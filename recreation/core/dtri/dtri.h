#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/fwd.h"

#include <array>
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
// Whether the swept circle meets the cylinder's edge, across the floor plan, nearer than the
// nearest it has met, running into it from the side its middle is on. Where and how far along
// each it is met are kept in the cylinder.
[[nodiscard]] bool cylinderEdgeIntersection(SIntersectXZCylinder &cylinder);
// Whether the swept cylinder meets the edge from start to end between its bottom and its top,
// where it crosses the edge; it is then pushed back from it, which becomes the nearest it has
// met.
bool cylinderEdgeTestWithHeight(SIntersectXZCylinder &cylinder, const common::CVector3f &start,
                                const common::CVector3f &end);
// Whether the swept cylinder meets the triangle with that normal and those corners nearer than
// the nearest it has met, which it then becomes, the push back taken from it. Only a face the
// sweep runs into from behind, the way its normal points, is met.
bool sweptCylinderMeetsTriangle(const common::CVector3f &normal,
                                const std::array<common::CVector3f, 3> &corners,
                                SIntersectXZCylinder &cylinder);
// As sweptCylinderMeetsTriangle, for a collision triangle.
void cylinderTriangleTest(const CDemonTriangle &triangle, SIntersectXZCylinder &cylinder);
// Whether the edge, its x and z taken from the circle's middle, crosses the circle of the radius
// there higher than height, which then becomes the highest it crosses at.
[[nodiscard]] bool rayEdgeHeightTest(const common::CVector3f &start, const common::CVector3f &end,
                                     float radius, float &height);
// Whether the triangle with that plane and those corners stands under the cylinder down from
// center, no lower than height, which then becomes how high it stands there. Only a triangle
// facing down, as the floor's back faces do, and wholly below center, is stood on.
[[nodiscard]] bool floorUnderCylinder(const STrianglePlane &plane,
                                      const std::array<common::CVector3f, 3> &corners,
                                      const common::CVector3f &center, float radius, float &height);
// As floorUnderCylinder, for a collision triangle.
[[nodiscard]] bool rayTriangleFloorTest(const CDemonTriangle &triangle,
                                        const common::CVector3f &position, float search_radius,
                                        float &height);

} // namespace nocturne::core
