#pragma once

#include "common/math/vector3f.h"

namespace nocturne::core {

// Where a ray met an actor: how far along the ray, 0 to 1, the way what it met faces, and for one
// met by its skinned model's triangles the part and bone met.
struct SActorRayHit {
    // Met as a shape, not by its model's triangles.
    static constexpr int kNone = -1;

    float along = 0.0F;
    common::CVector3f normal{};
    int part_index = kNone;
    int bone_index = kNone;
};

} // namespace nocturne::core
