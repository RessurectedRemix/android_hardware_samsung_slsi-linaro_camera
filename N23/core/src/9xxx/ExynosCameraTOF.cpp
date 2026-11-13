/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright (C) 2026 The LineageOS Project
 */

#define LOG_TAG "ExynosCameraTOF"
#include <log/log.h>
#include <system/graphics.h>

#include <stdio.h>

#include "ExynosCameraTOF.h"
#include "ExynosCameraNode.h"

#ifdef USE_TOF_CAMERA

namespace android {

/* IMX516: 640x480 pixels of 5um */
static const int32_t TOF_WIDTH = 640;
static const int32_t TOF_HEIGHT = 480;
static const float TOF_PIXEL_PITCH_MM = 0.005f;
static const float TOF_FOCAL_LENGTH_MM = 2.65f;
static const float TOF_APERTURE = 1.4f;
static const int64_t TOF_FRAME_DURATION_NS = 33333333;

ExynosCameraTOF::ExynosCameraTOF(int serviceCameraId)
    : m_serviceCameraId(serviceCameraId),
      m_callbackOps(NULL),
      m_defaultSettings(NULL)
{
}

ExynosCameraTOF::~ExynosCameraTOF()
{
    if (m_defaultSettings != NULL) {
        free_camera_metadata(m_defaultSettings);
    }
}

status_t ExynosCameraTOF::constructStaticInfo(camera_metadata_t **info)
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
    };
    m.update(ANDROID_DEPTH_AVAILABLE_DEPTH_STREAM_CONFIGURATIONS, depthConfigs, 4);
    const int64_t depthMinDurations[] = {
        HAL_PIXEL_FORMAT_Y16, TOF_WIDTH, TOF_HEIGHT, TOF_FRAME_DURATION_NS,
    };
    m.update(ANDROID_DEPTH_AVAILABLE_DEPTH_MIN_FRAME_DURATIONS, depthMinDurations, 4);
    const int64_t depthStallDurations[] = {
        HAL_PIXEL_FORMAT_Y16, TOF_WIDTH, TOF_HEIGHT, 0,
    };
    m.update(ANDROID_DEPTH_AVAILABLE_DEPTH_STALL_DURATIONS, depthStallDurations, 4);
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
    const int32_t orientation = 90;
    m.update(ANDROID_SENSOR_ORIENTATION, &orientation, 1);

    const uint8_t facing = ANDROID_LENS_FACING_BACK;
    m.update(ANDROID_LENS_FACING, &facing, 1);
    m.update(ANDROID_LENS_INFO_AVAILABLE_FOCAL_LENGTHS, &TOF_FOCAL_LENGTH_MM, 1);
    m.update(ANDROID_LENS_INFO_AVAILABLE_APERTURES, &TOF_APERTURE, 1);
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
    const float focalLengthPx = TOF_FOCAL_LENGTH_MM / TOF_PIXEL_PITCH_MM;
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

static void logSysfsValue(const char *name)
{
    char path[128];
    char value[64] = {'\0'};

    snprintf(path, sizeof(path), "/sys/class/camera/rear/%s", name);
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        ALOGW("%s: cannot open %s", __FUNCTION__, path);
        return;
    }
    if (fgets(value, sizeof(value), fp) != NULL) {
        size_t length = strlen(value);
        if (length > 0 && value[length - 1] == '\n') value[length - 1] = '\0';
    }
    fclose(fp);
    ALOGI("%s: %s = %s", __FUNCTION__, name, value);
}

/* Powers the module through the sensor node without streaming, so the laser stays off */
status_t ExynosCameraTOF::m_probeSensor()
{
    status_t ret = NO_ERROR;
    ExynosCameraNode *node = new ExynosCameraNode();

    ret = node->create("SENSOR", CAMERA_ID_BACK_TOF);
    if (ret != NO_ERROR) {
        ALOGE("%s: create failed (%d)", __FUNCTION__, ret);
        delete node;
        return ret;
    }

    int nodeNum = BACK_TOF_CAMERA_FLITE_NUM;
    ret = node->open(nodeNum);
    if (ret != NO_ERROR) {
        ALOGE("%s: open(%d) failed (%d)", __FUNCTION__, nodeNum, ret);
        delete node;
        return ret;
    }

    unsigned int scenario = SENSOR_SCENARIO_VISION;
    unsigned int leader = 1;
    unsigned int position = CAMERA_ID_BACK_TOF;
    int input = ((scenario << INPUT_SENSOR_SHIFT) & INPUT_SENSOR_MASK) |
                ((position << INPUT_POSITION_SHIFT) & INPUT_POSITION_MASK) |
                (((unsigned int)nodeNum << INPUT_VINDEX_SHIFT) & INPUT_VINDEX_MASK) |
                ((leader << INPUT_LEADER_SHIFT) & INPUT_LEADER_MASK);

    ret = node->setInput(input);
    ALOGI("%s: node %d setInput(0x%x) returned %d", __FUNCTION__, nodeNum, input, ret);

    if (ret == NO_ERROR) {
        int active = -1;
        node->getControl(V4L2_CID_IS_G_ACTIVE_CAMERA, &active);
        ALOGI("%s: active camera control = %d", __FUNCTION__, active);

        logSysfsValue("rear_tof_sensorid");
        logSysfsValue("rear_tofcal_size");
        logSysfsValue("rear_tofcal_uid");
        logSysfsValue("rear_tof_check_pd");
    }

    node->close();
    delete node;
    return ret;
}

status_t ExynosCameraTOF::initialize(const camera3_callback_ops_t *callbackOps)
{
    Mutex::Autolock lock(m_lock);
    m_callbackOps = callbackOps;
    m_probeSensor();
    return OK;
}

status_t ExynosCameraTOF::configureStreams(__unused camera3_stream_configuration_t *streamList)
{
    ALOGE("%s: streaming of the ToF camera is not implemented yet", __FUNCTION__);
    return -ENOSYS;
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

status_t ExynosCameraTOF::processCaptureRequest(__unused camera3_capture_request_t *request)
{
    return -ENOSYS;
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
