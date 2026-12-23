#pragma once

#include "common/fwd.h"
#include "core/fwd.h"

#include <optional>

namespace nocturne::core {

// Where an actor shows what its shots and flames throw off. All of it is decoration: nothing here
// reaches the simulation.
class IFireEffects {
public:
    virtual ~IFireEffects() = default;

    // A puff of still smoke, as thick as the game's is.
    virtual void createDefaultSmoke(const common::CVector3f &position) = 0;
    // A puff rising by the drag factor and moved by the wind, each in units a second, its opacity
    // 16.16 with 0xffff whole.
    virtual void createSmokeParticle(const common::CVector3f &position, float drag_factor,
                                     const common::CVector3f &wind_influence, int alpha_value) = 0;
    // A spark thrown at the velocity, or without one up and outward at random. The type is the
    // texture it is drawn with.
    virtual void createSpark(const common::CVector3f &position,
                             const std::optional<common::CVector3f> &velocity,
                             const SSparkBurn &burn, int spark_type) = 0;
    // The flash of a shot fired along the matrix's z.
    virtual void createMuzzleFlash(const common::CVector3f &position,
                                   const common::CMatrix3x3f &rotation_matrix) = 0;
    // A spent shell of the model, thrown out at the velocity.
    virtual void createShell(const common::CVector3f &position,
                             const common::CVector3f &euler_angles,
                             const common::CVector3f &velocity, CKeyFramedModel &model) = 0;
    // A bullet's hole, chips, sparks and ricochet where it hit ground of the type, facing along
    // the normal; the hole moves with the actor hit, null for the set's geometry.
    virtual void createBulletImpact(const common::CVector3f &impact_pos,
                                    const common::CVector3f &surface_normal, int ground_type,
                                    CDemonActor *hit_actor) = 0;
    // As the actor goes: the holes in it go with it.
    virtual void forgetActor(const CDemonActor &actor) = 0;
};

} // namespace nocturne::core
