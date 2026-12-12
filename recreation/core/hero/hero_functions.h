#pragma once

#include "common/fwd.h"
#include "core/fwd.h"

#include <span>

namespace nocturne::core {

CHero *closestHeroToPoint(CLocation *location);
// Strictly within; a hero not made yet is passed over.
[[nodiscard]] bool isAnyHeroWithinRadius(std::span<CHero *const> heroes,
                                         const common::CVector3f &point, float radius);
// Strictly within the radius across, and no further than the tolerance above or below; a hero
// not made yet is passed over.
[[nodiscard]] bool isAnyHeroWithinCylinder(std::span<CHero *const> heroes,
                                           const common::CVector3f &point, float horizontal_radius,
                                           float vertical_tolerance);
CHeroPlaceholder *factoryFuncHeroPlaceholder();

} // namespace nocturne::core
