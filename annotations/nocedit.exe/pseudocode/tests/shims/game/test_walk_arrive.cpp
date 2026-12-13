// =============================================================================
// WALK ARRIVE — how near a scripted walk steps onto its target
// =============================================================================
//
// Four steps, as shipped, unless the character turns too slowly to come that
// near: then its turning radius, which every lap of a circle round the target
// comes within, whatever the frame rate.

#include "game/walk_arrive.h"
#include "nocturne_test.h"

NOCTURNE_TEST(unscripted_walks_keep_four_steps) {
    CHECK_EQ(nocturne_walk_arrive_window(0, 0.05f, 0.01f), 0.2f);
}

NOCTURNE_TEST(a_character_that_cannot_turn_keeps_four_steps) {
    CHECK_EQ(nocturne_walk_arrive_window(1, 0.05f, 0.0f), 0.2f);
    CHECK_EQ(nocturne_walk_arrive_window(1, 0.05f, -0.1f), 0.2f);
}

// A quick turner's radius is inside four steps already.
NOCTURNE_TEST(a_quick_turner_keeps_four_steps) {
    CHECK_EQ(nocturne_walk_arrive_window(1, 0.05f, 0.5f), 0.2f);
}

// The Colonel walks about 0.8 units a second and turns about 1.6 radians a
// second: a turning radius of 0.5, the same at 20 fps as at 200, where four
// steps are 0.16 and 0.016.
NOCTURNE_TEST(a_slow_turner_steps_on_from_its_turning_radius) {
    for (const float fps : {20.0f, 60.0f, 200.0f}) {
        const float window = nocturne_walk_arrive_window(1, 0.8f / fps, 1.6f / fps);
        CHECK_NEAR(window, 0.5f, 1e-5f);
    }
}

NOCTURNE_TEST_MAIN()
