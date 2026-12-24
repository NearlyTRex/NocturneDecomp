#include "core/bodypart/bodypart.h"

#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/actorphysicsbox.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/damageinfo.h"
#include "core/event/eventconditions.h"
#include "core/flame/flame.h"
#include "core/gore/goreeffects.h"
#include "core/location.h"

#include <cmath>
#include <cstddef>
#include <memory>
#include <numbers>
#include <span>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 5;
// Seconds it falls for before it is stopped where it is: new, and dropped from the hand.
constexpr float kNewFallTime = 5.0F;
constexpr float kDroppedFallTime = 10.0F;
constexpr float kWeight = 5.0F;
constexpr std::size_t kFewestVertices = 3;
// What a hero can do with one: carry it in the hand.
constexpr int kCarried = 3;
// Dropped, it turns head over heels, one and a half turns a second.
constexpr float kDroppedSpin = std::numbers::pi_v<float> * 3.0F;
// The chance each frame that it bleeds while it moves.
constexpr float kBleedChance = 0.08F;
// Its flames' width, height and depth, which they die down from in their last seconds.
constexpr common::CVector3f kFlameSize{.x = 1.5F, .y = 3.0F, .z = 1.5F};
constexpr float kDyingDownTime = 5.0F;
constexpr float kDyingDownRate = 0.2F;

} // namespace

// nocedit 0x00418de0
constinit const CDemonActorType CBodyPart::kType =
    makeActorType("CBodyPart", &CDemonActor::kType, &CBodyPart::create, kVersion);

// nocedit 0x00419010
// nocturne 0x00415d20
// bw1 0x00418b40
// bw2 0x004156e0
// bw3 0x00414750
CBodyPart::CBodyPart(CActor &classes)
    : CDemonActor(classes), classes_(classes), physics_timer_(kNewFallTime) {}

// nocedit 0x00419130
// nocturne 0x00415e40
// bw1 0x00418c70
// bw2 0x00415800
// bw3 0x00414880
CBodyPart::~CBodyPart() = default;

// nocedit 0x00418fd0
// nocturne 0x00415cf0
// bw1 0x00418b10
// bw2 0x004156b0
// bw3 0x00414720
std::unique_ptr<CDemonActor> CBodyPart::create(CActor &classes) {
    return std::make_unique<CBodyPart>(classes);
}

// nocedit 0x00419000
// nocturne 0x00415d10
// bw1 0x00418b30
// bw2 0x004156d0
// bw3 0x00414740
const CDemonActorType &CBodyPart::getActorType() const {
    return kType;
}

// The original also had the renderer load its textures here (CDemonRenderer::captureTexture),
// which its first draw does.
// nocedit 0x00419810
// nocturne 0x00416500
// bw1 0x00419350
// bw2 0x00415ee0
// bw3 0x00414f60
void CBodyPart::setup() {
    CDemonActor::setup();
    if (transparent_geometry_ || !fires_.empty()) {
        setTransparent(true);
    }
}

// The original's setCounts, with counts of none.
// nocedit 0x004191d0
// nocturne 0x00415ee0
// bw1 0x00418d00
// bw2 0x00415890
// bw3 0x00414910
bool CBodyPart::destroyIfEmpty() {
    if (vertices_.size() >= kFewestVertices && !faces_.empty()) {
        return false;
    }
    setLifecycleState(EActorLifecycleState::kDestroyed);
    vertices_.clear();
    normals_.clear();
    faces_.clear();
    face_textures_.clear();
    bounding_box_ = {};
    return true;
}

// Drawn into the backdrop and lying still, it only burns. Else it bleeds as it falls or is
// carried, and falls until its time is up.
// deferred: BW3's kind of blow, a body part's own, with BW3's damage types
// nocedit 0x00419be0
// nocturne 0x004168d0
// bw1 0x00419740
// bw2 0x004162b0
// bw3 0x00415350
void CBodyPart::process(float delta_time) {
    if (destroyIfEmpty()) {
        return;
    }
    const bool falling = physics_box_.getValidity() != 0;
    if (background_ == EBodyPartBackground::kNotDrawn || falling) {
        if (carrier_ != nullptr || falling) {
            spawnGore();
        }
        if (carrier_ == nullptr) {
            fall(delta_time);
        }
    }
    processFires(delta_time);
}

void CBodyPart::fall(float delta_time) {
    physics_timer_ -= delta_time;
    if (physics_timer_ < 0.0F) {
        physics_box_.setValidity(0);
        physics_timer_ = 0.0F;
        return;
    }
    CLocation location = getLocation();
    const common::CVector3f was = location.position;
    physics_box_.process(delta_time, classes_.getSet().getGeometry());
    location.position = physics_box_.getPosition();
    setLocation(location);
    setOrientation(physics_box_.getOrientation());
    updateOrientationMatrix();
    harmWhatItHits(was);
}

// Faster than three units a second, whoever lies between where it was and where it is.
void CBodyPart::harmWhatItHits(const common::CVector3f &was) {
    const common::CVector3f &velocity = physics_box_.getLinearVelocity();
    const auto x = static_cast<double>(velocity.x);
    const auto y = static_cast<double>(velocity.y);
    const auto z = static_cast<double>(velocity.z);
    constexpr double kHarmfulSpeed = 3.0;
    if (!(std::sqrt((z * z) + (x * x) + (y * y)) > kHarmfulSpeed) ||
        classes_.getEvents().evaluateCondition("disableBodyPartDamage")) {
        return;
    }
    constexpr float kLeastDamage = 10.0F;
    constexpr float kMostDamage = 15.0F;
    SDamageInfo blow;
    blow.damage_amount = classes_.getRandomFloatFromRange(kLeastDamage, kMostDamage);
    blow.attacker = this;
    blow.wielder = this;
    classes_.getSet().notifyDamageListeners(was, getLocation().position, blow);
}

// nocedit 0x00419e10
// nocturne 0x00416b00
// bw1 0x00419940
// bw2 0x004164b0
// bw3 0x00415570
void CBodyPart::processFires(float delta_time) {
    if (fires_.empty()) {
        return;
    }
    fire_time_remaining_ -= delta_time;
    if (fire_time_remaining_ < 0.0F) {
        fires_.clear();
        fire_time_remaining_ = 0.0F;
        return;
    }
    const float scale =
        fire_time_remaining_ < kDyingDownTime ? fire_time_remaining_ * kDyingDownRate : 1.0F;
    for (SBodyPartFire &fire : fires_) {
        placeFire(fire);
        fire.flame->setFlameSize(
            {.x = scale * kFlameSize.x, .y = scale * kFlameSize.y, .z = scale * kFlameSize.z});
        fire.flame->process(delta_time);
    }
}

// The flame moved to its point on the part.
void CBodyPart::placeFire(SBodyPartFire &fire) {
    CLocation location = getLocation();
    localToWorldPoint(&location.position, &fire.local_position);
    fire.flame->setLocation(location);
}

// nocedit 0x0041ae50
// nocturne 0x00417b40
// bw1 0x0041ab20
// bw2 0x00417690
// bw3 0x00416750
void CBodyPart::addFire(const common::CVector3f &position) {
    if (fires_.size() >= kMaxFires) {
        return;
    }
    SBodyPartFire &fire = fires_.emplace_back(position, std::make_unique<CFlame>(classes_));
    placeFire(fire);
    fire.flame->setup();
    fire.flame->setGlobeScalar(0.0F);
    fire.flame->setFlameSize(kFlameSize);
    setTransparent(true);
    textures_.clear();
    textures_.push_back({.texture_name = "CHAR2.RAW"});
    face_textures_.assign(faces_.size(), 0);
    constexpr float kShortestFire = 12.0F;
    constexpr float kLongestFire = 20.0F;
    fire_time_remaining_ = classes_.getRandomFloatFromRange(kShortestFire, kLongestFire);
}

// The draw is cosmetic, the enhanced game's fx door (the decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x0041b1b0
// nocturne 0x00417eb0
// bw1 0x0041aef0
// bw2 0x00417a70
// bw3 0x00416b20
void CBodyPart::spawnGore() {
    if (classes_.isCosmeticChance(kBleedChance)) {
        classes_.getGoreEffects().spawnBloodParticles(getLocation().position, common::CVector3f{},
                                                      blood_type_);
    }
}

// nocedit 0x0041b070
// nocturne 0x00417d70
// bw1 0x0041ad40
// bw2 0x004178c0
// bw3 0x00416970
void CBodyPart::setupPhysicsBox() {
    if (!destroyIfEmpty()) {
        setupPhysicsBoxAround(physics_box_, *this, bounding_box_, kWeight);
    }
}

// Nothing meets it.
// nocedit 0x00419f50
// nocturne 0x00416c40
// bw1 0x00419aa0
// bw2 0x00416610
// bw3 0x004156d0
ECollisionType CBodyPart::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kNone;
}

// nocedit 0x00419f60
// nocturne 0x00416c50
// bw1 0x00419ab0
// bw2 0x00416620
// bw3 0x004156e0
CBoundingBox3D *CBodyPart::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = bounding_box_;
    return out_box;
}

// One in the backdrop can't leave it.
// nocedit 0x00419fa0
// nocturne 0x00416c90
// bw1 0x00419ae0
// bw2 0x00416650
// bw3 0x00415710
int CBodyPart::canPickup(CDemonActor * /*picker*/) {
    return background_ == EBodyPartBackground::kNotDrawn && !dont_pick_me_up_ ? kCarried : 0;
}

// nocedit 0x00419fc0
// nocturne 0x00416cb0
// bw1 0x00419b00
// bw2 0x00416670
// bw3 0x00415730
void CBodyPart::pickup(CDemonActor *carrier) {
    carrier_ = carrier;
}

// Without a velocity it falls from rest.
// nocedit 0x00419fd0
// nocturne 0x00416cc0
// bw1 0x00419b10
// bw2 0x00416680
// bw3 0x00415740
void CBodyPart::onDropped(common::CVector3f *drop_velocity) {
    carrier_ = nullptr;
    setupPhysicsBox();
    if (drop_velocity != nullptr) {
        physics_box_.setupVelocities(*drop_velocity, {.x = kDroppedSpin});
    }
    physics_timer_ = kDroppedFallTime;
}

// nocedit 0x0041a040
// nocturne 0x00416d30
// bw1 0x00419b80
// bw2 0x004166f0
// bw3 0x004157b0
CDemonActor *CBodyPart::getCarrier() {
    return carrier_;
}

// nocedit 0x0041b1f0
// nocturne 0x00417ef0
// bw1 0x0041af30
// bw2 0x00417ab0
// bw3 0x00416b60
int CBodyPart::getAllowedMeleeAttackTypes() {
    return background_ == EBodyPartBackground::kNotDrawn ? CDemonActor::getAllowedMeleeAttackTypes()
                                                         : 0;
}

// nocedit 0x0041b210
// nocturne 0x00417f10
// bw1 0x0041af50
// bw2 0x00417ad0
// bw3 0x00416b80
void CBodyPart::fillAttackDamageInfo(int attack_flags, SDamageInfo *out_damage_info,
                                     CDemonActor *victim) {
    constexpr float kLeastDamage = 5.0F;
    constexpr float kMostDamage = 15.0F;
    constexpr float kDismembers = 0.02F;
    CDemonActor::fillAttackDamageInfo(attack_flags, out_damage_info, victim);
    out_damage_info->damage_amount = classes_.getRandomFloatFromRange(kLeastDamage, kMostDamage);
    out_damage_info->dismember_prob = kDismembers;
}

void CBodyPart::setInitialVelocity(const common::CVector3f &initial_velocity) {
    initial_velocity_ = initial_velocity;
}

void CBodyPart::setBloodType(EBloodType blood_type) {
    blood_type_ = blood_type;
}

void CBodyPart::setBackground(EBodyPartBackground background) {
    background_ = background;
}

EBloodType CBodyPart::getBloodType() const {
    return blood_type_;
}

EBodyPartBackground CBodyPart::getBackground() const {
    return background_;
}

const common::CVector3f &CBodyPart::getInitialVelocity() const {
    return initial_velocity_;
}

const CBox &CBodyPart::getPhysicsBox() const {
    return physics_box_;
}

std::span<const SBodyPartModel> CBodyPart::getAttachedModels() const {
    return attached_models_;
}

std::span<const SBodyPartFire> CBodyPart::getFires() const {
    return fires_;
}

} // namespace nocturne::core
