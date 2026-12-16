/* SPDX-License-Identifier: Apache-2.0 */
#include "../core/src/common_v2/ExynosCameraHdr10Metadata.h"
#include <cassert>
#include <cstdint>

struct Point { uint32_t x, y; };
struct StaticInfo {
    uint32_t mID;
    struct {
        Point mR, mG, mB, mW;
        uint32_t mMaxDisplayLuminance, mMinDisplayLuminance;
        uint32_t mMaxContentLightLevel, mMaxFrameAverageLightLevel;
    } sType1;
};

int main()
{
    StaticInfo info{};
    info.mID = 9;
    info.sType1.mMaxContentLightLevel = 99;
    info.sType1.mMaxFrameAverageLightLevel = 98;
    android::exynos9820_hdr::setStockMasteringInfo(info);
    assert(info.mID == 0);
    const auto &m = info.sType1;
    assert(m.mR.x == 34000 && m.mR.y == 16000);
    assert(m.mG.x == 13250 && m.mG.y == 34500);
    assert(m.mB.x == 7500 && m.mB.y == 3000);
    assert(m.mW.x == 15635 && m.mW.y == 16450);
    assert(m.mMaxDisplayLuminance == 10000000);
    assert(m.mMinDisplayLuminance == 50);
    assert(m.mMaxContentLightLevel == 0 && m.mMaxFrameAverageLightLevel == 0);
    return 0;
}
