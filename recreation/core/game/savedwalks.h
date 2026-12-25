#pragma once

#include "core/fwd.h"

#include <optional>
#include <span>

namespace nocturne::core {

// The walks scripts have the mission's characters on, as a save's block: the original's saves
// keep each character's motion but not where it was sent. None with no one on a walk.
[[nodiscard]] std::optional<SSaveBlock> saveWalks(const CDemonMission &mission);
// Those of the blocks taken up again. A walk whose walker, target or door isn't in the mission,
// or whose line can't be read, is passed over.
void loadWalks(std::span<const SSaveBlock> blocks, const CDemonMission &mission);

} // namespace nocturne::core
