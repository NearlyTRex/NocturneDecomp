#include "core/fire/muzzleflash.h"

#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/render/renderstate.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorset.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fire/fireeffects.h"
#include "core/set/demonset.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"

#include <array>
#include <cstdint>
#include <numbers>

namespace nocturne::core {
namespace {

constexpr int kFrames = 2;
constexpr int kLastFrame = 1;
// Half a light, reaching 8 units.
constexpr int kLight = 0x8000;
constexpr float kReach = 8.0F;
constexpr std::uint8_t kCoronaIntensity = 32;
constexpr float kWholeTurn = 2.0F * std::numbers::pi_v<float>;
constexpr std::array<float, 3> kCrossedTurns{0.0F, std::numbers::pi_v<float> / 2.0F,
                                             std::numbers::pi_v<float> / 4.0F};
// How strongly it is added to the screen: this, and at random up to the spread more.
constexpr int kLeastAlpha = 0x1800;
constexpr int kAlphaSpread = 0x3fff;
constexpr int kModelFlags = static_cast<int>(common::kRenderTextured | common::kRenderBlend |
                                             common::kRenderDepthTest | common::kRenderSourceAlpha);

} // namespace

// nocedit 0x004c1940
// nocturne 0x00484e10
// bw1 0x004af340
// bw2 0x004969a0
// bw3 0x0049a390
void CMuzzleFlash::init(const common::CVector3f &position,
                        const common::CMatrix3x3f &rotation_matrix, IActorSet &set) {
    light_.setPosition(position);
    light_.setIntensityMultiplier(kLight);
    light_.setIntensity(kCoronaIntensity);
    light_.precomputeAttenuation(kReach);
    light_.setCoronaMode(EGlobeCorona::kWithHalos);
    set.addCoronaGlobe(light_);
    position_ = position;
    rotation_ = rotation_matrix.getEulerAngles();
    frames_remaining_ = kFrames;
}

// nocedit 0x004c1a00
// nocturne 0x00484ed0
// bw1 0x004af400
// bw2 0x00496a60
// bw3 0x0049a450
void CMuzzleFlash::process(IFireEffects &effects) {
    if (!isLit()) {
        return;
    }
    --frames_remaining_;
    if (isInLastFrame()) {
        effects.createDefaultSmoke(position_);
    }
}

// The draws are cosmetic, the enhanced game's fx door (the decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x004c1a30
// nocturne 0x00484f00
// bw1 0x004af430
// bw2 0x00496a90
// bw3 0x0049a480
void CMuzzleFlash::render(const SActorRenderOwners &owners, CKeyFramedModelInstance &model,
                          CActor &classes) const {
    if (frames_remaining_ != kFrames) {
        return;
    }
    engine::CDemonRenderer &renderer = owners.renderer;
    renderer.processCameraRelativeVertex(position_);
    renderer.applyScaledTransform(rotation_, nullptr);
    renderer.applyScaledTransform({.z = classes.getCosmeticFloatFromRange(0.0F, kWholeTurn)},
                                  nullptr);
    owners.set.setFullLight(true);
    renderer.setBlendMode(engine::C3d::kAdditiveBlend);
    static_cast<void>(
        renderer.setRenderAlpha((classes.getCosmeticRand() & kAlphaSpread) + kLeastAlpha));
    for (const float turn : kCrossedTurns) {
        renderer.applyScaledTransform({.z = turn}, nullptr);
        model.prepareForRendering(0.0F, kModelFlags, renderer, owners.set);
        renderer.matrixPop();
    }
    owners.set.setFullLight(false);
    renderer.matrixPop();
    renderer.matrixPop();
    renderer.setBlendMode(engine::C3d::kMixedBlend);
}

void CMuzzleFlash::putOut() {
    frames_remaining_ = 0;
}

bool CMuzzleFlash::isLit() const {
    return frames_remaining_ > 0;
}

bool CMuzzleFlash::isInLastFrame() const {
    return frames_remaining_ == kLastFrame;
}

const common::CVector3f &CMuzzleFlash::getPosition() const {
    return position_;
}

const common::CVector3f &CMuzzleFlash::getRotation() const {
    return rotation_;
}

} // namespace nocturne::core
