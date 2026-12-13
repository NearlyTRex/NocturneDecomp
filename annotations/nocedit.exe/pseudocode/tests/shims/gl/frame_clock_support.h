#pragma once

// =============================================================================
// FRAME CLOCK SUPPORT — the clock and setting the frame limit asks for
// =============================================================================
//
// This directory's build of frame_limit.cpp calls these in place of SDL's
// (CMakeLists.txt beside this), so a test sets the time and the limit and
// reads back how long the wait slept. Each read of the counter moves it on a
// little, as a real one does, so a wait watching it comes to an end.

#include <vector>

namespace frame_clock {

// A microsecond a tick.
constexpr unsigned long long kFrequency = 1000000;

struct Stand {
    int limit = 0;                     // nocturne_frame_limit_get
    unsigned long long counter = 0;    // SDL_GetPerformanceCounter
    unsigned long long read_cost = 50; // what each read moves it on by
    int reads = 0;
    std::vector<unsigned> delays; // asked of SDL_Delay, in milliseconds
};

extern Stand stand;

} // namespace frame_clock
