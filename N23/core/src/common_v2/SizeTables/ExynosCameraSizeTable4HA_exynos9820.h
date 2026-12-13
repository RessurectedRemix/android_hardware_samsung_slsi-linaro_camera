/*
 * S5K4HA size tables for the sensor modes of the Exynos9820 kernel
 * (fimc-is-device-module-4ha.c): 3104x2326@30, 2744x2056@30, 3104x1746@24/30,
 * 3104x1472@24, 2328x2328@24 and 768x576@120. The generic tables assume the
 * 3264x2448 mode of other SoCs, which the kernel rejects with
 * "sensor mode(3264x2448@30fps) is not found".
 *
 * 4:3 family -> 3104x2326, 16:9 family and 18.5:9 -> 3104x1746 (cropped to the
 * ratio), VT call -> 2744x2056, fast AE -> 768x576.
 */
/*
**
** Copyright 2018, Samsung Electronics Co. LTD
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

#ifndef EXYNOS_CAMERA_LUT_4HA_H
#define EXYNOS_CAMERA_LUT_4HA_H

/* -------------------------
    SIZE_RATIO_16_9 = 0,
    SIZE_RATIO_4_3,
    SIZE_RATIO_1_1,
    SIZE_RATIO_3_2,
    SIZE_RATIO_5_4,
    SIZE_RATIO_5_3,
    SIZE_RATIO_11_9,
    SIZE_RATIO_9_16,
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


static int PREVIEW_SIZE_LUT_4HA[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = OFF */

    /* 16:9 (Single, Dual) */
    { SIZE_RATIO_16_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      1920      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /*  4:3 (Single, Dual) */
    { SIZE_RATIO_4_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2326      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /*  1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2326      , 2326      ,   /* [bcrop  ] */
      1080      , 1080      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    /*  3:2 (Single, Dual) */
    { SIZE_RATIO_3_2,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2068      ,   /* [bcrop  ] */
      1616      , 1080      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    /*  5:4 (Single, Dual) */
    { SIZE_RATIO_5_4,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2908      , 2326      ,   /* [bcrop  ] */
      1344      , 1080      ,   /* [bds    ] *//* w=3060, Reduced for 16 pixel align */
      1344      , 1080      ,   /* [target ] */
    },
    /*  5:3 (Single, Dual) */
    { SIZE_RATIO_5_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 1862      ,   /* [bcrop  ] */
      1792      , 1080      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    /*  11:9 (Single, Dual) */
    { SIZE_RATIO_11_9,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2842      , 2326      ,   /* [bcrop  ] */
      1312      , 1080      ,   /* [bds    ] *//* w=1320, Reduced for 16 pixel align */
      1312      , 1080      ,   /* [target ] */
    },
    /* 9:16 (Single, Dual) */
    { SIZE_RATIO_9_16,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      1920      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /*  18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1510      ,   /* [bcrop  ] */
      2224      , 1080      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    }
};

static int PICTURE_SIZE_LUT_4HA[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = OFF */

    /* 16:9 (Single, Dual) */
    { SIZE_RATIO_16_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      3104      , 1746      ,   /* [bds    ] */
      3104      , 1746      ,   /* [target ] */
    },
    /*  4:3 (Single, Dual) */
    { SIZE_RATIO_4_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2326      ,   /* [bcrop  ] */
      3104      , 2326      ,   /* [bds    ] */
      3104      , 2326      ,   /* [target ] */
    },
    /*  1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2326      , 2326      ,   /* [bcrop  ] */
      2326      , 2326      ,   /* [bds    ] */
      2326      , 2326      ,   /* [target ] */
    },
    /* 3:2 (Single, Dual) */
    { SIZE_RATIO_3_2,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2068      ,   /* [bcrop  ] */
      3104      , 2068      ,   /* [bds    ] */
      3104      , 2068      ,   /* [target ] */
    },
    /* 5:4 (Single, Dual) */
    { SIZE_RATIO_5_4,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2908      , 2326      ,   /* [bcrop  ] */
      2908      , 2326      ,   /* [bds    ] */
      2908      , 2326      ,   /* [target ] */
    },
    /*	5:3 (Single, Dual) */
    { SIZE_RATIO_5_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 1862      ,   /* [bcrop  ] */
      3104      , 1862      ,   /* [bds    ] */
      3104      , 1862      ,   /* [target ] */
    },
    /*	11:9 (Single, Dual) */
    { SIZE_RATIO_11_9,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2842      , 2326      ,   /* [bcrop  ] */
      2842      , 2326      ,   /* [bds    ] */
      2842      , 2326      ,   /* [target ] */
    },
    /* 9:16 (Single, Dual) */
    { SIZE_RATIO_9_16,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      3104      , 1746      ,   /* [bds    ] */
      3104      , 1746      ,   /* [target ] */
    },
    /*  18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1510      ,   /* [bcrop  ] */
      3104      , 1510      ,   /* [bds    ] */
      3104      , 1510      ,   /* [target ] */
    }
};

static int VIDEO_SIZE_LUT_4HA[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = 1080p */

    /*  16:9 (Single) */
    { SIZE_RATIO_16_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      1920      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /*  4:3 (Single) */
    { SIZE_RATIO_4_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2326      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /*  1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2326      , 2326      ,   /* [bcrop  ] */
      1080      , 1080      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    /*  3:2 (Single, Dual) */
    { SIZE_RATIO_3_2,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2068      ,   /* [bcrop  ] */
      1616      , 1080      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    /*  5:4 (Single, Dual) */
    { SIZE_RATIO_5_4,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2908      , 2326      ,   /* [bcrop  ] */
      1344      , 1080      ,   /* [bds    ] *//* w=3060, Reduced for 16 pixel align */
      1344      , 1080      ,   /* [target ] */
    },
    /*  5:3 (Single, Dual) */
    { SIZE_RATIO_5_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 1862      ,   /* [bcrop  ] */
      1792      , 1080      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    /*  11:9 (Single, Dual) */
    { SIZE_RATIO_11_9,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2842      , 2326      ,   /* [bcrop  ] */
      1312      , 1080      ,   /* [bds    ] *//* w=1320, Reduced for 16 pixel align */
      1312      , 1080      ,   /* [target ] */
    },
    /* 9:16 (Single, Dual) */
    { SIZE_RATIO_9_16,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      1920      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /*  18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1510      ,   /* [bcrop  ] */
      2224      , 1080      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    }
};

static int VTCALL_SIZE_LUT_4HA[][SIZE_OF_LUT] =
{
    /* 16:9 (VT_Call) */
    { SIZE_RATIO_16_9,
     (2744 + 0) ,(2056 + 0),   /* [sensor ] */
      2744      , 2056      ,   /* [bns    ] */
      2744      , 1544      ,   /* [bcrop  ] */
      1632      , 918       ,   /* [bds    ] */
      1280      , 720       ,   /* [target ] */
    },
    { SIZE_RATIO_4_3,
     (2744 + 0) ,(2056 + 0),   /* [sensor ] */
      2744      , 2056      ,   /* [bns    ] */
      2744      , 2056      ,   /* [bcrop  ] */
      1632      , 1224      ,   /* [bds    ] */
      960       , 720       ,   /* [target ] */
    },
    { SIZE_RATIO_1_1,
     (2744 + 0) ,(2056 + 0),   /* [sensor ] */
      2744      , 2056      ,   /* [bns    ] */
      2056      , 2056      ,   /* [bcrop  ] */
      1080      , 1080      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_11_9,
     (2744 + 0) ,(2056 + 0),   /* [sensor ] */
      2744      , 2056      ,   /* [bns    ] */
      2512      , 2056      ,   /* [bcrop  ] */
      1168      , 960       ,   /* [bds    ] */
      1168      , 960       ,   /* [target ] */
    }
};

static int FAST_AE_STABLE_SIZE_LUT_4HA[][SIZE_OF_LUT] =
{
    /* Binning   = ON
       BNS ratio = 1.0
       BDS       = ON */
    /*  4:3 (Single) */
    { SIZE_RATIO_4_3,
     (768 + 0) ,(576 + 0),   /* [sensor ] *//* Sensor binning ratio = 4 */
      768       , 576       ,   /* [bns    ] */
      768       , 576       ,   /* [bcrop  ] */
      768       , 576       ,   /* [bds    ] */
      768       , 576       ,   /* [target ] */
    }
};

static int PREVIEW_FULL_SIZE_LUT_4HA[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = OFF */

    /* 16:9 (Single, Dual) */
    { SIZE_RATIO_16_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      1920      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /*  4:3 (Single, Dual) */
    { SIZE_RATIO_4_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2326      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    /*  1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2326      , 2326      ,   /* [bcrop  ] */
      1080      , 1080      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    /*  3:2 (Single, Dual) */
    { SIZE_RATIO_3_2,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2068      ,   /* [bcrop  ] */
      1616      , 1080      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    /*  5:4 (Single, Dual) */
    { SIZE_RATIO_5_4,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2908      , 2326      ,   /* [bcrop  ] */
      1344      , 1080      ,   /* [bds    ] *//* w=3060, Reduced for 16 pixel align */
      1344      , 1080      ,   /* [target ] */
    },
    /*  5:3 (Single, Dual) */
    { SIZE_RATIO_5_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 1862      ,   /* [bcrop  ] */
      1792      , 1080      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    /*  11:9 (Single, Dual) */
    { SIZE_RATIO_11_9,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2842      , 2326      ,   /* [bcrop  ] */
      1312      , 1080      ,   /* [bds    ] *//* w=1320, Reduced for 16 pixel align */
      1312      , 1080      ,   /* [target ] */
    },
    /* 9:16 (Single, Dual) */
    { SIZE_RATIO_9_16,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      1920      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    /*  18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1510      ,   /* [bcrop  ] */
      2224      , 1080      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    }
};

static int PICTURE_FULL_SIZE_LUT_4HA[][SIZE_OF_LUT] =
{
    /* Binning   = OFF
       BNS ratio = 1.0
       BDS       = OFF */

    /* 16:9 (Single, Dual) */
    { SIZE_RATIO_16_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      3104      , 1746      ,   /* [bds    ] */
      3104      , 1746      ,   /* [target ] */
    },
    /*  4:3 (Single, Dual) */
    { SIZE_RATIO_4_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2326      ,   /* [bcrop  ] */
      3104      , 2326      ,   /* [bds    ] */
      3104      , 2326      ,   /* [target ] */
    },
    /*  1:1 (Single, Dual) */
    { SIZE_RATIO_1_1,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2326      , 2326      ,   /* [bcrop  ] */
      2326      , 2326      ,   /* [bds    ] */
      2326      , 2326      ,   /* [target ] */
    },
    /* 3:2 (Single, Dual) */
    { SIZE_RATIO_3_2,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 2068      ,   /* [bcrop  ] */
      3104      , 2068      ,   /* [bds    ] */
      3104      , 2068      ,   /* [target ] */
    },
    /* 5:4 (Single, Dual) */
    { SIZE_RATIO_5_4,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2908      , 2326      ,   /* [bcrop  ] */
      2908      , 2326      ,   /* [bds    ] */
      2908      , 2326      ,   /* [target ] */
    },
    /*	5:3 (Single, Dual) */
    { SIZE_RATIO_5_3,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      3104      , 1862      ,   /* [bcrop  ] */
      3104      , 1862      ,   /* [bds    ] */
      3104      , 1862      ,   /* [target ] */
    },
    /*	11:9 (Single, Dual) */
    { SIZE_RATIO_11_9,
     (3104 + 0) ,(2326 + 0),   /* [sensor ] */
      3104      , 2326      ,   /* [bns    ] */
      2842      , 2326      ,   /* [bcrop  ] */
      2842      , 2326      ,   /* [bds    ] */
      2842      , 2326      ,   /* [target ] */
    },
    /* 9:16 (Single, Dual) */
    { SIZE_RATIO_9_16,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1746      ,   /* [bcrop  ] */
      3104      , 1746      ,   /* [bds    ] */
      3104      , 1746      ,   /* [target ] */
    },
    /*  18.5:9 (Single, Dual) */
    { SIZE_RATIO_18P5_9,
     (3104 + 0) ,(1746 + 0),   /* [sensor ] */
      3104      , 1746      ,   /* [bns    ] */
      3104      , 1510      ,   /* [bcrop  ] */
      3104      , 1510      ,   /* [bds    ] */
      3104      , 1510      ,   /* [target ] */
    }
};

static int S5K4HA_YUV_LIST[][SIZE_OF_RESOLUTION] =
{
    { 3104, 2326, 33331760, SIZE_RATIO_4_3},
    { 3104, 1746, 33331760, SIZE_RATIO_16_9},
    { 2326, 2326, 33331760, SIZE_RATIO_1_1},
    { 2048, 1536, 33331760, SIZE_RATIO_4_3},
    { 2048, 1152, 33331760, SIZE_RATIO_16_9},
    { 1920, 1920, 33331760, SIZE_RATIO_1_1},
    { 1920, 1080, 33331760, SIZE_RATIO_16_9},
    { 1440, 1080, 33331760, SIZE_RATIO_4_3},
    { 1280,  720, 16665880, SIZE_RATIO_16_9},
    { 1088, 1088, 16665880, SIZE_RATIO_1_1},
    { 1056,  704, 16665880, SIZE_RATIO_3_2},
    {  960,  720, 16665880, SIZE_RATIO_4_3},
    {  800,  480, 16665880, SIZE_RATIO_5_3},
    {  736,  736, 16665880, SIZE_RATIO_1_1},
    {  720,  480, 16665880, SIZE_RATIO_3_2},
    {  640,  480, 16665880, SIZE_RATIO_4_3},
    {  352,  288, 16665880, SIZE_RATIO_11_9},
    {  320,  240, 16665880, SIZE_RATIO_4_3},
    {  176,  144, 16665880, SIZE_RATIO_11_9}
};

static int S5K4HA_JPEG_LIST[][SIZE_OF_RESOLUTION] =
{
    { 3104, 2326, 50000000, SIZE_RATIO_4_3},
    { 3104, 1746, 50000000, SIZE_RATIO_16_9},
    { 2326, 2326, 50000000, SIZE_RATIO_1_1},
    { 2560, 1920, 50000000, SIZE_RATIO_4_3},
    { 2560, 1440, 50000000, SIZE_RATIO_16_9},
    { 2048, 1536, 50000000, SIZE_RATIO_4_3},
    { 2048, 1152, 50000000, SIZE_RATIO_16_9},
    { 1920, 1080, 33331760, SIZE_RATIO_16_9},
    { 1280,  720, 33331760, SIZE_RATIO_16_9},
    {  960,  720, 33331760, SIZE_RATIO_4_3},
    {  640,  480, 33331760, SIZE_RATIO_4_3},
};

static int S5K4HA_HIDDEN_PREVIEW_LIST[][SIZE_OF_RESOLUTION] =
{
    { 1440, 1440, 16665880, SIZE_RATIO_1_1}, /* for 1440*1440 recording*/
    { 2224, 1080, 16665880, SIZE_RATIO_18P5_9},
};

static int S5K4HA_HIDDEN_JPEG_LIST[][SIZE_OF_RESOLUTION] =
{
    { 3104, 1510, 50000000, SIZE_RATIO_18P5_9},
};

static int S5K4HA_VIDEO_LIST[][SIZE_OF_RESOLUTION] =
{
    { 1920, 1080, SIZE_RATIO_16_9},
    { 1440, 1080, SIZE_RATIO_4_3},
    { 1072, 1072, SIZE_RATIO_1_1},
    { 1280,  720, SIZE_RATIO_16_9},
    {  960,  720, SIZE_RATIO_4_3},
    {  800,  450, SIZE_RATIO_16_9},
    {  720,  480, SIZE_RATIO_3_2},
    {  640,  480, SIZE_RATIO_4_3},
    {  480,  320, SIZE_RATIO_3_2},
    {  352,  288, SIZE_RATIO_11_9},
    {  320,  240, SIZE_RATIO_4_3},
    {  176,  144, SIZE_RATIO_11_9}
};

static int S5K4HA_HIGH_SPEED_VIDEO_LIST[][SIZE_OF_RESOLUTION] =
{
    {  768,  576, 0, SIZE_RATIO_4_3},
};

static int S5K4HA_FPS_RANGE_LIST[][2] =
{
    {   7000,   7000},
    {  15000,  15000},
    {  24000,  24000},
    {   8000,  30000},
    {  10000,  30000},
    {  15000,  30000},
    {  30000,  30000},
};

static int S5K4HA_HIGH_SPEED_VIDEO_FPS_RANGE_LIST[][2] =
{
    {  30000,  60000},
    { 120000, 120000},
};

#endif
