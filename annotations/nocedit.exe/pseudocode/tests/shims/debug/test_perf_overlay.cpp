// =============================================================================
// PERF OVERLAY — the frame rate in the top-right corner
// =============================================================================
//
// While F7 has it shown: the frame rate, the mean and worst frame over the
// last half second, the time in the swap, and the resolution and renderer,
// right-aligned in the HUD's font. The clock is the stand's, a millisecond a
// tick, and so is the presenter's swap total.

#include "../core/screen_sprites_support.h"
#include "debug/perf_overlay.h"
#include "debug_support.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <string>
#include <vector>

namespace {

using debug_support::stand;

// A fresh stand, and the overlay as the ini has it: `shown` or not. The last
// test's readout is taken off and a frame shown without one first, which ends
// its measurement.
void loaded(int shown) {
    stand.reset();
    nocturne_perf_overlay_load();
    nocturne_perf_overlay_take_off();
    nocturne_perf_overlay_before_present();
    stand.perf_stats = shown;
    nocturne_perf_overlay_load();
}

// A frame `ms` after the last.
void frame_after(int ms) {
    stand.counter += (unsigned long long)ms;
    stand.drawn.clear();
    nocturne_perf_overlay_render();
}

// Where the last line, "640x480 software", starts: the one whose length does
// not follow what was measured.
constexpr int kLineX = 640 - 4 - 16 * 8;
constexpr int kLineY = 4 + 3 * 11;

// The pixel there as a screen is shown, and in the frame afterwards.
struct Shown {
    unsigned on_screen;
    unsigned left;
};

// A screen other than the game's shown, `ms` after the last.
Shown present(int ms) {
    stand.counter += (unsigned long long)ms;
    stand.drawn.clear();
    nocturne_perf_overlay_before_present();
    const unsigned on_screen = stand.frame_row(kLineY)[kLineX];
    nocturne_perf_overlay_take_off();
    return {on_screen, stand.frame_row(kLineY)[kLineX]};
}

constexpr unsigned kPicture = 0x203040;
void fill_picture() {
    stand.frame.assign(stand.frame.size(), kPicture);
}

} // namespace

// Hidden, as it begins, nothing is drawn.
NOCTURNE_TEST(while_hidden_nothing_is_drawn) {
    loaded(0);
    g_SmallEditorFont = debug_support::small_font();
    frame_after(16);
    CHECK(stand.drawn.empty());
}

// F7 shows it and hides it, and each time the ini keeps which.
NOCTURNE_TEST(the_toggle_is_kept_in_the_ini) {
    loaded(0);
    CHECK_EQ(nocturne_perf_overlay_toggle(), 1);
    CHECK_EQ(nocturne_perf_overlay_toggle(), 0);
    CHECK(stand.saved == (std::vector<std::string>{"Debug/perfStats=1", "Debug/perfStats=0"}));
}

// Each half second the figures are published: the rate, the mean and the worst
// frame; the lines sit against the right edge, one under another.
NOCTURNE_TEST(each_half_second_the_rate_and_frame_times_are_shown) {
    loaded(1);
    stand.counter = 1000;
    g_SmallEditorFont = debug_support::small_font();
    frame_after(0); // the first: the clock starts
    CHECK_EQ(stand.drawn[0].text, std::string("0 FPS"));
    for (int i = 0; i < 24; ++i)
        frame_after(20);
    stand.swap_ticks = 125; // 5 ms of each frame in the swap
    frame_after(20);        // 25 frames in 500 ms
    CHECK_EQ(stand.drawn[0].text, std::string("50 FPS"));
    CHECK_EQ(stand.drawn[1].text, std::string("20.0 ms avg  20.0 max"));
    CHECK_EQ(stand.drawn[2].text, std::string("5.0 ms in swap"));
    CHECK_EQ(stand.drawn[3].text, std::string("640x480 software"));
    CHECK_EQ(stand.drawn[0].x, 640 - 4 - 6 * 8);
    CHECK_EQ(stand.drawn[0].y, 4);
    CHECK_EQ(stand.drawn[1].y, 4 + 11);
    CHECK(stand.drawn_font == debug_support::small_font());

    // A slow frame is the worst, until the next half second publishes.
    frame_after(100);
    for (int i = 0; i < 20; ++i)
        frame_after(20);
    CHECK_EQ(stand.drawn[1].text, std::string("23.8 ms avg  100.0 max"));
    // Only what was spent since the last half second counts.
    CHECK_EQ(stand.drawn[2].text, std::string("0.0 ms in swap"));
}

// Shown again after being hidden, the gap is not counted as a frame.
NOCTURNE_TEST(the_time_hidden_is_not_a_frame) {
    loaded(1);
    stand.counter = 5000;
    g_SmallEditorFont = debug_support::small_font();
    frame_after(0);
    nocturne_perf_overlay_toggle();
    frame_after(10000);
    nocturne_perf_overlay_toggle();
    frame_after(0);
    for (int i = 0; i < 25; ++i)
        frame_after(20);
    CHECK_EQ(stand.drawn[1].text, std::string("20.0 ms avg  20.0 max"));
}

// Below 384 lines it is in the HUD's small font; with hardware rendering it
// says so; with no font loaded nothing is drawn.
NOCTURNE_TEST(the_font_and_renderer_follow_the_screen) {
    loaded(1);
    stand.counter = 9000;
    g_MicroFont = debug_support::micro_font();
    g_WindowWidth = 320;
    g_WindowHeight = 240;
    g_UseExternalRenderer = 1;
    frame_after(0);
    CHECK(stand.drawn_font == debug_support::micro_font());
    CHECK_EQ(stand.drawn[3].text, std::string("320x240 hardware"));
    g_MicroFont = nullptr;
    frame_after(16);
    CHECK(stand.drawn.empty());
}

// On any other screen it is there as the frame is shown and gone from the frame
// afterwards, so a picture shown again and again does not gather readouts.
NOCTURNE_TEST(another_screen_has_it_only_while_it_is_shown) {
    loaded(1);
    fill_picture();
    for (int i = 0; i < 3; ++i) {
        const Shown shown = present(16);
        CHECK_EQ(shown.on_screen, debug_support::kTextPixel);
        CHECK_EQ(shown.left, kPicture);
        CHECK_EQ(stand.drawn.size(), size_t{4});
    }
    CHECK(stand.frame == std::vector<unsigned>(stand.frame.size(), kPicture));
}

// Whatever the screen was drawing at, the readout is solid and unclipped, and
// the screen's own setting is back afterwards.
NOCTURNE_TEST(the_screens_own_alpha_and_clip_are_kept) {
    loaded(1);
    g_CurrentAlphaValue = 0x40;
    present(16);
    CHECK_EQ(stand.drawn_alpha, 0xff);
    CHECK_EQ(stand.drawn_clips, 1);
    CHECK_EQ(g_CurrentAlphaValue, 0x40);
    CHECK_EQ(stand.clips, 0);
}

NOCTURNE_TEST(f7_shows_and_hides_it_on_another_screen) {
    loaded(0);
    fill_picture();
    CHECK_EQ(present(16).on_screen, kPicture);
    stand.pressed = {DIK_F7};
    CHECK_EQ(present(16).on_screen, debug_support::kTextPixel);
    CHECK(stand.pressed.empty());
    stand.pressed = {DIK_F7};
    CHECK_EQ(present(16).on_screen, kPicture);
    CHECK(stand.saved == (std::vector<std::string>{"Debug/perfStats=1", "Debug/perfStats=0"}));
}

// The mission editor and script debug use F7 themselves.
NOCTURNE_TEST(the_editor_and_script_debug_keep_f7) {
    loaded(0);
    stand.pressed = {DIK_F7};
    g_CDemonMissionPtr->is_in_editor = 1;
    present(16);
    g_CDemonMissionPtr->is_in_editor = 0;
    g_CGamePtr->subtitle_system_enabled = 1;
    present(16);
    CHECK_EQ(stand.pressed.size(), size_t{1});
    CHECK(stand.saved.empty());
}

// The game's frame has it already: it is not drawn twice.
NOCTURNE_TEST(the_games_own_frame_is_left_alone) {
    loaded(1);
    frame_after(16);
    present(0);
    CHECK(stand.drawn.empty());
    present(16);
    CHECK_EQ(stand.drawn.size(), size_t{4});
}

// A frame already flipped, or in the renderer's hands, or not at 32 bits,
// cannot be drawn in; nor can any before the fonts are loaded.
NOCTURNE_TEST(a_frame_it_cannot_draw_in_is_left_alone) {
    loaded(1);
    g_FlipPending = 1;
    present(16);
    CHECK(stand.drawn.empty());
    g_UseExternalRenderer = 1;
    g_ExternalFrameLocked = 1;
    present(16);
    CHECK(stand.drawn.empty());
    g_ExternalFrameLocked = 0;
    present(16);
    CHECK_EQ(stand.drawn.size(), size_t{4});
    g_BitsPerPixel = 16;
    present(16);
    CHECK(stand.drawn.empty());
    g_BitsPerPixel = 32;
    g_SmallEditorFont = nullptr;
    present(16);
    CHECK(stand.drawn.empty());
}

// A frame on the renderer's target has it there, in the renderer's hands or
// not: what is under it is held first and returned once the frame is shown, and
// the CPU image is left as it is.
NOCTURNE_TEST(a_frame_the_renderer_has_is_drawn_on_there) {
    loaded(1);
    g_UseExternalRenderer = 1;
    g_ExternalFrameLocked = 1;
    screen_sprites_support::stand.on_target = 1;
    fill_picture();
    stand.counter += 16;
    nocturne_perf_overlay_before_present();
    CHECK_EQ(stand.drawn.size(), size_t{4});
    const int widest = 21 * 8; // "0.0 ms avg  0.0 max" at most
    CHECK_EQ(stand.held.size(), size_t{1});
    CHECK(stand.held[0].find(" 0 ") != std::string::npos);
    CHECK(std::stoi(stand.held[0]) >= 640 - 8 - widest);
    CHECK_EQ(stand.returned, 0);
    fill_picture();
    nocturne_perf_overlay_take_off();
    CHECK_EQ(stand.returned, 1);
    CHECK(stand.frame == std::vector<unsigned>(stand.frame.size(), kPicture));

    // Nothing held, nothing returned.
    stand.holds = 0;
    present(16);
    CHECK_EQ(stand.held.size(), size_t{2});
    CHECK_EQ(stand.returned, 1);
    screen_sprites_support::stand.on_target = 0;
}

// In the game itself it draws at 16 bits too, with nothing kept to put back.
NOCTURNE_TEST(the_game_has_it_at_16_bits) {
    loaded(1);
    g_BitsPerPixel = 16;
    frame_after(16);
    CHECK_EQ(stand.drawn.size(), size_t{4});
}

// A dialog keeps the game's frame as its backdrop before it is shown. The
// readout comes off for that, but for a row since drawn on, and the dialog's
// own frame has a new one.
NOCTURNE_TEST(the_games_readout_comes_off_a_dialogs_backdrop) {
    loaded(1);
    fill_picture();
    frame_after(16);
    CHECK_EQ(stand.frame_row(kLineY)[kLineX], debug_support::kTextPixel);
    stand.frame_row(kLineY + 1)[639] = 0x123456;
    nocturne_perf_overlay_take_off();
    CHECK_EQ(stand.frame_row(kLineY)[kLineX], kPicture);
    CHECK_EQ(stand.frame_row(kLineY + 1)[kLineX], debug_support::kTextPixel);
    CHECK_EQ(present(16).on_screen, debug_support::kTextPixel);
    CHECK_EQ(stand.drawn.size(), size_t{4});
}

// The same on the renderer's target, once for each time it is drawn: a new
// scene may be there by the next.
NOCTURNE_TEST(the_games_readout_comes_off_the_renderers_frame) {
    loaded(1);
    g_UseExternalRenderer = 1;
    screen_sprites_support::stand.on_target = 1;
    frame_after(16);
    CHECK_EQ(stand.held.size(), size_t{1});
    CHECK_EQ(stand.returned, 0);
    nocturne_perf_overlay_take_off();
    nocturne_perf_overlay_take_off();
    CHECK_EQ(stand.returned, 1);
    screen_sprites_support::stand.on_target = 0;
}

// Once the screen is narrower or shorter than where it was drawn, nothing is
// put back.
NOCTURNE_TEST(a_smaller_screen_is_not_written_past) {
    loaded(1);
    fill_picture();
    frame_after(16);
    g_WindowWidth = 320;
    nocturne_perf_overlay_take_off();
    CHECK_EQ(stand.frame_row(kLineY)[kLineX], debug_support::kTextPixel);
    g_WindowWidth = 640;
    frame_after(16);
    g_WindowHeight = 20;
    nocturne_perf_overlay_take_off();
    CHECK_EQ(stand.frame_row(kLineY)[kLineX], debug_support::kTextPixel);
}

NOCTURNE_TEST_MAIN()
