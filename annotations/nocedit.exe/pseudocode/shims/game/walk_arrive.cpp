// =============================================================================
// SCRIPTED WALKS ARRIVE AT ANY FRAME RATE — see walk_arrive.h
// =============================================================================

#include "game/walk_arrive.h"

namespace {

// walkToPoint's own window, in steps.
const float kShippedSteps = 4.0f;

} // namespace

extern "C" float nocturne_walk_arrive_window(int scripted, float step, float turn_speed) {
    const float shipped = step * kShippedSteps;
    if (scripted == 0 || turn_speed <= 0.0f)
        return shipped;
    const float radius = step / turn_speed;
    return radius > shipped ? radius : shipped;
}
