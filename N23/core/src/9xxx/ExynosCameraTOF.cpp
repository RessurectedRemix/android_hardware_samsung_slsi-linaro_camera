/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright (C) 2026 The LineageOS Project
 */

#define LOG_TAG "ExynosCameraTOF"
#include <log/log.h>
#include <system/graphics.h>

#include <math.h>
#include <stdio.h>
#include <sync/sync.h>
#include <utils/Timers.h>

#include "ExynosCameraTOF.h"
#include "ExynosCameraNode.h"
#include "ExynosCameraMemory.h"
#include "ExynosCameraUtils.h"
#include "ExynosGraphicBuffer.h"

#ifdef USE_TOF_CAMERA

namespace android {

/*
 * IMX516 (Note10+) in its binned 320x240 mode, IMX316 (S10 5G) in its native 240x180 mode, both with
 * 10um pixels and two taps per pixel
 */
static const bool TOF_IS_IMX316 = BACK_4_CAMERA_SENSOR_NAME == SENSOR_NAME_IMX316 ||
                                  FRONT_3_CAMERA_SENSOR_NAME == SENSOR_NAME_IMX316;
static const int32_t TOF_WIDTH = TOF_IS_IMX316 ? 240 : 320;
static const int32_t TOF_HEIGHT = TOF_IS_IMX316 ? 180 : 240;
static const float TOF_PIXEL_PITCH_MM = 0.01f;
static const float TOF_FOCAL_LENGTH_MM = TOF_IS_IMX316 ? 2.03f : 2.72f;
static const float TOF_APERTURE = TOF_IS_IMX316 ? 1.2f : 1.4f;
static const int64_t TOF_FRAME_DURATION_NS = 33333333;
/* A frame holds 8 subframes: four phases at the low frequency, then four at the high one */
static const int TOF_RAW_WIDTH = TOF_WIDTH * 2;
static const int TOF_RAW_HEIGHT = TOF_HEIGHT * 8;
static const float TOF_FREQ_HZ[2] = { TOF_IS_IMX316 ? 20.0e6f : 20.15e6f, TOF_IS_IMX316 ? 100.0e6f : 100.75e6f };
static const float TOF_MIN_AMPLITUDE = 20.0f;
static const int TOF_BUFFERS = 4;
static const int32_t TOF_MAX_POINTS = TOF_WIDTH * TOF_HEIGHT;

ExynosCameraTOF::ExynosCameraTOF(int serviceCameraId, bool front)
    : m_serviceCameraId(serviceCameraId),
      m_front(front),
      m_callbackOps(NULL),
      m_defaultSettings(NULL),
      m_calibrated(false)
{
    m_intrinsics[0] = TOF_WIDTH / 2.0;
    m_intrinsics[1] = TOF_HEIGHT / 2.0;
    m_intrinsics[2] = m_intrinsics[3] = TOF_FOCAL_LENGTH_MM / TOF_PIXEL_PITCH_MM;
    m_freqHz[0] = TOF_FREQ_HZ[0];
    m_freqHz[1] = TOF_FREQ_HZ[1];
}

ExynosCameraTOF::~ExynosCameraTOF()
{
    if (m_defaultSettings != NULL) {
        free_camera_metadata(m_defaultSettings);
    }
}

status_t ExynosCameraTOF::constructStaticInfo(camera_metadata_t **info, bool front)
{
    CameraMetadata m;

    const uint8_t capabilities[] = { ANDROID_REQUEST_AVAILABLE_CAPABILITIES_DEPTH_OUTPUT };
    m.update(ANDROID_REQUEST_AVAILABLE_CAPABILITIES, capabilities, 1);

    const uint8_t hwLevel = ANDROID_INFO_SUPPORTED_HARDWARE_LEVEL_LIMITED;
    m.update(ANDROID_INFO_SUPPORTED_HARDWARE_LEVEL, &hwLevel, 1);

    const int32_t maxStreams[] = { 0, 1, 0 };
    m.update(ANDROID_REQUEST_MAX_NUM_OUTPUT_STREAMS, maxStreams, 3);
    const int32_t maxInputStreams = 0;
    m.update(ANDROID_REQUEST_MAX_NUM_INPUT_STREAMS, &maxInputStreams, 1);
    const uint8_t pipelineMaxDepth = 4;
    m.update(ANDROID_REQUEST_PIPELINE_MAX_DEPTH, &pipelineMaxDepth, 1);
    const int32_t partialResultCount = 1;
    m.update(ANDROID_REQUEST_PARTIAL_RESULT_COUNT, &partialResultCount, 1);

    /* android.depth */
    const int32_t depthConfigs[] = {
        HAL_PIXEL_FORMAT_Y16, TOF_WIDTH, TOF_HEIGHT, ANDROID_DEPTH_AVAILABLE_DEPTH_STREAM_CONFIGURATIONS_OUTPUT,
        HAL_PIXEL_FORMAT_BLOB, TOF_MAX_POINTS, 1, ANDROID_DEPTH_AVAILABLE_DEPTH_STREAM_CONFIGURATIONS_OUTPUT,
    };
    m.update(ANDROID_DEPTH_AVAILABLE_DEPTH_STREAM_CONFIGURATIONS, depthConfigs, 8);
    const int64_t depthMinDurations[] = {
        HAL_PIXEL_FORMAT_Y16, TOF_WIDTH, TOF_HEIGHT, TOF_FRAME_DURATION_NS,
        HAL_PIXEL_FORMAT_BLOB, TOF_MAX_POINTS, 1, TOF_FRAME_DURATION_NS,
    };
    m.update(ANDROID_DEPTH_AVAILABLE_DEPTH_MIN_FRAME_DURATIONS, depthMinDurations, 8);
    const int64_t depthStallDurations[] = {
        HAL_PIXEL_FORMAT_Y16, TOF_WIDTH, TOF_HEIGHT, 0,
        HAL_PIXEL_FORMAT_BLOB, TOF_MAX_POINTS, 1, 0,
    };
    m.update(ANDROID_DEPTH_AVAILABLE_DEPTH_STALL_DURATIONS, depthStallDurations, 8);
    m.update(ANDROID_DEPTH_MAX_DEPTH_SAMPLES, &TOF_MAX_POINTS, 1);
    const uint8_t depthIsExclusive = ANDROID_DEPTH_DEPTH_IS_EXCLUSIVE_TRUE;
    m.update(ANDROID_DEPTH_DEPTH_IS_EXCLUSIVE, &depthIsExclusive, 1);

    /* android.sensor and android.lens */
    const int32_t pixelArraySize[] = { TOF_WIDTH, TOF_HEIGHT };
    m.update(ANDROID_SENSOR_INFO_PIXEL_ARRAY_SIZE, pixelArraySize, 2);
    const int32_t activeArraySize[] = { 0, 0, TOF_WIDTH, TOF_HEIGHT };
    m.update(ANDROID_SENSOR_INFO_ACTIVE_ARRAY_SIZE, activeArraySize, 4);
    const float physicalSize[] = { TOF_WIDTH * TOF_PIXEL_PITCH_MM, TOF_HEIGHT * TOF_PIXEL_PITCH_MM };
    m.update(ANDROID_SENSOR_INFO_PHYSICAL_SIZE, physicalSize, 2);
    const uint8_t timestampSource = ANDROID_SENSOR_INFO_TIMESTAMP_SOURCE_REALTIME;
    m.update(ANDROID_SENSOR_INFO_TIMESTAMP_SOURCE, &timestampSource, 1);
    const int32_t orientation = front ? 270 : 90;
    m.update(ANDROID_SENSOR_ORIENTATION, &orientation, 1);

    const uint8_t facing = front ? ANDROID_LENS_FACING_FRONT : ANDROID_LENS_FACING_BACK;
    m.update(ANDROID_LENS_FACING, &facing, 1);
    /* The lens of the front camera of the S10 5G is f/1.6 with 1.92 mm */
    const float focalLength = front && TOF_IS_IMX316 ? 1.92f : TOF_FOCAL_LENGTH_MM;
    const float aperture = front && TOF_IS_IMX316 ? 1.6f : TOF_APERTURE;
    m.update(ANDROID_LENS_INFO_AVAILABLE_FOCAL_LENGTHS, &focalLength, 1);
    m.update(ANDROID_LENS_INFO_AVAILABLE_APERTURES, &aperture, 1);
    const float filterDensity = 0.0f;
    m.update(ANDROID_LENS_INFO_AVAILABLE_FILTER_DENSITIES, &filterDensity, 1);
    const uint8_t ois = ANDROID_LENS_OPTICAL_STABILIZATION_MODE_OFF;
    m.update(ANDROID_LENS_INFO_AVAILABLE_OPTICAL_STABILIZATION, &ois, 1);
    const float minFocusDistance = 0.0f;
    m.update(ANDROID_LENS_INFO_MINIMUM_FOCUS_DISTANCE, &minFocusDistance, 1);
    const uint8_t focusCalibration = ANDROID_LENS_INFO_FOCUS_DISTANCE_CALIBRATION_UNCALIBRATED;
    m.update(ANDROID_LENS_INFO_FOCUS_DISTANCE_CALIBRATION, &focusCalibration, 1);

    const uint8_t poseReference = ANDROID_LENS_POSE_REFERENCE_PRIMARY_CAMERA;
    m.update(ANDROID_LENS_POSE_REFERENCE, &poseReference, 1);
    const float poseRotation[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    m.update(ANDROID_LENS_POSE_ROTATION, poseRotation, 4);
    const float poseTranslation[] = { 0.0f, 0.0f, 0.0f };
    m.update(ANDROID_LENS_POSE_TRANSLATION, poseTranslation, 3);
    const float focalLengthPx = focalLength / TOF_PIXEL_PITCH_MM;
    const float intrinsics[] = { focalLengthPx, focalLengthPx, TOF_WIDTH / 2.0f, TOF_HEIGHT / 2.0f, 0.0f };
    m.update(ANDROID_LENS_INTRINSIC_CALIBRATION, intrinsics, 5);
    const float distortion[] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    m.update(ANDROID_LENS_DISTORTION, distortion, 5);

    const uint8_t flashAvailable = ANDROID_FLASH_INFO_AVAILABLE_FALSE;
    m.update(ANDROID_FLASH_INFO_AVAILABLE, &flashAvailable, 1);

    const uint8_t croppingType = ANDROID_SCALER_CROPPING_TYPE_CENTER_ONLY;
    m.update(ANDROID_SCALER_CROPPING_TYPE, &croppingType, 1);
    const float maxDigitalZoom = 1.0f;
    m.update(ANDROID_SCALER_AVAILABLE_MAX_DIGITAL_ZOOM, &maxDigitalZoom, 1);

    /* android.request keys */
    const int32_t requestKeys[] = { ANDROID_CONTROL_MODE };
    m.update(ANDROID_REQUEST_AVAILABLE_REQUEST_KEYS, requestKeys, 1);
    const int32_t resultKeys[] = { ANDROID_SENSOR_TIMESTAMP };
    m.update(ANDROID_REQUEST_AVAILABLE_RESULT_KEYS, resultKeys, 1);

    /* The characteristics keys have to include all of the keys, including themselves */
    Vector<int32_t> keys;
    camera_metadata_t *raw = m.release();
    for (size_t i = 0; i < get_camera_metadata_entry_count(raw); i++) {
        camera_metadata_ro_entry_t entry;
        if (get_camera_metadata_ro_entry(raw, i, &entry) == OK) {
            keys.push_back(entry.tag);
        }
    }
    m.acquire(raw);
    keys.push_back(ANDROID_REQUEST_AVAILABLE_CHARACTERISTICS_KEYS);
    m.update(ANDROID_REQUEST_AVAILABLE_CHARACTERISTICS_KEYS, keys.array(), keys.size());

    *info = m.release();
    return (*info != NULL) ? OK : NO_MEMORY;
}

bool ExynosCameraTOF::m_readSysfs(const char *name, char *value, size_t size)
{
    char path[128];
    const char *side = m_front ? "front" : "rear";

    snprintf(path, sizeof(path), "/sys/class/camera/%s/%s_%s", side, side, name);
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        ALOGW("%s: cannot open %s", __FUNCTION__, path);
        return false;
    }
    value[0] = '\0';
    if (fgets(value, size, fp) != NULL) {
        size_t length = strlen(value);
        if (length > 0 && value[length - 1] == '\n') value[length - 1] = '\0';
    }
    fclose(fp);
    ALOGI("%s: %s = %s", __FUNCTION__, path, value);
    return true;
}

/*
 * A photodiode in the module measures the light of the laser while it runs. The stock HAL shuts the ToF down when
 * its value leaves a range (1 to 139 for the IMX516, 1 to 249 for the IMX316), which means that the laser or its
 * diffuser is broken. Stock averages the register over the 8 subframes of the embedded data of a frame. The
 * register read through sysfs is a different measurement (about 600 on a working IMX516, 0 while the laser is
 * off), so only a dead photodiode is detected here.
 */
bool ExynosCameraTOF::m_laserIsSafe()
{
    char value[16];

    if (!m_readSysfs("tof_check_pd", value, sizeof(value))) return false;

    return atoi(value) >= 1;
}

/*
 * The front module runs its high frequency at 80 MHz in the 0xCB46 mode and the transmit clock of the kernel moves
 * it to 83 MHz in some radio bands (register 0x1049, 0.74 MHz per step). The modes of the rear module all use 100 MHz.
 */
void ExynosCameraTOF::m_loadFrequency()
{
    char value[64];

    if (!m_front || !TOF_IS_IMX316) return;

    int mode = m_readSysfs("tofcal_uid", value, sizeof(value)) ? atoi(value) : 0;
    bool tx83 = m_readSysfs("tof_freq", value, sizeof(value)) && atoi(value) == 83;

    if (mode == 0xCB46) {
        m_freqHz[1] = tx83 ? 83.0e6f : 80.0e6f;
        m_highModel = 2;
    } else if (tx83) {
        m_freqHz[1] = 83.0e6f;
    }
}

int ExynosCameraTOF::m_sensorId(int nodeNum, bool leader)
{
    return ((SENSOR_SCENARIO_VISION << INPUT_SENSOR_SHIFT) & INPUT_SENSOR_MASK) |
           ((m_cameraId() << INPUT_POSITION_SHIFT) & INPUT_POSITION_MASK) |
           (((nodeNum - FIMC_IS_VIDEO_BAS_NUM) << INPUT_VINDEX_SHIFT) & INPUT_VINDEX_MASK) |
           ((leader << INPUT_LEADER_SHIFT) & INPUT_LEADER_MASK);
}


/* Reads the numbers of the MessagePack calibration blob stored in the module EEPROM */
struct MsgPack {
    const uint8_t *p, *end;

    uint32_t get(int n) { uint32_t v = 0; while (n-- > 0 && p < end) v = v << 8 | *p++; return v; }
    uint32_t length() {
        uint8_t t = p < end ? *p++ : 0;
        if ((t & 0xe0) == 0x80 || (t & 0xf0) == 0x90) return t & 15;
        return (t == 0xdc || t == 0xde) ? get(2) : (t == 0xdd || t == 0xdf) ? get(4) : 0;
    }
    double number() {
        uint8_t t = p < end ? *p++ : 0;
        if (t <= 0x7f || t >= 0xe0) return (int8_t)t;
        uint32_t hi = t == 0xcb ? get(4) : 0, b = get(t == 0xca || t == 0xce ? 4 : t == 0xcb ? 4 : t == 0xcd ? 2 : 1);
        if (t == 0xca) { float f; memcpy(&f, &b, 4); return f; }
        if (t == 0xcb) { uint64_t q = (uint64_t)hi << 32 | b; double d; memcpy(&d, &q, 8); return d; }
        return b;
    }
    void skip() {
        uint8_t t = p < end ? *p : 0;
        if ((t & 0xf0) == 0x80 || t == 0xde || t == 0xdf) { for (uint32_t n = length() * 2; n--;) skip(); }
        else if ((t & 0xf0) == 0x90 || t == 0xdc || t == 0xdd) { for (uint32_t n = length(); n--;) skip(); }
        else number();
    }
};

/* The "RB" container holds a copy of the "MP" block, which is a length-prefixed MessagePack map */
void ExynosCameraTOF::m_loadCalibration()
{
    uint8_t data[2048];
    FILE *fp = fopen(m_front ? "/sys/class/camera/front/front_tofcal" : "/sys/class/camera/rear/rear_tofcal", "rb");
    size_t size = fp ? fread(data, 1, sizeof(data), fp) : 0;
    if (fp) fclose(fp);

    for (size_t i = 0; i + 6 < size; i++) {
        uint32_t length = data[i + 2] | data[i + 3] << 8 | data[i + 4] << 16 | (uint32_t)data[i + 5] << 24;
        if (data[i] != 'M' || data[i + 1] != 'P' || length > size - i - 6) continue;

        MsgPack mp = { data + i + 6, data + i + 6 + length };
        for (uint32_t n = mp.length(); n--;) {
            int key = (int)mp.number();
            if (key == 8) { /* intrinsics of the full sensor, the IMX516 has 640x480 pixels: cx, cy, fx, fy */
                for (uint32_t m = mp.length(); m--;) {
                    int k = (int)mp.number();
                    double v = mp.number() / (TOF_IS_IMX316 ? 1 : 2);
                    if (k >= 9 && k <= 12) m_intrinsics[k - 9] = v;
                }
            } else if (key == 22) { /* per frequency phase offset model, the first term is the constant */
                for (int f = 0, nf = mp.length(); f < nf; f++) {
                    for (uint32_t m = mp.length(); m--;) {
                        int k = (int)mp.number();
                        if (k == 2 && (f == 0 || f == m_highModel)) {
                            for (uint32_t c = mp.length(), j = 0; j < c; j++) {
                                double v = mp.number();
                                if (j == 0) m_phaseOffset[f == 0 ? 0 : 1] = v;
                            }
                        } else {
                            mp.number();
                        }
                    }
                }
            } else {
                mp.skip();
            }
        }
        m_calibrated = true;
        ALOGI("%s: offsets %f %f, intrinsics %f %f %f %f", __FUNCTION__, m_phaseOffset[0], m_phaseOffset[1],
              m_intrinsics[0], m_intrinsics[1], m_intrinsics[2], m_intrinsics[3]);
        return;
    }
    ALOGE("%s: no calibration data", __FUNCTION__);
}

/*
 * Every subframe holds the two tap images interleaved by column. The tap difference removes the
 * ambient light, the four phases give I and Q, and the 20 MHz phase resolves the wraps of the
 * 100 MHz phase.
 */
void ExynosCameraTOF::m_computeDepth(const uint16_t *raw, uint16_t *depth, android_depth_points *points)
{
    const float c = 299792458.0f;
    const float range[2] = { c / (2 * m_freqHz[0]), c / (2 * m_freqHz[1]) };
    const double fx = m_intrinsics[2], fy = m_intrinsics[3];

    if (points != NULL) points->num_points = 0;
    for (int y = 0; y < TOF_HEIGHT; y++) {
        for (int x = 0; x < TOF_WIDTH; x++) {
            float dist[2], amplitude[2];

            for (int f = 0; f < 2; f++) {
                float d[4];
                for (int p = 0; p < 4; p++) {
                    const uint16_t *row = raw + ((f * 4 + p) * TOF_HEIGHT + y) * TOF_RAW_WIDTH;
                    d[p] = (float)row[2 * x] - (float)row[2 * x + 1];
                }
                float i = d[0] - d[2], q = d[1] - d[3];
                float phase = m_phaseOffset[f] - atan2f(q, i);
                phase -= 2 * (float)M_PI * floorf(phase / (2 * (float)M_PI));
                dist[f] = phase / (2 * (float)M_PI) * range[f];
                amplitude[f] = fabsf(i) + fabsf(q);
            }

            /* Distances slightly in front of the sensor wrap to the end of the range */
            float coarse = dist[0] > range[0] * 0.98f ? dist[0] - range[0] : dist[0];
            float meters = dist[1] + roundf((coarse - dist[1]) / range[1]) * range[1];
            float amp = fminf(amplitude[0], amplitude[1]);

            uint16_t value = 0;
            if (amp >= TOF_MIN_AMPLITUDE && meters > 0) {
                /* The measured distance is radial, Android wants the distance along the optical axis */
                double nx = (x + 0.5 - m_intrinsics[0]) / fx, ny = (y + 0.5 - m_intrinsics[1]) / fy;
                float z = meters / sqrt(1 + nx * nx + ny * ny);
                int mm = (int)(z * 1000 + 0.5f);
                int confidence = 1 + (int)fminf(6.0f, amp / 30.0f);
                if (mm > 0 && mm < 0x2000) value = mm | confidence << 13;
                if (points != NULL && z > 0) {
                    float *point = points->xyzc_points + 4 * points->num_points++;
                    point[0] = nx * z;
                    point[1] = ny * z;
                    point[2] = z;
                    point[3] = fminf(1.0f, amp / 200.0f);
                }
            }
            if (depth != NULL) depth[y * TOF_WIDTH + x] = value;
        }
    }
}

/*
 * Streams the sensor for TOF_BUFFERS frames, computes the depth of the last frame into dst or points and stops again,
 * so the laser is only on for a fraction of a second.
 */
status_t ExynosCameraTOF::m_captureFrame(uint16_t *dst, android_depth_points *points)
{
    const int leaderNum = m_front ? FRONT_TOF_CAMERA_FLITE_NUM : BACK_TOF_CAMERA_FLITE_NUM;
    const int bayerNum = getFliteCaptureNodenum(m_cameraId(), leaderNum);
    const int format = V4L2_PIX_FMT_SBGGR16;
    const int bayerBytes = getBayerLineSize(TOF_RAW_WIDTH, format) * TOF_RAW_HEIGHT;
    const int leaderBytes = 32 * 64 * 2;
    ExynosCameraNode *leader = new ExynosCameraNode();
    ExynosCameraNode *bayer = new ExynosCameraNode();
    ExynosCameraIonAllocator ion;
    ExynosCameraBuffer lBuf[TOF_BUFFERS], bBuf[TOF_BUFFERS], done;
    status_t ret = NO_ERROR;
    int idx = 0, started = 0;

    if (m_laserBroken) return -ENODEV;
    unsigned int leaderBpp[2] = {0, 0};
    unsigned int bayerBpp[2] = {(unsigned int)getBayerLineSize(TOF_RAW_WIDTH, format), 0};

    ion.init(false);
    leader->create("FLITE", m_cameraId());
    bayer->create("BAYER", m_cameraId());

    if ((ret = leader->open(leaderNum)) != NO_ERROR || (ret = bayer->open(bayerNum)) != NO_ERROR ||
        (ret = leader->setInput(m_sensorId(leaderNum, true))) != NO_ERROR) goto out;

    leader->setControl(V4L2_CID_IS_HAL_VERSION, IS_HAL_VER_3_2);
    leader->setControl(V4L2_CID_IS_S_SENSOR_SIZE,
                       (TOF_RAW_WIDTH << SENSOR_SIZE_WIDTH_SHIFT) | (TOF_RAW_HEIGHT << SENSOR_SIZE_HEIGHT_SHIFT));

    if ((ret = bayer->setInput(m_sensorId(leaderNum, false))) != NO_ERROR) goto out;

    leader->setSize(32, 64);
    leader->setColorFormat(format, 2);
    leader->setBufferType(TOF_BUFFERS, V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE, V4L2_CAMERA_MEMORY_TYPE);
    bayer->setSize(TOF_RAW_WIDTH, TOF_RAW_HEIGHT);
    bayer->setColorFormat(format, 2);
    bayer->setBufferType(TOF_BUFFERS, V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE, V4L2_CAMERA_MEMORY_TYPE);

    if ((ret = leader->setFormat(leaderBpp)) != NO_ERROR || (ret = leader->reqBuffers()) != NO_ERROR ||
        (ret = bayer->setFormat(bayerBpp)) != NO_ERROR || (ret = bayer->reqBuffers()) != NO_ERROR) goto out;

    for (int i = 0; i < TOF_BUFFERS; i++) {
        ExynosCameraBuffer *b[2] = {&lBuf[i], &bBuf[i]};
        int bytes[2] = {leaderBytes, bayerBytes};

        for (int n = 0; n < 2; n++) {
            b[n]->index = i;
            b[n]->planeCount = 2;
            b[n]->hasMetaPlane = true;
            b[n]->size[0] = bytes[n];
            b[n]->size[1] = EXYNOS_CAMERA_META_PLANE_SIZE;
            for (int p = 0; p < 2; p++) {
                if ((ret = ion.alloc(b[n]->size[p], &b[n]->fd[p], &b[n]->addr[p], true)) != NO_ERROR) goto out;
            }
        }

        struct camera2_shot_ext *shot = (struct camera2_shot_ext *)lBuf[i].addr[1];
        memset(shot, 0, sizeof(*shot));
        shot->shot.magicNumber = SHOT_MAGIC_NUMBER;
        shot->shot.ctl.request.frameCount = i + 1;
        shot->shot.ctl.sensor.frameDuration = TOF_FRAME_DURATION_NS;
        setMetaNodeLeaderRequest(shot, 1);
        setMetaNodeLeaderVideoID(shot, leaderNum - FIMC_IS_VIDEO_BAS_NUM);
        setMetaNodeLeaderPixFormat(shot, format);
        setMetaNodeLeaderInputSize(shot, 0, 0, TOF_RAW_WIDTH, TOF_RAW_HEIGHT);
        setMetaNodeLeaderOutputSize(shot, 0, 0, TOF_RAW_WIDTH, TOF_RAW_HEIGHT);
        setMetaNodeCaptureRequest(shot, PERFRAME_BACK_VC0_POS, 1);
        setMetaNodeCaptureVideoID(shot, PERFRAME_BACK_VC0_POS, bayerNum - FIMC_IS_VIDEO_BAS_NUM);
        setMetaNodeCapturePixFormat(shot, PERFRAME_BACK_VC0_POS, format);
        setMetaNodeCaptureInputSize(shot, PERFRAME_BACK_VC0_POS, 0, 0, TOF_RAW_WIDTH, TOF_RAW_HEIGHT);
        setMetaNodeCaptureOutputSize(shot, PERFRAME_BACK_VC0_POS, 0, 0, TOF_RAW_WIDTH, TOF_RAW_HEIGHT);
    }

    if ((ret = bayer->start()) != NO_ERROR || (ret = leader->start()) != NO_ERROR) goto out;
    started = 1;
    for (int i = 0; i < TOF_BUFFERS; i++) bayer->putBuffer(&bBuf[i]);
    for (int i = 0; i < TOF_BUFFERS; i++) leader->putBuffer(&lBuf[i]);

    if ((ret = leader->setControl(V4L2_CID_IS_S_STREAM, IS_ENABLE_STREAM)) != NO_ERROR) goto out;

    for (int i = 0; i < TOF_BUFFERS; i++) {
        if ((ret = bayer->polling()) != NO_ERROR || (ret = bayer->getBuffer(&done, &idx)) != NO_ERROR) break;
        /* The laser is on for sure from the second frame on */
        if (i > 0 && !m_laserIsSafe()) {
            ALOGE("%s: laser photodiode out of range, closing the ToF", __FUNCTION__);
            m_laserBroken = true;
            ret = -ENODEV;
            break;
        }
    }
    if (ret == NO_ERROR) {
        m_loadFrequency();
        m_computeDepth((const uint16_t *)done.addr[0], dst, points);
    }

out:
    if (started) {
        leader->setControl(V4L2_CID_IS_S_STREAM, IS_DISABLE_STREAM);
        bayer->stop();
        leader->stop();
    }
    bayer->clrBuffers();
    leader->clrBuffers();
    for (int i = 0; i < TOF_BUFFERS; i++) {
        for (int p = 0; p < 2; p++) {
            ion.free(lBuf[i].size[p], &lBuf[i].fd[p], &lBuf[i].addr[p], true);
            ion.free(bBuf[i].size[p], &bBuf[i].fd[p], &bBuf[i].addr[p], true);
        }
    }
    bayer->close();
    leader->close();
    delete bayer;
    delete leader;
    return ret;
}

/* Powers the module through the sensor node without streaming, so the laser stays off */
status_t ExynosCameraTOF::m_probeSensor()
{
    status_t ret = NO_ERROR;
    ExynosCameraNode *node = new ExynosCameraNode();

    ret = node->create("SENSOR", m_cameraId());
    if (ret != NO_ERROR) {
        ALOGE("%s: create failed (%d)", __FUNCTION__, ret);
        delete node;
        return ret;
    }

    int nodeNum = m_front ? FRONT_TOF_CAMERA_FLITE_NUM : BACK_TOF_CAMERA_FLITE_NUM;
    ret = node->open(nodeNum);
    if (ret != NO_ERROR) {
        ALOGE("%s: open(%d) failed (%d)", __FUNCTION__, nodeNum, ret);
        delete node;
        return ret;
    }

    int input = m_sensorId(nodeNum, true);
    ret = node->setInput(input);
    ALOGI("%s: node %d setInput(0x%x) returned %d", __FUNCTION__, nodeNum, input, ret);

    if (ret == NO_ERROR) {
        int active = -1;
        node->getControl(V4L2_CID_IS_G_ACTIVE_CAMERA, &active);
        ALOGI("%s: active camera control = %d", __FUNCTION__, active);

        char value[64];
        m_readSysfs("tof_sensorid", value, sizeof(value));
        m_readSysfs("tofcal_size", value, sizeof(value));
        m_readSysfs("tofcal_uid", value, sizeof(value));
        m_readSysfs("tof_check_pd", value, sizeof(value));
    }

    node->close();
    delete node;
    return ret;
}

status_t ExynosCameraTOF::initialize(const camera3_callback_ops_t *callbackOps)
{
    Mutex::Autolock lock(m_lock);
    m_callbackOps = callbackOps;
    m_loadFrequency();
    m_loadCalibration();
    m_probeSensor();
    return OK;
}

status_t ExynosCameraTOF::configureStreams(camera3_stream_configuration_t *streamList)
{
    if (streamList == NULL || streamList->num_streams != 1) return -EINVAL;

    camera3_stream_t *stream = streamList->streams[0];
    bool depth16 = stream->format == HAL_PIXEL_FORMAT_Y16 && stream->width == (uint32_t)TOF_WIDTH &&
                   stream->height == (uint32_t)TOF_HEIGHT;
    bool cloud = stream->format == HAL_PIXEL_FORMAT_BLOB && stream->width == (uint32_t)TOF_MAX_POINTS &&
                 stream->height == 1;
    if (!depth16 && !cloud) {
        ALOGE("%s: unsupported stream %dx%d format %#x", __FUNCTION__, stream->width, stream->height,
              stream->format);
        return -EINVAL;
    }

    stream->usage |= GRALLOC_USAGE_SW_WRITE_OFTEN;
    stream->max_buffers = 2;
    return OK;
}

const camera_metadata_t *ExynosCameraTOF::constructDefaultRequestSettings(__unused int type)
{
    Mutex::Autolock lock(m_lock);

    if (m_defaultSettings == NULL) {
        CameraMetadata settings;
        const uint8_t controlMode = ANDROID_CONTROL_MODE_OFF;
        settings.update(ANDROID_CONTROL_MODE, &controlMode, 1);
        m_defaultSettings = settings.release();
    }
    return m_defaultSettings;
}

status_t ExynosCameraTOF::processCaptureRequest(camera3_capture_request_t *request)
{
    Mutex::Autolock lock(m_lock);

    if (request->num_output_buffers != 1) return -EINVAL;

    camera3_stream_buffer_t out = request->output_buffers[0];
    void *dst = NULL;
    const bool cloud = out.stream->format == HAL_PIXEL_FORMAT_BLOB;

    if (out.acquire_fence >= 0) {
        sync_wait(out.acquire_fence, 1000);
        close(out.acquire_fence);
    }

    status_t ret = vendor::graphics::ExynosGraphicBufferMapper::get().lock(*out.buffer, GRALLOC_USAGE_SW_WRITE_OFTEN,
            cloud ? Rect(TOF_MAX_POINTS, 1) : Rect(TOF_WIDTH, TOF_HEIGHT), &dst);
    if (ret == NO_ERROR) {
        ret = cloud ? m_captureFrame(NULL, (android_depth_points *)dst) : m_captureFrame((uint16_t *)dst, NULL);
        vendor::graphics::ExynosGraphicBufferMapper::get().unlock(*out.buffer);
    }

    out.acquire_fence = -1;
    out.release_fence = -1;
    out.status = (ret == NO_ERROR) ? CAMERA3_BUFFER_STATUS_OK : CAMERA3_BUFFER_STATUS_ERROR;

    CameraMetadata result;
    const int64_t timestamp = systemTime(SYSTEM_TIME_MONOTONIC);
    result.update(ANDROID_SENSOR_TIMESTAMP, &timestamp, 1);

    camera3_notify_msg_t msg = {};
    msg.type = CAMERA3_MSG_SHUTTER;
    msg.message.shutter.frame_number = request->frame_number;
    msg.message.shutter.timestamp = timestamp;
    m_callbackOps->notify(m_callbackOps, &msg);

    camera3_capture_result_t res = {};
    res.frame_number = request->frame_number;
    res.result = result.getAndLock();
    res.num_output_buffers = 1;
    res.output_buffers = &out;
    res.partial_result = 1;
    m_callbackOps->process_capture_result(m_callbackOps, &res);
    result.unlock(res.result);
    return OK;
}

status_t ExynosCameraTOF::flush()
{
    return OK;
}

void ExynosCameraTOF::dump(int fd)
{
    dprintf(fd, "ExynosCameraTOF: service camera id %d\n", m_serviceCameraId);
}

}; /* namespace android */

#endif /* USE_TOF_CAMERA */
