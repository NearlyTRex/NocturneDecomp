#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/render/renderstate.h"
#include "core/actor/actorrenderowners.h"
#include "core/box/boundingbox3d.h"
#include "core/set/demonset.h"
#include "engine/drender/demonrenderer.h"
#include "platform/clipplane.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>

namespace nocturne::core {

namespace {

// Each corner's colour outside the shadow pass, half a channel's full value or none.
constexpr int kHalf = 0x7fff;
struct SCornerColour {
    int r = 0;
    int g = 0;
    int b = 0;
};
constexpr std::array<SCornerColour, CBoundingBox3D::kCorners> kCornerColours{{
    {.r = kHalf, .g = 0, .b = 0},
    {.r = 0, .g = kHalf, .b = 0},
    {.r = 0, .g = 0, .b = kHalf},
    {.r = kHalf, .g = kHalf, .b = 0},
    {.r = 0, .g = kHalf, .b = kHalf},
    {.r = kHalf, .g = 0, .b = kHalf},
    {.r = kHalf, .g = kHalf, .b = kHalf},
    {.r = 0, .g = 0, .b = 0},
}};
// The faces: each's corners and the axis it faces along, -x, +x, -y, +y, -z, +z.
struct SBoxFace {
    std::array<int, 4> corners;
    int axis = 0;
    int sign = 0;
};
constexpr std::array<SBoxFace, 6> kFaces{{
    {.corners = {0, 4, 6, 2}, .axis = 0, .sign = -1},
    {.corners = {1, 3, 7, 5}, .axis = 0, .sign = 1},
    {.corners = {0, 1, 5, 4}, .axis = 1, .sign = -1},
    {.corners = {2, 6, 7, 3}, .axis = 1, .sign = 1},
    {.corners = {0, 2, 3, 1}, .axis = 2, .sign = -1},
    {.corners = {4, 5, 7, 6}, .axis = 2, .sign = 1},
}};
// Smooth, coloured by its corners, tested against the depths and written to them.
constexpr auto kFaceFlags =
    static_cast<int>(common::kRenderSmooth | common::kRenderDepthTest | common::kRenderDepthWrite |
                     common::kRenderVertexColor);

// The coordinate along the axis, in 24.8.
int fixed8Along(const common::CVector3f &point, int axis) {
    constexpr float kOne = 256.0F;
    const std::array<float, 3> coordinates{point.x, point.y, point.z};
    return static_cast<int>(std::nearbyint(coordinates.at(static_cast<std::size_t>(axis)) * kOne));
}

} // namespace

// The box's six faces, unculled, each with its plane. Outside the shadow pass they are untextured,
// each corner its own colour.
// nocedit 0x004210b0
// bw1 0x00421670
// bw2 0x0041b700
// bw3 0x0041e9b0
void CBoundingBox3D::render(const SActorRenderOwners &owners) const {
    std::array<common::CVector3i, kCorners> corners;
    for (std::uint32_t i = 0; i < kCorners; ++i) {
        corners.at(i) = getCorner(i).toFixed8();
    }
    owners.set.rotateVerticies(corners);
    engine::CDemonRenderer &renderer = owners.renderer;
    renderer.setPlaneCullingEnabled(true);
    renderer.setRenderingState(false);
    if (renderer.isShadowPass() == 0) {
        renderer.clearSelectedTexture();
        const std::span<platform::SRenderVertex> buffer = renderer.getVertexBuffer();
        for (std::size_t i = 0; i < kCornerColours.size(); ++i) {
            buffer[i].r = kCornerColours.at(i).r;
            buffer[i].g = kCornerColours.at(i).g;
            buffer[i].b = kCornerColours.at(i).b;
        }
    }
    for (const SBoxFace &face : kFaces) {
        platform::SClipPlane plane;
        const bool towards_max = face.sign > 0;
        const int distance = fixed8Along(towards_max ? max : min, face.axis);
        std::array<int *, 3> normal{&plane.a, &plane.b, &plane.c};
        *normal.at(static_cast<std::size_t>(face.axis)) = face.sign;
        plane.d = towards_max ? distance : -distance;
        renderer.renderTexturedDirect(
            {.surface_normal = plane, .vertex_indices = {face.corners.begin(), face.corners.end()}},
            kFaceFlags);
    }
}

} // namespace nocturne::core
