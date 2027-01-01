#pragma once

#include "core/fwd.h"

#include <span>

namespace nocturne::core {

// Each camera's ambient light and group from the block an original game's save keeps them in when
// its set state has no room for them, put back on the set's cameras in order. A line that can't be
// read, or past the last camera, is passed over.
void loadCameras(std::span<const SSaveBlock> blocks, CDemonSet &set);

} // namespace nocturne::core
