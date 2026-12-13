// =============================================================================
// FRAME CLOCK SUPPORT — see frame_clock_support.h
// =============================================================================

#include "frame_clock_support.h"

#include <SDL.h>
#include <cstdio>
#include <cstdlib>

namespace frame_clock {

Stand stand;

namespace {

// More reads than any wait makes: a wait that never ends stops the run rather
// than spinning on.
constexpr int kMostReads = 100000;

} // namespace

} // namespace frame_clock

using frame_clock::stand;

extern "C" {

int nocturne_frame_limit_get(void) {
    return stand.limit;
}

Uint64 frame_clock_support_SDL_GetPerformanceCounter(void) {
    if (++stand.reads > frame_clock::kMostReads) {
        std::fprintf(stderr, "frame_clock: the wait never ended\n");
        std::abort();
    }
    stand.counter += stand.read_cost;
    return stand.counter;
}

Uint64 frame_clock_support_SDL_GetPerformanceFrequency(void) {
    return frame_clock::kFrequency;
}

void frame_clock_support_SDL_Delay(Uint32 ms) {
    stand.delays.push_back(ms);
    stand.counter += (unsigned long long)ms * frame_clock::kFrequency / 1000;
}

} // extern "C"
