#include "core/flame/flame.h"

#include "common/math/extendedfloat.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorset.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/dglobe/demonglobe.h"
#include "core/flame/flametype.h"
#include "engine/drender/demonrenderer.h"

#include <algorithm>
#include <memory>
#include <string>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// Of the class's fields, as save files write them.
constexpr int kVersion = 7;
constexpr int kLookVersion = 2;
constexpr int kOnEventVersion = 3;
constexpr int kOffEventVersion = 4;
constexpr int kStateVersion = 5;
constexpr int kFlickerVersion = 6;
constexpr int kBurnVersion = 7;
// The box's margin above and below the flame. The bottom's is a float, the top's a double.
constexpr float kBoxFloor = -0.1F;
constexpr double kBoxHeadroom = 0.1;
constexpr float kHalf = 0.5F;
// How near another flame's corona leaves a torch without one of its own.
constexpr double kNearbyCorona = 5.0;

} // namespace

// nocedit 0x004c9a30
constinit const CDemonActorType CFlame::kType =
    makeActorType("CFlame", &CDemonActor::kType, &CFlame::create, kVersion);

// Its animation starts at a frame drawn from the cosmetic stream, the enhanced game's fx door (the
// decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x004c9aa0
CFlame::CFlame(CActor &classes)
    : CDemonActor(classes), classes_(classes),
      animation_time_(classes.getCosmeticFloatFromRange(0.0F, kAnimationFrames)),
      which_flame_(EFlameType::kTorch) {
    setTransparent(true);
}

// The flip is drawn from the cosmetic stream, as the decomp's nocturne_rng_fx draws it, so
// netplay can't fall out of step over it (the decomp's NOCTURNE_AUTHENTIC_RNG).
// deferred: capturing every flame's eight frames, the torch's F, the candle's CAN and the other
//   three's BF, with CFlame::renderTransparent
// nocedit 0x004c9b90
void CFlame::setup() {
    CDemonActor::setup();
    texture_flipped_ = (classes_.getCosmeticRand() & 1) != 0;
}

bool CFlame::isTextureFlipped() const {
    return texture_flipped_;
}

// nocedit 0x00412690
CFlame::~CFlame() = default;

// nocedit 0x004c9a90
const CDemonActorType &CFlame::getActorType() const {
    return kType;
}

// nocedit 0x004c9a60
// bw1 0x004b7a00
// bw2 0x0049f150
// bw3 0x004a5980
std::unique_ptr<CDemonActor> CFlame::create(CActor &classes) {
    return std::make_unique<CFlame>(classes);
}

// The original saves the off event under the on event's description too.
// nocedit 0x004cac60
// bw2 0x004a0460
void CFlame::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveVector(flame_size_, "flameSize");
    const int version = actor_archive.getSavedVersion(kType);
    if (version >= kLookVersion) {
        actor_archive.archiveEnum(which_flame_, "whichFlame");
        actor_archive.archiveFloat(globe_scalar_, "globeScalar");
    }
    if (version >= kOnEventVersion) {
        actor_archive.archiveString(on_event_, "onEvent");
    }
    if (version >= kOffEventVersion) {
        actor_archive.archiveString(off_event_, "onEvent");
    }
    if (version >= kStateVersion) {
        actor_archive.archiveFlag(flame_state_, "flameState");
    }
    if (version >= kFlickerVersion) {
        actor_archive.archiveFloat(intensity_, "intensity");
        actor_archive.archiveFloat(randomness_, "randomness");
    }
    if (version >= kBurnVersion) {
        actor_archive.archiveFlag(burn_hero_, "burnHero");
        actor_archive.archiveFlag(burn_enemy_, "burnEnemy");
    }
}

// From the first backdrop on, the transparent pass keeps the visibility tested here. Nothing is
// tested in the shadow pass, and a flame draws its corona only when this backdrop says so.
// unverified: the x87 rounding of the size's length and the distance to another corona, not run
//   against nocedit's own code
// nocedit 0x004caa80
// bw1 0x004b8ac0
// bw2 0x004a0210
// bw3 0x004a6a50
void CFlame::renderBackground(int layer_flag, const SActorRenderOwners &owners) {
    corona_ = false;
    tests_visibility_ = false;
    if (owners.renderer.isShadowPass() != 0 || layer_flag == 0) {
        return;
    }
    is_visible_ = renderIfBoxVisible(owners, [] {});
    corona_ = is_visible_ && drawsCorona();
}

// The size's length and each distance are summed and rooted at the x87's precision. Of each
// distance, the x87 squares the stored float but for y and z, which it multiplies by their exact
// differences.
bool CFlame::drawsCorona() const {
    const CExtendedFloat width(flame_size_.x);
    const CExtendedFloat height(flame_size_.y);
    const CExtendedFloat depth(flame_size_.z);
    if (!(((height * height) + (width * width) + (depth * depth)).sqrt() > CExtendedFloat(1.0)) ||
        !(globe_scalar_ > 0.0F) || which_flame_ != EFlameType::kTorch) {
        return false;
    }
    const common::CVector3f &here = getLocation().position;
    return std::ranges::none_of(classes_.getSet().getActors(), [&here](const CDemonActor *actor) {
        const auto *other = castToClass<CFlame>(actor);
        if (other == nullptr || !other->corona_) {
            return false;
        }
        const common::CVector3f &there = other->getLocation().position;
        const CExtendedFloat dx((CExtendedFloat(here.x) - CExtendedFloat(there.x)).toFloat());
        const CExtendedFloat dy = CExtendedFloat(here.y) - CExtendedFloat(there.y);
        const CExtendedFloat dz = CExtendedFloat(here.z) - CExtendedFloat(there.z);
        const CExtendedFloat squared =
            (dy * CExtendedFloat(dy.toFloat())) + (dx * dx) + (dz * CExtendedFloat(dz.toFloat()));
        return squared.sqrt() < CExtendedFloat(kNearbyCorona);
    });
}

bool CFlame::hasCorona() const {
    return corona_;
}

// The size's length, by the globe scalar, at the x87's precision.
bool CFlame::queuesGlobe() const {
    const CExtendedFloat width(flame_size_.x);
    const CExtendedFloat height(flame_size_.y);
    const CExtendedFloat depth(flame_size_.z);
    return ((depth * depth) + (width * width) + (height * height)).sqrt() *
               CExtendedFloat(globe_scalar_) >
           CExtendedFloat(1.0);
}

const CDemonGlobe &CFlame::getGlobe() const {
    return globe_;
}

// A lit flame, outside the shadow pass, tests its box until a backdrop has, and returns whether it
// is visible; a visible one whose size by its globe scalar passes one queues its globe. The
// original also drew the editor's selected flame's corona and drew unlit flames while the mission
// is in the editor, which the game never is.
// deferred: each flame but the light-only one's sprite, turned to face the eye, once or, with the
//   eye pitched past 45 degrees, three times a sixth of a turn apart, faded by the fog at its place
//   and its type, then the candle's glow (the renderer's getCameraRotationFixed,
//   applyDirectTransform and getCameraRotationRadians), with CFlame::setup's capture of the frames
// deferred: the editor's selected flame's corona (CDemonGlobe::renderCoronaTextured), with the
//   editor's mission mode
// nocedit 0x004ca110
// bw1 0x004b8100
// bw2 0x0049f850
// bw3 0x004a6090
int CFlame::renderTransparent(const SActorRenderOwners &owners) {
    if (!flame_state_ || owners.renderer.isShadowPass() != 0) {
        return 0;
    }
    if (tests_visibility_) {
        is_visible_ = renderIfBoxVisible(owners, [] {});
    }
    if (is_visible_ && queuesGlobe()) {
        classes_.getSet().addQueuedCoronaGlobe(globe_);
    }
    return is_visible_ ? 1 : 0;
}

// nocedit 0x004cac00
// bw1 0x004b8c90
// bw2 0x004a03e0
// bw3 0x004a6c20
CBoundingBox3D *CFlame::getBoundingBox(CBoundingBox3D *out_box) {
    out_box->min = {.x = -flame_size_.x * kHalf, .y = kBoxFloor, .z = -flame_size_.z * kHalf};
    const common::CExtendedFloat top =
        common::CExtendedFloat(flame_size_.y) + common::CExtendedFloat(kBoxHeadroom);
    out_box->max = {.x = flame_size_.x * kHalf, .y = top.toFloat(), .z = flame_size_.z * kHalf};
    return out_box;
}

// nocedit 0x004cad80
ECollisionType CFlame::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kNone;
}

// nocedit 0x004caa70
void CFlame::hide() {
    is_visible_ = false;
}

const common::CVector3f &CFlame::getFlameSize() const {
    return flame_size_;
}

EFlameType CFlame::getFlameType() const {
    return which_flame_;
}

float CFlame::getGlobeScalar() const {
    return globe_scalar_;
}

void CFlame::setFlameSize(const common::CVector3f &flame_size) {
    flame_size_ = flame_size;
}

void CFlame::setGlobeScalar(float globe_scalar) {
    globe_scalar_ = globe_scalar;
}

const std::string &CFlame::getOnEvent() const {
    return on_event_;
}

const std::string &CFlame::getOffEvent() const {
    return off_event_;
}

bool CFlame::isFlameOn() const {
    return flame_state_;
}

float CFlame::getIntensity() const {
    return intensity_;
}

float CFlame::getRandomness() const {
    return randomness_;
}

bool CFlame::burnsHero() const {
    return burn_hero_;
}

bool CFlame::burnsEnemies() const {
    return burn_enemy_;
}

bool CFlame::isVisible() const {
    return is_visible_;
}

float CFlame::getAnimationTime() const {
    return animation_time_;
}

} // namespace nocturne::core
