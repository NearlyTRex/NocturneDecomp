// =============================================================================
// SDL SUPPORT — see sdl_support.h
// =============================================================================
//
// The presenter and the game's own state stood in for: the SDL shims under test
// reach them, and neither is what these tests are asking about.

#include "sdl_support.h"

#include "core/window_icon.h"
#include "debug/debug_window.h"
#include "debug/focus_trace.h"
#include "game/gamepad.h"
#include "game/movie_audio.h"
#include "game/reverb_setting.h"
#include "gl/gl_present.h"
#include "win32/mouse_capture.h"

#include <SDL.h>

namespace sdl_support {

Stand stand;

} // namespace sdl_support

using sdl_support::stand;

extern "C" {

int nocturne_gl_is_active(void) {
    return stand.gl_active;
}

void nocturne_gl_present_framebuffer(const void *pixels, int width, int height, int, int bpp) {
    ++stand.presents;
    stand.present_first_byte = *(const unsigned char *)pixels;
    stand.present_width = width;
    stand.present_height = height;
    stand.present_bpp = bpp;
    stand.present_own_shape = 0;
}

void nocturne_gl_present_picture(const void *pixels, int width, int height, int pitch, int bpp) {
    nocturne_gl_present_framebuffer(pixels, width, height, pitch, bpp);
    stand.present_own_shape = 1;
}

float nocturne_movie_audio_gain(void) {
    return stand.movie_gain;
}

int nocturne_reverb_enabled(void) {
    return 1;
}

// DirectDraw's, which shim_init links and no case here sets a mode through.
int nocturne_gl_init(struct SDL_Window *) {
    return stand.gl_active;
}
void nocturne_gl_set_logical_size(int, int) {}
void nocturne_window_mode_apply(struct SDL_Window *) {}
int nocturne_window_preferred_size(int *, int *) {
    return 0;
}
int g_nocturne_fixed_display = 0;

void nocturne_gl_window_to_logical(int window_x, int window_y, int *out_x, int *out_y) {
    *out_x = window_x / stand.logical_scale;
    *out_y = window_y / stand.logical_scale;
}

void nocturne_gl_logical_to_window(int logical_x, int logical_y, int *out_x, int *out_y) {
    *out_x = logical_x * stand.logical_scale;
    *out_y = logical_y * stand.logical_scale;
}

// DirectDraw's presenter asks; these cases do not present through it.
int nocturne_vsync_get(void) {
    return 1;
}

// The GDI shim reads the text's codepage from it.
int nocturne_os_font_double_byte(void) {
    return stand.double_byte;
}

void nocturne_apply_window_icon(struct SDL_Window *) {
    ++stand.icons;
}
void nocturne_gamepad_pump(void) {
    ++stand.gamepad_pumps;
}

int g_nocturne_focus_trace_active = 0;
void nocturne_focus_trace_arm(void) {
    ++stand.focus_arms;
}

unsigned int nocturne_debug_window_id(void) {
    return stand.debug_window_id;
}
void nocturne_debug_window_close(void) {
    ++stand.debug_closes;
    stand.debug_window_id = 0;
}

int nocturne_mouse_capture_update(SDL_Window *, int focused) {
    ++stand.capture_updates;
    stand.capture_focused = focused;
    const int let_go = stand.capture_let_go;
    stand.capture_let_go = 0;
    return let_go;
}

void nocturne_mouse_capture_cursor_put(void) {
    ++stand.capture_puts;
}

int nocturne_mouse_capture_held(void) {
    return stand.capture_held;
}

void nocturne_mouse_capture_move(int dx, int dy, int *x, int *y) {
    stand.capture_moves.emplace_back(dx, dy);
    stand.capture_x += dx;
    stand.capture_y += dy;
    *x = stand.capture_x;
    *y = stand.capture_y;
}

void nocturne_mouse_capture_point(int *x, int *y) {
    *x = stand.capture_x;
    *y = stand.capture_y;
}

void nocturne_mouse_capture_place(int x, int y) {
    stand.capture_places.emplace_back(x, y);
    stand.capture_x = x;
    stand.capture_y = y;
}

} // extern "C"
