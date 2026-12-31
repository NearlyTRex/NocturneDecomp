#pragma once

#include <cstdint>

namespace nocturne::common {

// A 0xAARRGGBB colour with each channel scaled by its alpha, rounded to nearest: what lets an
// image's smoothed edge keep its colour.
[[nodiscard]] constexpr std::uint32_t premultiply(std::uint32_t color) {
    constexpr std::uint32_t kLevels = 0xff;
    const std::uint32_t alpha = color >> 24U;
    std::uint32_t scaled = alpha << 24U;
    for (std::uint32_t shift = 0; shift < 24; shift += 8) {
        const std::uint32_t level = (color >> shift) & kLevels;
        scaled |= (((level * alpha) + (kLevels / 2)) / kLevels) << shift;
    }
    return scaled;
}

} // namespace nocturne::common
