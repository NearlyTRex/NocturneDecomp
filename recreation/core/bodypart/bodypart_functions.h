#pragma once

#include "common/fwd.h"
#include "core/fwd.h"

#include <optional>

namespace nocturne::core {

// A body part in the mission, where the actor it comes off is, turned and sized as it is, with no
// geometry yet. Without a velocity it is thrown up and outward at random.
CBodyPart &createBodyPart(CActor &classes, const CDemonActor &source,
                          const std::optional<common::CVector3f> &initial_velocity,
                          EBloodType blood_type);

} // namespace nocturne::core
