#pragma once

#include <array>
#include <cstddef>
#include <vector>

namespace nocturne::core {

// Where a corona's shape covers the display, 320 by 240: each row's first and last pixel, and
// the shape's depth at each pixel, which a corona lights only what is behind.
struct SCoronaOutline {
    static constexpr std::size_t kWidth = 320;
    static constexpr std::size_t kHeight = 240;
    static constexpr int kFarthest = 0x7f7f7f7f;

    std::vector<int> depths = std::vector<int>(kWidth * kHeight, kFarthest);
    std::array<int, kHeight> left_extents{};
    std::array<int, kHeight> right_extents{};
};

} // namespace nocturne::core
