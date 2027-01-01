#pragma once

// =============================================================================
// SAVE BLOCKS — what the additions keep in a save
// =============================================================================
//
// Each feature's state goes after the save's last section, in the framed
// blocks the recreation writes, so either game reads the other's:
//
//     //-- BEGIN <Label> <line count>
//     <the lines>
//     //-- END <Label>
//
// A label not known here is skipped by its count. The shipped games stop at
// their last section and never reach a block, so no save version changes. The
// format is in research/30-save_games/extensions.md.
//
// The blocks are `Automap` (NOCTURNE_AUTHENTIC_AUTOMAP), `Walks`
// (NOCTURNE_AUTHENTIC_LOAD_WALK) and `Cameras` (NOCTURNE_AUTHENTIC_SET_STATE),
// each neither written nor read with its flag at 1.

// The engine's stream type, not libc's.
struct _FILE;
struct CDemonSet;

#ifdef __cplusplus
extern "C" {
#endif

void nocturne_save_blocks_save(struct _FILE *file, struct CDemonSet *set);

// Called last in CGame::loadGame, with the save's set up and its script
// restored. A feature with no block, or a damaged one, starts empty. An NPC
// still in a walk with nowhere to go is then told to stand.
void nocturne_save_blocks_load(struct _FILE *file, struct CDemonSet *set);

#ifdef __cplusplus
}
#endif
