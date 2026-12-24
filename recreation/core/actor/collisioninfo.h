#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"

#include <cstdint>

namespace nocturne::core {

// What a ray is cast for; an actor's collision test may let some through.
enum class ERayType : std::uint8_t {
    // A body moving or standing, which meets a character as its cylinder.
    kBody = 0,
    kShot = 1,
    // A line of sight, which passes through characters.
    kSight = 2,
    kLaser = 3,
};

// What an actor's collision test is handed: the ray's type, and what the test fills in. A
// cylinder runs from its bottom to its top, each up from the actor's place.
struct SCollisionInfo {
    ERayType ray_type = ERayType::kBody;
    // Which laser a laser ray is.
    int laser_type = 0;
    float cylinder_bottom_y = 0.0F;
    float cylinder_top_y = 0.0F;
    float cylinder_radius = 0.0F;
    // The model a mesh is met as, if any.
    CDeformableModelInstance *deformable_model = nullptr;
    CKeyFramedModelInstance *keyframed_model = nullptr;
};

// A point tested against an actor's cylinder, in the actor's own space.
struct SCollisionReturnInfo {
    common::CVector3f position;
};

} // namespace nocturne::core
