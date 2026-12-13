// =============================================================================
// SCRIPTED WALKS GET OFF A DOORFRAME — see walk_unpin.h
// =============================================================================

#include "game/walk_unpin.h"

#include "nocturne.h"

#include <unordered_map>

namespace {

// Slower than this, in units a second, is not moving.
const float kStillSpeed = 0.1f;
// Slower than this, in radians a second, is not turning.
const float kStillTurn = 0.1f;
// Still this long while walking is pinned.
const float kPinnedAfter = 0.75f;
// How far a sidestep bends the path heading, and for how long.
const float kSidestepAngle = 0.7853982f; // 45 degrees
const float kSidestepTime = 1.0f;
// Moving this long without a pin forgets the tries so far.
const float kFreeAfter = 2.0f;
// Sidesteps before the walker is put on its target.
const int kTries = 4;

const float kPi = 3.14159265f;

struct Pin {
    const void *target = nullptr;
    CVector3f at = {};
    float heading = 0.0f;
    float still = 0.0f;
    float free = 0.0f;
    float bias = 0.0f;
    float bias_left = 0.0f;
    float side = 1.0f;
    int tries = 0;
};

std::unordered_map<const CCharacter *, Pin> s_pins;

const void *target_of(const CCharacter *walker) {
    if (walker->door_target != nullptr)
        return walker->door_target;
    return walker->walk_to_target;
}

float turned(float from, float to) {
    float turn = to - from;
    if (turn > kPi)
        turn -= 2.0f * kPi;
    else if (turn < -kPi)
        turn += 2.0f * kPi;
    return turn < 0.0f ? -turn : turn;
}

// As a walk whose script timeout ran out: on the target, facing its way, done.
void put_on_target(CCharacter *walker) {
    CDemonActor *target = walker->walk_to_target;
    walker->base.location = target->location;
    walker->base.orient = target->orient;
    walker->walk_state = WALK_STATE_IDLE;
}

} // namespace

extern "C" int nocturne_walk_unpin_update(CCharacter *walker, float delta_time) {
    Pin &pin = s_pins[walker];
    const CVector3f at = walker->base.location.position;
    const float heading = walker->base.orient.vec.y;
    const void *target = target_of(walker);
    if (pin.target != target) {
        pin = Pin();
        pin.target = target;
        pin.at = at;
        pin.heading = heading;
        return 0;
    }
    const float dx = at.x - pin.at.x;
    const float dz = at.z - pin.at.z;
    const float most = kStillSpeed * delta_time;
    const bool still =
        dx * dx + dz * dz <= most * most && turned(pin.heading, heading) <= kStillTurn * delta_time;
    pin.at = at;
    pin.heading = heading;
    if (walker->walk_state != WALK_STATE_WALKING) {
        // Standing within its distance of the target is not a pin.
        pin.still = 0.0f;
        return 0;
    }
    if (pin.bias_left > 0.0f) {
        pin.bias_left -= delta_time;
        if (pin.bias_left <= 0.0f)
            pin.bias = 0.0f;
        return 0;
    }
    if (!still) {
        pin.still = 0.0f;
        pin.free += delta_time;
        if (pin.free >= kFreeAfter)
            pin.tries = 0;
        return 0;
    }
    pin.free = 0.0f;
    pin.still += delta_time;
    if (pin.still < kPinnedAfter)
        return 0;
    pin.still = 0.0f;
    if (pin.tries >= kTries && walker->door_target == nullptr) {
        put_on_target(walker);
        return 1;
    }
    pin.tries++;
    pin.bias = kSidestepAngle * pin.side;
    pin.side = -pin.side;
    pin.bias_left = kSidestepTime;
    return 0;
}

extern "C" float nocturne_walk_unpin_bias(const CCharacter *walker) {
    const auto found = s_pins.find(walker);
    return found == s_pins.end() ? 0.0f : found->second.bias;
}
