#pragma once

// =============================================================================
// MOUSE CAPTURE SUPPORT — the SDL calls, setting and mapping the capture uses
// =============================================================================
//
// This directory's build of mouse_capture.cpp calls these in place of SDL's
// (CMakeLists.txt beside this). A test sets the window, the pointer, whether
// relative mode is refused and the INI's value, and reads back what was asked.
// The game's coordinates are the window's divided by `scale`, held inside the
// game's `logical_width` x `logical_height` as a letterboxed picture's are, and
// a game pixel's window point is its middle.

#include <map>
#include <string>

namespace mouse_capture_support {

struct Stand {
    unsigned flags = 0; // SDL_GetWindowFlags
    int width = 640;    // SDL_GetWindowSize
    int height = 480;
    unsigned ticks = 0; // SDL_GetTicks
    int mouse_x = 0;    // SDL_GetMouseState
    int mouse_y = 0;
    int refuse = 0;         // SDL_SetRelativeMouseMode fails asked to turn on
    int relative = 0;       // what it was last set to
    int relative_calls = 0; // how often it was asked
    std::map<std::string, std::string> hints;

    int scale = 1;
    int logical_width = 640;
    int logical_height = 480;
    std::map<std::string, int> ini; // "section/key"
};

extern Stand stand;

} // namespace mouse_capture_support
