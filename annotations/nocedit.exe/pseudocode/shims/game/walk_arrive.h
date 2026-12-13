#pragma once

// =============================================================================
// SCRIPTED WALKS ARRIVE AT ANY FRAME RATE
// =============================================================================
//
// CCharacter::walkToPoint steps a character straight onto its target only once
// the target is within four steps; further out it walks forward and turns, no
// faster than turn_speed. A step is one frame's walk, so the faster the frame
// rate the smaller that window, while the circle the character turns in stays
// the same size. One that comes in beside its target circles it, and at a high
// frame rate the window is too small for any lap to reach.
//
// This widens the window to the turning radius, the step over the turn, which
// every lap of such a circle comes within. Scripted walks only, as walk_turn.h.
//
// Gated by NOCTURNE_AUTHENTIC_WALK_ARRIVE at the call site.

#ifdef __cplusplus
extern "C" {
#endif

// The distance within which walkToPoint steps straight onto the target.
// `step` and `turn_speed` are this frame's walk and turn. As shipped, four
// steps; when `scripted` is nonzero and the character turns at all, at least
// its turning radius.
float nocturne_walk_arrive_window(int scripted, float step, float turn_speed);

#ifdef __cplusplus
}
#endif
