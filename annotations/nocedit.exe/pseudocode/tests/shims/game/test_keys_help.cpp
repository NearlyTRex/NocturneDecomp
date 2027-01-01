// =============================================================================
// KEYS HELP — F1's quick help, listing every key
// =============================================================================
//
// The stand's characters are 6 by 10 pixels a scale. The help lists the
// function keys, every binding by the key's name, the main menu's keys and,
// in developer mode only, the developer's; down columns a third of the screen
// wide, at the largest HUD scale it fits.

#include "game/keys_help.h"
#include "hotkeys_support.h"
#include "nocturne_test.h"

#include <algorithm>
#include <string>

namespace {

using hotkeys_support::Drawn;
using hotkeys_support::game;
using hotkeys_support::stand;

const Drawn *find(const std::string &text) {
    const auto found = std::find_if(stand.drawn.begin(), stand.drawn.end(),
                                    [&](const Drawn &d) { return d.text == text; });
    return found == stand.drawn.end() ? nullptr : &*found;
}

bool shown(const std::string &text) {
    return find(text) != nullptr;
}

} // namespace

// The title four lines down, the first heading two below, four characters in;
// the colour drawn opaque.
NOCTURNE_TEST(the_title_and_the_first_heading_are_where_the_shipped_screen_put_them) {
    stand.reset();
    nocturne_keys_help_render(game);
    CHECK_EQ(stand.alpha, 0xffff);
    CHECK_EQ(stand.drawn[0].text, std::string("Quick help"));
    CHECK_EQ(stand.drawn[0].x, 24);
    CHECK_EQ(stand.drawn[0].y, 40);
    CHECK_EQ(stand.drawn[1].text, std::string("Hotkeys"));
    CHECK_EQ(stand.drawn[1].x, 24);
    CHECK_EQ(stand.drawn[1].y, 60);
    CHECK_EQ(stand.drawn[2].text, std::string("F1 = Toggle help"));
    CHECK_EQ(stand.drawn[2].y, 70);
}

NOCTURNE_TEST(every_key_is_listed_and_the_developers_only_in_developer_mode) {
    stand.reset();
    game->key_walk = 17;
    stand.translations["Screenshot"] = "Bildschirmfoto";
    nocturne_keys_help_render(game);
    CHECK(shown("F4 = Bildschirmfoto"));
    CHECK(shown("F7 = Performance stats"));
    CHECK(shown("F8 = Logging"));
    CHECK(shown("Ctrl+M = Toggle mute"));
    CHECK(shown("Controls"));
    CHECK(shown("key17 = Forward"));
    CHECK(shown("key0 = Next ammo"));
    CHECK(shown("key50 = Map"));
    CHECK(shown("Main menu"));
    CHECK(shown("Ctrl+F = File manager"));
    CHECK(!shown("Developer mode"));
    CHECK(!shown("Ctrl+Z = Camera debug"));

    stand.drawn.clear();
    game->developer_mode_enabled = 1;
    nocturne_keys_help_render(game);
    CHECK(shown("Developer mode"));
    CHECK(shown("Ctrl+Z = Camera debug"));
    CHECK(shown("Alt+M = Motion debug"));
    CHECK(shown("Ctrl+W = Script debug"));
    CHECK(shown("Ctrl+V = Director debug"));
    CHECK(shown("Ctrl+P = Geometry debug"));
    CHECK(shown("Ctrl+O = Sound debug"));
}

// Run is Walk under always-run, as on the key bindings page; a binding with
// no label, the map's with the automap off, is left out.
NOCTURNE_TEST(the_bindings_read_as_the_key_bindings_page_has_them) {
    stand.reset();
    game->always_run = 1;
    stand.map_label.clear();
    nocturne_keys_help_render(game);
    CHECK(shown("key0 = Walk"));
    CHECK(!shown("key0 = Run"));
    CHECK(!shown("key50 = "));
    CHECK(shown("key60 = View up"));
    CHECK(shown("key61 = View down"));
}

// A full column carries on at the top of the next, a third of the screen
// across.
NOCTURNE_TEST(a_full_column_carries_on_in_the_next) {
    stand.reset();
    nocturne_keys_help_render(game);
    int right = 0;
    int bottom = 0;
    for (const Drawn &d : stand.drawn) {
        right = std::max(right, d.x);
        bottom = std::max(bottom, d.y + 10);
    }
    CHECK_EQ(right, 24 + (640 / 3));
    CHECK(bottom <= 480 - 40);
}

// At the HUD scale it fits.
NOCTURNE_TEST(it_is_drawn_at_the_hud_scale_when_it_fits) {
    stand.reset();
    g_WindowWidth = 1920;
    g_WindowHeight = 1080;
    stand.ui_scale = 2;
    nocturne_keys_help_render(game);
    CHECK_EQ(stand.drawn[0].scale, 2);
    CHECK_EQ(stand.drawn[0].y, 80);
}

// Too long for three columns at the HUD scale, though every row fits its
// column, it is drawn smaller.
NOCTURNE_TEST(too_long_for_three_columns_it_is_drawn_smaller) {
    stand.reset();
    g_WindowWidth = 1920;
    g_WindowHeight = 500;
    stand.ui_scale = 2;
    nocturne_keys_help_render(game);
    CHECK_EQ(stand.drawn[0].scale, 1);
}

// Too wide for its column at the HUD scale, it is drawn smaller.
NOCTURNE_TEST(too_wide_for_a_column_it_is_drawn_smaller) {
    stand.reset();
    g_WindowWidth = 1920;
    g_WindowHeight = 1080;
    stand.ui_scale = 3;
    game->developer_mode_enabled = 1;
    nocturne_keys_help_render(game);
    CHECK_EQ(stand.drawn[0].scale, 2);
}

// Nothing fits a screen this small, so it is drawn at scale 1 regardless.
NOCTURNE_TEST(nothing_smaller_than_scale_one) {
    stand.reset();
    g_WindowWidth = 320;
    g_WindowHeight = 200;
    stand.ui_scale = 2;
    nocturne_keys_help_render(game);
    CHECK_EQ(stand.drawn[0].scale, 1);
}

NOCTURNE_TEST_MAIN()
