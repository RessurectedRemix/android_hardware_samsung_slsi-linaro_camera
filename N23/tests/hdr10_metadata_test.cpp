/* SPDX-License-Identifier: Apache-2.0
 * Build against the manifest-selected Exynos VendorVideoAPI.h:
 * c++ -std=c++11 -Wall -Wextra -Werror -I<exynos>/include \
 *     N23/tests/hdr10_metadata_test.cpp -o /tmp/hdr10_metadata_test
 */
#include "../core/src/common_v2/ExynosCameraHdr10Metadata.h"
#include <cassert>
#include <cstdint>
#include <VendorVideoAPI.h>

int main()
{
    ExynosHdrStaticInfo info{};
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
    using android::exynos9820_hdr::findVideoMetaPlane;
    constexpr unsigned int cameraSize = 32768;
    constexpr unsigned int videoSize = sizeof(ExynosVideoMeta) + 64;
    unsigned int sizes[] = {4096, 2048, videoSize, cameraSize, 4096};
    assert(findVideoMetaPlane(4, true, false, sizes, cameraSize, videoSize,
                              sizeof(ExynosVideoMeta)) == 2);
    assert(findVideoMetaPlane(5, true, true, sizes, cameraSize, videoSize,
                              sizeof(ExynosVideoMeta)) == 2);
    assert(findVideoMetaPlane(4, false, false, sizes, cameraSize, videoSize,
                              sizeof(ExynosVideoMeta)) == -1);
    assert(findVideoMetaPlane(0, true, false, sizes, cameraSize, videoSize,
                              sizeof(ExynosVideoMeta)) == -1);
    assert(findVideoMetaPlane(6, true, true, sizes, cameraSize, videoSize,
                              sizeof(ExynosVideoMeta)) == -1);
    assert(findVideoMetaPlane(3, true, false, sizes, cameraSize, videoSize,
                              sizeof(ExynosVideoMeta)) == -1);
    sizes[3] = 0;
    assert(findVideoMetaPlane(4, true, false, sizes, cameraSize, videoSize,
                              sizeof(ExynosVideoMeta)) == -1);
    sizes[3] = cameraSize;
    sizes[2] = 1;
    assert(findVideoMetaPlane(4, true, false, sizes, cameraSize, videoSize,
                              sizeof(ExynosVideoMeta)) == -1);
    assert(findVideoMetaPlane(4, true, false, sizes, cameraSize, 1,
                              sizeof(ExynosVideoMeta)) == -1);
    return 0;
}
