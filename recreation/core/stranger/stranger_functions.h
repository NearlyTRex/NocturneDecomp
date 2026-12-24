#pragma once

#include "core/fwd.h"

namespace nocturne::core {

namespace stranger {

// His upper body's share of a turn from the bone: four tenths at the bone, seven tenths one below
// it, and the whole further down.
float blendWeightCallback(int current_bone_index, int target_bone_index, float blend_weight,
                          int hierarchy_distance, CDeformableModelInstance &instance);

} // namespace stranger

CStranger *factoryFuncStranger();

} // namespace nocturne::core
