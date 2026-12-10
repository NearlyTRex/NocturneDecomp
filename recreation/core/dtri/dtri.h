#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/fwd.h"

#include <cstdint>

namespace nocturne::core {

// A triangle's plane: its unit normal, the plane's distance along it, and the axis the normal
// leans on most, 0 to 2 for x to z.
struct STrianglePlane {
    common::CVector3f normal;
    float plane_distance = 0.0F;
    std::uint32_t dominant_axis = 0;
};

// How far along the ray, 0 to 1, it meets the back face of the triangle with that plane and those
// corners, the way the normal points; -1 when it misses, meets the front, or would meet it only
// past its end. A dominant axis past 2 meets nothing.
[[nodiscard]] float rayMeetsTriangle(const STrianglePlane &plane, const common::CVector3f &first,
                                     const common::CVector3f &second,
                                     const common::CVector3f &third,
                                     const common::CVector3f &ray_origin,
                                     const common::CVector3f &ray_direction);
// As rayMeetsTriangle, for a collision triangle.
[[nodiscard]] float rayTriangleIntersection(const CDemonTriangle &triangle,
                                            const common::CVector3f &ray_origin,
                                            const common::CVector3f &ray_direction);
void cylinderTriangleTest(CDemonTriangle *triangle, SIntersectXZCylinder *cylinder);
int rayTriangleFloorTest(CDemonTriangle *triangle, common::CVector3f *position, float search_radius,
                         float *out_height);

} // namespace nocturne::core
