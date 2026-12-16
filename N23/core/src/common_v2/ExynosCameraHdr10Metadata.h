/* SPDX-License-Identifier: Apache-2.0 */
#ifndef EXYNOS_CAMERA_HDR10_METADATA_H
#define EXYNOS_CAMERA_HDR10_METADATA_H

#include <cstddef>

namespace android {
namespace exynos9820_hdr {

/*
 * A single-frame HDR buffer has two image planes, a video metadata
 * plane, a camera metadata plane, and optionally a debug plane.
 * Do not call getMetaPlaneIndex(): it aborts on invalid metadata size.
 */
template <std::size_t N>
inline int findVideoMetaPlane(int planeCount, bool hasMetaPlane,
                             bool hasDebugInfoPlane,
                             const unsigned int (&sizes)[N],
                             unsigned int cameraMetaSize,
                             unsigned int videoMetaSize,
                             std::size_t requiredVideoMetaSize)
{
    const int trailing = hasDebugInfoPlane ? 3 : 2;
    // Two image planes plus the trailing metadata planes.
    if (!hasMetaPlane || planeCount != 2 + trailing ||
            static_cast<std::size_t>(planeCount) > N)
        return -1;

    const int cameraIndex = planeCount - (hasDebugInfoPlane ? 2 : 1);
    const int videoIndex = cameraIndex - 1;
    if (sizes[cameraIndex] != cameraMetaSize ||
            sizes[videoIndex] != videoMetaSize ||
            sizes[videoIndex] < requiredVideoMetaSize)
        return -1;

    return videoIndex;
}

/*
 * Fixed mastering-display values from the stock d1 libexynoscamera3.so
 * updateHDRBuffer symbol (Git blob 799d7e32e5fc029bfab407d682f88ce754ad8fa9).
 * The existing Codec2 HEVC encoder uses the same defaults.
 *
 * Chromaticities use 1/50000 units; mastering luminance uses 1/10000
 * cd/m^2. Zero content-light fields mean unspecified, not measured black.
 * This describes stock mastering defaults, not measured scene luminance.
 */
template <typename StaticInfo>
inline void setStockMasteringInfo(StaticInfo &info)
{
    info.mID = 0;
    info.sType1.mR.x = 34000;
    info.sType1.mR.y = 16000;
    info.sType1.mG.x = 13250;
    info.sType1.mG.y = 34500;
    info.sType1.mB.x = 7500;
    info.sType1.mB.y = 3000;
    info.sType1.mW.x = 15635;
    info.sType1.mW.y = 16450;
    info.sType1.mMaxDisplayLuminance = 10000000;
    info.sType1.mMinDisplayLuminance = 50;
    info.sType1.mMaxContentLightLevel = 0;
    info.sType1.mMaxFrameAverageLightLevel = 0;
}

} // namespace exynos9820_hdr
} // namespace android

#endif
