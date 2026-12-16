/* SPDX-License-Identifier: Apache-2.0 */
#ifndef EXYNOS_CAMERA_HDR10_METADATA_H
#define EXYNOS_CAMERA_HDR10_METADATA_H

namespace android {
namespace exynos9820_hdr {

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
