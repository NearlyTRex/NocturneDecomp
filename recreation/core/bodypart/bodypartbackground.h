#pragma once

#include <cstdint>

namespace nocturne::core {

// Whether a body part is drawn into the camera's backdrop, which is done once, rather than each
// frame. Files save the number.
enum class EBodyPartBackground : std::uint8_t {
    kNotDrawn = 0,
    // To be drawn into the next backdrop made once it lies still.
    kWaiting = 1,
    kDrawn = 2,
};

} // namespace nocturne::core
