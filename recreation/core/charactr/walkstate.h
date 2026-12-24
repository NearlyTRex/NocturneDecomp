#pragma once

#include <cstdint>

namespace nocturne::core {

// Where a character is on a walk the script gave it.
enum class EWalkState : std::uint8_t {
    // There, or given none.
    kIdle = 0,
    kWalking = 1,
    // Further off than the walk lets it be, so hurrying.
    kRunning = 2,
    // Lost the way, or what it walks to.
    kNoPath = 3,
};

} // namespace nocturne::core
