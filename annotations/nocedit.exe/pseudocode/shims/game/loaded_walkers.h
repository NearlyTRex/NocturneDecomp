#pragma once

// =============================================================================
// LOADED WALKERS — scripted walks across a save
// =============================================================================
//
// A save keeps each character's motion and frame but not where a script sent
// it. The fix side of NOCTURNE_AUTHENTIC_LOAD_WALK, called from
// CGame::loadGame once the mission and script are restored.

struct CDemonSet;

#ifdef __cplusplus
extern "C" {
#endif

// Tells each NPC in `set` that has no walk under way but whose motion is in
// its WALK or RUN state to stand, so it does not play the walk on for ever.
void nocturne_stand_loaded_walkers(struct CDemonSet *set);

#ifdef __cplusplus
}
#endif
