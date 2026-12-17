// =============================================================================
// HOTKEYS — F4, F7, F8 and the debug view keys in the game
// =============================================================================
//
// F4 asks for a screenshot and the next frame's poll says whether it was
// saved; F7 shows and hides the frame rate overlay; F8 turns logging on and
// off and says which. In developer mode Ctrl and a letter switch a debug view
// and say which way it went. Script debug keeps all of them for the script.

#include "game/hotkeys.h"
#include "hotkeys_support.h"
#include "nocturne_test.h"

#include <string>
#include <vector>

namespace {

using hotkeys_support::game;
using hotkeys_support::stand;
using Messages = std::vector<std::string>;
using Views = std::vector<int>;

// A developer in the game, not in edit mode, with Ctrl down.
void developer_holding_ctrl() {
    stand.reset();
    game->developer_mode_enabled = 1;
    game->is_game_active = 1;
    stand.held = {DIK_LCONTROL};
}

} // namespace

NOCTURNE_TEST(nothing_pressed_does_nothing) {
    stand.reset();
    nocturne_hotkeys_poll(game);
    CHECK_EQ(stand.screenshots_asked, 0);
    CHECK_EQ(stand.perf_toggles, 0);
    CHECK(stand.views_toggled.empty());
    CHECK(stand.logging);
    CHECK(stand.messages.empty());
}

NOCTURNE_TEST(f4_asks_for_a_screenshot_and_the_next_frame_says_how_it_went) {
    stand.reset();
    stand.pressed = {DIK_F4};
    nocturne_hotkeys_poll(game);
    CHECK_EQ(stand.screenshots_asked, 1);
    CHECK(stand.messages.empty());
    stand.screenshot_result = 1;
    nocturne_hotkeys_poll(game);
    stand.screenshot_result = -1;
    nocturne_hotkeys_poll(game);
    CHECK(stand.messages == (Messages{"Screenshot saved", "Screenshot not saved"}));
}

NOCTURNE_TEST(f7_shows_and_hides_the_frame_rate_overlay) {
    stand.reset();
    stand.pressed = {DIK_F7};
    nocturne_hotkeys_poll(game);
    CHECK_EQ(stand.perf_toggles, 1);
    CHECK(stand.messages.empty());
}

NOCTURNE_TEST(edit_mode_says_which_way_it_went) {
    stand.reset();
    game->is_game_active = 0;
    nocturne_hotkeys_edit_mode_changed(game);
    game->is_game_active = 1;
    nocturne_hotkeys_edit_mode_changed(game);
    CHECK(stand.messages == (Messages{"Edit mode on", "Edit mode off"}));
}

NOCTURNE_TEST(f8_turns_logging_off_and_on_and_says_so_translated) {
    stand.reset();
    stand.translations["Logging off"] = "Protokoll aus";
    stand.pressed = {DIK_F8};
    nocturne_hotkeys_poll(game);
    CHECK(!stand.logging);
    stand.pressed = {DIK_F8};
    nocturne_hotkeys_poll(game);
    CHECK(stand.logging);
    CHECK(stand.messages == (Messages{"Protokoll aus", "Logging on"}));
}

// Script debug's F-keys run the script; a screenshot already taken is still
// reported.
NOCTURNE_TEST(script_debug_keeps_the_function_keys) {
    developer_holding_ctrl();
    game->subtitle_system_enabled = 1;
    stand.screenshot_result = 1;
    stand.pressed = {DIK_F4, DIK_F7, DIK_F8, DIK_P};
    nocturne_hotkeys_poll(game);
    CHECK_EQ(stand.screenshots_asked, 0);
    CHECK_EQ(stand.perf_toggles, 0);
    CHECK(stand.views_toggled.empty());
    CHECK(stand.logging);
    CHECK_EQ(stand.pressed.size(), size_t{4});
    CHECK(stand.messages == (Messages{"Screenshot saved"}));
}

// Each key switches its view, and says which way, as its Debug page line reads.
NOCTURNE_TEST(ctrl_and_a_letter_switch_a_debug_view_and_say_so) {
    developer_holding_ctrl();
    stand.translations["Sound debug"] = "Sound-Debug";
    stand.translations["On"] = "An";
    stand.pressed = {DIK_P, DIK_L, DIK_N, DIK_U, DIK_O};
    nocturne_hotkeys_poll(game);
    CHECK(stand.views_toggled ==
          (Views{NOCTURNE_CHEAT_GEOMETRY_DEBUG, NOCTURNE_CHEAT_COLLISION_DEBUG,
                 NOCTURNE_CHEAT_EVENT_DEBUG, NOCTURNE_CHEAT_MEMORY_DEBUG,
                 NOCTURNE_CHEAT_SOUND_DEBUG}));
    CHECK(stand.messages == (Messages{"Geometry debug : An", "Collision render : An",
                                      "Event debug : An", "Memory debug : An",
                                      "Sound-Debug : An"}));
    stand.messages.clear();
    stand.pressed = {DIK_P};
    nocturne_hotkeys_poll(game);
    CHECK(stand.messages == (Messages{"Geometry debug : Off"}));
}

// Only in developer mode, with Ctrl down, and not in edit mode, where the
// editors take these letters.
NOCTURNE_TEST(the_debug_view_keys_are_a_developers_with_ctrl_outside_edit_mode) {
    developer_holding_ctrl();
    game->developer_mode_enabled = 0;
    stand.pressed = {DIK_P};
    nocturne_hotkeys_poll(game);

    developer_holding_ctrl();
    stand.held.clear();
    stand.pressed = {DIK_P};
    nocturne_hotkeys_poll(game);

    developer_holding_ctrl();
    game->is_game_active = 0;
    stand.pressed = {DIK_P};
    nocturne_hotkeys_poll(game);

    CHECK(stand.views_toggled.empty());
    CHECK_EQ(stand.pressed.size(), size_t{1});
}

NOCTURNE_TEST_MAIN()
