#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/actorrenderowners.h"
#include "core/box/boundingbox3d.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/dlight/demonlight.h"
#include "core/set/demonset.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/special/special.h"
#include "platform/clipplane.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>

namespace nocturne::core {
namespace {

// A face's outward normal and its corners, wound as the original draws them.
struct SBoxFace {
    common::CVector3i normal;
    std::array<int, 4> corners;
};

constexpr std::array<SBoxFace, 6> kFaces{{
    {.normal = {.x = -1, .y = 0, .z = 0}, .corners = {0, 4, 6, 2}},
    {.normal = {.x = 1, .y = 0, .z = 0}, .corners = {1, 3, 7, 5}},
    {.normal = {.x = 0, .y = -1, .z = 0}, .corners = {0, 1, 5, 4}},
    {.normal = {.x = 0, .y = 1, .z = 0}, .corners = {2, 6, 7, 3}},
    {.normal = {.x = 0, .y = 0, .z = -1}, .corners = {0, 2, 3, 1}},
    {.normal = {.x = 0, .y = 0, .z = 1}, .corners = {4, 5, 7, 6}},
}};

// Every side bit a projected corner can carry.
constexpr std::uint32_t kAllSides = 0xff;
// Past this the fog in front of the box hides it.
constexpr int kFoggedOut = 65000;
// 24.8 to world units.
constexpr float kFixedToWorld = 1.0F / 256.0F;
// A projected point's screen position is 16.16.
constexpr int kScreenFractionBits = 16;
// World units to 24.8.
constexpr float kWorldToFixed = 256.0F;
// The size of a box whose centre is behind the eye: every level of detail's height is below it.
constexpr float kBehindEyeSize = 99999.0F;

// The face's plane through the box's corner on its side, in 24.8.
platform::SClipPlane facePlane(const SBoxFace &face, const common::CVector3i &low,
                               const common::CVector3i &high) {
    const bool on_max = face.normal.x + face.normal.y + face.normal.z > 0;
    const common::CVector3i &on_plane = on_max ? high : low;
    return {.a = face.normal.x,
            .b = face.normal.y,
            .c = face.normal.z,
            .d = (face.normal.x * on_plane.x) + (face.normal.y * on_plane.y) +
                 (face.normal.z * on_plane.z)};
}

} // namespace

// In the shadow pass the fog does not hide the box, but the light's map must show it.
// nocedit 0x004204f0
bool CBoundingBox3D::isVisible(const SActorRenderOwners &owners) const {
    if (!isVisibleWithCamera(owners)) {
        return false;
    }
    if (owners.renderer.isShadowPass() != 0) {
        return isVisibleWithShadow(owners);
    }
    const common::CVector3f centre{
        .x = (min.x + max.x) * 0.5F, .y = (min.y + max.y) * 0.5F, .z = (min.z + max.z) * 0.5F};
    const common::CVector3i &stored = owners.three_d.getStoredPoint();
    common::CVector3f world_centre{.x = (static_cast<float>(stored.x) * kFixedToWorld) + centre.x,
                                   .y = (static_cast<float>(stored.y) * kFixedToWorld) + centre.y,
                                   .z = (static_cast<float>(stored.z) * kFixedToWorld) + centre.z};
    platform::SProjectedVertex projected_centre;
    owners.special.transformAndProjectPoint(projected_centre, centre.toFixed8());
    SCameraTables &tables = owners.camera_tables;
    if (tables.scene_camera == nullptr) {
        tables.perspective_reciprocal = 0;
        return true;
    }
    tables.scene_camera->setupPerspectiveAndFog(&world_centre, &projected_centre);
    return tables.perspective_reciprocal <= kFoggedOut;
}

// nocedit 0x00420320
bool CBoundingBox3D::isVisibleWithShadow(const SActorRenderOwners &owners) {
    const CDemonLight *light = owners.camera_tables.shadow_light;
    if (light == nullptr) {
        return true;
    }
    const engine::SProjectionParams &view = owners.two_d.getProjection();
    const int left_edge = view.center_x_fixed - view.half_width_fixed;
    const int right_edge = view.center_x_fixed + view.half_width_fixed;
    const int top_edge = view.center_y_fixed + view.neg_half_height_fixed;
    const int bottom_edge = view.center_y_fixed - view.neg_half_height_fixed;
    int x_min = right_edge;
    int x_max = left_edge;
    int y_min = bottom_edge;
    int y_max = top_edge;
    const std::span<const platform::SRenderVertex> vertices = owners.renderer.getVertexBuffer();
    for (std::uint32_t corner = 0; corner < kCorners; ++corner) {
        const platform::SProjectedVertex &point = vertices[corner].projected_vertex;
        if (point.screen_x >= 0) {
            x_min = std::min(x_min, point.screen_x);
            x_max = std::max(x_max, point.screen_x);
            y_min = std::min(y_min, point.screen_y);
            y_max = std::max(y_max, point.screen_y);
            continue;
        }
        const int depth = point.transformed_z;
        const auto project = [depth](int along, int half, int centre) {
            return static_cast<int>((static_cast<std::int64_t>(along) * half) / depth) + centre;
        };
        if (-depth < point.transformed_x && point.transformed_x < depth) {
            const int x = project(point.transformed_x, view.half_width_fixed, view.center_x_fixed);
            x_min = std::min(x_min, x);
            x_max = std::max(x_max, x);
        }
        if (-depth < point.transformed_y && point.transformed_y < depth) {
            const int y =
                project(point.transformed_y, view.neg_half_height_fixed, view.center_y_fixed);
            y_min = std::min(y_min, y);
            y_max = std::max(y_max, y);
        }
        if (depth <= point.transformed_x) {
            x_max = right_edge;
        }
        if (point.transformed_x <= -depth) {
            x_min = left_edge;
        }
        if (depth <= point.transformed_y) {
            y_min = top_edge;
        }
        if (point.transformed_y <= -depth) {
            y_max = bottom_edge;
        }
    }
    return light->testShadowMapRegion({.x_min = x_min >> kScreenFractionBits,
                                       .x_max = x_max >> kScreenFractionBits,
                                       .y_min = y_min >> kScreenFractionBits,
                                       .y_max = y_max >> kScreenFractionBits});
}

// Retail's body. The editor's went through the scene camera's testVisibility, which swapped in
// the background camera and so tested a mirrored character as if it stood inside the wall.
// nocedit 0x00420680
// nocturne 0x0041d050
bool CBoundingBox3D::isVisibleWithCamera(const SActorRenderOwners &owners) const {
    const std::span<platform::SRenderVertex> vertices = owners.renderer.getVertexBuffer();
    std::uint32_t shared_sides = kAllSides;
    bool any_outside = false;
    for (std::uint32_t corner = 0; corner < kCorners; ++corner) {
        platform::SProjectedVertex &projected = vertices[corner].projected_vertex;
        owners.special.transformAndProjectPoint(projected, getCorner(corner).toFixed8());
        if (projected.screen_x >= 0) {
            shared_sides = 0;
        } else {
            any_outside = true;
            shared_sides &= static_cast<std::uint32_t>(projected.screen_x);
        }
    }
    if (shared_sides != 0) {
        return false;
    }
    owners.renderer.enableFaceCapture(any_outside);
    owners.renderer.setPlaneCullingEnabled(false);
    const common::CVector3i low = min.toFixed8();
    const common::CVector3i high = max.toFixed8();
    // With the eye inside every face's plane, the box is around it.
    bool visible = true;
    for (const SBoxFace &face : kFaces) {
        const platform::SClipPlane plane = facePlane(face, low, high);
        if (!owners.three_d.isVisiblePlane(plane)) {
            continue;
        }
        if (owners.set.renderSinglePrimitive(
                {.surface_normal = plane,
                 .vertex_indices = {face.corners.begin(), face.corners.end()}})) {
            visible = true;
            break;
        }
        visible = false;
    }
    owners.renderer.enableFaceCapture(true);
    owners.renderer.setPlaneCullingEnabled(true);
    return visible;
}

// The centre is stored as floats before it goes to 24.8, rounded to nearest.
// nocedit 0x00420840
float CBoundingBox3D::getBoundingBoxScreenSize(const SActorRenderOwners &owners) const {
    const auto toFixed = [](float low, float high) {
        const auto centre = static_cast<float>((double{low} + high) * 0.5);
        return static_cast<int>(std::nearbyint(centre * kWorldToFixed));
    };
    const common::CVector3i centre{
        .x = toFixed(min.x, max.x), .y = toFixed(min.y, max.y), .z = toFixed(min.z, max.z)};
    platform::SProjectedVertex &projected =
        owners.renderer.getVertexBuffer().back().projected_vertex;
    owners.special.transformAndProjectPoint(projected, centre);
    if (projected.transformed_z <= 0) {
        return kBehindEyeSize;
    }
    const double depth = projected.transformed_z * double{kFixedToWorld};
    const double size = (double{max.y} - min.y) / depth *
                        owners.two_d.getProjection().neg_half_height_fixed /
                        owners.renderer.getProjectionScale();
    return static_cast<float>(std::abs(size));
}

} // namespace nocturne::core
