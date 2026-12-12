#pragma once

#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"

namespace nocturne::common {

// The squared distance as the x87 works it out: each gap, its square and the sums at its
// precision, x's square added to y's and then z's.
[[nodiscard]] CExtendedFloat extendedDistanceSquared(const CVector3f &from, const CVector3f &to);

} // namespace nocturne::common
