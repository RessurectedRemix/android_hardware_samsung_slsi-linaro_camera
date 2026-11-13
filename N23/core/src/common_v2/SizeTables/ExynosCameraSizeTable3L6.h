/*
**
** Copyright 2013, Samsung Electronics Co. LTD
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

#ifndef EXYNOS_CAMERA_LUT_3L6_H
#define EXYNOS_CAMERA_LUT_3L6_H

#include "ExynosCameraConfig.h"

/* -------------------------
    SIZE_RATIO_16_9 = 0,
    SIZE_RATIO_4_3,
    SIZE_RATIO_1_1,
    SIZE_RATIO_3_2,
    SIZE_RATIO_5_4,
    SIZE_RATIO_5_3,
    SIZE_RATIO_11_9,
    SIZE_RATIO_18P5_9,
    SIZE_RATIO_END
----------------------------
    RATIO_ID,
    SENSOR_W   = 1,
    SENSOR_H,
    BNS_W,
    BNS_H,
    BCROP_W,
    BCROP_H,
    BDS_W,
    BDS_H,
    TARGET_W,
    TARGET_H,
-----------------------------
    Sensor Margin Width  = 0,
    Sensor Margin Height = 0
-----------------------------*/

static int PREVIEW_SIZE_LUT_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = 1440p */

    /* 16:9 (Single, Dual) */
    { SIZE_RATIO_16_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2256      ,   /* [bcrop  ] */
      2688      , 1512      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /* 4:3 (Single, Dual) */
    { SIZE_RATIO_4_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 3000      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3000      , 3000      ,   /* [bcrop  ] */
      2016      , 2016      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    /* 3:2 (Single, Dual) */
    { SIZE_RATIO_3_2,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2666      ,   /* [bcrop  ] */
      2688      , 1792      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    /* 5:4 (Single, Dual) */
    { SIZE_RATIO_5_4,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3750      , 3000      ,   /* [bcrop  ] */
      2480      , 1984      ,   /* [bds    ] */
      1344      , 1080      ,   /* [target ] */
    },
    /* 5:3 (Single, Dual) */
    { SIZE_RATIO_5_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2400      ,   /* [bcrop  ] */
      2640      , 1584      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    /* 11:9 (Single, Dual) */
    { SIZE_RATIO_11_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3666      , 3000      ,   /* [bcrop  ] */
      2464      , 2016      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    /* Dummy (not used) */
    { SIZE_RATIO_9_16,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      1688      , 3000      ,   /* [bcrop  ] */
      1688      , 3000      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    /* 18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 1946      ,   /* [bcrop  ] */
      2688      , 1306      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    },
};

static int PREVIEW_SIZE_LUT_3L6_BNS[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.5
       BDS       = 1440p */

    /* 16:9 (Single, Dual) */
    { SIZE_RATIO_16_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2256      ,   /* [bcrop  ] */
      1920      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /* 4:3 (Single, Dual) */
    { SIZE_RATIO_4_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 3000      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3000      , 3000      ,   /* [bcrop  ] */
      1080      , 1080      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    /* 3:2 (Single, Dual) */
    { SIZE_RATIO_3_2,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2666      ,   /* [bcrop  ] */
      1616      , 1080      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    /* 5:4 (Single, Dual) */
    { SIZE_RATIO_5_4,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3750      , 3000      ,   /* [bcrop  ] */
      1344      , 1080      ,   /* [bds    ] */
      1344      , 1080      ,   /* [target ] */
    },
    /* 5:3 (Single, Dual) */
    { SIZE_RATIO_5_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2400      ,   /* [bcrop  ] */
      1792      , 1080      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    /* 11:9 (Single, Dual) */
    { SIZE_RATIO_11_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3666      , 3000      ,   /* [bcrop  ] */
      1312      , 1080      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    /* Dummy (not used) */
    { SIZE_RATIO_9_16,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      1688      , 3000      ,   /* [bcrop  ] */
      1688      , 3000      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    /* 18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 1946      ,   /* [bcrop  ] */
      2224      , 1080      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    },
};

static int PICTURE_SIZE_LUT_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = OFF */

    /* 16:9 (Single, Dual) */
    { SIZE_RATIO_16_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2256      ,   /* [bcrop  ] */
      4000      , 2256      ,   /* [bds    ] */
      4000      , 2256      ,   /* [target ] */
    },
    /* 4:3 (Single, Dual) */
    { SIZE_RATIO_4_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 3000      ,   /* [bcrop  ] */
      4000      , 3000      ,   /* [bds    ] */
      4000      , 3000      ,   /* [target ] */
    },
    /* 1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3000      , 3000      ,   /* [bcrop  ] */
      3000      , 3000      ,   /* [bds    ] */
      3000      , 3000      ,   /* [target ] */
    },
    /* 18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 1946      ,   /* [bcrop  ] */
      4000      , 1946      ,   /* [bds    ] */
      4000      , 1946      ,   /* [target ] */
    },
};

static int VIDEO_SIZE_LUT_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = 1440p */

    /* 16:9 (Single, Dual) */
    { SIZE_RATIO_16_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2256      ,   /* [bcrop  ] */
      2688      , 1512      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /* 4:3 (Single, Dual) */
    { SIZE_RATIO_4_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 3000      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3000      , 3000      ,   /* [bcrop  ] */
      2016      , 2016      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    /* 3:2 (Single, Dual) */
    { SIZE_RATIO_3_2,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2666      ,   /* [bcrop  ] */
      2688      , 1792      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    /* 5:4 (Single, Dual) */
    { SIZE_RATIO_5_4,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3750      , 3000      ,   /* [bcrop  ] */
      2480      , 1984      ,   /* [bds    ] */
      1344      , 1080      ,   /* [target ] */
    },
    /* 5:3 (Single, Dual) */
    { SIZE_RATIO_5_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2400      ,   /* [bcrop  ] */
      2640      , 1584      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    /* 11:9 (Single, Dual) */
    { SIZE_RATIO_11_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3666      , 3000      ,   /* [bcrop  ] */
      2464      , 2016      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    /* Dummy (not used) */
    { SIZE_RATIO_9_16,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      1688      , 3000      ,   /* [bcrop  ] */
      1688      , 3000      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    /* 18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 1946      ,   /* [bcrop  ] */
      2688      , 1306      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    },
};

static int VIDEO_SIZE_LUT_120FPS_HIGH_SPEED_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = ON
       BNS ratio = 1.0
       BDS       = ON */

    /* HD_120 16:9 (Single) */
    { SIZE_RATIO_16_9,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      992       , 558       ,   /* [bcrop  ] */
      992       , 558       ,   /* [bds    ] */
      1280      , 720       ,   /* [target ] */
    },
    /* HD_120 4:3 (Single) */
    { SIZE_RATIO_4_3,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      992       , 744       ,   /* [bcrop  ] */
      960       , 720       ,   /* [bds    ] */
      960       , 720       ,   /* [target ] */
    },
    /* HD_120 1:1 (Single) */
    { SIZE_RATIO_1_1,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      744       , 744       ,   /* [bcrop  ] */
      720       , 720       ,   /* [bds    ] */
      720       , 720       ,   /* [target ] */
    },
    /* HD_120 3:2 (Single) */
    { SIZE_RATIO_3_2,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      992       , 660       ,   /* [bcrop  ] */
      992       , 660       ,   /* [bds    ] */
      1056      , 704       ,   /* [target ] */
    },
};

static int VIDEO_SIZE_LUT_240FPS_HIGH_SPEED_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = ON
       BNS ratio = 1.0
       BDS       = ON */

    /* HD_240 16:9 (Single) */
    { SIZE_RATIO_16_9,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      992       , 558       ,   /* [bcrop  ] */
      992       , 558       ,   /* [bds    ] */
      1280      , 720       ,   /* [target ] */
    },
    /* HD_240 4:3 (Single) */
    { SIZE_RATIO_4_3,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      992       , 744       ,   /* [bcrop  ] */
      960       , 720       ,   /* [bds    ] */
      960       , 720       ,   /* [target ] */
    },
    /* HD_240 1:1 (Single) */
    { SIZE_RATIO_1_1,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      744       , 744       ,   /* [bcrop  ] */
      720       , 720       ,   /* [bds    ] */
      720       , 720       ,   /* [target ] */
    },
    /* HD_240 3:2 (Single) */
    { SIZE_RATIO_3_2,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      992       , 660       ,   /* [bcrop  ] */
      992       , 660       ,   /* [bds    ] */
      1056      , 704       ,   /* [target ] */
    },
};

static int VIDEO_SIZE_LUT_SSM_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = ON
       BNS ratio = 1.0
       BDS       = ON */

    /* HD_240 16:9 (Single) */
    { SIZE_RATIO_16_9,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      992       , 558       ,   /* [bcrop  ] */
      992       , 558       ,   /* [bds    ] */
      1280      , 720       ,   /* [target ] */
    },
};

static int VTCALL_SIZE_LUT_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = 2
       BNS ratio = 1.0
       BDS       = ON */

    /* 16:9 (VT_Call) */
    { SIZE_RATIO_16_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2256      ,   /* [bcrop  ] */
      1920      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /* 4:3 (VT_Call) */
    { SIZE_RATIO_4_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 3000      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 1:1 (VT_Call) */
    { SIZE_RATIO_1_1,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3000      , 3000      ,   /* [bcrop  ] */
      1080      , 1080      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    /* 3:2 (VT_Call) */
    { SIZE_RATIO_3_2,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2666      ,   /* [bcrop  ] */
      1616      , 1080      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    /* 11:9 (VT_Call) */
    { SIZE_RATIO_11_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3666      , 3000      ,   /* [bcrop  ] */
      1584      , 1296      ,   /* [bds    ] */
      1232      , 1008      ,   /* [target ] */
    },
};

static int FAST_AE_STABLE_SIZE_LUT_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = ON
       BNS ratio = 4.0 / FPS = 120
       BDS       = ON */

    /* FAST_AE 4:3 (Single) */
    { SIZE_RATIO_4_3,
     (992 + 0) ,(744 + 0),   /* [sensor ] */
      992       , 744       ,   /* [bns    ] */
      992       , 744       ,   /* [bcrop  ] */
      992       , 744       ,   /* [bds    ] */
      1008      , 756       ,   /* [target ] */
    },
};

static int PREVIEW_FULL_SIZE_LUT_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = 1080p */

    /* 16:9 (Single) */
    { SIZE_RATIO_16_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2256      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 4:3 (Single) */
    { SIZE_RATIO_4_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 3000      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3000      , 3000      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 3:2 (Single) */
    { SIZE_RATIO_3_2,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2666      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 5:4 (Single) */
    { SIZE_RATIO_5_4,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3750      , 3000      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 5:3 (Single) */
    { SIZE_RATIO_5_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2400      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* 11:9 (Single) */
    { SIZE_RATIO_11_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3666      , 3000      ,   /* [bcrop  ] */
      2688      , 2016      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /* Dummy (not used) */
    { SIZE_RATIO_9_16,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      1688      , 3000      ,   /* [bcrop  ] */
      1688      , 3000      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
};

static int PICTURE_FULL_SIZE_LUT_3L6[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = 1080p */

    /* 16:9 (Single) */
    { SIZE_RATIO_16_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2256      ,   /* [bcrop  ] */
      4000      , 2256      ,   /* [bds    ] */
      4000      , 2256      ,   /* [target ] */
    },
    /* 4:3 (Single) */
    { SIZE_RATIO_4_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 3000      ,   /* [bcrop  ] */
      4000      , 3000      ,   /* [bds    ] */
      4000      , 3000      ,   /* [target ] */
    },
    /* 1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3000      , 3000      ,   /* [bcrop  ] */
      3000      , 3000      ,   /* [bds    ] */
      3000      , 3000      ,   /* [target ] */
    },
    /* 3:2 (Single) */
    { SIZE_RATIO_3_2,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2666      ,   /* [bcrop  ] */
      4000      , 2666      ,   /* [bds    ] */
      4000      , 2666      ,   /* [target ] */
    },
    /* 5:4 (Single) */
    { SIZE_RATIO_5_4,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3750      , 3000      ,   /* [bcrop  ] */
      3750      , 3000      ,   /* [bds    ] */
      3750      , 3000      ,   /* [target ] */
    },
    /* 5:3 (Single) */
    { SIZE_RATIO_5_3,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      4000      , 2400      ,   /* [bcrop  ] */
      4000      , 2400      ,   /* [bds    ] */
      4000      , 2400      ,   /* [target ] */
    },
    /* 11:9 (Single) */
    { SIZE_RATIO_11_9,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      3666      , 3000      ,   /* [bcrop  ] */
      3666      , 3000      ,   /* [bds    ] */
      3666      , 3000      ,   /* [target ] */
    },
    /* Dummy (not used) */
    { SIZE_RATIO_9_16,
     (4000 + 0) ,(3000 + 0),   /* [sensor ] */
      4000      , 3000      ,   /* [bns    ] */
      1688      , 3000      ,   /* [bcrop  ] */
      1688      , 3000      ,   /* [bds    ] */
      1688      , 3000      ,   /* [target ] */
    },
};

/* yuv stream size list */
static int S5K3L6_YUV_LIST[][SIZE_OF_RESOLUTION] =
{
    /* { width, height, minFrameDuration, ratioId } */
    { 4000, 3000, 33331760, SIZE_RATIO_4_3},
    { 4000, 2256, 33331760, SIZE_RATIO_16_9},
    { 3000, 3000, 33331760, SIZE_RATIO_1_1},
    { 3968, 2976, 33331760, SIZE_RATIO_4_3},
    { 3840, 2160, 16665880, SIZE_RATIO_16_9},
    { 3264, 2448, 16665880, SIZE_RATIO_4_3},
    { 3264, 1836, 16665880, SIZE_RATIO_16_9},
    { 2976, 2976, 16665880, SIZE_RATIO_1_1},
    { 2880, 2160, 16665880, SIZE_RATIO_4_3},
    { 2560, 1440, 16665880, SIZE_RATIO_16_9},
    { 2160, 2160, 16665880, SIZE_RATIO_1_1},
    { 2048, 1152, 16665880, SIZE_RATIO_16_9},
    { 1920, 1080, 16665880, SIZE_RATIO_16_9},
    { 1440, 1080, 16665880, SIZE_RATIO_4_3},
    { 1088, 1088, 16665880, SIZE_RATIO_1_1},
    { 1280,  720, 16665880, SIZE_RATIO_16_9},
    { 1056,  704, 16665880, SIZE_RATIO_3_2},
    { 1024,  768, 16665880, SIZE_RATIO_4_3},
    {  960,  720, 16665880, SIZE_RATIO_4_3},
    {  800,  450, 16665880, SIZE_RATIO_16_9},
    {  720,  720, 16665880, SIZE_RATIO_1_1},
    {  720,  480, 16665880, SIZE_RATIO_3_2},
    {  640,  480, 16665880, SIZE_RATIO_4_3},
    {  352,  288, 16665880, SIZE_RATIO_11_9},
    {  320,  240, 16665880, SIZE_RATIO_4_3},
    {  256,  144, 16665880, SIZE_RATIO_16_9}, /* DngCreatorTest */
    {  176,  144, 16665880, SIZE_RATIO_11_9}, /* RecordingTest */
};

/* availble Jpeg size (only for  HAL_PIXEL_FORMAT_BLOB) */
static int S5K3L6_JPEG_LIST[][SIZE_OF_RESOLUTION] =
{
    /* { width, height, minFrameDuration, ratioId } */
    { 4000, 3000, 50000000, SIZE_RATIO_4_3},
    { 4000, 2256, 50000000, SIZE_RATIO_16_9},
    { 3000, 3000, 50000000, SIZE_RATIO_1_1},
    { 3968, 2976, 50000000, SIZE_RATIO_4_3},
    { 3840, 2160, 50000000, SIZE_RATIO_16_9},
    { 3264, 2448, 50000000, SIZE_RATIO_4_3},
    { 3264, 1836, 50000000, SIZE_RATIO_16_9},
    { 2976, 2976, 50000000, SIZE_RATIO_1_1},
    { 2880, 2160, 50000000, SIZE_RATIO_4_3},
    { 2560, 1440, 50000000, SIZE_RATIO_16_9},
    { 2160, 2160, 50000000, SIZE_RATIO_1_1},
    { 2048, 1152, 50000000, SIZE_RATIO_16_9},
    { 1920, 1080, 33331760, SIZE_RATIO_16_9},
    { 1440, 1080, 33331760, SIZE_RATIO_4_3},
    { 1088, 1088, 33331760, SIZE_RATIO_1_1},
    { 1280,  720, 33331760, SIZE_RATIO_16_9},
    { 1056,  704, 33331760, SIZE_RATIO_3_2},
    { 1024,  768, 33331760, SIZE_RATIO_4_3},
    {  960,  720, 33331760, SIZE_RATIO_4_3},
    {  800,  450, 33331760, SIZE_RATIO_16_9},
    {  720,  720, 33331760, SIZE_RATIO_1_1},
    {  720,  480, 33331760, SIZE_RATIO_3_2},
    {  640,  480, 33331760, SIZE_RATIO_4_3},
    {  352,  288, 33331760, SIZE_RATIO_11_9},
    {  320,  240, 33331760, SIZE_RATIO_4_3},
};

/* vendor static info : hidden preview size list */
static int S5K3L6_HIDDEN_PREVIEW_SIZE_LIST[][SIZE_OF_RESOLUTION] =
{
    { 1440, 1440, 16665880, SIZE_RATIO_1_1}, /* for 1440*1440 recording*/
    { 2224, 1080, 16665880, SIZE_RATIO_18P5_9},
};

/* vendor static info : hidden picture size list */
static int S5K3L6_HIDDEN_PICTURE_SIZE_LIST[][SIZE_OF_RESOLUTION] =
{
    { 4032, 1960, 50000000, SIZE_RATIO_18P5_9},
};

/* For HAL3 */
static int S5K3L6_HIGH_SPEED_VIDEO_LIST[][SIZE_OF_RESOLUTION] =
{
    { 1920,  1080, 0, SIZE_RATIO_16_9},
    { 1280,   720, 0, SIZE_RATIO_16_9},
};

static int S5K3L6_FPS_RANGE_LIST[][2] =
{
    {  15000,  15000},
    {  10000,  24000},
    {  15000,  24000},
    {  24000,  24000},
    {   7000,  30000},
    {  10000,  30000},
    {  15000,  30000},
    {  30000,  30000},
//    {  60000,  60000},
};

/* For HAL3 */
static int S5K3L6_HIGH_SPEED_VIDEO_FPS_RANGE_LIST[][2] =
{
    {  30000, 120000},
    {  60000, 120000},
    { 120000, 120000},
    {  30000, 240000},
    {  60000, 240000},
    { 240000, 240000},
};

/* vendor static info : width, height, min_fps, max_fps, vdis width, vdis height, recording limit time(sec) */
static int S5K3L6_AVAILABLE_VIDEO_LIST[][7] =
{
#ifdef USE_UHD_RECORDING
    { 3840, 2160, 60000, 60000, 0, 0, 300},
    { 3840, 2160, 30000, 30000, 4032, 2268, 600},
#endif
#ifdef USE_WQHD_RECORDING
    { 2560, 1440, 30000, 30000, 3072, 1728, 0},
#endif
    { 2224, 1080, 30000, 30000, 2672, 1296, 0},
    { 1920, 1080, 60000, 60000, 2304, 1296, 600},
    { 1920, 1080, 30000, 30000, 2304, 1296, 0},
    { 1440, 1440, 30000, 30000, 0, 0, 0},
    { 1280,  720, 30000, 30000, 1536, 864, 0},
    {  640,  480, 30000, 30000, 0, 0, 0},
    {  320,  240, 30000, 30000, 0, 0, 0},    /* For support the CameraProvider lib of Message app*/
    {  176,  144, 30000, 30000, 0, 0, 0},    /* For support the CameraProvider lib of Message app*/
};

/*  vendor static info :  width, height, min_fps, max_fps, recording limit time(sec) */
static int S5K3L6_AVAILABLE_HIGH_SPEED_VIDEO_LIST[][5] =
{
    { 1920, 1080, 240000, 240000, 0},
    { 1280,  720, 240000, 240000, 0},
    { 1280,  720, 120000, 120000, 0},
};

static camera_metadata_rational COLOR_MATRIX1_3L6_3X3[] =
{
    {1094, 1024}, {-306, 1024}, {-146, 1024},
    {-442, 1024}, {1388, 1024}, {52, 1024},
    {-104, 1024}, {250, 1024}, {600, 1024}
};

static camera_metadata_rational COLOR_MATRIX2_3L6_3X3[] =
{
    {2263, 1024}, {-1364, 1024}, {-145, 1024},
    {-194, 1024}, {1257, 1024}, {-56, 1024},
    {-24, 1024}, {187, 1024}, {618, 1024}
};

static camera_metadata_rational FORWARD_MATRIX1_3L6_3X3[] =
{
    {612, 1024}, {233, 1024}, {139, 1024},
    {199, 1024}, {831, 1024}, {-6, 1024},
    {15, 1024}, {-224, 1024}, {1049, 1024}
};

static camera_metadata_rational FORWARD_MATRIX2_3L6_3X3[] =
{
    {441, 1024}, {317, 1024}, {226, 1024},
    {29, 1024}, {908, 1024}, {87, 1024},
    {9, 1024}, {-655, 1024}, {1486, 1024}
};
#endif
