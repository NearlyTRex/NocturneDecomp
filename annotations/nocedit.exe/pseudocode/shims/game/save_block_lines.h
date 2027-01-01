#pragma once

// =============================================================================
// SAVE BLOCK LINES — each feature's side of its save block
// =============================================================================
//
// For save_blocks.cpp and the features it asks. C++ only, so apart from the
// headers the engine's own code reaches.

#include <string>
#include <vector>

struct CDemonSet;

// A block's lines, without their ends.
typedef std::vector<std::string> NocturneBlockLines;

// The level's reveal; empty with no level, or no map.
NocturneBlockLines nocturne_automap_save_lines();

// Applies a block to the level now up, which is the save's own:
// CDemonMission::startMission has loaded its set, and nothing after rebuilds
// it. The level is cleared to unexplored first, and left so by no lines, or by
// another level's.
void nocturne_automap_load_lines(const NocturneBlockLines &lines);

// The walks scripts have the set's characters on, a line each, and the walks
// taken up again. A line that can't be read, or that names an actor the mission
// doesn't have, is passed over.
NocturneBlockLines nocturne_walks_save_lines(const CDemonSet *set);
void nocturne_walks_load_lines(const NocturneBlockLines &lines);

// Each camera's ambient light and group, a line each, and those put back on the
// set's cameras in order. A line that can't be read, or past the last camera,
// is passed over; no lines leave the cameras as they are.
NocturneBlockLines nocturne_cameras_save_lines(const CDemonSet *set);
void nocturne_cameras_load_lines(const NocturneBlockLines &lines, CDemonSet *set);
