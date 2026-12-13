// =============================================================================
// MOUSE CAPTURE — implementation
// =============================================================================
//
// See mouse_capture.h, and NOCTURNE_AUTHENTIC_MOUSE_CAPTURE in
// config/shim_config_authentic.h.

#include "win32/mouse_capture.h"

#include "core/ini_setting.h"
#include "gl/gl_present.h"
#include "shim_config.h"

#include <SDL.h>

#if !NOCTURNE_AUTHENTIC_MOUSE_CAPTURE

namespace {

// Beside the movement scheme and the pad's tuning.
const char kIniSection[] = "Control";
const char kCaptureKey[] = "mouseCapture";

// The window states the pointer is never held in.
const Uint32 kNotShown = SDL_WINDOW_HIDDEN | SDL_WINDOW_MINIMIZED;

// How close together the cursor's puts come while mouse-look runs, and how
// recently the last one came, in milliseconds. A frame every half second is
// slower than any play.
const Uint32 kLookWithin = 500;

int s_setting = NOCTURNE_MOUSE_CAPTURE_IN_GAME;
bool s_setting_loaded = false;

// When the game last put the cursor and when the time before, and how many
// times it has, up to the two looking needs.
Uint32 s_put_last = 0;
Uint32 s_put_before = 0;
int s_puts = 0;

bool s_held = false;
bool s_refused = false;
SDL_Window *s_window = nullptr;

// The held point, in window units.
double s_x = 0.0;
double s_y = 0.0;

double clamp(double value, int size) {
    const double last = size > 0 ? (double)(size - 1) : 0.0;
    if (value < 0.0)
        return 0.0;
    return value > last ? last : value;
}

void keep_inside() {
    int width = 0, height = 0;
    SDL_GetWindowSize(s_window, &width, &height);
    s_x = clamp(s_x, width);
    s_y = clamp(s_y, height);
}

// Whether mouse-look is running: the cursor put twice or more, each within
// kLookWithin of the one before, the last within kLookWithin of now.
bool looking() {
    const Uint32 now = SDL_GetTicks();
    return s_puts >= 2 && now - s_put_last <= kLookWithin &&
           s_put_last - s_put_before <= kLookWithin;
}

bool wanted(SDL_Window *window, int focused) {
    const int setting = nocturne_mouse_capture_get();
    if (setting == NOCTURNE_MOUSE_CAPTURE_OFF || window == nullptr || focused == 0)
        return false;
    if ((SDL_GetWindowFlags(window) & kNotShown) != 0)
        return false;
    return setting == NOCTURNE_MOUSE_CAPTURE_ALWAYS || looking();
}

} // namespace

extern "C" int nocturne_mouse_capture_get(void) {
    if (!s_setting_loaded) {
        s_setting = nocturne_ini_get_int(kIniSection, kCaptureKey, NOCTURNE_MOUSE_CAPTURE_IN_GAME);
        s_setting_loaded = true;
    }
    // A value no line offers, from a hand-edited INI, is the default.
    if ((unsigned)s_setting >= (unsigned)NOCTURNE_MOUSE_CAPTURE_COUNT)
        s_setting = NOCTURNE_MOUSE_CAPTURE_IN_GAME;
    return s_setting;
}

extern "C" int nocturne_mouse_capture_cycle(int step) {
    s_setting =
        nocturne_ini_cycle(nocturne_mouse_capture_get(), step, NOCTURNE_MOUSE_CAPTURE_COUNT);
    nocturne_ini_set_int(kIniSection, kCaptureKey, s_setting);
    return s_setting;
}

extern "C" void nocturne_mouse_capture_cursor_put(void) {
    s_put_before = s_put_last;
    s_put_last = SDL_GetTicks();
    if (s_puts < 2)
        ++s_puts;
}

extern "C" int nocturne_mouse_capture_update(SDL_Window *window, int focused) {
    const bool want = !s_refused && wanted(window, focused);
    if (want == s_held)
        return 0;
    if (!want) {
        SDL_SetRelativeMouseMode(SDL_FALSE);
        s_held = false;
        return 1;
    }
    // The system's own acceleration, so the sensitivity settings feel as they
    // did with the pointer free.
    SDL_SetHint(SDL_HINT_MOUSE_RELATIVE_SYSTEM_SCALE, "1");
    if (SDL_SetRelativeMouseMode(SDL_TRUE) != 0) {
        s_refused = true;
        return 0;
    }
    s_window = window;
    int x = 0, y = 0;
    SDL_GetMouseState(&x, &y);
    s_x = (double)x;
    s_y = (double)y;
    keep_inside();
    s_held = true;
    return 0;
}

extern "C" int nocturne_mouse_capture_held(void) {
    return s_held ? 1 : 0;
}

extern "C" void nocturne_mouse_capture_move(int dx, int dy, int *x, int *y) {
    s_x += (double)dx;
    s_y += (double)dy;
    keep_inside();
    nocturne_mouse_capture_point(x, y);
}

extern "C" void nocturne_mouse_capture_point(int *x, int *y) {
    nocturne_gl_window_to_logical((int)s_x, (int)s_y, x, y);
}

extern "C" void nocturne_mouse_capture_place(int x, int y) {
    int at_x = 0, at_y = 0;
    nocturne_mouse_capture_point(&at_x, &at_y);
    int from_x = 0, from_y = 0, to_x = 0, to_y = 0;
    nocturne_gl_logical_to_window(at_x, at_y, &from_x, &from_y);
    nocturne_gl_logical_to_window(x, y, &to_x, &to_y);
    s_x += (double)(to_x - from_x);
    s_y += (double)(to_y - from_y);
    keep_inside();
    // What was left over can carry the point over a pixel's edge; then the
    // middle of the asked-for pixel, which is always on it.
    int now_x = 0, now_y = 0;
    nocturne_mouse_capture_point(&now_x, &now_y);
    if (now_x != x || now_y != y) {
        s_x = (double)to_x;
        s_y = (double)to_y;
    }
}

#else

extern "C" int nocturne_mouse_capture_get(void) {
    return 0;
}

extern "C" int nocturne_mouse_capture_cycle(int) {
    return 0;
}

extern "C" void nocturne_mouse_capture_cursor_put(void) {}

extern "C" int nocturne_mouse_capture_update(SDL_Window *, int) {
    return 0;
}

extern "C" int nocturne_mouse_capture_held(void) {
    return 0;
}

extern "C" void nocturne_mouse_capture_move(int, int, int *x, int *y) {
    *x = 0;
    *y = 0;
}

extern "C" void nocturne_mouse_capture_point(int *x, int *y) {
    *x = 0;
    *y = 0;
}

extern "C" void nocturne_mouse_capture_place(int, int) {}

#endif
