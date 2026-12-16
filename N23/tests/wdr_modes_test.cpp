/* SPDX-License-Identifier: Apache-2.0
 * Host test: c++ -std=c++11 -Wall -Wextra -Werror N23/tests/wdr_modes_test.cpp -o /tmp/wdr_modes_test && /tmp/wdr_modes_test
 */
#include "../core/src/9xxx/ExynosCameraWdrModes.h"
#include <cassert>

using android::exynos9820_wdr::Sensor;
using android::exynos9820_wdr::supportsNormalMode;
using android::exynos9820_wdr::supportsFullSizeRecording;

int main()
{
    const unsigned int rear[][2] = {
        {4032, 3024}, {4032, 2268}, {4032, 1908}, {3024, 3024},
    };
    const unsigned int front[][2] = {
        {3648, 2736}, {2736, 2736}, {3968, 2232}, {3968, 1880},
        {2944, 2208}, {3216, 1808}, {3216, 1528}, {2208, 2208},
    };
    for (const auto &mode : rear) {
        assert(supportsNormalMode(Sensor::SAK2L4, mode[0], mode[1], 30));
        assert(supportsNormalMode(Sensor::SAK2L4, mode[0], mode[1], 24));
        assert(!supportsNormalMode(Sensor::S5K3J1, mode[0], mode[1], 30));
    }
    for (const auto &mode : front) {
        assert(supportsNormalMode(Sensor::S5K3J1, mode[0], mode[1], 30));
        assert(!supportsNormalMode(Sensor::SAK2L4, mode[0], mode[1], 30));
    }
    assert(!supportsNormalMode(Sensor::SAK2L4, 4032, 1960, 30));
    assert(!supportsNormalMode(Sensor::S5K3J1, 3968, 1928, 30));
    assert(!supportsNormalMode(Sensor::SAK2L4, 2016, 1512, 30));
    assert(!supportsNormalMode(Sensor::S5K3J1, 1824, 1368, 30));
    assert(supportsNormalMode(Sensor::SAK2L4, 4032, 2268, 60));
    assert(!supportsNormalMode(Sensor::SAK2L4, 4032, 3024, 60));
    assert(!supportsNormalMode(Sensor::SAK2L4, 4032, 1908, 60));
    assert(!supportsNormalMode(Sensor::SAK2L4, 3024, 3024, 60));
    assert(!supportsNormalMode(Sensor::SAK2L4, 2016, 1134, 60));
    assert(!supportsNormalMode(Sensor::SAK2L4, 4032, 2268, 120));
    assert(!supportsNormalMode(Sensor::SAK2L4, 4032, 2268, 31));
    assert(!supportsNormalMode(Sensor::S5K3J1, 3648, 2736, 60));
    assert(!supportsNormalMode(Sensor::S5K3J1, 3968, 2232, 60));
    assert(!supportsNormalMode(Sensor::SAK2L4, 4032, 3024, 0));
    assert(!supportsNormalMode(static_cast<Sensor>(-1), 4032, 3024, 30));
    assert(supportsFullSizeRecording(Sensor::SAK2L4, 3840, 2160, 30));
    assert(!supportsFullSizeRecording(Sensor::S5K3J1, 3840, 2160, 30));
    assert(!supportsFullSizeRecording(Sensor::SAK2L4, 3840, 2160, 60));
    assert(!supportsFullSizeRecording(Sensor::SAK2L4, 3840, 2160, 24));
    assert(!supportsFullSizeRecording(Sensor::SAK2L4, 2560, 1440, 30));
    assert(!supportsFullSizeRecording(Sensor::SAK2L4, 1920, 1080, 30));
    assert(!supportsFullSizeRecording(Sensor::SAK2L4, 4032, 2268, 30));
    using android::exynos9820_wdr::p010MByteStride;
    static_assert(p010MByteStride(3840) == 7680, "UHD P010_M stride");
    static_assert(p010MByteStride(2560) == 5120, "QHD P010_M stride");
    static_assert(p010MByteStride(1920) == 3840, "FHD P010_M stride");
    static_assert(p010MByteStride(1930) == 3872, "unaligned width must round up");
    static_assert(p010MByteStride(16) == 32, "one alignment unit");
    static_assert(p010MByteStride(17) == 64, "two alignment units");
    using android::exynos9820_wdr::p010MAlignedHeight;
    static_assert(p010MAlignedHeight(2160) == 2160, "UHD height");
    static_assert(p010MAlignedHeight(1080) == 1088, "FHD allocation height");
    static_assert(p010MByteStride(3840) * p010MAlignedHeight(2160) == 16588800,
                  "UHD luma allocation");
    static_assert(p010MByteStride(1920) * p010MAlignedHeight(1080) / 2 == 2088960,
                  "FHD chroma allocation");
    return 0;
}
