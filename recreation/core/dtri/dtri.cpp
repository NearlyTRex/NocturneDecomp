#include "core/dtri/dtri.h"

#include "common/math/vector3f.h"
#include "core/dtri/demontriangle.h"

#include <cstdint>

namespace nocturne::core {

// The plane is met where the ray runs into it from behind, the way its normal points, within the
// ray's length; the point is then tested against the triangle on the two axes its dominant axis
// leaves. A dominant axis past 2 tests against nothing, as the originals' zeros and leftovers
// came to.
float rayMeetsTriangle(const STrianglePlane &plane, const common::CVector3f &first,
                       const common::CVector3f &second, const common::CVector3f &third,
                       const common::CVector3f &ray_origin,
                       const common::CVector3f &ray_direction) {
    constexpr float kMiss = -1.0F;
    const common::CVector3f &normal = plane.normal;
    const float facing =
        (normal.z * ray_direction.z) + (normal.x * ray_direction.x) + (normal.y * ray_direction.y);
    if (facing <= 0.0F) {
        return kMiss;
    }
    const float behind = -((normal.z * ray_origin.z) + (normal.y * ray_origin.y) +
                           (normal.x * ray_origin.x) + plane.plane_distance);
    if (behind < 0.0F || facing < behind) {
        return kMiss;
    }
    const std::uint32_t axis = plane.dominant_axis;
    if (axis > 2) {
        return kMiss;
    }
    const float along = behind / facing;
    const common::CVector3f hit{.x = (along * ray_direction.x) + ray_origin.x,
                                .y = (along * ray_direction.y) + ray_origin.y,
                                .z = (along * ray_direction.z) + ray_origin.z};
    // The two axes tested on: y and z for dominant axis 0, x and z for 1, x and y for 2.
    const auto across = [axis](const common::CVector3f &point) {
        return axis == 0 ? point.y : point.x;
    };
    const auto down = [axis](const common::CVector3f &point) {
        return axis == 2 ? point.y : point.z;
    };
    const float point_across = across(hit) - across(first);
    const float point_down = down(hit) - down(first);
    const float second_across = across(second) - across(first);
    const float second_down = down(second) - down(first);
    const float third_across = across(third) - across(first);
    const float third_down = down(third) - down(first);
    const float inverse = 1.0F / ((second_across * third_down) - (second_down * third_across));
    const float u = ((point_across * third_down) - (third_across * point_down)) * inverse;
    if (!(0.0F <= u)) {
        return kMiss;
    }
    const float v = ((second_across * point_down) - (second_down * point_across)) * inverse;
    if (0.0F <= v && u + v <= 1.0F) {
        return along;
    }
    return kMiss;
}

// unverified: the hit and the barycentric tests, worked in floats where the original kept the
//   x87's precision, against a machine-code oracle
// nocedit 0x0049a800
// bw1 0x0048ff40
// bw2 0x00477a50
// bw3 0x00478ac0
float rayTriangleIntersection(const CDemonTriangle &triangle, const common::CVector3f &ray_origin,
                              const common::CVector3f &ray_direction) {
    const STrianglePlane plane{.normal = triangle.normal,
                               .plane_distance = triangle.plane_distance,
                               .dominant_axis = static_cast<std::uint32_t>(triangle.dominant_axis)};
    return rayMeetsTriangle(plane, triangle.vertex1, triangle.vertex2, triangle.vertex3, ray_origin,
                            ray_direction);
}

} // namespace nocturne::core
