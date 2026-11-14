/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright (C) 2026 The LineageOS Project
 */

#ifndef EXYNOS_CAMERA_TOF_H
#define EXYNOS_CAMERA_TOF_H

#include <hardware/camera3.h>
#include <system/graphics.h>
#include <CameraMetadata.h>

#include "ExynosCameraCommonInclude.h"

namespace android {

using ::android::hardware::camera::common::V1_0::helper::CameraMetadata;

/*
 * Time of flight camera exposed as a Camera2 depth camera. It runs next to
 * ExynosCamera and does not share its request flow.
 */
class ExynosCameraTOF {
public:
    ExynosCameraTOF(int serviceCameraId, bool front);
    ~ExynosCameraTOF();

    static status_t constructStaticInfo(camera_metadata_t **info, bool front);

    status_t initialize(const camera3_callback_ops_t *callbackOps);
    status_t configureStreams(camera3_stream_configuration_t *streamList);
    const camera_metadata_t *constructDefaultRequestSettings(int type);
    status_t processCaptureRequest(camera3_capture_request_t *request);
    status_t flush();
    void dump(int fd);

    int getServiceCameraId() const { return m_serviceCameraId; }
    bool isFront() const { return m_front; }

private:
    int m_sensorId(int nodeNum, bool leader);
    int m_cameraId() const { return m_front ? CAMERA_ID_FRONT_TOF : CAMERA_ID_BACK_TOF; }
    bool m_readSysfs(const char *name, char *value, size_t size);
    void m_loadFrequency();
    bool m_laserIsSafe();
    void m_loadCalibration();
    void m_computeDepth(const uint16_t *raw, uint16_t *depth, android_depth_points *points);
    status_t m_captureFrame(uint16_t *dst, android_depth_points *points);
    status_t m_probeSensor();

    int m_serviceCameraId;
    bool m_front;
    const camera3_callback_ops_t *m_callbackOps;
    camera_metadata_t *m_defaultSettings;
    Mutex m_lock;
    bool m_calibrated;
    float m_phaseOffset[2] = { 0, 0 };
    float m_freqHz[2];
    int m_highModel = 1; /* calibration model of the high frequency */
    bool m_laserBroken = false;
    double m_intrinsics[4]; /* cx, cy, fx, fy */
};

}; /* namespace android */

#endif /* EXYNOS_CAMERA_TOF_H */
