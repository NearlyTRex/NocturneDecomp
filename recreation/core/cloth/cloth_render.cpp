#include "common/error/error.h"
#include "common/math/vector3i.h"
#include "common/render/renderstate.h"
#include "core/actor/actorrenderowners.h"
#include "core/cloth/cloth.h"
#include "core/cloth/cloth_functions.h"
#include "core/set/demonset.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrglprimitivequad.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::core {

namespace {

// Fully opaque, as the renderer's alpha is.
constexpr int kOpaqueAlpha = 0xffff;
constexpr double kOpaqueScale = 65535.0;
// Clearer than this the cloth isn't drawn; from this up it is drawn opaque.
constexpr int kClearestDrawn = 1000;
constexpr int kSeeThroughBelow = 63000;
// See-through cloth is textured, smooth and blended by its source alpha, tested against the depths
// but not written to them.
constexpr std::uint32_t kSeeThroughFlags = common::kRenderTextured | common::kRenderBlend |
                                           common::kRenderSmooth | common::kRenderSourceAlpha |
                                           common::kRenderDepthTest | common::kRenderVertexColor;
constexpr int kAllFlags = -1;
// The most back faces a double-sided cloth draws.
constexpr std::size_t kMaxBackFaces = 1000;

// The polygon's back: its corners the other way round.
platform::SMRGLPrimitiveQuad backOf(const platform::SMRGLPrimitiveQuad &polygon) {
    return {.surface_normal = {}, .vertices = {polygon.vertices.rbegin(), polygon.vertices.rend()}};
}

} // namespace

// The original also quit with no body; here there is always one.
// nocedit 0x0043b9f0
// bw1 0x00441710
// bw2 0x005b0ef0
// bw3 0x0043f370
int CCloth::saveJoinedLight(const CDeformableModelInstance &model,
                            const engine::CDemonRenderer &renderer) {
    const int lod = model.getCachedSkinnedLodIndex();
    if (lod < 0) {
        common::displayErrorAndQuit("CCloth::saveJoinedLight - Model wasn't drawn");
    }
    const std::span<const platform::SRenderVertex> buffer = renderer.getVertexBuffer();
    for (SClothJoin &join : joins_) {
        const platform::SRenderVertex &body =
            buffer[static_cast<std::size_t>(join.body_vertex.at(static_cast<std::size_t>(lod)))];
        join.r = body.r;
        join.g = body.g;
        join.b = body.b;
    }
    return static_cast<int>(joins_.size());
}

// Culled by winding, the cloth is lit and drawn in two halves: a single-sided cloth's file holds
// its fronts, then its backs; a double-sided one's backs are its polygons turned round, the first
// 1000 of them. Only the fronts take the body's colour. Nearly clear, it is left with culling on.
// The original also asked whether this is the shadow pass, and didn't use the answer. It drew the
// cloth at its own depth, and a coat lies on the body closer than the depth buffer tells apart, so
// the body showed through it in patches that came and went as it moved; it is drawn a little
// nearer the viewer, where it is on screen, by pullNearer as the enhanced game's draw-nearer does
// (the decomp's NOCTURNE_AUTHENTIC_CLOTH).
// nocedit 0x0043bae0
// bw1 0x00441800
// bw2 0x005b0fe0
// bw3 0x0043f460
void CCloth::render(bool joined_to_body, const SActorRenderOwners &owners) {
    engine::CDemonRenderer &renderer = owners.renderer;
    const std::span<const common::CVector3i> points = model_.getFrameVertices(0);
    owners.set.rotateVerticies(points);
    pullNearer(renderer.getVertexBuffer().first(points.size()), kDepthPull);
    renderer.setRenderingState(true);
    renderer.setRenderAlpha(kOpaqueAlpha);
    const auto alpha =
        static_cast<int>(std::round(static_cast<double>(transparency_) * kOpaqueScale));
    if (alpha < kClearestDrawn) {
        return;
    }
    const bool see_through = alpha < kSeeThroughBelow;
    if (see_through) {
        renderer.setRenderAlpha(alpha);
    }
    const int flags = see_through ? static_cast<int>(kSeeThroughFlags) : kAllFlags;
    const std::span<platform::SMRGLTextureBasic> textures = model_.getTextures();
    if (!textures.empty()) {
        renderer.selectTexture(textures.front());
    }
    const std::span<const platform::SMRGLPrimitiveQuad> polygons = model_.getPolygons();
    if (double_sided_) {
        lightAndDraw(polygons, joined_to_body, flags, owners);
        std::vector<platform::SMRGLPrimitiveQuad> backs;
        for (const platform::SMRGLPrimitiveQuad &polygon :
             polygons.first(std::min(polygons.size(), kMaxBackFaces))) {
            backs.push_back(backOf(polygon));
        }
        lightAndDraw(backs, false, flags, owners);
    } else {
        const std::size_t half = polygons.size() / 2;
        lightAndDraw(polygons.first(half), joined_to_body, flags, owners);
        lightAndDraw(polygons.subspan(half, half), false, flags, owners);
    }
    renderer.setRenderingState(false);
    renderer.enableFaceCapture(true);
}

void CCloth::lightAndDraw(std::span<const platform::SMRGLPrimitiveQuad> polygons,
                          bool joined_to_body, int render_flags,
                          const SActorRenderOwners &owners) const {
    owners.set.lightVerticies(model_.getVertexCount(), polygons, {});
    if (joined_to_body) {
        const std::span<platform::SRenderVertex> buffer = owners.renderer.getVertexBuffer();
        for (std::size_t pin = 0; pin < joins_.size(); ++pin) {
            platform::SRenderVertex &vertex =
                buffer[static_cast<std::size_t>(locked_vertex_indices_[pin])];
            vertex.r = joins_[pin].r;
            vertex.g = joins_[pin].g;
            vertex.b = joins_[pin].b;
        }
    }
    owners.set.renderPrimitiveBatch(polygons, render_flags);
}

} // namespace nocturne::core
