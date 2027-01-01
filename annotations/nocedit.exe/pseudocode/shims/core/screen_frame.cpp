// =============================================================================
// SCREEN FRAME — implementation
// =============================================================================
//
// See screen_frame.h.

#include "core/screen_frame.h"

#include "core/screen_sprites.h"
#include "debug/perf_overlay.h"
#include "nocturne.h"
#include "renderer/trigl_device.h"

#if !NOCTURNE_AUTHENTIC_MENU

namespace {

const int kWindows = sizeof(g_WindowStack) / sizeof(g_WindowStack[0]);
static_assert(kWindows <= NOCTURNE_TRIGL_HELD_FRAMES, "a window needs a frame to hold");

// Whether the frame being drawn was left unlocked.
bool s_on_target = false;
bool s_window_held[kWindows] = {};

// The goggles' view covers the screen a pixel at a time, a recorded movie is
// read from it, and the shipped screenshot key and debug views do one or the
// other.
bool wants_cpu_image(const CGame &game) {
    if (game.goggles_active != 0 || g_MovieRecordingArmed != 0)
        return true;
#if NOCTURNE_AUTHENTIC_DEBUG_WINDOW
    if (game.screen_clear_enabled != 0 || game.subtitle_system_enabled != 0)
        return true;
#endif
    return NOCTURNE_AUTHENTIC_HOTKEYS != 0;
}

} // namespace

extern "C" int nocturne_screen_frame_begin(const struct CGame *game) {
    s_on_target = false;
    if (g_UseExternalRenderer == 0 || wants_cpu_image(*game))
        return 0;
    // The scene's geometry has landed by now, as a lock would have made it.
    nocturne_trigl_device_end_scene();
    s_on_target = nocturne_screen_on_target() != 0;
    return s_on_target ? 1 : 0;
}

extern "C" int nocturne_screen_frame_end(void) {
    return s_on_target ? 1 : 0;
}

extern "C" int nocturne_screen_window_hold(int window) {
    nocturne_perf_overlay_take_off();
    s_window_held[window] =
        nocturne_screen_on_target() != 0 && nocturne_trigl_device_hold_frame(window) != 0;
    return s_window_held[window] ? 1 : 0;
}

extern "C" void nocturne_screen_window_show(int window) {
    if (s_window_held[window])
        nocturne_trigl_device_return_frame(window);
}

extern "C" void nocturne_screen_window_drop(int window) {
    if (s_window_held[window])
        nocturne_trigl_device_drop_frame(window);
    s_window_held[window] = false;
}

#else

extern "C" int nocturne_screen_frame_begin(const struct CGame *) {
    return 0;
}

extern "C" int nocturne_screen_frame_end(void) {
    return 0;
}

extern "C" int nocturne_screen_window_hold(int) {
    return 0;
}

extern "C" void nocturne_screen_window_show(int) {}

extern "C" void nocturne_screen_window_drop(int) {}

#endif
