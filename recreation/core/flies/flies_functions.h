#pragma once

#include "core/fwd.h"

namespace nocturne::core {

// The flies in the set that follow the actor; null for none.
[[nodiscard]] CFlies *findFliesByFollowActor(const IActorSet &set, const CDemonActor &actor);

} // namespace nocturne::core
