#include "core/dtri/dtri.h"

#include "common/math/vector3f.h"
#include "core/dtri/demontriangle.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <utility>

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

// The edge's points at t from 0 to 1 that lie on the circle are where |start + t * edge|, in x
// and z, is the radius: the two roots of a quadratic in t.
// The cube's own, intersectVerticalCylinderSegment, is the same.
// unverified: the quadratic worked in floats where the original kept the x87's precision,
//   against a machine-code oracle
// nocedit 0x0049b180
// nocturne 0x0046cfa0
// bw1 0x004908d0
// bw2 0x004783e0
// bw3 0x00479450
bool rayEdgeHeightTest(const common::CVector3f &start, const common::CVector3f &end, float radius,
                       float &height) {
    const float across = end.x - start.x;
    const float down = end.z - start.z;
    const float length = (down * down) + (across * across);
    if (!(length > 0.0F)) {
        return false;
    }
    const float slope = ((start.x * across) + (start.z * down)) * 2.0F;
    const float discriminant =
        (slope * slope) -
        (length * 4.0F * (((start.x * start.x) + (start.z * start.z)) - (radius * radius)));
    if (!(discriminant >= 0.0F)) {
        return false;
    }
    bool met = false;
    const auto cross = [&](float along) {
        if (along >= 0.0F && along <= 1.0F) {
            const float crossing = ((end.y - start.y) * along) + start.y;
            if (height < crossing) {
                height = crossing;
                met = true;
            }
        }
    };
    cross((-slope - std::sqrt(discriminant)) / (length * 2.0F));
    cross((std::sqrt(discriminant) - slope) / (length * 2.0F));
    return met;
}

// The corners are sorted highest first. The highest within the circle is stood on; else each
// edge crossing the circle is, and a sloping triangle is met straight down from the circle's
// edge furthest down its slope, a level one straight down from the middle.
bool floorUnderCylinder(const STrianglePlane &plane,
                        const std::array<common::CVector3f, 3> &corners,
                        const common::CVector3f &center, float radius, float &height) {
    // Straight down, far enough to cross any triangle stood on.
    constexpr common::CVector3f kFloorRay{.x = 0.0F, .y = -100.0F, .z = 0.0F};
    // The most a stood-on triangle's normal may point up.
    constexpr float kMostUpwardFloor = -0.34F;
    // How far off straight down the normal must lean for the circle's edge to meet it first.
    constexpr double kLeastLean = 0.01;
    const common::CVector3f &normal = plane.normal;
    if (!(normal.y <= kMostUpwardFloor)) {
        return false;
    }
    const auto around = [&center](const common::CVector3f &corner) {
        return common::CVector3f{.x = corner.x - center.x, .y = corner.y, .z = corner.z - center.z};
    };
    common::CVector3f highest = around(corners[0]);
    common::CVector3f middle = around(corners[1]);
    common::CVector3f lowest = around(corners[2]);
    if (highest.y < middle.y) {
        std::swap(highest, middle);
    }
    if (middle.y < lowest.y) {
        std::swap(middle, lowest);
    }
    if (!(lowest.y <= center.y)) {
        return false;
    }
    if (highest.y < middle.y) {
        std::swap(highest, middle);
    }
    if (!(height <= highest.y)) {
        return false;
    }
    if ((highest.x * highest.x) + (highest.z * highest.z) < radius * radius) {
        height = highest.y;
        return true;
    }
    const bool first_edge = rayEdgeHeightTest(highest, middle, radius, height);
    const bool second_edge = rayEdgeHeightTest(middle, lowest, radius, height);
    const bool third_edge = rayEdgeHeightTest(lowest, highest, radius, height);
    const bool met = first_edge || second_edge || third_edge;
    const float lean = std::sqrt((normal.z * normal.z) + (normal.x * normal.x));
    if (static_cast<double>(lean) >= kLeastLean) {
        const float reach = radius / lean;
        const common::CVector3f edge{
            .x = (normal.x * reach) + center.x, .y = center.y, .z = (reach * normal.z) + center.z};
        const float along =
            rayMeetsTriangle(plane, corners[0], corners[1], corners[2], edge, kFloorRay);
        const float meets = (along * kFloorRay.y) + edge.y;
        if (along >= 0.0F && height < meets) {
            height = meets;
            return true;
        }
        return met;
    }
    if (met ||
        rayMeetsTriangle(plane, corners[0], corners[1], corners[2], center, kFloorRay) < 0.0F) {
        return met;
    }
    height = highest.y;
    return true;
}

// unverified: floorUnderCylinder's lean and crossings worked in floats where the original kept
//   the x87's precision, against a machine-code oracle
// nocedit 0x0049b2f0
// nocturne 0x0046d110
// bw1 0x00490a40
// bw2 0x00478550
// bw3 0x004795c0
bool rayTriangleFloorTest(const CDemonTriangle &triangle, const common::CVector3f &position,
                          float search_radius, float &height) {
    const STrianglePlane plane{.normal = triangle.normal,
                               .plane_distance = triangle.plane_distance,
                               .dominant_axis = static_cast<std::uint32_t>(triangle.dominant_axis)};
    return floorUnderCylinder(plane, {triangle.vertex1, triangle.vertex2, triangle.vertex3},
                              position, search_radius, height);
}

} // namespace nocturne::core
