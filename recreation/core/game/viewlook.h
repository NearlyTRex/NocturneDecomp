#pragma once

#include <cstdint>

namespace nocturne::core {

// What a pad's right stick does up and down. The INI's stickUpDown; the values are frozen.
enum class EStickUpDown : std::uint8_t {
    Aims = 0,
    MovesView = 1,
};

// What a pan-and-scan shot does once the player has moved it: goes back to who it follows, or
// stays until the camera changes. The INI's movedView; the values are frozen.
enum class EMovedView : std::uint8_t {
    Returns = 0,
    Stays = 1,
};

} // namespace nocturne::core
