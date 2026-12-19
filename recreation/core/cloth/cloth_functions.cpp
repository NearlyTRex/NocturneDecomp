#include "core/cloth/cloth_functions.h"

#include "common/math/vector3f.h"
#include "core/cloth/cloth.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/pose.h"
#include "core/xform/xform.h"
#include "platform/inputface.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"
#include "platform/trianglepackedindices.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::core {
namespace {

// 1.0's bits plus half of them, as flattn.cpp's static initialiser computes it at startup.
// nocedit 0x004cbcb0
constexpr std::int32_t kFastInvSqrtMagic = 0x3f800000 + (0x3f800000 >> 1);

// The reciprocal depth the projection stores beside the depth.
constexpr std::int64_t kInverseDepthNumerator = 0x7fffffff;

common::CVector3f sub(const common::CVector3f &a, const common::CVector3f &b) {
    return {.x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z};
}

common::CVector3f addScaled(const common::CVector3f &a, const common::CVector3f &d, float s) {
    return {.x = a.x + (d.x * s), .y = a.y + (d.y * s), .z = a.z + (d.z * s)};
}

float dot(const common::CVector3f &a, const common::CVector3f &b) {
    return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

common::CVector3f cross(const common::CVector3f &a, const common::CVector3f &b) {
    return {.x = (a.y * b.z) - (a.z * b.y),
            .y = (a.z * b.x) - (a.x * b.z),
            .z = (a.x * b.y) - (a.y * b.x)};
}

} // namespace

// nocedit 0x0043e2a0
float fastInvSqrt(float dist_sq) {
    return std::bit_cast<float>(kFastInvSqrtMagic - (std::bit_cast<std::int32_t>(dist_sq) >> 1));
}

// The original pushed a point to 1.05 times the bone's radius, past its surface, so cloth resting
// on the body bounced off it. On a bone wider than deep it put the point at the angle it was at,
// not out along its own line from the axis, so each touch also slid the point round the bone. And
// its rough square root left a point up to 6% inside a bone alone.
std::optional<common::CVector3f> pushOutOfBone(const SClothBone &bone,
                                               const common::CVector3f &local) {
    // Written so a point whose place along the bone isn't a number is outside it.
    if (!(local.z >= 0.0F) || !(local.z <= bone.child_distance)) {
        return std::nullopt;
    }
    const double a = double{local.x} * bone.inv_radius1;
    const double b = double{local.y} * bone.inv_radius2;
    const double inside = (a * a) + (b * b);
    if (!(inside < 1.0)) {
        return std::nullopt;
    }
    if (inside == 0.0) {
        return common::CVector3f{.x = bone.radius1, .y = 0.0F, .z = local.z};
    }
    const double out = 1.0 / std::sqrt(inside);
    return common::CVector3f{.x = static_cast<float>(local.x * out),
                             .y = static_cast<float>(local.y * out),
                             .z = local.z};
}

common::CVector3f skinVertex(const SVert &vertex, const SPose &pose) {
    common::CVector3f sum;
    for (std::size_t k = 0; k < vertex.num_bone_influences; ++k) {
        const common::CVector3f p = transformVector3x4(
            vertex.bone_offsets[k], pose.bone_model_matrices[vertex.bone_indices[k]]);
        const auto weight = static_cast<double>(vertex.bone_weights[k]);
        sum = {.x = static_cast<float>(sum.x + (p.x * weight)),
               .y = static_cast<float>(sum.y + (p.y * weight)),
               .z = static_cast<float>(sum.z + (p.z * weight))};
    }
    return sum;
}

int mainBone(const SVert &vertex) {
    std::size_t best = 0;
    for (std::size_t k = 1; k < vertex.num_bone_influences; ++k) {
        if (vertex.bone_weights[k] > vertex.bone_weights[best]) {
            best = k;
        }
    }
    return vertex.bone_indices[best];
}

std::optional<SBodyTriangle> makeBodyTriangle(const common::CVector3f &a,
                                              const common::CVector3f &b,
                                              const common::CVector3f &c) {
    const common::CVector3f n = cross(sub(b, a), sub(c, a));
    const float length = std::sqrt(dot(n, n));
    if (!(length > 0.0F)) {
        return std::nullopt;
    }
    SBodyTriangle triangle{.corners = {a, b, c},
                           .normal = {.x = n.x / length, .y = n.y / length, .z = n.z / length},
                           .centre = {}};
    for (const common::CVector3f &corner : triangle.corners) {
        triangle.centre = addScaled(triangle.centre, corner, 1.0F / 3.0F);
    }
    float radius_squared = 0.0F;
    for (const common::CVector3f &corner : triangle.corners) {
        const common::CVector3f out = sub(corner, triangle.centre);
        radius_squared = std::max(radius_squared, dot(out, out));
    }
    triangle.radius = std::sqrt(radius_squared);
    return triangle;
}

std::vector<SBodyTriangle> bodyTrianglesOn(const SLodMesh &mesh, const SPose &pose,
                                           std::span<const int> bones) {
    std::vector<common::CVector3f> skinned;
    std::vector<bool> on_bones;
    skinned.reserve(mesh.vertices.size());
    on_bones.reserve(mesh.vertices.size());
    for (const SVert &vertex : mesh.vertices) {
        skinned.push_back(skinVertex(vertex, pose));
        on_bones.push_back(std::ranges::contains(bones, mainBone(vertex)));
    }
    std::vector<SBodyTriangle> triangles;
    for (const platform::SInputFace &face : mesh.faces) {
        const std::array<std::size_t, 3> corners = {face.vertex_indices.vertex_index_0,
                                                    face.vertex_indices.vertex_index_1,
                                                    face.vertex_indices.vertex_index_2};
        if (std::ranges::any_of(corners, [&](std::size_t c) { return c >= skinned.size(); }) ||
            std::ranges::count_if(corners, [&](std::size_t c) { return on_bones[c]; }) < 2) {
            continue;
        }
        if (const std::optional<SBodyTriangle> triangle =
                makeBodyTriangle(skinned[corners[0]], skinned[corners[1]], skinned[corners[2]])) {
            triangles.push_back(*triangle);
        }
    }
    return triangles;
}

// Straight across to its plane when that is within all three edges, otherwise the nearest point
// of an edge.
common::CVector3f closestOnTriangle(const common::CVector3f &point, const SBodyTriangle &triangle) {
    bool within = true;
    common::CVector3f nearest = point;
    float nearest_distance = std::numeric_limits<float>::infinity();
    for (std::size_t i = 0; i < triangle.corners.size(); ++i) {
        const common::CVector3f &from = triangle.corners[i];
        const common::CVector3f edge =
            sub(triangle.corners[(i + 1) % triangle.corners.size()], from);
        const common::CVector3f to_point = sub(point, from);
        if (dot(cross(edge, to_point), triangle.normal) < 0.0F) {
            within = false;
        }
        const float along = std::clamp(dot(to_point, edge) / dot(edge, edge), 0.0F, 1.0F);
        const common::CVector3f on_edge = addScaled(from, edge, along);
        const common::CVector3f gap = sub(point, on_edge);
        const float distance = dot(gap, gap);
        if (distance < nearest_distance) {
            nearest = on_edge;
            nearest_distance = distance;
        }
    }
    if (within) {
        return addScaled(point, triangle.normal,
                         -dot(sub(point, triangle.corners[0]), triangle.normal));
    }
    return nearest;
}

std::optional<SBodyPush> pushOffTriangles(const common::CVector3f &point,
                                          std::span<const SBodyTriangle> triangles, float reach,
                                          float clearance) {
    const SBodyTriangle *nearest = nullptr;
    common::CVector3f nearest_point;
    float nearest_distance = reach;
    for (const SBodyTriangle &triangle : triangles) {
        const common::CVector3f to_centre = sub(point, triangle.centre);
        const float within = nearest_distance + triangle.radius;
        if (dot(to_centre, to_centre) >= within * within) {
            continue;
        }
        const common::CVector3f q = closestOnTriangle(point, triangle);
        const common::CVector3f gap = sub(point, q);
        const float distance = std::sqrt(dot(gap, gap));
        if (distance < nearest_distance) {
            nearest = &triangle;
            nearest_point = q;
            nearest_distance = distance;
        }
    }
    if (nearest == nullptr || !(dot(sub(point, nearest_point), nearest->normal) < clearance)) {
        return std::nullopt;
    }
    return SBodyPush{.position = addScaled(nearest_point, nearest->normal, clearance),
                     .normal = nearest->normal};
}

common::CVector3f stopMovingAgainst(const common::CVector3f &velocity,
                                    const common::CVector3f &way) {
    const float along = dot(velocity, way);
    return (along < 0.0F) ? addScaled(velocity, way, -along) : velocity;
}

// A clipped vertex's screen x holds its clip bits rather than a position, and it has no
// reciprocal depth of its own to keep in step.
void pullNearer(std::span<platform::SRenderVertex> vertices, int distance) {
    for (platform::SRenderVertex &vertex : vertices) {
        platform::SProjectedVertex &p = vertex.projected_vertex;
        if (p.transformed_z <= 2 * distance) {
            continue;
        }
        // Moving the depth alone would move a vertex near a screen edge across it for the
        // clipper, which tests x and y against the depth, and cut the cloth there. Scaled toward
        // zero, a vertex inside an edge stays inside it.
        const std::int64_t nearer = p.transformed_z - distance;
        p.transformed_x = static_cast<int>(p.transformed_x * nearer / p.transformed_z);
        p.transformed_y = static_cast<int>(p.transformed_y * nearer / p.transformed_z);
        p.transformed_z = static_cast<int>(nearer);
        if (p.screen_x >= 0) {
            p.inv_z = static_cast<int>(kInverseDepthNumerator / p.transformed_z);
        }
    }
}

} // namespace nocturne::core
