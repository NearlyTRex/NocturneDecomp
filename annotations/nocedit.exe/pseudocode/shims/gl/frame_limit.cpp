// =============================================================================
// FRAME LIMIT — implementation
// =============================================================================
//
// See frame_limit.h, and NOCTURNE_AUTHENTIC_MENU in
// config/shim_config_authentic.h.

#include "gl/frame_limit.h"

#include "gl/display_settings.h"

#include <SDL.h>

namespace {

const Uint64 kMillisecondsPerSecond = 1000;

// How long before the frame is due the wait stops sleeping and watches the
// clock: a sleep can overrun by a millisecond or so.
const Uint64 kWatchedMilliseconds = 2;

// When the last frame was let through, by the performance counter; 0 before
// the first.
Uint64 s_last = 0;

} // namespace

extern "C" void nocturne_frame_limit_wait(void) {
    const int limit = nocturne_frame_limit_get();
    Uint64 now = SDL_GetPerformanceCounter();
    if (limit <= 0 || s_last == 0) {
        s_last = now;
        return;
    }
    const Uint64 frequency = SDL_GetPerformanceFrequency();
    const Uint64 period = frequency / (Uint64)limit;
    const Uint64 due = s_last + period;
    if (now >= due) {
        // A little late keeps the steady count; a frame or more starts again.
        s_last = now - due < period ? due : now;
        return;
    }
    while (now < due) {
        const Uint64 left = (due - now) * kMillisecondsPerSecond / frequency;
        if (left > kWatchedMilliseconds)
            SDL_Delay((Uint32)(left - kWatchedMilliseconds));
        now = SDL_GetPerformanceCounter();
    }
    s_last = due;
}
