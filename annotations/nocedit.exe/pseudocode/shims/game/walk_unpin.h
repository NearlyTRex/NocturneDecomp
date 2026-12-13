#pragma once

// =============================================================================
// SCRIPTED WALKS GET OFF A DOORFRAME
// =============================================================================
//
// The path planner steers a walking character by a coarse grid that does not
// know how wide the character is. Past a doorway's edge or a wall's corner it
// can send the character straight into it, and since the planner's answer is
// kept by the exact spot it was asked from, a character that stops there is
// told the same thing every frame. Cutscene walks have no recovery unless the
// script set a timeout, so the script waits on that walk forever.
//
// This watches each scripted walk. A walker that has neither moved nor turned
// for a while is pinned: its path heading is bent to one side for a moment, so
// it slides along whatever it is pressed against, and the next time to the
// other side. One still pinned after several tries is put on its target, as a
// walk whose script timeout ran out is, and its walk ends there. Plain
// arithmetic, no libm, so every platform in a netplay session agrees.
//
// Gated by NOCTURNE_AUTHENTIC_WALK_UNPIN at the call sites.

#ifdef __cplusplus
extern "C" {
#endif

struct CCharacter;

// Each frame of a scripted walk, from CCharacter::processWalking before it
// steps. Returns nonzero when it put the walker on its target, which is that
// frame's walk.
int nocturne_walk_unpin_update(struct CCharacter *walker, float delta_time);

// What to add to this frame's path heading, in radians: zero unless the walker
// is sidestepping.
float nocturne_walk_unpin_bias(const struct CCharacter *walker);

#ifdef __cplusplus
}
#endif
