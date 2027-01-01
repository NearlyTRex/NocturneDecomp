// =============================================================================
// MENU SCREEN — what every front-end screen shares
// =============================================================================
//
// The moon behind it, a frame at a time; where its lines start, pulled up so a
// long menu still fits; and whether it was backed out of.

#include "core/menu_screen.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "screen_sprites_support.h"
#include "ui_support.h"

#include <string>
#include <vector>

namespace {

using ui_support::stand;
screen_sprites_support::Stand &screens = screen_sprites_support::stand;

} // namespace

NOCTURNE_TEST(the_backdrop_moves_the_moon_on_a_frame) {
    stand.reset();
    static CGame game = {};
    g_CGamePtr = &game;
    nocturne_menu_backdrop_frame();
    CHECK_EQ(stand.updates, 1);
    CHECK_EQ(stand.moon_frames, 1);
}

// The fangs: the front end's mode where the screen is in another, the editor
// font the menu's, and the picture over the layout, shown and freed.
NOCTURNE_TEST(the_fangs_take_the_front_ends_mode) {
    static CGame game = {};
    static CDemonMission mission = {};
    game.game_pixx = 1280;
    game.game_pixy = 960;
    game.game_bpp = 32;
    g_CGamePtr = &game;
    g_CDemonMissionPtr = &mission;
    g_UseDirect3D = 1;
    ui_support::screen(640, 480, 32);
    stand.reset();
    g_EditorFont = nullptr;
    nocturne_front_end_fangs(&game);
    CHECK(stand.renderer == std::vector<std::string>{"start"});
    CHECK_EQ(stand.modes.size(), (size_t)1);
    CHECK_EQ(stand.modes[0], std::string("1280x960x32"));
    CHECK(g_EditorFont == nocturne_menu_font());
    CHECK_EQ(stand.clears, 1);
    CHECK_EQ(stand.loaded[0], std::string("fangs 640x480"));
    CHECK_EQ(stand.rows32.size(), (size_t)960); // twice the size, a row at a time
    CHECK_EQ(stand.swaps, 1);
    CHECK_EQ(stand.freed, 1);

    // Already in the mode it is set all the same, since a mission may have left
    // the renderer as it likes. The editor keeps its own font.
    stand.reset();
    mission.is_in_editor = 1;
    g_EditorFont = g_SmallEditorFont;
    nocturne_front_end_fangs(&game);
    CHECK_EQ(stand.modes.size(), (size_t)1);
    CHECK(g_EditorFont == g_SmallEditorFont);
    mission.is_in_editor = 0;
    g_UseDirect3D = 0;
}

// A lens spans the screen's width, so the moon is as large against the layout
// as at 4:3 when the lens is shortened by the layout's share of that width.
NOCTURNE_TEST(the_moon_keeps_its_size_against_the_layout) {
    g_UseExternalRenderer = 1;
    stand.reset();
    screens.reset();
    ui_support::screen(640, 480, 32);
    CHECK_EQ(nocturne_menu_scene_begin(112.0f), 112.0f);
    nocturne_menu_scene_end();
    CHECK(screens.scenes == (std::vector<int>{1, -1}));

    // Larger at the same shape, the lens is the same.
    ui_support::screen(1280, 960, 32);
    CHECK_EQ(nocturne_menu_scene_begin(112.0f), 112.0f);
    nocturne_menu_scene_end();
    // 16:9, where the layout is three quarters of the width.
    ui_support::screen(1920, 1080, 32);
    CHECK_EQ(nocturne_menu_scene_begin(112.0f), 84.0f);
    nocturne_menu_scene_end();
    // Taller than 4:3 the layout is the whole width.
    ui_support::screen(1280, 1024, 32);
    CHECK_EQ(nocturne_menu_scene_begin(112.0f), 112.0f);
    nocturne_menu_scene_end();

    // The same view in software, which needs no scene.
    screens.reset();
    g_UseExternalRenderer = 0;
    ui_support::screen(1920, 1080, 32);
    CHECK_EQ(nocturne_menu_scene_begin(112.0f), 84.0f);
    CHECK(screens.scenes.empty());
    nocturne_menu_scene_end();
    g_UseExternalRenderer = 1;
}

// The lines start at the shipped height, or high enough to fit, or the top.
NOCTURNE_TEST(a_menu_starts_where_it_fits) {
    ui_support::screen(640, 480, 32);
    stand.reset();
    CHECK_EQ(nocturne_menu_start_y(5), NOCTURNE_MENU_START_Y);
    CHECK_EQ(nocturne_menu_start_y(30), 480 - 300);
    CHECK_EQ(nocturne_menu_start_y(60), 0);
}

// On a larger screen the same, in the layout's rows.
NOCTURNE_TEST(a_menu_fits_in_the_layouts_rows) {
    ui_support::screen(1920, 1080, 32);
    stand.reset();
    CHECK_EQ(nocturne_menu_start_y(5), NOCTURNE_MENU_START_Y);
    CHECK_EQ(nocturne_menu_start_y(30), 480 - 300);
}

// A title sits below the logo, lifted only as far as a long list needs, and
// never above the top.
NOCTURNE_TEST(a_title_sits_below_the_logo) {
    ui_support::screen(640, 480, 32);
    stand.reset();
    CHECK_EQ(nocturne_menu_titled_y(5), NOCTURNE_MENU_TITLE_Y);
    CHECK_EQ(nocturne_menu_titled_y(30), 480 - 340);
    CHECK_EQ(nocturne_menu_titled_y(60), 0);
}

// Escape, or the window closing, backs out.
NOCTURNE_TEST(escape_or_closing_backs_out) {
    ui_support::screen(640, 480, 32);
    stand.reset();
    g_InputDisabled = 0;
    CHECK_EQ(nocturne_menu_cancelled(), 0);
    stand.pressed = {DIK_ESCAPE};
    CHECK_EQ(nocturne_menu_cancelled(), 1);
    g_InputDisabled = 1;
    CHECK_EQ(nocturne_menu_cancelled(), 1);
    g_InputDisabled = 0;
}

NOCTURNE_TEST_MAIN()
