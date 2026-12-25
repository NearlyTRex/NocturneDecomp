#pragma once

#include "core/charactr/walkstate.h"
#include "core/fwd.h"

namespace nocturne::core {

// Where a script sent a character, to an actor, a door or both, and how the walk goes.
struct SScriptedWalk {
    CDemonActor *target = nullptr;
    CDoor *door = nullptr;
    EWalkState state = EWalkState::kIdle;
    // How near it is to come, below 0 to turn on the spot, and how far off it hurries.
    float min_distance = 0.0F;
    float max_distance = 0.0F;
    // The seconds left before it gives up; below 0 for never.
    float timeout = 0.0F;
    // Whether, given up, it stays where it stands.
    bool is_turn = false;
};

} // namespace nocturne::core
