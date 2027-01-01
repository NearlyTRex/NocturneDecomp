#pragma once

// =============================================================================
// SET STATE — a save's camera state in every version
// =============================================================================
//
// nocedit, retail and Blair Witch 2 write a set's state as version 1: which
// cameras are enabled. Blair Witch 1 and 3 write version 3, with each camera's
// ambient light and group after them, and so do older saves of the
// recreation's; the shipped reader quits on it. The fix side of
// NOCTURNE_AUTHENTIC_SET_STATE, called from CDemonSet::loadStateInfo.
//
// The version written stays 1, which retail Nocturne reads. The light and
// groups go in a `Cameras` block instead, as the recreation's do
// (save_blocks.h).

struct _FILE;
struct CDemonSet;

#ifdef __cplusplus
extern "C" {
#endif

int nocturne_set_state_reads(int version);

// What follows the enabled cameras in `version`, for the `count` cameras saved.
// Those past the set's own are read and dropped.
void nocturne_set_state_cameras(struct CDemonSet *set, struct _FILE *file, int version, int count);

#ifdef __cplusplus
}
#endif
