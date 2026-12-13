// =============================================================================
// MOUSE CAPTURE SUPPORT — see mouse_capture_support.h
// =============================================================================

#include "mouse_capture_support.h"

#include "core/ini_setting.h"
#include "gl/gl_present.h"

#include <SDL.h>
#include <algorithm>

namespace mouse_capture_support {

Stand stand;

} // namespace mouse_capture_support

using mouse_capture_support::stand;

namespace {

std::string ini_name(const char *section, const char *key) {
    return std::string(section) + "/" + key;
}

} // namespace

extern "C" {

Uint32 mouse_capture_support_SDL_GetWindowFlags(SDL_Window *) {
    return stand.flags;
}

void mouse_capture_support_SDL_GetWindowSize(SDL_Window *, int *w, int *h) {
    *w = stand.width;
    *h = stand.height;
}

Uint32 mouse_capture_support_SDL_GetTicks(void) {
    return stand.ticks;
}

Uint32 mouse_capture_support_SDL_GetMouseState(int *x, int *y) {
    *x = stand.mouse_x;
    *y = stand.mouse_y;
    return 0;
}

int mouse_capture_support_SDL_SetRelativeMouseMode(SDL_bool enabled) {
    ++stand.relative_calls;
    if (enabled == SDL_TRUE && stand.refuse != 0)
        return -1;
    stand.relative = enabled == SDL_TRUE ? 1 : 0;
    return 0;
}

SDL_bool mouse_capture_support_SDL_SetHint(const char *name, const char *value) {
    stand.hints[name] = value;
    return SDL_TRUE;
}

void nocturne_gl_window_to_logical(int window_x, int window_y, int *out_x, int *out_y) {
    *out_x = std::min(window_x / stand.scale, stand.logical_width - 1);
    *out_y = std::min(window_y / stand.scale, stand.logical_height - 1);
}

void nocturne_gl_logical_to_window(int logical_x, int logical_y, int *out_x, int *out_y) {
    *out_x = logical_x * stand.scale + stand.scale / 2;
    *out_y = logical_y * stand.scale + stand.scale / 2;
}

int nocturne_ini_get_int(const char *section, const char *key, int fallback) {
    const auto at = stand.ini.find(ini_name(section, key));
    return at == stand.ini.end() ? fallback : at->second;
}

void nocturne_ini_set_int(const char *section, const char *key, int value) {
    stand.ini[ini_name(section, key)] = value;
}

int nocturne_ini_cycle(int value, int step, int count) {
    return ((value + step) % count + count) % count;
}

} // extern "C"
