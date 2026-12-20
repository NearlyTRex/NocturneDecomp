// =============================================================================
// DEBUG VIEWS — one switch for the developer keys and the Debug page
// =============================================================================

#include "../gl/ini_support.h"
#include "cheats_support.h"
#include "game/cheats.h"
#include "game/debug_views.h"
#include "nocturne_test.h"

using namespace cheats_support;

namespace {

void fresh() {
    enter_empty_dir("nocturne_debug_views_test");
    stand.reset();
}

} // namespace

// A key turns its view on and off, and the page's line goes with it.
NOCTURNE_TEST(a_key_turns_the_view_and_its_line) {
    struct Case {
        int view;
        int *flag;
        const char *key;
    };
    fresh();
    const Case cases[] = {
        {NOCTURNE_CHEAT_GEOMETRY_DEBUG, &game->geometry_debug_enabled, "Cheats/geometryDebug"},
        {NOCTURNE_CHEAT_COLLISION_DEBUG, &game->collision_render_enabled, "Cheats/collisionDebug"},
        {NOCTURNE_CHEAT_EVENT_DEBUG, &game->event_processing_enabled, "Cheats/eventDebug"},
        {NOCTURNE_CHEAT_CAMERA_DEBUG, &game->camera_debug_enabled, "Cheats/cameraDebug"},
        {NOCTURNE_CHEAT_MOTION_DEBUG, &g_RenderMotionDebug, "Cheats/motionDebug"},
        {NOCTURNE_CHEAT_DIRECTOR_DEBUG, &game->debug_toggle_flag, "Cheats/directorDebug"},
        {NOCTURNE_CHEAT_MEMORY_DEBUG, &game->editor_tools_enabled, "Cheats/memoryDebug"},
        {NOCTURNE_CHEAT_SOUND_DEBUG, &g_SoundDebugEnabled, "Cheats/soundDebug"},
    };
    for (const Case &c : cases) {
        nocturne_debug_view_toggle(c.view);
        CHECK_EQ_AT(*c.flag, 1, c.key);
        CHECK_EQ_AT(nocturne_cheat_local(c.view), 1, c.key);
        CHECK_EQ_AT(ini_support::values[c.key], std::string("1"), c.key);
        nocturne_debug_view_toggle(c.view);
        CHECK_EQ_AT(*c.flag, 0, c.key);
        CHECK_EQ_AT(nocturne_cheat_local(c.view), 0, c.key);
    }
}

// Ctrl+W is the Script debug line: the script view and the light view
// together, with the 3D view left whole for the debug window.
NOCTURNE_TEST(ctrl_w_is_script_debug) {
    fresh();
    nocturne_debug_view_toggle(NOCTURNE_CHEAT_SCRIPT_DEBUG);
    CHECK_EQ(game->subtitle_system_enabled, 1);
    CHECK_EQ(game->screen_clear_enabled, 1);
    CHECK_EQ(nocturne_cheat_local(NOCTURNE_CHEAT_SCRIPT_DEBUG), 1);
    nocturne_debug_view_toggle(NOCTURNE_CHEAT_SCRIPT_DEBUG);
    CHECK_EQ(game->subtitle_system_enabled, 0);
    CHECK_EQ(game->screen_clear_enabled, 0);
    CHECK_EQ(nocturne_cheat_local(NOCTURNE_CHEAT_SCRIPT_DEBUG), 0);
    CHECK(stand.camera_heights.empty());
}

// A view turned on some other way, as by the typed SCRIPT code, is turned off
// by its key, and the line follows the view rather than its own old state.
NOCTURNE_TEST(the_key_follows_the_view_not_the_line) {
    fresh();
    game->camera_debug_enabled = 1;
    nocturne_debug_view_toggle(NOCTURNE_CHEAT_CAMERA_DEBUG);
    CHECK_EQ(game->camera_debug_enabled, 0);
    CHECK_EQ(nocturne_cheat_local(NOCTURNE_CHEAT_CAMERA_DEBUG), 0);
}

// Any other line is not a view: never on, and setting it does nothing.
NOCTURNE_TEST(other_lines_are_not_views) {
    fresh();
    game->god_mode_enabled = 1;
    CHECK_EQ(nocturne_debug_view_on(NOCTURNE_CHEAT_GOD_MODE), 0);
    nocturne_debug_view_set(NOCTURNE_CHEAT_GOD_MODE, 0);
    CHECK_EQ(game->god_mode_enabled, 1);
}

// A view reads as on for any non-zero flag, as the engine tests them.
NOCTURNE_TEST(any_set_flag_is_on) {
    fresh();
    game->debug_toggle_flag = 2;
    CHECK_EQ(nocturne_debug_view_on(NOCTURNE_CHEAT_DIRECTOR_DEBUG), 1);
}

// A line out of range is set nowhere.
NOCTURNE_TEST(a_line_out_of_range_is_not_set) {
    fresh();
    nocturne_cheat_set_local(-1, 1);
    nocturne_cheat_set_local(NOCTURNE_CHEAT_COUNT, 1);
    for (int i = 0; i < NOCTURNE_CHEAT_COUNT; i++) {
        CHECK_EQ_AT(nocturne_cheat_local(i), 0, std::to_string(i));
    }
}

NOCTURNE_TEST_MAIN()
