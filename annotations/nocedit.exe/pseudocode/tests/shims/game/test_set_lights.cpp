// =============================================================================
// SET LIGHTS — Ctrl+H's lights come back as they were
// =============================================================================

#include "game/set_lights.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <memory>

namespace {

std::unique_ptr<CDemonLight> light_that_is(int lit) {
    std::unique_ptr<CDemonLight> light(new CDemonLight());
    light->light_enabled_flag = lit;
    return light;
}

} // namespace

// Put out while the switch is off, however many frames; given back as it was.
NOCTURNE_TEST(a_steady_light_comes_back_as_it_was) {
    nocturne_set_lights_forget();
    auto lit = light_that_is(1);
    auto unlit = light_that_is(0);
    for (int frame = 0; frame < 2; ++frame) {
        nocturne_set_light_switch(lit.get(), 0, 0);
        nocturne_set_light_switch(unlit.get(), 0, 0);
        CHECK_EQ(lit->light_enabled_flag, 0);
    }
    nocturne_set_light_switch(lit.get(), 1, 0);
    nocturne_set_light_switch(unlit.get(), 1, 0);
    CHECK_EQ(lit->light_enabled_flag, 1);
    CHECK_EQ(unlit->light_enabled_flag, 0);
    // Given back once: what happens to it after is the set's.
    lit->light_enabled_flag = 0;
    nocturne_set_light_switch(lit.get(), 1, 0);
    CHECK_EQ(lit->light_enabled_flag, 0);
}

// A blinking light's cycle has just set it, and is left to.
NOCTURNE_TEST(a_cycling_light_is_left_to_its_cycle) {
    nocturne_set_lights_forget();
    auto light = light_that_is(1);
    nocturne_set_light_switch(light.get(), 0, 1);
    light->light_enabled_flag = 0; // the cycle's off part
    nocturne_set_light_switch(light.get(), 1, 1);
    CHECK_EQ(light->light_enabled_flag, 0);
}

// A new set forgets the last one's lights.
NOCTURNE_TEST(a_new_set_forgets_what_was_put_out) {
    nocturne_set_lights_forget();
    auto light = light_that_is(1);
    nocturne_set_light_switch(light.get(), 0, 0);
    nocturne_set_lights_forget();
    nocturne_set_light_switch(light.get(), 1, 0);
    CHECK_EQ(light->light_enabled_flag, 0);
}

NOCTURNE_TEST_MAIN()
