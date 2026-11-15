/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 *
 * Size tables of the GC02M1, rear macro / depth (2 MP).
 * Kernel sensor mode used for all ratios: 1600x1200.
 */

#ifndef EXYNOS_CAMERA_LUT_GC02M1_H
#define EXYNOS_CAMERA_LUT_GC02M1_H

#include "ExynosCameraConfig.h"

static int PREVIEW_SIZE_LUT_GC02M1[][SIZE_OF_LUT] =
{
    /* Binning = OFF, BNS ratio = 1.0, full sensor mode for all ratios */

    { SIZE_RATIO_16_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_4_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_1_1,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_3_2,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_5_4,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1344      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_5_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_11_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_9_16,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_18P5_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    },
};

static int PREVIEW_SIZE_LUT_GC02M1_BNS[][SIZE_OF_LUT] =
{
    /* Binning = OFF, BDS = 1080p */

    { SIZE_RATIO_16_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_4_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_1_1,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_3_2,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_5_4,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1344      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_5_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_11_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_9_16,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_18P5_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    },
};

static int PICTURE_SIZE_LUT_GC02M1[][SIZE_OF_LUT] =
{
    /* Binning = OFF, BDS = OFF */

    { SIZE_RATIO_16_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 900       ,   /* [bcrop  ] */
      1600      , 900       ,   /* [bds    ] */
      1600      , 900       ,   /* [target ] */
    },
    { SIZE_RATIO_4_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1600      , 1200      ,   /* [target ] */
    },
    { SIZE_RATIO_1_1,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1200      , 1200      ,   /* [bcrop  ] */
      1200      , 1200      ,   /* [bds    ] */
      1200      , 1200      ,   /* [target ] */
    },
    { SIZE_RATIO_18P5_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 778       ,   /* [bcrop  ] */
      1600      , 778       ,   /* [bds    ] */
      1600      , 778       ,   /* [target ] */
    },
};

static int VIDEO_SIZE_LUT_GC02M1[][SIZE_OF_LUT] =
{
    /* Binning = OFF, full sensor mode for all ratios */

    { SIZE_RATIO_16_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_4_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_1_1,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_3_2,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_5_4,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1344      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_5_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1792      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_11_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_9_16,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1312      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_18P5_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      2224      , 1080      ,   /* [target ] */
    },
};

static int VTCALL_SIZE_LUT_GC02M1[][SIZE_OF_LUT] =
{
    /* Binning = OFF, BDS = 1080p */

    { SIZE_RATIO_16_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1920      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_4_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_1_1,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1080      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_3_2,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1616      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_11_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1232      , 1008      ,   /* [target ] */
    },
};

static int FAST_AE_STABLE_SIZE_LUT_GC02M1[][SIZE_OF_LUT] =
{
    /* Not used: USE_FASTEN_AE_STABLE is off */

    { SIZE_RATIO_4_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1440      , 1080      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
};

static int PREVIEW_FULL_SIZE_LUT_GC02M1[][SIZE_OF_LUT] =
{
    /* Binning = OFF, full sensor mode */

    { SIZE_RATIO_16_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_4_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_1_1,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_3_2,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_5_4,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_5_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_11_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
    { SIZE_RATIO_9_16,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1440      , 1080      ,   /* [target ] */
    },
};

static int PICTURE_FULL_SIZE_LUT_GC02M1[][SIZE_OF_LUT] =
{
    /* Binning = OFF, BDS = OFF */

    { SIZE_RATIO_16_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 900       ,   /* [bcrop  ] */
      1600      , 900       ,   /* [bds    ] */
      1600      , 900       ,   /* [target ] */
    },
    { SIZE_RATIO_4_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1200      ,   /* [bcrop  ] */
      1600      , 1200      ,   /* [bds    ] */
      1600      , 1200      ,   /* [target ] */
    },
    { SIZE_RATIO_1_1,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1200      , 1200      ,   /* [bcrop  ] */
      1200      , 1200      ,   /* [bds    ] */
      1200      , 1200      ,   /* [target ] */
    },
    { SIZE_RATIO_3_2,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 1066      ,   /* [bcrop  ] */
      1600      , 1066      ,   /* [bds    ] */
      1600      , 1066      ,   /* [target ] */
    },
    { SIZE_RATIO_5_4,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1488      , 1190      ,   /* [bcrop  ] */
      1488      , 1190      ,   /* [bds    ] */
      1488      , 1190      ,   /* [target ] */
    },
    { SIZE_RATIO_5_3,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1600      , 960       ,   /* [bcrop  ] */
      1600      , 960       ,   /* [bds    ] */
      1600      , 960       ,   /* [target ] */
    },
    { SIZE_RATIO_11_9,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      1456      , 1190      ,   /* [bcrop  ] */
      1456      , 1190      ,   /* [bds    ] */
      1456      , 1190      ,   /* [target ] */
    },
    { SIZE_RATIO_9_16,
     (1600 + 0) ,(1200 + 0),   /* [sensor ] */
      1600      , 1200      ,   /* [bns    ] */
      672       , 1194      ,   /* [bcrop  ] */
      672       , 1194      ,   /* [bds    ] */
      672       , 1194      ,   /* [target ] */
    },
};

static int GC02M1_YUV_LIST[][SIZE_OF_RESOLUTION] =
{
    /* upscaled from the 1600x900 crop by the MCSC, for 1080p recording */
    { 1920, 1080, 33331760, SIZE_RATIO_16_9},
    { 1600, 1200, 33331760, SIZE_RATIO_4_3},
    { 1600,  900, 33331760, SIZE_RATIO_16_9},
    { 1200, 1200, 33331760, SIZE_RATIO_1_1},
    { 1600,  778, 33331760, SIZE_RATIO_18P5_9},
    { 1440, 1080, 33331760, SIZE_RATIO_4_3},
    { 1280,  960, 33331760, SIZE_RATIO_4_3},
    { 1280,  720, 33331760, SIZE_RATIO_16_9},
    { 1088, 1088, 33331760, SIZE_RATIO_1_1},
    { 1024,  768, 33331760, SIZE_RATIO_4_3},
    {  960,  720, 33331760, SIZE_RATIO_4_3},
    {  720,  720, 33331760, SIZE_RATIO_1_1},
    {  720,  480, 33331760, SIZE_RATIO_3_2},
    {  640,  480, 33331760, SIZE_RATIO_4_3},
    {  352,  288, 33331760, SIZE_RATIO_11_9},
    {  320,  240, 33331760, SIZE_RATIO_4_3},
    {  256,  144, 33331760, SIZE_RATIO_16_9},
    {  176,  144, 33331760, SIZE_RATIO_11_9},
};

static int GC02M1_JPEG_LIST[][SIZE_OF_RESOLUTION] =
{
    { 1600, 1200, 50000000, SIZE_RATIO_4_3},
    { 1600,  900, 50000000, SIZE_RATIO_16_9},
    { 1200, 1200, 50000000, SIZE_RATIO_1_1},
    { 1600,  778, 50000000, SIZE_RATIO_18P5_9},
    { 1440, 1080, 50000000, SIZE_RATIO_4_3},
    { 1280,  960, 50000000, SIZE_RATIO_4_3},
    { 1280,  720, 50000000, SIZE_RATIO_16_9},
    { 1088, 1088, 50000000, SIZE_RATIO_1_1},
    { 1024,  768, 50000000, SIZE_RATIO_4_3},
    {  960,  720, 50000000, SIZE_RATIO_4_3},
    {  720,  720, 50000000, SIZE_RATIO_1_1},
    {  720,  480, 50000000, SIZE_RATIO_3_2},
    {  640,  480, 50000000, SIZE_RATIO_4_3},
    {  352,  288, 50000000, SIZE_RATIO_11_9},
    {  320,  240, 50000000, SIZE_RATIO_4_3},
    {  256,  144, 50000000, SIZE_RATIO_16_9},
    {  176,  144, 50000000, SIZE_RATIO_11_9},
};

static int GC02M1_FPS_RANGE_LIST[][2] =
{
    {  15000,  15000},
    {  10000,  24000},
    {  15000,  24000},
    {  24000,  24000},
    {   7000,  30000},
    {  10000,  30000},
    {  15000,  30000},
    {  30000,  30000},
};

#endif
