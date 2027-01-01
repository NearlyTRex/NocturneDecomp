// =============================================================================
// SCREEN FRAME — the game's own frame and its windows, kept on the renderer
// =============================================================================
//
// Which frames are left unlocked, and what is held for a window over its life.
// Built three times: with the additions, and with the shipped debug views or
// screenshot key, which draw on the CPU image or read it. The renderer is stood
// in for here.

#include "core/screen_frame.h"
#include "debug/perf_overlay.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "renderer/trigl_device.h"
#include "screen_sprites_support.h"

#include <memory>
#include <string>
#include <vector>

int g_UseExternalRenderer = 1;
int g_MovieRecordingArmed = 0;
SWindow g_WindowStack[5] = {};

namespace {

std::vector<std::string> calls;
int holds = 1;
std::unique_ptr<CGame> game;

void reset() {
    screen_sprites_support::stand.reset();
    screen_sprites_support::stand.on_target = 1;
    calls.clear();
    holds = 1;
    g_UseExternalRenderer = 1;
    g_MovieRecordingArmed = 0;
    game.reset(new CGame());
}

void record(const char *what, int place) {
    calls.push_back(what + std::to_string(place));
}

} // namespace

extern "C" int nocturne_trigl_device_end_scene(void) {
    calls.emplace_back("end scene");
    return 1;
}
extern "C" int nocturne_trigl_device_hold_frame(int place) {
    record("hold ", place);
    return holds;
}
extern "C" int nocturne_trigl_device_return_frame(int place) {
    record("return ", place);
    return 1;
}
extern "C" void nocturne_trigl_device_drop_frame(int place) {
    record("drop ", place);
}
extern "C" void nocturne_perf_overlay_take_off(void) {
    calls.emplace_back("readout off");
}

// -----------------------------------------------------------------------------

#if !NOCTURNE_AUTHENTIC_HOTKEYS && !NOCTURNE_AUTHENTIC_DEBUG_WINDOW

// Left unlocked on the renderer, its scene closed first.
NOCTURNE_TEST(the_frame_is_left_unlocked_where_the_renderer_has_it) {
    reset();
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 1);
    CHECK_EQ(nocturne_screen_frame_end(), 1);
    CHECK(calls == std::vector<std::string>{"end scene"});

    screen_sprites_support::stand.on_target = 0;
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 0);
    CHECK_EQ(nocturne_screen_frame_end(), 0);
    calls.clear();
    screen_sprites_support::stand.on_target = 1;
    g_UseExternalRenderer = 0;
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 0);
    CHECK_EQ(nocturne_screen_frame_end(), 0);
    CHECK(calls.empty());
}

// The goggles and a recorded movie work on the CPU image. The debug views have
// a window of their own.
NOCTURNE_TEST(a_frame_painted_on_the_cpu_is_locked) {
    reset();
    game->goggles_active = 1;
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 0);
    game->goggles_active = 0;
    g_MovieRecordingArmed = 1;
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 0);
    g_MovieRecordingArmed = 0;
    CHECK(calls.empty());
    game->screen_clear_enabled = 1;
    game->subtitle_system_enabled = 1;
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 1);
}

// The screen is held as a window opens, without the frame rate on it, returned
// under it each time it is drawn, and dropped as it closes.
NOCTURNE_TEST(the_screen_under_a_window_is_held_while_it_is_open) {
    reset();
    CHECK_EQ(nocturne_screen_window_hold(0), 1);
    CHECK_EQ(nocturne_screen_window_hold(1), 1);
    nocturne_screen_window_show(1);
    nocturne_screen_window_show(1);
    nocturne_screen_window_drop(1);
    nocturne_screen_window_show(1);
    nocturne_screen_window_drop(1);
    nocturne_screen_window_show(0);
    nocturne_screen_window_drop(0);
    CHECK(calls ==
          (std::vector<std::string>{"readout off", "hold 0", "readout off", "hold 1", "return 1",
                                    "return 1", "drop 1", "return 0", "drop 0"}));
}

// What cannot be held is the caller's to keep, the frame rate off it too.
NOCTURNE_TEST(a_screen_the_renderer_cannot_hold_is_the_callers) {
    reset();
    holds = 0;
    CHECK_EQ(nocturne_screen_window_hold(0), 0);
    screen_sprites_support::stand.on_target = 0;
    CHECK_EQ(nocturne_screen_window_hold(0), 0);
    nocturne_screen_window_show(0);
    nocturne_screen_window_drop(0);
    CHECK(calls == (std::vector<std::string>{"readout off", "hold 0", "readout off"}));
}

#elif NOCTURNE_AUTHENTIC_DEBUG_WINDOW

// The shipped script and light views draw over the game's own screen.
NOCTURNE_TEST(a_debug_view_on_the_screen_is_painted_on_the_cpu) {
    reset();
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 1);
    game->screen_clear_enabled = 1;
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 0);
    game->screen_clear_enabled = 0;
    game->subtitle_system_enabled = 1;
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 0);
}

#else

// The shipped screenshot key reads the frame as it is drawn.
NOCTURNE_TEST(a_frame_the_screenshot_key_reads_is_locked) {
    reset();
    CHECK_EQ(nocturne_screen_frame_begin(game.get()), 0);
}

#endif

NOCTURNE_TEST_MAIN()
