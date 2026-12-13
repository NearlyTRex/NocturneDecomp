#pragma once

// =============================================================================
// FRAME LIMIT — the most frames shown a second, as [Graphics] frameLimit says
// =============================================================================
//
// An addition, not a reconstruction. The shipped game draws as fast as it can,
// which on a fast machine with vsync off is hundreds of frames a second, for a
// hot, loud machine and nothing gained. With a limit, each frame is held until
// a frame's time has passed since the last was let through. Reached from the
// presenter, before each swap, so every screen is held: play, menus, movies.

#ifdef __cplusplus
extern "C" {
#endif

// Holds the frame about to be shown until a frame's time at the limit has
// passed since the last; returns at once with no limit. Frames late by more
// than a frame start the count again rather than hurrying to catch up.
void nocturne_frame_limit_wait(void);

#ifdef __cplusplus
}
#endif
