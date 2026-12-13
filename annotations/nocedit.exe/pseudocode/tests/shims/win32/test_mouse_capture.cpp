// =============================================================================
// MOUSE CAPTURE — the pointer held by the focused window, and the game's point
// =============================================================================
//
// The capture keeps its setting, whether it holds the pointer and the held
// point from one call to the next, so the cases run in order, each from where
// the one before left it. SDL, the INI and the mapping to the game's
// coordinates are mouse_capture_support.cpp's.

// The test's own main(), which SDL would otherwise rename on Windows.
#define SDL_MAIN_HANDLED

#include "mouse_capture_support.h"
#include "nocturne_test.h"
#include "win32/mouse_capture.h"

#include <SDL.h>
#include <string>

namespace {

using mouse_capture_support::stand;

SDL_Window *window() {
    return reinterpret_cast<SDL_Window *>(&stand);
}

struct Point {
    int x;
    int y;
};

Point point() {
    Point at{-1, -1};
    nocturne_mouse_capture_point(&at.x, &at.y);
    return at;
}

Point move(int dx, int dy) {
    Point at{-1, -1};
    nocturne_mouse_capture_move(dx, dy, &at.x, &at.y);
    return at;
}

bool at(Point p, int x, int y) {
    return p.x == x && p.y == y;
}

} // namespace

// Read once from the INI, a value no line offers taken as In game, and stepped
// either way through Off, In game and Always, wrapping, and saved.
NOCTURNE_TEST(the_setting_steps_and_is_saved) {
    stand.ini["Control/mouseCapture"] = 7;
    CHECK_EQ(nocturne_mouse_capture_get(), NOCTURNE_MOUSE_CAPTURE_IN_GAME);
    CHECK_EQ(nocturne_mouse_capture_cycle(1), NOCTURNE_MOUSE_CAPTURE_ALWAYS);
    CHECK_EQ(stand.ini["Control/mouseCapture"], NOCTURNE_MOUSE_CAPTURE_ALWAYS);
    CHECK_EQ(nocturne_mouse_capture_cycle(1), NOCTURNE_MOUSE_CAPTURE_OFF);
    CHECK_EQ(nocturne_mouse_capture_cycle(-1), NOCTURNE_MOUSE_CAPTURE_ALWAYS);
    CHECK_EQ(nocturne_mouse_capture_cycle(-1), NOCTURNE_MOUSE_CAPTURE_IN_GAME);
    CHECK_EQ(nocturne_mouse_capture_get(), NOCTURNE_MOUSE_CAPTURE_IN_GAME);
}

// No window, no focus, a hidden or minimised window, the setting off, or In
// game with no mouse-look: the pointer is not held, and SDL is never asked.
NOCTURNE_TEST(the_pointer_is_held_only_when_everything_says_so) {
    stand.flags = SDL_WINDOW_SHOWN;
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(nocturne_mouse_capture_update(nullptr, 1), 0);
    CHECK_EQ(nocturne_mouse_capture_update(window(), 0), 0);
    stand.flags = SDL_WINDOW_HIDDEN;
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    stand.flags = SDL_WINDOW_MINIMIZED;
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    stand.flags = SDL_WINDOW_SHOWN;
    nocturne_mouse_capture_cycle(-1);
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    nocturne_mouse_capture_cycle(1);
    CHECK_EQ(nocturne_mouse_capture_held(), 0);
    CHECK_EQ(stand.relative_calls, 0);
}

// In game, the pointer is held once the cursor has been put twice within half
// a second, and let go half a second after the last put. A lone put, or two
// further apart, is a menu's.
NOCTURNE_TEST(in_game_holds_while_mouse_look_puts_the_cursor) {
    stand.ticks = 1000;
    nocturne_mouse_capture_cursor_put();
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(nocturne_mouse_capture_held(), 0);
    stand.ticks = 1600;
    nocturne_mouse_capture_cursor_put();
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(nocturne_mouse_capture_held(), 0);

    stand.ticks = 1900;
    nocturne_mouse_capture_cursor_put();
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(nocturne_mouse_capture_held(), 1);
    stand.ticks = 2400;
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(nocturne_mouse_capture_held(), 1);
    stand.ticks = 2401;
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 1);
    CHECK_EQ(nocturne_mouse_capture_held(), 0);
    CHECK_EQ(stand.relative, 0);
}

// Always, the pointer is held with nothing putting the cursor. Held, SDL's
// relative mode is on with the system's acceleration, and the held point
// starts where the system's pointer was, kept inside the window.
NOCTURNE_TEST(always_holds_from_where_the_systems_pointer_was) {
    nocturne_mouse_capture_cycle(1);
    stand.ticks = 60000;
    stand.scale = 2;
    stand.mouse_x = 700;
    stand.mouse_y = -5;
    const int calls = stand.relative_calls;
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(nocturne_mouse_capture_held(), 1);
    CHECK_EQ(stand.relative, 1);
    CHECK_EQ(stand.hints[SDL_HINT_MOUSE_RELATIVE_SYSTEM_SCALE], std::string("1"));
    CHECK(at(point(), 319, 0));
    // Already held, nothing is asked again.
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(stand.relative_calls, calls + 1);
}

// Movement smaller than a game pixel adds up, and the point stays inside the
// window, however small.
NOCTURNE_TEST(movement_adds_up_inside_the_window) {
    stand.scale = 4;
    CHECK(at(move(-539, 100), 25, 25));
    CHECK(at(move(1, 0), 25, 25));
    CHECK(at(move(2, 0), 25, 25));
    CHECK(at(move(1, 0), 26, 25));
    CHECK(at(move(-1000, 1000), 0, 119));
    stand.width = 0;
    stand.height = 0;
    CHECK(at(move(5, 5), 0, 0));
    stand.width = 640;
    stand.height = 480;
}

// Placing keeps what was left over within the pixel, so the next movement
// still counts it; where that would land off the asked-for pixel, the point is
// the pixel's middle.
NOCTURNE_TEST(placing_keeps_what_was_left_over) {
    CHECK(at(move(101, 100), 25, 25));
    nocturne_mouse_capture_place(25, 25);
    CHECK(at(point(), 25, 25));
    nocturne_mouse_capture_place(30, 25);
    CHECK(at(point(), 30, 25));
    CHECK(at(move(2, 0), 30, 25));
    CHECK(at(move(1, 0), 31, 25));

    // Past the picture's right edge, the leftover is more than a pixel.
    stand.scale = 1;
    stand.logical_width = 100;
    CHECK(at(point(), 99, 100));
    nocturne_mouse_capture_place(50, 100);
    CHECK(at(point(), 50, 100));

    // And past its bottom.
    stand.logical_height = 60;
    CHECK(at(point(), 50, 59));
    nocturne_mouse_capture_place(50, 10);
    CHECK(at(point(), 50, 10));
    stand.logical_width = 640;
    stand.logical_height = 480;
}

// Losing the focus lets the pointer go, once.
NOCTURNE_TEST(losing_the_focus_lets_go) {
    CHECK_EQ(nocturne_mouse_capture_update(window(), 0), 1);
    CHECK_EQ(nocturne_mouse_capture_held(), 0);
    CHECK_EQ(stand.relative, 0);
    CHECK_EQ(nocturne_mouse_capture_update(window(), 0), 0);
}

// An SDL that cannot hold the pointer is asked once.
NOCTURNE_TEST(a_refused_hold_is_not_asked_again) {
    stand.refuse = 1;
    const int calls = stand.relative_calls;
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(nocturne_mouse_capture_held(), 0);
    CHECK_EQ(stand.relative_calls, calls + 1);
    CHECK_EQ(nocturne_mouse_capture_update(window(), 1), 0);
    CHECK_EQ(stand.relative_calls, calls + 1);
}

NOCTURNE_TEST_MAIN()
