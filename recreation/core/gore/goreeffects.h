#pragma once

#include "common/fwd.h"
#include "core/fwd.h"

#include <optional>

namespace nocturne::core {

// Where an actor bleeds. All of it is decoration: nothing here reaches the simulation. The type
// of blood that is none leaves nothing.
class IGoreEffects {
public:
    virtual ~IGoreEffects() = default;

    // So many drops thrown about the direction at its speed, or without one up and outward at
    // random.
    virtual void spawnBloodBurst(const common::CVector3f &position,
                                 const std::optional<common::CVector3f> &direction, int count,
                                 EBloodType blood_type) = 0;
    // A drop, which leaves a splat where it lands.
    virtual void spawnBloodParticles(const common::CVector3f &position,
                                     const std::optional<common::CVector3f> &velocity,
                                     EBloodType blood_type) = 0;
    virtual void createGroundBloodSplat(const common::CVector3f &position,
                                        EBloodType blood_type) = 0;
    // On a surface facing along the normal.
    virtual void createWallBloodSplat(const common::CVector3f &position,
                                      const common::CVector3f &normal, EBloodType blood_type) = 0;
    // A pool spreading on the ground under the position.
    virtual void createBloodPool(const common::CVector3f &position, EBloodType blood_type) = 0;
    // So many flies gathering about the actor, so many a minute.
    virtual void spawnFliesOnActor(CDemonActor &actor, int gather_count,
                                   float flies_per_minute) = 0;
};

} // namespace nocturne::core
