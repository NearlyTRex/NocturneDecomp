#include "core/dlight/dlight.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/actorrenderowners.h"
#include "core/dcamera/cameratables.h"
#include "core/dlight/lightglow.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/special/special.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"

#include <cmath>
#include <cstddef>
#include <span>

namespace nocturne::core {
namespace {

// The original's static pool of depths, and what each allotment took on top for its alignment.
constexpr std::size_t kRestoreMemoryDepths = 0x300060;
constexpr std::size_t kRestoreMemoryAlignment = 8;

// A light's cone is drawn as rings round its axis, each cut into slices; the first ring, along
// the axis itself, is left out.
constexpr int kConeRings = 8;
constexpr int kConeSlices = 8;
// Each ring spreads an eighth further, by the field of view against the unit one.
constexpr double kRingSpread = 0.125;
constexpr double kUnitFieldOfView = 18.0;
// Each slice's share of a turn.
constexpr double kSliceTurn = 1.0 / kConeSlices;
// The original's pi.
constexpr double kPi = 3.1415926535;
constexpr double kOpaqueAlpha = 1024.0;
// Points in 24.8.
constexpr float kToFixed = 256.0F;
constexpr int kWhite = 0xffff;
// The fuzz texture's corners, eight texels in from its edges, in 16.16.
constexpr int kNearTexel = 8 << 16;
constexpr int kFarTexel = 248 << 16;

// The cone's point at the distance along its axis, round it by the slice's sine and cosine.
common::CVector3i conePoint(float distance, float across, float up) {
    return {.x = static_cast<int>(std::nearbyint(distance * across * kToFixed)),
            .y = static_cast<int>(std::nearbyint(distance * up * kToFixed)),
            .z = static_cast<int>(std::nearbyint(distance * kToFixed))};
}

// How opaque the cone is at the distance along it, fading to nothing at the falloff.
int coneAlpha(float falloff, float inverse_falloff, float distance) {
    return static_cast<int>(
        std::round((static_cast<double>(falloff) - static_cast<double>(distance)) *
                   static_cast<double>(inverse_falloff) * kOpaqueAlpha));
}

// A corner of a slice, white, as opaque as given, at the fuzz texture's corner.
void setConeCorner(platform::SRenderVertex &corner, int alpha, int u, int v) {
    corner.r = kWhite;
    corner.g = kWhite;
    corner.b = kWhite;
    corner.a = alpha;
    corner.u = u;
    corner.v = v;
}

// Where a slice's edge runs round the cone, as far out as the ring spreads.
struct SConeEdge {
    float across = 0.0F;
    float up = 0.0F;
};

SConeEdge coneEdge(int edge, float spread) {
    const double angle = edge * kSliceTurn * kPi * 2.0;
    return {.across = static_cast<float>(std::sin(angle) * spread),
            .up = static_cast<float>(std::cos(angle) * spread)};
}

} // namespace

// nocedit 0x004729c0
void resetRestoreMemoryAllocator(SCameraTables &tables) {
    tables.restore_memory_used = 0;
}

// Each light keeps its master depths itself; the original took them from its pool, which this
// counts against.
// nocedit 0x00472950
void getRestoreMemory(SCameraTables &tables, std::size_t pixel_count) {
    if (pixel_count > kRestoreMemoryDepths ||
        kRestoreMemoryDepths - pixel_count < tables.restore_memory_used) {
        common::displayErrorAndQuit("getRestoreMemory - Need more static memory");
    }
    tables.restore_memory_used += pixel_count + kRestoreMemoryAlignment;
}

// deferred: each flare sprite's size and texture coordinates beside its texture, with
//   renderLightGlowSprites
// nocedit 0x00474a90
void captureLightTextures(engine::CDemonRenderer &renderer, SLightGlowTextures &glow) {
    renderer.captureTexture(glow.headlight);
    for (platform::SMRGLTextureBasic &sprite : glow.sprites) {
        renderer.captureTexture(sprite);
    }
}

// Each slice runs from the light, fully opaque, out to the ring, fading by how near the falloff
// the ring reaches; the slices add to the screen.
// unverified: how far each ring reaches, and the slices' angles and their sines and cosines,
//   which the original took at the x87's precision, against an oracle of the machine code
// nocedit 0x004760d0
void renderConeLightGeometry(const SActorRenderOwners &owners, const common::CVector3f &position,
                             const common::CVector3f &rotation, float fov, float falloff) {
    engine::CDemonRenderer &renderer = owners.renderer;
    if (renderer.isShadowPass() != 0) {
        return;
    }
    renderer.processCameraRelativeVertex(position);
    renderer.applyScaledTransform(rotation, nullptr);
    renderer.captureTexture(owners.glow.fuzz);
    renderer.setBlendMode(engine::C3d::kAdditiveBlend);
    const float inverse_falloff = 1.0F / falloff;
    const std::span<platform::SRenderVertex> buffer = renderer.getVertexBuffer();
    const platform::SMRGLHeaderPrimitive slice{.surface_normal = {},
                                               .vertex_indices = {0, 1, 2, 3}};
    const int light_alpha = coneAlpha(falloff, inverse_falloff, 0.0F);
    for (int ring = 1; ring < kConeRings; ++ring) {
        const float spread =
            (common::CExtendedFloat(kUnitFieldOfView) / common::CExtendedFloat(fov) *
             common::CExtendedFloat(ring) * common::CExtendedFloat(kRingSpread))
                .toFloat();
        const auto reach = static_cast<float>(std::cos(std::atan(static_cast<double>(spread))) *
                                              static_cast<double>(falloff));
        const int ring_alpha = coneAlpha(falloff, inverse_falloff, reach);
        for (int edge = 0; edge < kConeSlices; ++edge) {
            const SConeEdge from = coneEdge(edge, spread);
            const SConeEdge to = coneEdge(edge + 1, spread);
            owners.special.transformAndProjectPoint(buffer[0].projected_vertex,
                                                    conePoint(0.0F, from.across, from.up));
            owners.special.transformAndProjectPoint(buffer[1].projected_vertex,
                                                    conePoint(0.0F, to.across, to.up));
            owners.special.transformAndProjectPoint(buffer[2].projected_vertex,
                                                    conePoint(reach, to.across, to.up));
            owners.special.transformAndProjectPoint(buffer[3].projected_vertex,
                                                    conePoint(reach, from.across, from.up));
            setConeCorner(buffer[0], light_alpha, kFarTexel, kFarTexel);
            setConeCorner(buffer[1], light_alpha, kNearTexel, kFarTexel);
            setConeCorner(buffer[2], ring_alpha, kNearTexel, kNearTexel);
            setConeCorner(buffer[3], ring_alpha, kFarTexel, kNearTexel);
            renderer.renderVertexAlphaDirect(slice);
        }
    }
    renderer.matrixPop();
    renderer.setBlendMode(engine::C3d::kMixedBlend);
}

} // namespace nocturne::core
