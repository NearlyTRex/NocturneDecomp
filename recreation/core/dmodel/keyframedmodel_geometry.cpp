#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/math/matrix3x3f.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dtri/demontriangle.h"
#include "core/dtri/dtri.h"
#include "engine/keyframe/keyframe.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <span>

namespace nocturne::core {
namespace {

// Model positions are 24.8.
constexpr float kWorldScale = 1.0F / 256.0F;
// The length vertex normals are scaled to.
constexpr double kUnitLength = 65535.0;

common::CVector3f toWorld(const common::CVector3i &vertex) {
    return {.x = static_cast<float>(vertex.x) * kWorldScale,
            .y = static_cast<float>(vertex.y) * kWorldScale,
            .z = static_cast<float>(vertex.z) * kWorldScale};
}

// A corner off the frame's vertices, which the original read past them for, is the origin.
common::CVector3f toWorld(std::span<const common::CVector3i> vertices, int index) {
    if (index < 0 || static_cast<std::size_t>(index) >= vertices.size()) {
        return {};
    }
    return toWorld(vertices[static_cast<std::size_t>(index)]);
}

} // namespace

// Each vertex takes the sum of the planes of the polygons using it, scaled to unit length. A
// corner off the vertex list, a stray write in the original, adds to nothing.
// nocedit 0x00477e60
void CKeyFramedModel::calcNormals() {
    if (frame_count_ != 1) {
        return;
    }
    std::ranges::fill(vertex_normals_, common::CVector3i{});
    for (platform::SMRGLPrimitiveQuad &polygon : polygons_) {
        polygon.surface_normal = engine::calculateSurfaceNormal(vertices_, polygon);
        for (const platform::SMRGLVertex &corner : polygon.vertices) {
            if (corner.vertex_index < 0 || corner.vertex_index >= vertex_count_) {
                continue;
            }
            common::CVector3i &normal =
                vertex_normals_[static_cast<std::size_t>(corner.vertex_index)];
            normal = {.x = common::wrappingAdd(normal.x, polygon.surface_normal.a),
                      .y = common::wrappingAdd(normal.y, polygon.surface_normal.b),
                      .z = common::wrappingAdd(normal.z, polygon.surface_normal.c)};
        }
    }
    for (common::CVector3i &normal : vertex_normals_) {
        normal = toUnitNormal(normal);
    }
}

// The squares are summed and rooted at the x87's precision and the length stored as a double;
// the scale and its products are kept at that precision, then chopped toward zero by the CRT
// round the original calls.
common::CVector3i CKeyFramedModel::toUnitNormal(const common::CVector3i &sum) {
    const common::CExtendedFloat x(static_cast<double>(sum.x));
    const common::CExtendedFloat y(static_cast<double>(sum.y));
    const common::CExtendedFloat z(static_cast<double>(sum.z));
    const double length = (((x * x) + (y * y)) + (z * z)).sqrt().toDouble();
    if (!(length > 0.0)) {
        return {};
    }
    const common::CExtendedFloat scale =
        common::CExtendedFloat(kUnitLength) / common::CExtendedFloat(length);
    return {.x = (x * scale).truncateToInt(),
            .y = (y * scale).truncateToInt(),
            .z = (z * scale).truncateToInt()};
}

// A frame without vertices keeps an empty box, where the original read past its list.
// nocedit 0x00478010
// bw1 0x00467a30
void CKeyFramedModel::calculateFrameBounds() {
    for (int frame = 0; frame < frame_count_; ++frame) {
        CBoundingBox3D &box = frame_bounds_[static_cast<std::size_t>(frame)];
        const std::span<const common::CVector3i> vertices = getFrameVertices(frame);
        if (!vertices.empty()) {
            box.min = toWorld(vertices.front());
            box.max = box.min;
            for (const common::CVector3i &vertex : vertices.subspan(1)) {
                box.expand(toWorld(vertex));
            }
        }
        if (frame == 0) {
            bounds_.min = box.min;
            bounds_.max = box.min;
        }
        bounds_.expand(box.min);
        bounds_.expand(box.max);
    }
}

// A polygon of fewer than three corners makes no triangles; the original counted it as making
// a negative number and overran the list.
// nocedit 0x00478830
// bw1 0x00468340
// bw2 0x0044f760
// bw3 0x00461fe0
void CKeyFramedModel::buildCollisionTriList() {
    collision_triangles_.clear();
    collision_triangle_count_ = 0;
    if (polygons_.empty() || frame_count_ == 0) {
        return;
    }
    for (const platform::SMRGLPrimitiveQuad &polygon : polygons_) {
        collision_triangle_count_ += std::max(static_cast<int>(polygon.vertices.size()) - 2, 0);
    }
    collision_triangles_.resize(static_cast<std::size_t>(frame_count_) *
                                static_cast<std::size_t>(collision_triangle_count_));
    populateCollisionList({});
}

// Each polygon fans from its first corner, in world units turned by the angles, the turn kept for
// intersectRay and the angles for getFloorHeight.
// nocedit 0x00478950
// bw1 0x00468420
// bw2 0x0044f840
// bw3 0x004620c0
void CKeyFramedModel::populateCollisionList(const common::CVector3f &transform_vector) {
    collision_angles_ = transform_vector;
    collision_rotation_.buildRotationMatrix(transform_vector);
    const common::CMatrix3x3f &rotation = collision_rotation_;
    auto triangle = collision_triangles_.begin();
    for (int frame = 0; frame < frame_count_; ++frame) {
        const std::span<const common::CVector3i> vertices = getFrameVertices(frame);
        const auto corner = [&](const platform::SMRGLVertex &vertex) {
            return rotation.transformVector(toWorld(vertices, vertex.vertex_index));
        };
        for (const platform::SMRGLPrimitiveQuad &polygon : polygons_) {
            if (polygon.vertices.size() < 3) {
                continue;
            }
            const common::CVector3f first = corner(polygon.vertices[0]);
            common::CVector3f previous = corner(polygon.vertices[1]);
            for (const platform::SMRGLVertex &vertex : std::span(polygon.vertices).subspan(2)) {
                const common::CVector3f next = corner(vertex);
                triangle->buildCollision(first, previous, next);
                ++triangle;
                previous = next;
            }
        }
    }
}

// With collision triangles, the ray is turned into their frame and the face's normal back out of
// it. Without, each polygon is fanned from its first corner for the test, unturned. A later face
// met as near replaces the normal. A model of no frames, whose box the original read past its
// list, meets nothing.
// nocedit 0x004781d0
// bw1 0x00467c00
// bw2 0x0044f020
// bw3 0x004618a0
float CKeyFramedModel::intersectRay(int frame_index, const common::CVector3f &ray_origin,
                                    const common::CVector3f &ray_direction,
                                    common::CVector3f *output_normal) const {
    constexpr float kNone = 2.0F;
    if (frame_bounds_.empty()) {
        return kNone;
    }
    frame_index = std::max(std::min(frame_index, frame_count_ - 1), 0);
    const float box_hit = frame_bounds_[static_cast<std::size_t>(frame_index)].doesRayIntersect(
        ray_origin, ray_direction, nullptr);
    // The box gives no fraction past 1, which the original also turned away.
    if (box_hit < 0.0F) {
        return kNone;
    }
    float nearest = kNone;
    const auto meet = [&nearest, output_normal](const CDemonTriangle &triangle,
                                                const common::CVector3f &origin,
                                                const common::CVector3f &direction) {
        // A triangle gives no fraction past 1, which the original also turned away.
        const float along = rayTriangleIntersection(triangle, origin, direction);
        if (along <= nearest && along >= 0.0F) {
            nearest = along;
            return output_normal != nullptr;
        }
        return false;
    };
    const auto facing = [](const CDemonTriangle &triangle) {
        return common::CVector3f{
            .x = -triangle.normal.x, .y = -triangle.normal.y, .z = -triangle.normal.z};
    };
    if (collision_triangles_.empty()) {
        const std::span<const common::CVector3i> vertices = getFrameVertices(frame_index);
        for (const platform::SMRGLPrimitiveQuad &polygon : polygons_) {
            if (polygon.vertices.size() < 3) {
                continue;
            }
            const common::CVector3f first = toWorld(vertices, polygon.vertices[0].vertex_index);
            common::CVector3f previous = toWorld(vertices, polygon.vertices[1].vertex_index);
            for (const platform::SMRGLVertex &vertex : std::span(polygon.vertices).subspan(2)) {
                const common::CVector3f next = toWorld(vertices, vertex.vertex_index);
                CDemonTriangle triangle;
                triangle.buildCollision(first, previous, next);
                previous = next;
                if (meet(triangle, ray_origin, ray_direction)) {
                    *output_normal = facing(triangle);
                }
            }
        }
        return nearest;
    }
    const common::CVector3f origin = collision_rotation_.transformVectorTranspose(ray_origin);
    const common::CVector3f direction = collision_rotation_.transformVectorTranspose(ray_direction);
    const std::span<const CDemonTriangle> triangles = getCollisionTriangles().subspan(
        static_cast<std::size_t>(frame_index) * static_cast<std::size_t>(collision_triangle_count_),
        static_cast<std::size_t>(collision_triangle_count_));
    for (const CDemonTriangle &triangle : triangles) {
        if (meet(triangle, origin, direction)) {
            *output_normal = collision_rotation_.transformVector(facing(triangle));
        }
    }
    return nearest;
}

// The collision triangles are built again first when the angles have changed since; the
// original did so before finding it had none.
// nocedit 0x00478650
// nocturne 0x00453e10
// bw1 0x00468160
// bw2 0x0044f580
// bw3 0x00461e00
void CKeyFramedModel::intersectCylinder(int frame_index, SIntersectXZCylinder &cylinder,
                                        const common::CVector3f &angles) {
    frame_index = std::max(std::min(frame_index, frame_count_ - 1), 0);
    if (collision_triangles_.empty()) {
        common::displayErrorAndQuit(
            std::format("Tried to call CKeyFramedModel::intersectCylinderXZ for model {} but this "
                        "model does not have a collision triangle list!",
                        model_filename_));
    }
    if (collision_angles_.x != angles.x || collision_angles_.y != angles.y ||
        collision_angles_.z != angles.z) {
        populateCollisionList(angles);
    }
    for (const CDemonTriangle &triangle :
         getCollisionTriangles().subspan(static_cast<std::size_t>(frame_index) *
                                             static_cast<std::size_t>(collision_triangle_count_),
                                         static_cast<std::size_t>(collision_triangle_count_))) {
        cylinderTriangleTest(triangle, cylinder);
    }
}

// The collision triangles are built again first when the angles have changed since.
// nocedit 0x00478740
// nocturne 0x00453f00
// bw1 0x00468250
// bw2 0x0044f670
// bw3 0x00461ef0
bool CKeyFramedModel::getFloorHeight(int frame_index, const common::CVector3f &position,
                                     float search_radius, float &height,
                                     const common::CVector3f &angles) {
    frame_index = std::max(std::min(frame_index, frame_count_ - 1), 0);
    if (collision_triangles_.empty()) {
        common::displayErrorAndQuit(
            std::format("Tried to call CKeyFramedModel::getFloorHeight for model {} but this "
                        "model does not have a collision triangle list!",
                        model_filename_));
    }
    if (collision_angles_.x != angles.x || collision_angles_.y != angles.y ||
        collision_angles_.z != angles.z) {
        populateCollisionList(angles);
    }
    bool met = false;
    for (const CDemonTriangle &triangle :
         getCollisionTriangles().subspan(static_cast<std::size_t>(frame_index) *
                                             static_cast<std::size_t>(collision_triangle_count_),
                                         static_cast<std::size_t>(collision_triangle_count_))) {
        if (rayTriangleFloorTest(triangle, position, search_radius, height)) {
            met = true;
        }
    }
    return met;
}

} // namespace nocturne::core
