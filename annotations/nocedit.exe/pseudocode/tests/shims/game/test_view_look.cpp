// =============================================================================
// VIEW LOOK — moving a pan-and-scan shot, under either movement scheme
// =============================================================================
//
// The stick's up and down follows the movement scheme until the player picks;
// two keys look whatever the control type. Each setting is kept in nocturne.ini
// and read once, so the first case is the one that reads it.

#include "../gl/ini_support.h"
#include "game/movement.h"
#include "game/view_look.h"
#include "nocturne_test.h"
#include "view_support.h"

#include <filesystem>
#include <string>
#include <system_error>

namespace {

using view_support::game;
using view_support::stand;

std::string saved(const char *key) {
    return ini_support::values[std::string("Control/") + key];
}

void hold(int code, bool down = true) {
    g_KeyboardState[code] = down ? 1 : 0;
}

void set_stick(int wanted) {
    while (nocturne_view_stick_get() != wanted)
        nocturne_view_stick_cycle(1);
}

} // namespace

// What the ini names is taken, and a value it cannot mean is the default.
NOCTURNE_TEST(the_settings_are_read_from_the_ini) {
    std::error_code ec;
    const std::filesystem::path dir =
        std::filesystem::temp_directory_path(ec) / "nocturne_view_look_test";
    std::filesystem::remove_all(dir, ec);
    std::filesystem::create_directories(dir, ec);
    std::filesystem::current_path(dir, ec);
    ini_support::save("Control", "stickUpDown", "9");
    ini_support::save("Control", "movedView", "-4");
    ini_support::save("Control", "keyViewDown", "77");
    stand.reset();
    CHECK_EQ(nocturne_view_stick_get(), NOCTURNE_STICK_AIMS);
    CHECK_EQ(nocturne_view_moved_get(), NOCTURNE_VIEW_RETURNS);
    CHECK_EQ(*nocturne_view_key_binding(NOCTURNE_VIEW_KEY_UP), (int)DIK_PRIOR);
    CHECK_EQ(*nocturne_view_key_binding(NOCTURNE_VIEW_KEY_DOWN), 77);
}

// Until it is picked the stick aims under Tank and has the view under Camera;
// picked, it is the same under both.
NOCTURNE_TEST(the_stick_follows_the_movement_until_it_is_picked) {
    nocturne_movement_cycle(1);
    CHECK_EQ(nocturne_view_stick_get(), NOCTURNE_STICK_MOVES_VIEW);
    CHECK_EQ(nocturne_view_stick_cycle(1), NOCTURNE_STICK_AIMS);
    CHECK_EQ(saved("stickUpDown"), std::string("0"));
    CHECK_EQ(nocturne_view_stick_get(), NOCTURNE_STICK_AIMS);
    nocturne_movement_cycle(1);
    CHECK_EQ(nocturne_view_stick_cycle(-1), NOCTURNE_STICK_MOVES_VIEW);
    CHECK_EQ(saved("stickUpDown"), std::string("1"));
    CHECK_EQ(nocturne_view_stick_get(), NOCTURNE_STICK_MOVES_VIEW);
}

NOCTURNE_TEST(the_moved_view_steps_and_is_saved) {
    CHECK_EQ(nocturne_view_moved_cycle(1), NOCTURNE_VIEW_STAYS);
    CHECK_EQ(saved("movedView"), std::string("1"));
    CHECK_EQ(nocturne_view_moved_cycle(1), NOCTURNE_VIEW_RETURNS);
}

// The bindings page writes a code in place and saves it; restoring puts Page Up
// and Page Down back.
NOCTURNE_TEST(the_keys_are_saved_and_restored) {
    *nocturne_view_key_binding(NOCTURNE_VIEW_KEY_UP) = 30;
    nocturne_view_keys_save();
    CHECK_EQ(saved("keyViewUp"), std::string("30"));
    CHECK_EQ(saved("keyViewDown"), std::string("77"));
    nocturne_view_keys_restore();
    CHECK_EQ(*nocturne_view_key_binding(NOCTURNE_VIEW_KEY_UP), (int)DIK_PRIOR);
    CHECK_EQ(*nocturne_view_key_binding(NOCTURNE_VIEW_KEY_DOWN), (int)DIK_NEXT);
    CHECK_EQ(saved("keyViewDown"), std::to_string((int)DIK_NEXT));
    CHECK_EQ(std::string(nocturne_view_key_label(NOCTURNE_VIEW_KEY_UP)), std::string("View up"));
    CHECK_EQ(std::string(nocturne_view_key_label(NOCTURNE_VIEW_KEY_DOWN)),
             std::string("View down"));
}

// The keys look under every control type, both at once cancelling out; a code
// past the keyboard's, or none, is never held.
NOCTURNE_TEST(the_keys_look_up_and_down) {
    stand.reset();
    set_stick(NOCTURNE_STICK_AIMS);
    CHECK_EQ(nocturne_view_look(game.get()), 0.0f);
    hold(DIK_PRIOR);
    CHECK_EQ(nocturne_view_look(game.get()), 1.0f);
    hold(DIK_NEXT);
    CHECK_EQ(nocturne_view_look(game.get()), 0.0f);
    hold(DIK_PRIOR, false);
    CHECK_EQ(nocturne_view_look(game.get()), -1.0f);
    *nocturne_view_key_binding(NOCTURNE_VIEW_KEY_DOWN) = (int)sizeof(g_KeyboardState);
    CHECK_EQ(nocturne_view_look(game.get()), 0.0f);
    *nocturne_view_key_binding(NOCTURNE_VIEW_KEY_DOWN) = -1;
    CHECK_EQ(nocturne_view_look(game.get()), 0.0f);
    nocturne_view_keys_restore();
}

// The stick looks, pushed away for up, only on a pad, only while it has the
// view, and not through the goggles; a key held is what counts.
NOCTURNE_TEST(the_stick_looks_while_it_has_the_view) {
    stand.reset();
    stand.look_y = -0.75f;
    set_stick(NOCTURNE_STICK_MOVES_VIEW);
    CHECK_EQ(nocturne_view_stick_has_view(game.get()), 0); // the keyboard
    CHECK_EQ(nocturne_view_look(game.get()), 0.0f);
    game->game_control = CONTROL_MODE_GAMEPAD;
    CHECK_EQ(nocturne_view_stick_has_view(game.get()), 1);
    CHECK_EQ(nocturne_view_look(game.get()), 0.75f);
    hold(DIK_NEXT);
    CHECK_EQ(nocturne_view_look(game.get()), -1.0f);
    hold(DIK_NEXT, false);
    game->goggles_active = 1;
    CHECK_EQ(nocturne_view_look(game.get()), 0.0f);
    game->goggles_active = 0;
    set_stick(NOCTURNE_STICK_AIMS);
    CHECK_EQ(nocturne_view_look(game.get()), 0.0f);
}

// The map pans with the same stick and keys.
NOCTURNE_TEST(the_map_has_the_controls_while_it_is_open) {
    stand.reset();
    hold(DIK_PRIOR);
    stand.map_owns = 1;
    CHECK_EQ(nocturne_view_look(game.get()), 0.0f);
}

NOCTURNE_TEST_MAIN()
