#pragma once

#include "core/dcamera/coronaoutline.h"
#include "core/fwd.h"

#include <array>
#include <cstdint>
#include <vector>

namespace nocturne::core {

// A flame's corona as the camera last worked it out: the light, 0 to 63, it gives each display
// pixel before its flicker, and each row's first and last pixel.
struct SCoronaLightEntry {
    const CDemonGlobe *globe = nullptr;
    std::vector<std::uint8_t> light =
        std::vector<std::uint8_t>(SCoronaOutline::kWidth * SCoronaOutline::kHeight);
    std::array<int, SCoronaOutline::kHeight> left_extents{};
    std::array<int, SCoronaOutline::kHeight> right_extents{};
};

} // namespace nocturne::core
