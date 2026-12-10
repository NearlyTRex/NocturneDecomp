#include "core/dtri/dtri.h"

#include "common/math/vector3f.h"
#include "core/dtrace/dtrace.h"
#include "core/dtri/demontriangle.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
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

namespace {

// The cylinder's push back from the edge it has just met, which becomes the nearest it has met.
void pushBackFromEdge(SIntersectXZCylinder &cylinder) {
    cylinder.push_normal = {
        .x = ((cylinder.dir_x * cylinder.param_t) + cylinder.center_x) - cylinder.intersect_x,
        .y = 0.0F,
        .z = ((cylinder.dir_z * cylinder.param_t) + cylinder.center_z) - cylinder.intersect_z};
    cylinder.closest_t = cylinder.param_t;
}

} // namespace

// The circle's leading point meets the edge's line first; past the edge's ends, its end is met as
// a point. The sweep's fraction is kept also when the end is met too far along.
// The cube's intersectXZCylinder is the same function.
// unverified: worked in floats where the original kept the x87's precision, against a
//   machine-code oracle
// nocedit 0x0049aa00
// nocturne 0x0046c820
// bw1 0x00490150
// bw2 0x00477c60
// bw3 0x00478cd0
// nocedit 0x004556b0
// nocturne 0x004493a0
// bw1 0x00456340
// bw2 0x00444c90
// bw3 0x00452490
bool cylinderEdgeIntersection(SIntersectXZCylinder &cylinder) {
    const float edge_z = cylinder.edge_z2 - cylinder.edge_z1;
    const float edge_x = cylinder.edge_x2 - cylinder.edge_x1;
    const float length_squared = (edge_x * edge_x) + (edge_z * edge_z);
    if (!(length_squared > 0.0F)) {
        return false;
    }
    const float inverse = 1.0F / std::sqrt(length_squared);
    // The edge's normal, turned away from the circle's middle.
    float out_x = -edge_z * inverse;
    float out_z = edge_x * inverse;
    if (((cylinder.center_z - cylinder.edge_z1) * out_z) +
            ((cylinder.center_x - cylinder.edge_x1) * out_x) >
        0.0F) {
        out_x = -out_x;
        out_z = -out_z;
    }
    const float approach = (cylinder.dir_z * out_z) + (cylinder.dir_x * out_x);
    if (approach <= 0.0F) {
        return false;
    }
    const float edge_distance = (cylinder.edge_z1 * out_z) + (cylinder.edge_x1 * out_x);
    if (edge_distance < (cylinder.center_z * out_z) + (cylinder.center_x * out_x)) {
        return false;
    }
    const float lead_x = (out_x * cylinder.radius) + cylinder.center_x;
    const float lead_z = (out_z * cylinder.radius) + cylinder.center_z;
    const float gap = edge_distance - ((lead_z * out_z) + (lead_x * out_x));
    if (approach < gap) {
        return false;
    }
    const float along = gap / approach;
    if (cylinder.closest_t <= along) {
        return false;
    }
    cylinder.intersect_x = (cylinder.dir_x * along) + lead_x;
    cylinder.intersect_z = (cylinder.dir_z * along) + lead_z;
    cylinder.param_clamped = std::abs(edge_x) <= std::abs(edge_z)
                                 ? (cylinder.intersect_z - cylinder.edge_z1) / edge_z
                                 : (cylinder.intersect_x - cylinder.edge_x1) / edge_x;
    if (cylinder.param_clamped >= 0.0F && cylinder.param_clamped <= 1.0F) {
        cylinder.param_t = std::max(along, 0.0F);
        return true;
    }
    if (cylinder.param_clamped >= 0.0F) {
        cylinder.param_clamped = 1.0F;
        cylinder.intersect_x = cylinder.edge_x2;
        cylinder.intersect_z = cylinder.edge_z2;
    } else {
        cylinder.param_clamped = 0.0F;
        cylinder.intersect_x = cylinder.edge_x1;
        cylinder.intersect_z = cylinder.edge_z1;
    }
    // Where the circle's rim, swept, first passes over the end.
    const float to_x = cylinder.intersect_x - cylinder.center_x;
    const float to_z = cylinder.intersect_z - cylinder.center_z;
    const float sweep_squared =
        (cylinder.dir_z * cylinder.dir_z) + (cylinder.dir_x * cylinder.dir_x);
    const float slope = ((cylinder.dir_z * to_z) + (cylinder.dir_x * to_x)) * -2.0F;
    const float discriminant =
        (slope * slope) - (sweep_squared * 4.0F *
                           (((to_z * to_z) + (to_x * to_x)) - (cylinder.radius * cylinder.radius)));
    if (!(discriminant >= 0.0F)) {
        return false;
    }
    cylinder.param_t = (-slope - std::sqrt(discriminant)) / (sweep_squared * 2.0F);
    return cylinder.param_t >= 0.0F && cylinder.param_t <= 1.0F &&
           cylinder.param_t < cylinder.closest_t;
}

// The cube's intersectXZCylinderWithHeight is the same function.
// nocedit 0x0049ace0
// nocturne 0x0046cb00
// bw1 0x00490430
// bw2 0x00477f40
// bw3 0x00478fb0
// nocedit 0x00455990
// nocturne 0x00449680
// bw1 0x00456620
// bw2 0x00444f70
// bw3 0x00452770
bool cylinderEdgeTestWithHeight(SIntersectXZCylinder &cylinder, const common::CVector3f &start,
                                const common::CVector3f &end) {
    cylinder.edge_x1 = start.x;
    cylinder.edge_z1 = start.z;
    cylinder.edge_x2 = end.x;
    cylinder.edge_z2 = end.z;
    if (!cylinderEdgeIntersection(cylinder)) {
        return false;
    }
    const float height = ((end.y - start.y) * cylinder.param_clamped) + start.y;
    const bool within_height = cylinder.bottom_y < height && height < cylinder.top_y;
    if (!within_height) {
        return false;
    }
    pushBackFromEdge(cylinder);
    return true;
}

namespace {

// Whether the swept cylinder meets the line where the triangle crosses the height, between the
// corners on either side of it.
bool slicedEdgeMet(const std::array<common::CVector3f, 3> &corners,
                   const std::array<bool, 3> &beyond, float height,
                   SIntersectXZCylinder &cylinder) {
    std::array<float, 3> crossing_x{};
    std::array<float, 3> crossing_z{};
    std::size_t crossings = 0;
    for (std::size_t i = 0; i < corners.size(); ++i) {
        const std::size_t next = (i + 1) % corners.size();
        if (beyond[i] == beyond[next]) {
            continue;
        }
        const common::CVector3f &from = corners[i];
        const common::CVector3f &to = corners[next];
        const float along = (height - from.y) / (to.y - from.y);
        crossing_x[crossings] = ((to.x - from.x) * along) + from.x;
        crossing_z[crossings] = ((to.z - from.z) * along) + from.z;
        ++crossings;
    }
    if (crossings < 2) {
        return false;
    }
    cylinder.edge_x1 = crossing_x[0];
    cylinder.edge_z1 = crossing_z[0];
    cylinder.edge_x2 = crossing_x[1];
    cylinder.edge_z2 = crossing_z[1];
    if (!cylinderEdgeIntersection(cylinder)) {
        return false;
    }
    pushBackFromEdge(cylinder);
    return true;
}

} // namespace

// The corners are ordered along the sweep; a triangle wholly behind or beyond the sweep's reach,
// or wholly above or below the cylinder, isn't met. A face turned up is met where it crosses the
// cylinder's top, one turned down where it crosses its bottom; failing those, the two edges from
// the corner nearest along the sweep are each tested where they cross the cylinder.
bool sweptCylinderMeetsTriangle(const common::CVector3f &normal,
                                const std::array<common::CVector3f, 3> &corners,
                                SIntersectXZCylinder &cylinder) {
    if ((normal.z * cylinder.dir_z) + (normal.x * cylinder.dir_x) <= 0.0F) {
        return false;
    }
    std::array<float, 3> along{};
    for (std::size_t i = 0; i < corners.size(); ++i) {
        along[i] = (corners[i].x * cylinder.dir_x) + (corners[i].z * cylinder.dir_z);
    }
    std::size_t nearest = 0;
    std::size_t middle = 1;
    std::size_t furthest = 2;
    if (along[middle] < along[nearest]) {
        std::swap(nearest, middle);
    }
    if (along[furthest] < along[middle]) {
        std::swap(middle, furthest);
    }
    if (along[middle] < along[nearest]) {
        std::swap(nearest, middle);
    }
    if (along[furthest] < cylinder.sweep_slab_near || cylinder.sweep_slab_far < along[nearest]) {
        return false;
    }
    std::array<bool, 3> above{};
    std::array<bool, 3> below{};
    for (std::size_t i = 0; i < corners.size(); ++i) {
        above[i] = cylinder.top_y <= corners[i].y;
        below[i] = corners[i].y <= cylinder.bottom_y;
    }
    if (std::ranges::all_of(above, std::identity{}) ||
        std::ranges::all_of(below, std::identity{})) {
        return false;
    }
    if (normal.y >= 0.0F && slicedEdgeMet(corners, above, cylinder.top_y, cylinder)) {
        return true;
    }
    if (normal.y <= 0.0F && slicedEdgeMet(corners, below, cylinder.bottom_y, cylinder)) {
        return true;
    }
    const bool toward_middle =
        cylinderEdgeTestWithHeight(cylinder, corners[nearest], corners[middle]);
    const bool toward_furthest =
        cylinderEdgeTestWithHeight(cylinder, corners[nearest], corners[furthest]);
    return toward_middle || toward_furthest;
}

// nocedit 0x0049ad80
// nocturne 0x0046cba0
// bw1 0x004904d0
// bw2 0x00477fe0
// bw3 0x00479050
void cylinderTriangleTest(const CDemonTriangle &triangle, SIntersectXZCylinder &cylinder) {
    static_cast<void>(sweptCylinderMeetsTriangle(
        triangle.normal, {triangle.vertex1, triangle.vertex2, triangle.vertex3}, cylinder));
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
