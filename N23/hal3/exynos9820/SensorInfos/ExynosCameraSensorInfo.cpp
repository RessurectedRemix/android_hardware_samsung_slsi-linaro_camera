/*
**
** Copyright 2017, Samsung Electronics Co. LTD
**
** Licensed under the Apache License, Version 2.0 (the "License");
** you may not use this file except in compliance with the License.
** You may obtain a copy of the License at
**
**     http://www.apache.org/licenses/LICENSE-2.0
**
** Unless required by applicable law or agreed to in writing, software
** distributed under the License is distributed on an "AS IS" BASIS,
** WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
** See the License for the specific language governing permissions and
** limitations under the License.
*/

/*#define LOG_NDEBUG 0 */
#define LOG_TAG "ExynosCameraSensorInfo"
#include <math.h>
#include <log/log.h>

#include "ExynosCameraSensorInfo.h"

namespace android {

/* Lens data as reported by the stock HAL of the Note10+, or of the S10 family with USE_BEYONDLTE_LENSES */
static void setLensInfo(ExynosCameraSensorInfoBase *info, float fNumber, float focalLength,
                        int focalLength35mm, float width, float height)
{
    info->aperture = fNumber;
    info->fNumber = fNumber;
    info->focalLength = focalLength;
    info->focalLengthIn35mmLength = focalLength35mm;
    info->sensorPhysicalSize[WIDTH] = width;
    info->sensorPhysicalSize[HEIGHT] = height;

    /* Ratios wider than 4:3 keep the full sensor width, the others crop it */
    const struct { int ratio; float aspect; } ratios[] = {
        { SIZE_RATIO_16_9, 16.0f / 9 }, { SIZE_RATIO_4_3, 4.0f / 3 }, { SIZE_RATIO_1_1, 1.0f },
        { SIZE_RATIO_3_2, 3.0f / 2 }, { SIZE_RATIO_5_4, 5.0f / 4 }, { SIZE_RATIO_5_3, 5.0f / 3 },
        { SIZE_RATIO_11_9, 11.0f / 9 }, { SIZE_RATIO_18P5_9, 18.5f / 9 }, { SIZE_RATIO_19_9, 19.0f / 9 },
    };
    for (const auto &r : ratios) {
        float w = (r.aspect >= 4.0f / 3) ? width : height * r.aspect;
        info->horizontalViewAngle[r.ratio] = 2 * atanf(w / 2 / focalLength) * 180 / M_PI;
    }
    info->verticalViewAngle = 2 * atanf(height / 2 / focalLength) * 180 / M_PI;
}

#ifdef USE_CONFLICTING_LISTS
__unused static char *CONFLICTING_LIST_OPEN_ID_REAR_0[] =
{
    TO_STRING(CAMERA_OPEN_ID_FRONT_1),
};

__unused static char *CONFLICTING_LIST_OPEN_ID_FRONT_1[] =
{
    TO_STRING(CAMERA_OPEN_ID_REAR_0),
};
#endif

static struct HAL_CameraInfo_t sCameraConfigTotalInfo[] = {
#ifdef CAMERA_OPEN_ID_REAR_0
    {
        CAMERA_OPEN_ID_REAR_0,
        CAMERA_FACING_BACK,
        BACK_ROTATION,  /* orientation */
        51,      /* resoruce_cost               : [0 , 100] */
#if 0 /* #ifdef USE_CONFLICTING_LISTS */
        CONFLICTING_LIST_OPEN_ID_REAR_0,
        TO_SIZE(CONFLICTING_LIST_OPEN_ID_REAR_0, char*),
#else
        NULL,
        0,
#endif
    },
#endif
#ifdef CAMERA_OPEN_ID_FRONT_1
    {
        CAMERA_OPEN_ID_FRONT_1,
        CAMERA_FACING_FRONT,
        FRONT_ROTATION,  /* orientation */
        51,      /* resoruce_cost               : [0 , 100] */
#if 0 /* #ifdef USE_CONFLICTING_LISTS */
        CONFLICTING_LIST_OPEN_ID_FRONT_1,
        TO_SIZE(CONFLICTING_LIST_OPEN_ID_FRONT_1, char*),
#else
        NULL,
        0,
#endif
    },
#endif
#ifdef CAMERA_OPEN_ID_REAR_2
    {
        CAMERA_SERVICE_ID_BACK_2,
        CAMERA_FACING_BACK,
        BACK_ROTATION,  /* orientation */
        51,      /* resoruce_cost               : [0 , 100] */
#if 0 /* #ifdef USE_CONFLICTING_LISTS */
        CONFLICTING_LIST_OPEN_ID_REAR_0,
        TO_SIZE(CONFLICTING_LIST_OPEN_ID_REAR_0, char*),
#else
        NULL,
        0,
#endif
    },
#endif

#ifdef CAMERA_OPEN_ID_REAR_3
    {
        CAMERA_SERVICE_ID_BACK_3,
        CAMERA_FACING_BACK,
        BACK_ROTATION,  /* orientation */
        51,      /* resoruce_cost               : [0 , 100] */
#if 0 /* #ifdef USE_CONFLICTING_LISTS */
        CONFLICTING_LIST_OPEN_ID_REAR_0,
        TO_SIZE(CONFLICTING_LIST_OPEN_ID_REAR_0, char*),
#else
        NULL,
        0,
#endif
    },
#endif

#ifdef CAMERA_OPEN_ID_REAR_4
    {
        CAMERA_SERVICE_ID_BACK_4,
        CAMERA_FACING_BACK,
        BACK_ROTATION,  /* orientation */
        51,      /* resoruce_cost               : [0 , 100] */
        NULL,
        0,
    },
#endif
#ifdef CAMERA_OPEN_ID_FRONT_2
    {
        CAMERA_SERVICE_ID_FRONT_SUB,
        CAMERA_FACING_FRONT,
        FRONT_ROTATION,  /* orientation */
        51,      /* resoruce_cost               : [0 , 100] */
        NULL,
        0,
    },
#endif
#ifdef CAMERA_OPEN_ID_REAR_TOF
    {
        CAMERA_SERVICE_ID_BACK_TOF,
        CAMERA_FACING_BACK,
        BACK_ROTATION,  /* orientation */
        51,      /* resoruce_cost               : [0 , 100] */
        NULL,
        0,
    },
#endif
#ifdef CAMERA_OPEN_ID_FRONT_TOF
    {
        CAMERA_SERVICE_ID_TOF_FRONT,
        CAMERA_FACING_FRONT,
        FRONT_ROTATION,  /* orientation */
        51,      /* resoruce_cost               : [0 , 100] */
        NULL,
        0,
    },
#endif


#ifdef CAMERA_OPEN_ID_LCAM_0
    {
        CAMERA_SERVICE_ID_LCAM_0,
        CAMERA_FACING_BACK,
        BACK_ROTATION,  /* orientation */
        100,      /* resoruce_cost               : [0 , 100] */
        NULL,
        0,
    },
#endif
};

bool m_getSensorGyroSupport(int cameraId)
{
    bool ret = false;

    switch (cameraId) {
#ifdef SUPPORT_SENSOR_GYRO_BACK_0
    case CAMERA_ID_BACK:
        ret = true;
        break;
#endif
#ifdef SUPPORT_SENSOR_GYRO_FRONT_0
    case CAMERA_ID_FRONT:
        ret = true;
        break;
#endif
#ifdef SUPPORT_SENSOR_GYRO_FRONT_1
    case CAMERA_ID_FRONT_2:
        ret = true;
        break;
#endif
    default:
        break;
    }

    return ret;
}

struct ExynosCameraSensorInfoBase *createExynosCameraSensorInfo(int cameraId, __unused int serviceCameraId)
{
    struct ExynosCameraSensorInfoBase *sensorInfo = NULL;
    int sensorId = getSensorId(cameraId);
    if (sensorId < 0) {
        ALOGE("[CAM_ID(%d)]-ERR(%s[%d]):Inavalid sensorId %d",
                cameraId, __FUNCTION__, __LINE__, sensorId);
        sensorId = SENSOR_NAME_NOTHING;
    }

    switch (sensorId) {
    case SENSOR_NAME_S5K2L7:
        sensorInfo = new ExynosCameraSensor2L7();
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K2L7");
        break;
    case SENSOR_NAME_S5K2P6:
        sensorInfo = new ExynosCameraSensor2P6();
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K2P6");
        break;
    case SENSOR_NAME_S5K2P8:
        sensorInfo = new ExynosCameraSensor2P8();
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K2P8");
        break;
    case SENSOR_NAME_S5K3M3:
    case SENSOR_NAME_S5K3M5: /* same modes as the 3M3 */
        sensorInfo = new ExynosCameraSensor3M3(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K3M3");
        break;
    case SENSOR_NAME_SAK2L3:
        sensorInfo = new ExynosCameraSensor2L3(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "SAK2L3");
        break;
    case SENSOR_NAME_IMX333:
        sensorInfo = new ExynosCameraSensorIMX333_2L2(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "IMX333");
        break;
    case SENSOR_NAME_S5K2L2:
        sensorInfo = new ExynosCameraSensorIMX333_2L2(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K2L2");
        break;
    case SENSOR_NAME_SAK2L4:
        sensorInfo = new ExynosCameraSensor2L4(serviceCameraId, sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "SAK2L4");
        break;
    case SENSOR_NAME_S5K3P9:
        sensorInfo = new ExynosCameraSensor3P9(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K3P9");
        break;
    case SENSOR_NAME_IMX320:
        sensorInfo = new ExynosCameraSensorIMX320_3H1(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "IMX320");
        break;
    case SENSOR_NAME_S5K3H1:
        sensorInfo = new ExynosCameraSensorIMX320_3H1(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K3H1");
        break;
    case SENSOR_NAME_S5K3J1:
        sensorInfo = new ExynosCameraSensor3J1(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K3J1");
        break;
    case SENSOR_NAME_S5K4HA:
        sensorInfo = new ExynosCameraSensor4HA(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K4HA");
        break;
    case SENSOR_NAME_S5K5E9:
        sensorInfo = new ExynosCameraSensor5E9(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K5E9");
        break;
    case SENSOR_NAME_S5K5F1:
        sensorInfo = new ExynosCameraSensorS5K5F1(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K5F1");
        break;
    case SENSOR_NAME_S5KRPB:
        sensorInfo = new ExynosCameraSensorS5KRPB(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "RPB");
        break;
    case SENSOR_NAME_S5K2P7SQ:
        sensorInfo = new ExynosCameraSensorS5K2P7SQ(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K2P7SQ");
        break;
    case SENSOR_NAME_S5K2T7SX:
        sensorInfo = new ExynosCameraSensorS5K2T7SX(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K2T7SX");
        break;
    case SENSOR_NAME_S5K6B2:
        sensorInfo = new ExynosCameraSensor6B2(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "6B2");
        break;
    case SENSOR_NAME_IMX576:
        sensorInfo = new ExynosCameraSensorIMX576(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "IMX576");
        break;
    case SENSOR_NAME_GC5035:
        sensorInfo = new ExynosCameraSensorGC5035(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "GC5035");
        /* The fourth rear camera is the macro, the second one the depth camera */
        if (cameraId == CAMERA_ID_BACK_4) {
            setLensInfo(sensorInfo, 2.4f, 2.13f, 30, 2.88511992f, 1.16384006f);
            sensorInfo->flashAvailable = ANDROID_FLASH_INFO_AVAILABLE_TRUE;
        }
        break;
    case SENSOR_NAME_S5K3L6:
        sensorInfo = new ExynosCameraSensor3L6(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K3L6");
        break;
    case SENSOR_NAME_IMX616:
        sensorInfo = new ExynosCameraSensorIMX616(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "IMX616");
        break;
    case SENSOR_NAME_IMX682:
        sensorInfo = new ExynosCameraSensorIMX682(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "IMX682");
        break;
    case SENSOR_NAME_S5K3L2:
        sensorInfo = new ExynosCameraSensor3L2(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K3L2");
        break;
    case SENSOR_NAME_S5K4H5YC:
        sensorInfo = new ExynosCameraSensor4H5YC(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "S5K4H5YC");
        break;
    case SENSOR_NAME_S5KGM1SP:
        sensorInfo = new ExynosCameraSensorGM1SP(sensorId);
        snprintf(sensorInfo->name, sizeof(sensorInfo->name), "GM1SP");
        break;
    default:
        android_printAssert(NULL, LOG_TAG, "[CAM_ID(%d)]-ASSERT(%s[%d]):Unknown sensorId %d",
                cameraId, __FUNCTION__, __LINE__, sensorId);
        break;
    }

    ////////////////////////////////////////////////
    // set common infomation
    sensorInfo->sensorId = sensorId;

    // decide sensor gyro.
    sensorInfo->sensorGyroSupport = m_getSensorGyroSupport(cameraId);

    ////////////////////////////////////////////////

    ALOGI("[CAM_ID(%d)]-INFO(%s[%d]):sensorId %d name %s",
            cameraId, __FUNCTION__, __LINE__, sensorId, sensorInfo->name);

    return sensorInfo;
}

struct HAL_CameraInfo_t *getExynosCameraVendorDeviceInfoByServiceCamId(int serviceCameraId)
{
    struct HAL_CameraInfo_t *cameraInfo = NULL;
    int size = getExynosCameraVendorDeviceInfoSize();

    for (int i = 0; i < size; i++) {
        if (sCameraConfigTotalInfo[i].cameraId == serviceCameraId) {
            cameraInfo = &sCameraConfigTotalInfo[i];
            break;
        }
    }
    return cameraInfo;
}

struct HAL_CameraInfo_t *getExynosCameraVendorDeviceInfoByCamIndex(int camIndex)
{
    return &sCameraConfigTotalInfo[camIndex];
}

int getExynosCameraVendorDeviceInfoSize()
{
    int size = sizeof(sCameraConfigTotalInfo) / sizeof(HAL_CameraInfo_t);
    return size;
}

ExynosCameraSensor2L7::ExynosCameraSensor2L7() : ExynosCameraSensor2L7Base()
{
    /* Use ExynosCameraSensor2L7Base Constructor */
    /* Optional capabilities */
    supportedCapabilities |= (CAPABILITIES_PRIVATE_REPROCESSING | CAPABILITIES_RAW |
                              CAPABILITIES_CONSTRAINED_HIGH_SPEED_VIDEO);
};

ExynosCameraSensor2P6::ExynosCameraSensor2P6() : ExynosCameraSensor2P6Base()
{
    /* Use ExynosCameraSensorS5K2P8Base Constructor */
    /* Optional capabilities : vendor feature */
    supportedCapabilities |= (CAPABILITIES_CONSTRAINED_HIGH_SPEED_VIDEO);
};

ExynosCameraSensor2P8::ExynosCameraSensor2P8() : ExynosCameraSensor2P8Base()
{
    /* Use ExynosCameraSensorS5K2P8Base Constructor */
};

ExynosCameraSensorIMX333_2L2::ExynosCameraSensorIMX333_2L2(int sensorId) : ExynosCameraSensorIMX333_2L2Base(sensorId)
{
    /* Use ExynosCameraSensorIMX333_2L2Base Constructor */
};

/*
 * The S5K2L4 module has a mechanical dual aperture (f/1.5 and f/2.4) driven by
 * the OIS MCU. Samsung's HAL publishes both stops through
 * ANDROID_LENS_INFO_AVAILABLE_APERTURES; without the list the HAL reports one
 * fixed f-number and apps never see the variable aperture.
 */
static float s_sensor2L4AvailableApertures[] = {1.5f, 2.4f};

/* RAW16 stream size, the full 4:3 mode. { width, height, minFrameDuration, ratioId } */
static int s_sensor2L4RawOutputList[][SIZE_OF_RESOLUTION] =
{
    { 4032, 3024, 33331760, SIZE_RATIO_4_3 },
};

ExynosCameraSensor2L4::ExynosCameraSensor2L4(int serviceCameraId, int sensorId) : ExynosCameraSensor2L4Base(serviceCameraId, sensorId)
{
    /* Use ExynosCameraSensor2L4Base Constructor */
    availableApertureValues = s_sensor2L4AvailableApertures;
    availableApertureValuesLength = sizeof(s_sensor2L4AvailableApertures) / sizeof(s_sensor2L4AvailableApertures[0]);
    rawOutputList = s_sensor2L4RawOutputList;
    rawOutputListMax = sizeof(s_sensor2L4RawOutputList) / (sizeof(int) * SIZE_OF_RESOLUTION);
    supportedCapabilities |= (CAPABILITIES_PRIVATE_REPROCESSING | CAPABILITIES_RAW |
                              CAPABILITIES_CONSTRAINED_HIGH_SPEED_VIDEO);
};

ExynosCameraSensor3P9::ExynosCameraSensor3P9(int sensorId) : ExynosCameraSensor3P9Base(sensorId)
{
    /* Use ExynosCameraSensor3P9Base Constructor */
    /* ultra wide */
    setLensInfo(this, 2.2f, 1.8f, 13, 4.608f, 3.456f);
#ifdef USE_BEYONDLTE_LENSES
    flashAvailable = ANDROID_FLASH_INFO_AVAILABLE_FALSE;
#endif
};

ExynosCameraSensorIMX320_3H1::ExynosCameraSensorIMX320_3H1(int sensorId) : ExynosCameraSensorIMX320_3H1Base(sensorId)
{
    /* Use ExynosCameraSensorIMX320_3H1Base Constructor */
    /* Optional capabilities */
    supportedCapabilities |= (CAPABILITIES_BURST_CAPTURE | CAPABILITIES_PRIVATE_REPROCESSING);
    supportedHwLevel = ANDROID_INFO_SUPPORTED_HARDWARE_LEVEL_FULL;
    aperture = 1.9f;
    fNumber = 1.9f;
};

ExynosCameraSensorIMX576::ExynosCameraSensorIMX576(int sensorId) : ExynosCameraSensorIMX576Base(sensorId)
{
    /* Use ExynosCameraSensorIMX576Base Constructor */
};

ExynosCameraSensorGC5035::ExynosCameraSensorGC5035(int sensorId) : ExynosCameraSensorGC5035Base(sensorId)
{
    /* Use ExynosCameraSensorGC5035Base Constructor */
    /* Lens data as reported by the stock HAL of the F62 */
    setLensInfo(this, 2.4f, 1.95f, 18, 3.65111065f, 2.73833275f);
};

ExynosCameraSensor3L6::ExynosCameraSensor3L6(int sensorId) : ExynosCameraSensor3L6Base(sensorId)
{
    /* Use ExynosCameraSensor3L6Base Constructor */
    /* Lens data as reported by the stock HAL of the F62 */
    setLensInfo(this, 2.2f, 1.74f, 13, 4.48f, 3.36f);
};

ExynosCameraSensorIMX616::ExynosCameraSensorIMX616(int sensorId) : ExynosCameraSensorIMX616Base(sensorId)
{
    /* Use ExynosCameraSensorIMX616Base Constructor */
    /* Lens data as reported by the stock HAL of the F62 */
    setLensInfo(this, 2.2f, 3.72f, 25, 5.2224f, 3.9168f);
};

ExynosCameraSensorIMX682::ExynosCameraSensorIMX682(int sensorId) : ExynosCameraSensorIMX682Base(sensorId)
{
    /* Use ExynosCameraSensorIMX682Base Constructor */
    /* Lens data as reported by the stock HAL of the F62 */
    setLensInfo(this, 1.8f, 5.23f, 24, 7.424f, 5.5552f);
};

ExynosCameraSensor2L3::ExynosCameraSensor2L3(int sensorId) : ExynosCameraSensor2L3Base(sensorId)
{
    /* Optional capabilities : vendor feature */
    supportedHwLevel = ANDROID_INFO_SUPPORTED_HARDWARE_LEVEL_FULL;

    supportedCapabilities |= (CAPABILITIES_PRIVATE_REPROCESSING | CAPABILITIES_RAW |
                                CAPABILITIES_CONSTRAINED_HIGH_SPEED_VIDEO);
};

ExynosCameraSensor3J1::ExynosCameraSensor3J1(int sensorId) : ExynosCameraSensor3J1Base(sensorId)
{
    /* Use ExynosCameraSensor3J1Base Constructor */
    supportedCapabilities |= (CAPABILITIES_BURST_CAPTURE | CAPABILITIES_PRIVATE_REPROCESSING);
    supportedHwLevel = ANDROID_INFO_SUPPORTED_HARDWARE_LEVEL_FULL;
#ifdef USE_BEYONDLTE_LENSES
    setLensInfo(this, 1.9f, 3.3f, 25, 4.451f, 3.338f);
#else
    setLensInfo(this, 2.2f, 3.25f, 25, 4.451f, 3.338f);
#endif
};

ExynosCameraSensor3M3::ExynosCameraSensor3M3(int sensorId) : ExynosCameraSensor3M3Base(sensorId)
{
    /* Use ExynosCameraSensorS5K3M3Base Constructor */
    /* telephoto, f/2.1 on the S5K3M5 (Note10+) and f/2.4 on the S5K3M3 (S10) */
    setLensInfo(this, sensorId == SENSOR_NAME_S5K3M5 ? 2.1f : 2.4f, 6.0f, 52, 4.032f, 3.024f);
#ifdef USE_BEYONDLTE_LENSES
    minimumFocusDistance = 2.0f;
    hyperFocalDistance = 0.1388889f;
#endif
};

ExynosCameraSensorS5K5F1::ExynosCameraSensorS5K5F1(int sensorId) : ExynosCameraSensorS5K5F1Base(sensorId)
{
    gain = 20;                      // 2.0;
    exposureTime = 332 * 100000;    // 33.2ms;
    ledCurrent = 5;                 // 450mA
    ledPulseDelay = 0 * 100000;     // 0ms
    ledPulseWidth = 240 * 100000;   // 24ms
    ledMaxTime = 10 * 1000;         // 10s;

    gainRange[MIN] = 1;
    gainRange[MAX] = 160;
    ledCurrentRange[MIN] = 1;                // 0mA
    ledCurrentRange[MAX] = 10;               // 950mA
    ledPulseDelayRange[MIN] = 0 * 100000;    // 0.0ms
    ledPulseDelayRange[MAX] = 1000 * 100000; // 100.0ms
    ledPulseWidthRange[MIN] = 0 * 100000;    // 0.0ms
    ledPulseWidthRange[MAX] = 333 * 100000;  // 33.3ms
    ledMaxTimeRange[MIN] = 1 * 1000;         // 1s
    ledMaxTimeRange[MAX] = 10 * 1000;        // 10s
};

ExynosCameraSensorS5KRPB::ExynosCameraSensorS5KRPB(int sensorId) : ExynosCameraSensorS5KRPBBase(sensorId)
{
    /* Use ExynosCameraSensorS5KRPBBase Constructor */
};

ExynosCameraSensorS5K2P7SQ::ExynosCameraSensorS5K2P7SQ(int sensorId) : ExynosCameraSensor2P7SQBase(sensorId)
{
    /* Use ExynosCameraSensorS5K2P7SQBase Constructor */
    supportedCapabilities |= (CAPABILITIES_RAW) | (CAPABILITIES_YUV_REPROCESSING);
};

ExynosCameraSensorS5K2T7SX::ExynosCameraSensorS5K2T7SX(int sensorId) : ExynosCameraSensor2T7SXBase(sensorId)
{
    /* Use ExynosCameraSensorS5KRPBBase Constructor */
};

ExynosCameraSensor6B2::ExynosCameraSensor6B2(int sensorId) : ExynosCameraSensor6B2Base(sensorId)
{
    /* Use ExynosCameraSensorS5KRPBBase Constructor */
    colorTransformMatrix1 = COLOR_MATRIX1_S5K6B2_3X3;
    colorTransformMatrix2 = COLOR_MATRIX2_S5K6B2_3X3;
    forwardMatrix1 = FORWARD_MATRIX1_S5K6B2_3X3;
    forwardMatrix2 = FORWARD_MATRIX2_S5K6B2_3X3;
    supportedCapabilities |= (CAPABILITIES_YUV_REPROCESSING);
};

ExynosCameraSensor5E9::ExynosCameraSensor5E9(int sensorId) : ExynosCameraSensor5E9Base(sensorId)
{
    /* Use ExynosCameraSensorS5K5E9Base Constructor */
};

ExynosCameraSensor4HA::ExynosCameraSensor4HA(int sensorId) : ExynosCameraSensor4HABase(sensorId)
{
    /* Use ExynosCameraSensorS5K4HABase Constructor */
    /* Secondary front camera (beyond2lte); the base class reports a rear one */
    lensFacing = ANDROID_LENS_FACING_FRONT;
};

ExynosCameraSensor3L2::ExynosCameraSensor3L2(int sensorId) : ExynosCameraSensor3L2Base(sensorId)
{
    /* Use ExynosCameraSensorS5K3L2Base Constructor */
};

ExynosCameraSensor4H5YC::ExynosCameraSensor4H5YC(int sensorId) : ExynosCameraSensor4H5YCBase(sensorId)
{
    /* Use ExynosCameraSensorS5K4H5YCBase Constructor */
    lensFacing = ANDROID_LENS_FACING_FRONT;
    if (lensFacing == ANDROID_LENS_FACING_BACK) {
        orientation = BACK_ROTATION;
    } else {
        orientation = FRONT_ROTATION;
    }

    minimumFocusDistance = 0.0f;
    afModes = AVAILABLE_AF_MODES_FIXED;
    afModesLength = ARRAY_LENGTH(AVAILABLE_AF_MODES_FIXED);
    focusDistanceCalibration = ANDROID_LENS_INFO_FOCUS_DISTANCE_CALIBRATION_UNCALIBRATED;
};

ExynosCameraSensorGM1SP::ExynosCameraSensorGM1SP(int sensorId) : ExynosCameraSensorGM1SPBase(sensorId)
{
    /* Use ExynosCameraSensorS5K5E9Base Constructor */
    sessionKeys = AVAILABLE_SESSION_KEYS_VENDOR;
    sessionKeysLength = ARRAY_LENGTH(AVAILABLE_SESSION_KEYS_VENDOR);
    supportedCapabilities |= (CAPABILITIES_RAW) | (CAPABILITIES_YUV_REPROCESSING);
};

/* Convert Id to the one for HAL. Refer to the enum CAMERA_ID in ExynosCameraSensorInfoBase.h  */
int getCameraIdInfo(cameraId_Info *camIdInfo)
{
    uint32_t numOfSensors = 1;
    camIdInfo->scenario = SCENARIO_NORMAL;

    switch (camIdInfo->serviceCameraId) {
        /* open ID */
#ifdef CAMERA_OPEN_ID_REAR_0
        case CAMERA_OPEN_ID_REAR_0:
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_BACK;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = CAMERA_INDEX_REAR_0;
            camIdInfo->numOfSensors = 1;
            camIdInfo->logicalSyncType = -1;
            break;
#endif
#ifdef CAMERA_OPEN_ID_FRONT_1
        case CAMERA_OPEN_ID_FRONT_1:
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_FRONT;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = CAMERA_INDEX_FRONT_1;
            camIdInfo->numOfSensors = 1;
            camIdInfo->logicalSyncType = -1;
            break;
#endif
#ifdef CAMERA_OPEN_ID_REAR_2
        case CAMERA_SERVICE_ID_BACK_2:
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_BACK_2;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = CAMERA_INDEX_REAR_2;
            camIdInfo->numOfSensors = 1;
            camIdInfo->logicalSyncType = -1;
            break;
#endif

#ifdef CAMERA_OPEN_ID_REAR_3
        case CAMERA_SERVICE_ID_BACK_3:
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_BACK_3;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = CAMERA_INDEX_REAR_3;
            camIdInfo->numOfSensors = 1;
            camIdInfo->logicalSyncType = -1;
            break;
#endif

#ifdef CAMERA_OPEN_ID_REAR_4
        case CAMERA_SERVICE_ID_BACK_4:
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_BACK_4;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = CAMERA_INDEX_REAR_4;
            camIdInfo->numOfSensors = 1;
            camIdInfo->logicalSyncType = -1;
            break;
#endif
#ifdef CAMERA_OPEN_ID_FRONT_2
        case CAMERA_SERVICE_ID_FRONT_SUB:
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_FRONT_2;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = CAMERA_INDEX_FRONT_2;
            camIdInfo->numOfSensors = 1;
            camIdInfo->logicalSyncType = -1;
            break;
#endif
#ifdef CAMERA_OPEN_ID_REAR_TOF
        case CAMERA_SERVICE_ID_BACK_TOF:
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_BACK_TOF;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = CAMERA_INDEX_REAR_TOF;
            camIdInfo->numOfSensors = 1;
            camIdInfo->logicalSyncType = -1;
            break;
#endif
#ifdef CAMERA_OPEN_ID_FRONT_TOF
        case CAMERA_SERVICE_ID_TOF_FRONT:
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_FRONT_TOF;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = CAMERA_INDEX_FRONT_TOF;
            camIdInfo->numOfSensors = 1;
            camIdInfo->logicalSyncType = -1;
            break;
#endif


#ifdef CAMERA_OPEN_ID_LCAM_0
        case CAMERA_SERVICE_ID_LCAM_0:
#if defined (LCAM_0_ID_0) && defined (LCAM_0_ID_1)
            camIdInfo->cameraId[MAIN_CAM] = LCAM_0_ID_0;
            camIdInfo->cameraId[SUB_CAM] = LCAM_0_ID_1;
#else
            camIdInfo->cameraId[MAIN_CAM] = CAMERA_ID_BACK;
            camIdInfo->cameraId[SUB_CAM] = CAMERA_ID_BACK_3;
#endif
            camIdInfo->camInfoIndex = CAMERA_INDEX_LCAM_0;
            camIdInfo->numOfSensors = 2;
            camIdInfo->scenario = SCENARIO_DUAL_REAR_ZOOM;
            camIdInfo->logicalSyncType = SENSOR_SYNC_TYPE_CALIBRATED;
        break;
#endif
        default:
            ALOGV("ERR(%s[%d]:Invaild Camera Id(%d)", __FUNCTION__, __LINE__, camIdInfo->serviceCameraId);
            camIdInfo->cameraId[MAIN_CAM] = -1;
            camIdInfo->cameraId[SUB_CAM] = -1;
            camIdInfo->camInfoIndex = -1;
            camIdInfo->numOfSensors = -1;
            camIdInfo->logicalSyncType = -1;
            break;
    }

    return camIdInfo->numOfSensors;
}

int getPhysicalIdFromInternalId(int id)
{
    int serviceID = -1;

    switch (id) {
        case CAMERA_ID_BACK:
#ifdef  CAMERA_OPEN_ID_REAR_0
            serviceID = CAMERA_OPEN_ID_REAR_0;
#endif
            break;
        case CAMERA_ID_FRONT:
#ifdef  CAMERA_OPEN_ID_FRONT_1
            serviceID = CAMERA_OPEN_ID_FRONT_1;
#endif
            break;

        case CAMERA_ID_BACK_2:
#ifdef  CAMERA_OPEN_ID_REAR_2
            serviceID = CAMERA_SERVICE_ID_BACK_2;
#endif
            break;
        case CAMERA_ID_BACK_3:
#ifdef  CAMERA_OPEN_ID_REAR_3
            serviceID = CAMERA_SERVICE_ID_BACK_3;
#endif
            break;
        case CAMERA_ID_BACK_4:
#ifdef  CAMERA_OPEN_ID_REAR_4
            serviceID = CAMERA_SERVICE_ID_BACK_4;
#endif
            break;
        case CAMERA_ID_FRONT_2:
#ifdef  CAMERA_OPEN_ID_FRONT_2
            serviceID = CAMERA_SERVICE_ID_FRONT_SUB;
#endif
            break;
        case CAMERA_ID_BACK_TOF:
#ifdef  CAMERA_OPEN_ID_REAR_TOF
            serviceID = CAMERA_SERVICE_ID_BACK_TOF;
#endif
            break;
        case CAMERA_ID_FRONT_TOF:
#ifdef  CAMERA_OPEN_ID_FRONT_TOF
            serviceID = CAMERA_SERVICE_ID_TOF_FRONT;
#endif
            break;

        default:
            return -1;
    }
    return serviceID;
}

}; /* namespace android */
