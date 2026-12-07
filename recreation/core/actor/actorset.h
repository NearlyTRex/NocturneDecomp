#pragma once

#include "core/fwd.h"

#include <span>

namespace nocturne::core {

// The set an actor is in: the other actors in it, and the shadows actors cast in its voxels.
class IActorSet {
public:
    virtual ~IActorSet() = default;

    [[nodiscard]] virtual std::span<CDemonActor *const> getActors() const = 0;
    // Marks the voxels the actor's box fills, as it is placed and turned.
    virtual void castVoxelShadow(CDemonActor &actor) = 0;
    // Clears the shadow the actor's box cast, as it is placed and turned.
    virtual void transferVoxelShadow(CDemonActor &actor) = 0;
};

} // namespace nocturne::core
