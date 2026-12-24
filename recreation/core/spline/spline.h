#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"

#include <array>

namespace nocturne::core {

// How much each of four control points counts, toward a point of the curve between the middle
// two and toward the way the curve goes there.
struct SSplineBasis {
    std::array<float, 4> point{};
    std::array<float, 4> tangent{};
};

// At t, 0 at the second control point and 1 at the third. The curve bends more loosely the less
// the tension, 1 for none.
[[nodiscard]] SSplineBasis computeSplineBasis(float t, float tension);
[[nodiscard]] common::CVector3f
evaluateSplinePoint3D(const SSplineBasis &basis, const std::array<common::CVector3f, 4> &points);
common::CVector3f *evaluateSplineTangent3D(float *basis, common::CVector3f *out,
                                           common::CVector3f *p0, common::CVector3f *p1,
                                           common::CVector3f *p2, common::CVector3f *p3);

} // namespace nocturne::core
