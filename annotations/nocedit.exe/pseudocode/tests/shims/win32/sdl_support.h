#pragma once

// =============================================================================
// SDL SUPPORT — the game-side and presenter calls the SDL shims make
// =============================================================================
//
// What they answer, and what they were handed. A test sets the answers it
// needs and reads back the rest; reset() puts both back.

#include <utility>
#include <vector>

namespace sdl_support {

struct Stand {
    int gl_active = 0;       // nocturne_gl_is_active
    float movie_gain = 1.0f; // nocturne_movie_audio_gain

    // nocturne_gl_present_framebuffer, and nocturne_gl_present_picture, which
    // sets present_own_shape
    int presents = 0;
    int present_own_shape = 0;
    int present_width = 0;
    int present_height = 0;
    int present_bpp = 0;
    int present_first_byte = -1; // of the pixels

    // The window side: what nocturne_gl_window_to_logical divides by and
    // nocturne_gl_logical_to_window multiplies by, and how
    // often the icon was set, the focus trace armed and the gamepad sampled.
    int logical_scale = 1;
    int icons = 0;
    int focus_arms = 0;
    int gamepad_pumps = 0;

    // The debug window: the SDL window ID nocturne_debug_window_id answers,
    // 0 for none, and how often its close button was pressed, which clears it.
    unsigned int debug_window_id = 0;
    int debug_closes = 0;

    // nocturne_os_font_double_byte: the message file's double-byte switch.
    int double_byte = 0;

    // The mouse capture (win32/mouse_capture.h): whether it holds the pointer,
    // the game's point it keeps, and what the next update answers, once.
    // Movement moves the point by its own amount and placing puts it there;
    // both are written down, as is the focus each update was given.
    int capture_held = 0;
    int capture_x = 0;
    int capture_y = 0;
    int capture_let_go = 0;
    int capture_updates = 0;
    int capture_focused = -1;
    int capture_puts = 0; // nocturne_mouse_capture_cursor_put
    std::vector<std::pair<int, int>> capture_moves;
    std::vector<std::pair<int, int>> capture_places;

    void reset() {
        *this = Stand();
    }
};

extern Stand stand;

} // namespace sdl_support
