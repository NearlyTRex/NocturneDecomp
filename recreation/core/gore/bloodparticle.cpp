#include "core/gore/bloodparticle.h"

#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/fire/billboard.h"
#include "core/gore/goreeffects.h"
#include "core/set/demonset.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <cstddef>

namespace nocturne::core {
namespace {

constexpr float kReach = 0.1F;
constexpr std::size_t kCorners = 4;
// A surface facing up more than this, by its normal's y, is ground.
constexpr double kGroundNormal = 0.9;
// The pictures a row, from one to the next across or down the texture, and a picture's edges.
constexpr int kPicturesARow = 4;
constexpr int kPictureStep = 0x400000;
constexpr int kPictureNearEdge = 0x80000;
constexpr int kPictureFarEdge = 0x380000;

// The original drew each picture bottom up.
SBillboardTexture getPicture(int index) {
    const int left = (index % kPicturesARow) * kPictureStep;
    const int top = (index / kPicturesARow) * kPictureStep;
    return {.left = left + kPictureNearEdge,
            .right = left + kPictureFarEdge,
            .top = top + kPictureFarEdge,
            .bottom = top + kPictureNearEdge};
}

} // namespace

// nocedit 0x004ee3f0
CBloodParticle::CBloodParticle() = default;

// nocedit 0x004ee410
CBloodParticle::~CBloodParticle() = default;

// The picture's draw is cosmetic, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x004eb9a0
// nocturne 0x004ae070
// bw1 0x004e3e20
// bw2 0x004c7460
// bw3 0x004ccac0
void CBloodParticle::fill(const SBloodDrop &drop, CActor &classes) {
    drop_ = drop;
    picture_index_ = classes.getCosmeticInt(0, kPictureCount - 1);
}

// nocedit 0x004ebac0
// nocturne 0x004ae190
// bw1 0x004e3f40
// bw2 0x004c7580
// bw3 0x004ccbe0
void CBloodParticle::render(const SActorRenderOwners &owners) {
    if (drop_.texture == nullptr || !isPointOnScreen(owners, getPosition())) {
        return;
    }
    owners.renderer.captureTexture(*drop_.texture);
    renderAt(owners, getPosition(), kReach);
    for (const STailStep &step : getTail()) {
        renderAt(owners, step.position, kReach * step.scale);
    }
}

// The tail is fogged where the drop is.
void CBloodParticle::renderAt(const SActorRenderOwners &owners, const common::CVector3f &position,
                              float reach) const {
    engine::CDemonRenderer &renderer = owners.renderer;
    const SBillboardView view = getBillboardView(owners);
    renderer.processCameraRelativeVertex(position);
    renderer.applyDirectTransform(view.angles);
    placeBillboard(owners, reach, getPicture(picture_index_));
    owners.set.computeLighting(position.toFixed8(), view.normal, 0, kCorners);
    for (platform::SRenderVertex &corner : renderer.getVertexBuffer().first(kCorners)) {
        corner.r = common::fixedMultiply(corner.r, drop_.color.r);
        corner.g = common::fixedMultiply(corner.g, drop_.color.g);
        corner.b = common::fixedMultiply(corner.b, drop_.color.b);
    }
    static_cast<void>(renderer.setRenderAlpha(getShareThroughFog(owners, getPosition())));
    renderer.renderBlendedDirect(getBillboardPrimitive());
    renderer.matrixPop();
}

// deferred: BW3's drops of its fourth type leaving no splat, with whatever gives that type
// nocedit 0x004ec290
// nocturne 0x004ae900
// bw1 0x004e4730
// bw2 0x004c7da0
// bw3 0x004cd3f0
bool CBloodParticle::onCollision(const common::CVector3f &collision_normal, CActor &classes) {
    IGoreEffects &gore = classes.getGoreEffects();
    if (static_cast<double>(collision_normal.y) > kGroundNormal) {
        gore.createGroundBloodSplat(getPosition(), drop_.blood_type);
    } else {
        gore.createWallBloodSplat(getPosition(), collision_normal, drop_.blood_type);
    }
    return true;
}

EBloodType CBloodParticle::getBloodType() const {
    return drop_.blood_type;
}

int CBloodParticle::getPictureIndex() const {
    return picture_index_;
}

} // namespace nocturne::core
