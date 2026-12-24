#pragma once

#include <cstdint>

namespace nocturne::core {

// When a globe's corona is drawn over the backdrop.
enum class EGlobeCorona : std::uint8_t {
    // Only while the game's halos are on, over whatever it reaches.
    kWithHalos = 0,
    // Always, where the eye sees past what stands in front of it; a flame's.
    kFlame = 2,
};

} // namespace nocturne::core
