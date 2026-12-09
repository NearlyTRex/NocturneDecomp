#pragma once

#include "core/fwd.h"

#include <span>

namespace nocturne::core {

// The set an actor is in: the other actors in it, its geometry, the shadows actors cast in its
// voxels, and the characters a blow may reach.
class IActorSet {
public:
    virtual ~IActorSet() = default;

    [[nodiscard]] virtual std::span<CDemonActor *const> getActors() const = 0;
    [[nodiscard]] virtual const IRayGeometry &getGeometry() const = 0;
    // Each character takes the blow if it lies on the line from start to end.
    virtual void notifyDamageListeners(const common::CVector3f &start, const common::CVector3f &end,
                                       const SDamageInfo &damage_info) = 0;
    // Marks the voxels the actor's box fills, as it is placed and turned.
    virtual void castVoxelShadow(CDemonActor &actor) = 0;
    // Clears the shadow the actor's box cast, as it is placed and turned.
    virtual void transferVoxelShadow(CDemonActor &actor) = 0;
};

} // namespace nocturne::core
