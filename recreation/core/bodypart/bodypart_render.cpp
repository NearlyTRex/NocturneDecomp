#include "common/render/renderstate.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/bodypart/bodypart.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/flame/flame.h"
#include "core/set/demonset.h"
#include "engine/console/console.h"
#include "engine/drender/demonrenderer.h"

#include <cstddef>
#include <cstdint>
#include <format>

namespace nocturne::core {

namespace {

// The renderer's own flags for a textured polygon.
constexpr int kOpaqueFlags = -1;
// See-through: textured and blended by its source alpha, smooth, tested and written to the depths.
constexpr std::uint32_t kSeeThroughFlags = common::kRenderTextured | common::kRenderBlend |
                                           common::kRenderSmooth | common::kRenderSourceAlpha |
                                           common::kRenderDepthTest | common::kRenderDepthWrite |
                                           common::kRenderVertexColor;
// The renderer's alpha for drawing fully opaque.
constexpr int kOpaqueAlpha = 0xffff;

} // namespace

// Drawn a texture's run of triangles at a time; in the shadow pass whole, without one.
// nocedit 0x00419340
// nocturne 0x00416030
// bw1 0x00418e50
// bw2 0x004159e0
// bw3 0x00414a60
void CBodyPart::renderGeometry(const SActorRenderOwners &owners, int render_flags) {
    owners.set.rotateVerticies(vertices_);
    owners.set.lightVerticies(static_cast<int>(vertices_.size()), faces_, normals_);
    if (owners.renderer.isShadowPass() != 0) {
        owners.renderer.renderQuadBatch(faces_, render_flags);
    } else if (textures_.size() == 1) {
        owners.renderer.captureTexture(textures_.front());
        owners.renderer.renderQuadBatch(faces_, render_flags);
    } else {
        int current_texture = -1;
        for (std::size_t i = 0; i < faces_.size(); ++i) {
            const int texture = face_textures_[i];
            if (texture != current_texture) {
                owners.renderer.captureTexture(textures_[static_cast<std::size_t>(texture)]);
                current_texture = texture;
            }
            owners.renderer.renderTexturedPoly(faces_[i], render_flags);
        }
    }
    owners.renderer.enableFaceCapture(true);
}

void CBodyPart::renderAttachedModels(const SActorRenderOwners &owners) {
    for (SBodyPartModel &attached : attached_models_) {
        owners.renderer.applyScaledTransform(attached.euler_angles, &attached.position_offset);
        attached.model.prepareForRendering(0.0F, CKeyFramedModelInstance::kModelsOwnFlags,
                                           owners.renderer, owners.set);
        owners.renderer.matrixPop();
    }
}

// See-through geometry waits for the transparent pass, but casts its shadow with the rest.
bool CBodyPart::drawIfVisible(const SActorRenderOwners &owners, bool with_attached_models) {
    owners.set.setDisableDirectionalLighting(dont_use_normals_);
    is_visible_ = renderIfBoxVisible(owners, [this, &owners, with_attached_models] {
        if (!transparent_geometry_ || owners.renderer.isShadowPass() != 0) {
            renderGeometry(owners, kOpaqueFlags);
        }
        if (with_attached_models) {
            renderAttachedModels(owners);
        }
    });
    owners.set.setDisableDirectionalLighting(false);
    return is_visible_;
}

// In the backdrop already, it asks to be drawn only for its fires.
// nocedit 0x004194b0
// nocturne 0x004161a0
// bw1 0x00418fc0
// bw2 0x00415b60
// bw3 0x00414bd0
int CBodyPart::renderOpaque(const SActorRenderOwners &owners) {
    if (background_ == EBodyPartBackground::kDrawn) {
        return static_cast<int>(is_visible_ && !fires_.empty());
    }
    return static_cast<int>(drawIfVisible(owners, true));
}

// Lying still, carried by nobody and too short to swing, it goes into the backdrop with the first
// camera set up, never to move again. A partial pass doesn't bake one still waiting (the decomp's
// NOCTURNE_AUTHENTIC_BODY_PART_BAKE). The stakes in it aren't drawn there.
// deferred: staying out of the backdrop in a netplay session, where each machine's camera would
//   decide it (the decomp's NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions
// deferred: BW3's flag that keeps one from being drawn at all, with BW3's actors that set it
// nocedit 0x00419610
// nocturne 0x00416300
// bw1 0x00419130
// bw2 0x00415cd0
// bw3 0x00414d40
void CBodyPart::renderBackground(int layer_flag, const SActorRenderOwners &owners) {
    const bool can_bake = layer_flag != 0 && physics_box_.getValidity() == 0;
    if (background_ == EBodyPartBackground::kNotDrawn) {
        if (!can_bake || carrier_ != nullptr || getAllowedMeleeAttackTypes() != 0) {
            return;
        }
        background_ = EBodyPartBackground::kWaiting;
        classes_.getConsole().printf(std::format("{} going into background\n", getActorName()));
    }
    if (background_ == EBodyPartBackground::kWaiting && !can_bake) {
        return;
    }
    background_ = EBodyPartBackground::kDrawn;
    drawIfVisible(owners, false);
}

// nocedit 0x00419740
// nocturne 0x00416430
// bw1 0x00419280
// bw2 0x00415e10
// bw3 0x00414e90
int CBodyPart::renderTransparent(const SActorRenderOwners &owners) {
    if (!is_visible_ || (background_ == EBodyPartBackground::kDrawn && fires_.empty())) {
        return 0;
    }
    if (transparent_geometry_) {
        owners.set.setDisableDirectionalLighting(dont_use_normals_);
        setupRenderState(owners.renderer);
        static_cast<void>(owners.renderer.setRenderAlpha(kOpaqueAlpha));
        renderGeometry(owners, static_cast<int>(kSeeThroughFlags));
        restoreRenderState(owners.renderer);
        owners.set.setDisableDirectionalLighting(false);
    }
    for (const SBodyPartFire &fire : fires_) {
        fire.flame->renderTransparent(owners);
    }
    return 1;
}

} // namespace nocturne::core
