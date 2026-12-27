#pragma once

#include <array>
#include <cstddef>

namespace nocturne::core {

// Where a corona's shape covers the display, 320 by 240: each row's first and last pixel. Each
// pixel between is then tested against the light's own view or radius.
struct SCoronaOutline {
    static constexpr std::size_t kWidth = 320;
    static constexpr std::size_t kHeight = 240;

    std::array<int, kHeight> left_extents{};
    std::array<int, kHeight> right_extents{};
};

} // namespace nocturne::core
