#pragma once

#include "common/math/vector3f.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/flame/flame.h"

#include <memory>

namespace nocturne::core {

// A model stuck in a body part, placed and turned in the part's own space.
struct SBodyPartModel {
    common::CVector3f position_offset;
    common::CVector3f euler_angles;
    CKeyFramedModelInstance model;
};

// A flame on a body part, at a point in the part's own space.
struct SBodyPartFire {
    common::CVector3f local_position;
    std::unique_ptr<CFlame> flame;
};

} // namespace nocturne::core
