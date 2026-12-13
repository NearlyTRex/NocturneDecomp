// =============================================================================
// WALK UNPIN — a scripted walker pinned on a doorframe
// =============================================================================
//
// A walker that has neither moved nor turned for a while is sidestepping: its
// path heading is bent to one side, then the other next time. Still pinned
// after four tries it is put on its target and its walk ends. Standing within
// its distance of the target, moving, turning in place or a new walk is never
// a pin.

#include "game/walk_unpin.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <memory>
#include <vector>

namespace {

// An eighth of a second a frame, exact in binary: a pin is six still frames
// and a sidestep eight.
const float kFrame = 0.125f;
const float kSidestep = 0.7853982f;

// Pins are kept by the walker's address, so every walker and target here lives
// to the end and no test meets another's.
std::vector<std::unique_ptr<CCharacter>> s_walkers;
std::vector<std::unique_ptr<CDemonActor>> s_targets;

struct Walk {
    CCharacter *walker = s_walkers.emplace_back(std::make_unique<CCharacter>()).get();
    CDemonActor *target = s_targets.emplace_back(std::make_unique<CDemonActor>()).get();
    CDoor door = {};

    Walk() {
        target->location.position = {10.0f, 0.0f, 20.0f};
        target->orient.vec.y = 1.5f;
        walker->walk_to_target = target;
        walker->walk_state = WALK_STATE_WALKING;
    }

    int frame() {
        return nocturne_walk_unpin_update(walker, kFrame);
    }

    // Frames until the bias changes, at most `limit`.
    int frames_until_bias_is(float bias, int limit) {
        for (int i = 1; i <= limit; i++) {
            CHECK_EQ(frame(), 0);
            if (nocturne_walk_unpin_bias(walker) == bias)
                return i;
        }
        return -1;
    }
};

} // namespace

NOCTURNE_TEST(a_walker_never_seen_has_no_bias) {
    CCharacter walker = {};
    CHECK_EQ(nocturne_walk_unpin_bias(&walker), 0.0f);
}

// Still for 0.75 s: a sidestep one way for a second, and the next the other.
NOCTURNE_TEST(a_pinned_walker_sidesteps_to_alternate_sides) {
    Walk walk;
    // The first frame only meets the walk.
    CHECK_EQ(walk.frames_until_bias_is(kSidestep, 20), 7);
    CHECK_EQ(walk.frames_until_bias_is(0.0f, 20), 8);
    CHECK_EQ(walk.frames_until_bias_is(-kSidestep, 20), 6);
    CHECK_EQ(walk.frames_until_bias_is(0.0f, 20), 8);
    CHECK_EQ(walk.frames_until_bias_is(kSidestep, 20), 6);
}

// After four sidesteps it is put on its target, facing its way, done.
NOCTURNE_TEST(a_walker_pinned_through_four_sidesteps_is_put_on_its_target) {
    Walk walk;
    int frames = 0;
    while (walk.frame() == 0 && frames < 200)
        frames++;
    CHECK_EQ(frames, 1 + 4 * (6 + 8) + 5);
    CHECK_EQ(walk.walker->base.location.position.x, 10.0f);
    CHECK_EQ(walk.walker->base.location.position.z, 20.0f);
    CHECK_EQ(walk.walker->base.orient.vec.y, 1.5f);
    CHECK_EQ((int)walk.walker->walk_state, (int)WALK_STATE_IDLE);
}

// A door walk has no target actor to be put on: it keeps sidestepping.
NOCTURNE_TEST(a_pinned_door_walk_keeps_sidestepping) {
    Walk walk;
    walk.walker->door_target = &walk.door;
    for (int i = 0; i < 200; i++)
        CHECK_EQ(walk.frame(), 0);
    CHECK_EQ(walk.walker->base.location.position.x, 0.0f);
}

// Moving, or turning in place, is not a pin; standing within its distance
// isn't either.
NOCTURNE_TEST(moving_turning_or_standing_by_is_not_a_pin) {
    Walk walk;
    for (int i = 0; i < 30; i++) {
        walk.walker->base.location.position.x += 0.05f;
        CHECK_EQ(walk.frame(), 0);
    }
    for (int i = 0; i < 30; i++) {
        walk.walker->base.orient.vec.y += 0.2f;
        if (walk.walker->base.orient.vec.y > 3.14159265f)
            walk.walker->base.orient.vec.y -= 6.2831853f;
        CHECK_EQ(walk.frame(), 0);
    }
    for (int i = 0; i < 30; i++) {
        walk.walker->base.orient.vec.y -= 0.2f;
        if (walk.walker->base.orient.vec.y < -3.14159265f)
            walk.walker->base.orient.vec.y += 6.2831853f;
        CHECK_EQ(walk.frame(), 0);
    }
    walk.walker->walk_state = WALK_STATE_IDLE;
    for (int i = 0; i < 30; i++)
        CHECK_EQ(walk.frame(), 0);
    CHECK_EQ(nocturne_walk_unpin_bias(walk.walker), 0.0f);
}

// Pinned a moment, then free: the stillness does not add up across moves.
NOCTURNE_TEST(a_short_stop_is_not_a_pin) {
    Walk walk;
    for (int round = 0; round < 10; round++) {
        for (int i = 0; i < 5; i++)
            CHECK_EQ(walk.frame(), 0);
        walk.walker->base.location.position.z += 1.0f;
        CHECK_EQ(walk.frame(), 0);
    }
    CHECK_EQ(nocturne_walk_unpin_bias(walk.walker), 0.0f);
}

// Two seconds of walking forgets the tries so far, so a long walk with a few
// separate pins is not put on its target.
NOCTURNE_TEST(walking_free_forgets_the_tries) {
    Walk walk;
    for (int pin = 0; pin < 8; pin++) {
        CHECK(walk.frames_until_bias_is(pin % 2 == 0 ? kSidestep : -kSidestep, 20) > 0);
        CHECK(walk.frames_until_bias_is(0.0f, 20) > 0);
        for (int i = 0; i < 25; i++) {
            walk.walker->base.location.position.z += 0.1f;
            CHECK_EQ(walk.frame(), 0);
        }
    }
    CHECK_EQ((int)walk.walker->walk_state, (int)WALK_STATE_WALKING);
}

// A new target is a new walk: what the last one tried is forgotten.
NOCTURNE_TEST(a_new_walk_starts_afresh) {
    Walk walk;
    CHECK(walk.frames_until_bias_is(kSidestep, 20) > 0);
    CDemonActor other = {};
    walk.walker->walk_to_target = &other;
    CHECK_EQ(walk.frame(), 0);
    CHECK_EQ(nocturne_walk_unpin_bias(walk.walker), 0.0f);
    CHECK_EQ(walk.frames_until_bias_is(kSidestep, 20), 6);
}

NOCTURNE_TEST_MAIN()
