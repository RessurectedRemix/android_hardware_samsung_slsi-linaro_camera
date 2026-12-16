/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Normal-rate WDR sensor geometry for Exynos9820/9825.
 */
#ifndef EXYNOS_CAMERA_WDR_MODES_H
#define EXYNOS_CAMERA_WDR_MODES_H

namespace android {
namespace exynos9820_wdr {

enum class Sensor { SAK2L4, S5K3J1 };

struct Mode {
    unsigned int width;
    unsigned int height;
};

/* Match fimc-is-device-module-{2l4,3j1}.c and the corresponding CIS
 * WDR mode masks. Extended modes are excluded. Only 2L4 mode 1 is
 * WDR-capable at 60 fps; 3J1's 60 fps modes are not in its WDR mask.
 */
static inline bool supportsNormalMode(Sensor sensor, unsigned int width,
                                      unsigned int height, unsigned int fps)
{
    if (fps == 60)
        return sensor == Sensor::SAK2L4 && width == 4032 && height == 2268;
    if (fps == 0 || fps > 30)
        return false;

    static constexpr Mode rear[] = {
        {4032, 3024}, {4032, 2268}, {4032, 1908}, {3024, 3024},
    };
    static constexpr Mode front[] = {
        {3648, 2736}, {2736, 2736}, {3968, 2232}, {3968, 1880},
        {2944, 2208}, {3216, 1808}, {3216, 1528}, {2208, 2208},
    };

    switch (sensor) {
    case Sensor::SAK2L4:
        for (const auto &mode : rear)
            if (mode.width == width && mode.height == height)
                return true;
        break;
    case Sensor::S5K3J1:
        for (const auto &mode : front)
            if (mode.width == width && mode.height == height)
                return true;
        break;
    }
    return false;
}

/* Private P010_M allocates both image planes with a 16-pixel aligned
 * width and 16-bit components (Gralloc4 setup_p010_sp). */
static inline constexpr unsigned int p010MByteStride(unsigned int width)
{
    return ((width + 15U) & ~15U) * 2U;
}

static inline constexpr unsigned int p010MAlignedHeight(unsigned int height)
{
    return (height + 15U) & ~15U;
}

/* Full-size BDS is required by the existing rear UHD30 recording path.
 * Other full-size combinations remain excluded pending pipeline validation.
 */
static inline bool supportsFullSizeRecording(Sensor sensor, unsigned int width,
                                             unsigned int height, unsigned int fps)
{
    return sensor == Sensor::SAK2L4 && width == 3840 && height == 2160 && fps == 30;
}

} // namespace exynos9820_wdr
} // namespace android

#endif
