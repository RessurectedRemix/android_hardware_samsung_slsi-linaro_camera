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

#define TOF_DEFAULT_CX 160.0
#define TOF_DEFAULT_CY 120.0
#define TOF_DEFAULT_F 272.0

using ::android::hardware::camera::common::V1_0::helper::CameraMetadata;

/*
 * Rear time of flight camera exposed as a Camera2 depth camera. It runs next to
 * ExynosCamera and does not share its request flow.
 */
class ExynosCameraTOF {
public:
    ExynosCameraTOF(int serviceCameraId);
    ~ExynosCameraTOF();

    static status_t constructStaticInfo(camera_metadata_t **info);

    status_t initialize(const camera3_callback_ops_t *callbackOps);
    status_t configureStreams(camera3_stream_configuration_t *streamList);
    const camera_metadata_t *constructDefaultRequestSettings(int type);
    status_t processCaptureRequest(camera3_capture_request_t *request);
    status_t flush();
    void dump(int fd);

    int getServiceCameraId() const { return m_serviceCameraId; }

private:
    static int m_sensorId(int nodeNum, bool leader);
    void m_loadCalibration();
    void m_computeDepth(const uint16_t *raw, uint16_t *depth, android_depth_points *points);
    status_t m_captureFrame(uint16_t *dst, android_depth_points *points);
    status_t m_probeSensor();

    int m_serviceCameraId;
    const camera3_callback_ops_t *m_callbackOps;
    camera_metadata_t *m_defaultSettings;
    Mutex m_lock;
    bool m_calibrated;
    float m_phaseOffset[2] = { 0, 0 };
    double m_intrinsics[4] = { TOF_DEFAULT_CX, TOF_DEFAULT_CY, TOF_DEFAULT_F, TOF_DEFAULT_F };
};

}; /* namespace android */

#endif /* EXYNOS_CAMERA_TOF_H */
