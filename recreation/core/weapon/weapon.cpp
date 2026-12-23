#include "core/weapon/weapon.h"

#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actormission.h"
#include "core/actor/actorset.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/ammo/ammotype.h"
#include "core/box/actorphysicsbox.h"
#include "core/box/boundingbox3d.h"
#include "core/box/box.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/dlight/demonlight.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/inv/inventory.h"
#include "core/weapon/weaponstate.h"

#include <algorithm>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 7;
// A lying weapon whose box moves faster than this is still flying.
constexpr float kMaxPickupSpeed = 0.5F;
// The versions that first held who carries the weapon, its state and ammunition, and its clock,
// and the one that held a shown name.
constexpr int kCarriedVersion = 3;
constexpr int kStateVersion = 4;
constexpr int kNamedVersion = 5;
constexpr int kTimedVersion = 7;
// The flashlight's beam is tipped this far about its x axis from the weapon's turn, 20 degrees,
// and focused as a 32 mm lens.
constexpr float kBeamTilt = 0.3490658F;
constexpr float kFlashlightFocalLength = 32.0F;
// Below this charge the beam dims with it, to nothing at none.
constexpr float kDimmingCharge = 15.0F;
constexpr float kChargeToIntensity = 0.06666667F;
// The lens's globe: half a light at its centre, its corona's intensity, and its reach.
constexpr int kLensLight = 0x8000;
constexpr std::uint8_t kLensCoronaIntensity = 32;
constexpr float kLensReach = 3.0F;
// How long an empty weapon waits before it clicks again.
constexpr float kEmptyClickSeconds = 0.3F;
// How long a dropped weapon's physics moves it before it rests.
constexpr float kFallSeconds = 5.0F;

} // namespace

// nocedit 0x005ede40
constinit const CDemonActorType CWeapon::kType =
    makeActorType("CWeapon", &CDemonActor::kType, nullptr, kVersion);

// A flashlight can be lit on it; it is a gun firing automatically at 200 units a second. The
// original also zeroed is_spread_weapon, which nothing reads.
// deferred: fire_cooldown, zeroed, with CGabriella::process, which reads it
// deferred: the muzzle flash's colour, red, with CWeapon::renderAimBeam
// deferred: is_rendered, cleared, with CTommyGun::fire, which reads it
// deferred: BW1's, which leaves a weapon's collision on, with a check of what BW1's weapons meet
// deferred: BW3's, which also gives a weapon one round a shot, not from the hero's own stock, not
//   infinite, and its other added fields, with BW3's hero ammunition
// nocedit 0x005ede70
// bw2 0x005899d0
CWeapon::CWeapon(CActor &classes)
    : CDemonActor(classes), classes_(classes), model_(classes.getKeyFramedModels()) {
    setCollisionDisabled(true);
    model_.setModelName("gat.kfm");
}

// nocedit 0x005edf80
// bw2 0x00589ae0
CWeapon::~CWeapon() = default;

// deferred: clearing is_rendered, with CTommyGun::fire, which reads it
// nocedit 0x005edff0
void CWeapon::setup() {
    CDemonActor::setup();
    model_.preCache();
    setupPhysicsBox();
}

// deferred: is_rendered, set while drawn outside the shadow pass and cleared otherwise, with
//   CTommyGun::fire, which reads it
// nocedit 0x005ee030
// bw1 0x005ad680
// bw2 0x00589b90
// bw3 0x0057af80
int CWeapon::renderOpaque(const SActorRenderOwners &owners) {
    return static_cast<int>(renderModelIfBoxVisible(model_, 0.0F, owners));
}

// Not until its model is found: a weapon made and dropped into an inventory at once is left out
// of the physics. The original also checked the actor hadn't been deleted.
// nocedit 0x005ee740
// bw1 0x005ade40
// bw2 0x0058a2f0
// bw3 0x0057ba10
void CWeapon::setupPhysicsBox() {
    if (!model_.isModelFound()) {
        return;
    }
    CBoundingBox3D bounds;
    getBoundingBox(&bounds);
    setupPhysicsBoxAround(physics_box_, *this, bounds, weight_);
}

// The original read past the end of a model with no frames, which has no bounds here.
// nocedit 0x005ee0c0
// bw1 0x005ad730
// bw2 0x00589c40
// bw3 0x0057b120
CBoundingBox3D *CWeapon::getBoundingBox(CBoundingBox3D *out_box) {
    const std::span<const CBoundingBox3D> bounds = model_.getModelPtr().getFrameBounds();
    *out_box = bounds.empty() ? CBoundingBox3D{} : bounds.front();
    return out_box;
}

// A weapon's frame counts down the time before it can fire again. One lying around falls with its
// box's physics until its sim timer runs out, then rests. Its turn's matrix is brought up to date.
// While the local hero carries it with his flashlight on and it can take the light, it aims the
// flashlight, whose beam then lights the scene while it has any intensity.
// deferred: each network player's hero lighting his own beam (the decomp's hero_light.h,
//   NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions
// deferred: BW2's, which never aims or adds the flashlight from the weapon, with BW2's flashlight
// nocedit 0x005ee110
// nocturne 0x00554030
void CWeapon::process(float delta_time) {
    if (fire_cooldown_timer_ > 0.0F) {
        fire_cooldown_timer_ = std::max(fire_cooldown_timer_ - delta_time, 0.0F);
    }
    if (carried_by_actor_ == nullptr && weapon_state_ == EWeaponState::kLyingAround &&
        sim_timer_ > 0.0F) {
        sim_timer_ = std::max(sim_timer_ - delta_time, 0.0F);
        physics_box_.process(delta_time, getSet().getGeometry());
        CLocation location = getLocation();
        location.position = physics_box_.getPosition();
        setLocation(location);
        setOrientation(physics_box_.getOrientation());
    }
    updateOrientationMatrix();
    const CHero *local_hero = classes_.getMission().getLocalHero();
    if (local_hero == nullptr || carried_by_actor_ != local_hero || !local_hero->isFlashlightOn() ||
        !can_attach_light_) {
        return;
    }
    updateLighting();
    CDemonLight &flashlight = getSet().getFlashlight();
    if (flashlight.getVolumetricIntensity() > 0.0F) {
        getSet().addDynamicLight(flashlight);
    }
}

// nocedit 0x005ee670
common::CVector3f *CWeapon::getMuzzlePoint(common::CVector3f *out_point) {
    const common::CVector3f &top_front = model_.getModelPtr().getBounds().max;
    *out_point = {.x = 0.0F, .y = top_front.y, .z = top_front.z};
    return out_point;
}

// The original set the flashlight's reach to 32 every frame; it is the game's flashlight range,
// 32 unless the player chose Long.
// deferred: each network player's hero's own light, lens globe and switch (the decomp's
//   hero_light.h, NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions
// While the local hero's flashlight is on, the lens's globe lights what is within 3 of the
// muzzle at half a light, its corona drawn with the halos. The original kept one lens globe for
// every weapon; only the one carrying the flashlight adds it.
// deferred: its volumetric beam on, with the volumetric shafts that read it
// nocedit 0x005ee4a0
void CWeapon::updateLighting() {
    common::CVector3f muzzle;
    common::CVector3f world;
    localToWorldPoint(&world, getMuzzlePoint(&muzzle));
    CDemonLight &flashlight = getSet().getFlashlight();
    flashlight.setLightEnabled(true);
    flashlight.setPosition(world);
    const common::CVector3f &turn = getOrientation();
    common::CMatrix3x3f aim;
    aim.buildRotationMatrix({.x = turn.x + kBeamTilt, .y = turn.y, .z = turn.z});
    flashlight.setRotationMatrix(aim);
    flashlight.setMaxDistance(static_cast<float>(classes_.getGame().getFlashlightRange()));
    flashlight.setFocalLength(kFlashlightFocalLength);
    flashlight.setAntialiasingEnabled(true);
    float intensity = 1.0F;
    if (auto *hero = castToClass<CHero>(getCarrier())) {
        const float charge = hero->getInventory().getBatteryCharge();
        if (charge < kDimmingCharge) {
            intensity = charge * kChargeToIntensity;
        }
    }
    flashlight.setVolumetricIntensity(intensity);
    const CHero *local_hero = classes_.getMission().getLocalHero();
    if (local_hero == nullptr || !local_hero->isFlashlightOn()) {
        return;
    }
    lens_globe_.setPosition(world);
    lens_globe_.setIntensityMultiplier(kLensLight);
    lens_globe_.setIntensity(kLensCoronaIntensity);
    lens_globe_.precomputeAttenuation(kLensReach);
    lens_globe_.setCoronaMode(EGlobeCorona::kWithHalos);
    getSet().addCoronaGlobe(lens_globe_);
}

const CDemonGlobe &CWeapon::getLensGlobe() const {
    return lens_globe_;
}

// Version 5 held a shown name, which is read and dropped.
// nocedit 0x005ee250
// bw2 0x00589d60
void CWeapon::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveKeyframedModelInstance(model_, "modelName");
    const int saved_version = actor_archive.getSavedVersion(kType);
    if (saved_version >= kCarriedVersion) {
        actor_archive.archiveActor(carried_by_actor_, "carriedByActor");
    }
    if (saved_version >= kStateVersion) {
        actor_archive.archiveEnum(weapon_state_, "weaponState");
        actor_archive.archiveInteger(ammo_count_, "ammoCount");
        actor_archive.archiveEnum(ammo_type_, "ammoType");
    }
    if (saved_version == kNamedVersion) {
        std::string descriptive_name;
        actor_archive.archiveLocalizedString(descriptive_name, "descriptiveName");
    }
    if (saved_version >= kTimedVersion) {
        actor_archive.archiveFloat(sim_timer_, "simTimer");
    }
}

// A hero takes it into the inventory, and an ice pick, a hero too, or anyone else carries it off
// when it lies or hangs on its hook; not while it is held, or still flying from a throw.
// nocedit 0x005ee340
// bw1 0x005ad9a0
// bw2 0x00589e50
// bw3 0x0057b440
int CWeapon::canPickup(CDemonActor *picker) {
    const bool flying = weapon_state_ == EWeaponState::kLyingAround &&
                        physics_box_.getValidity() != 0 &&
                        physics_box_.getLocalLinearVelocity().length() > kMaxPickupSpeed;
    if (carried_by_actor_ != nullptr || flying) {
        return 0;
    }
    const int carried = std::to_underlying(EBoxPickupType::kCarry);
    if (isOfClass(picker, "CIcePick")) {
        return carried;
    }
    if (isOfClass(picker, "CHero")) {
        return std::to_underlying(EBoxPickupType::kInventory);
    }
    if (weapon_state_ == EWeaponState::kLyingAround || weapon_state_ == EWeaponState::kOnHook) {
        return carried;
    }
    return 0;
}

// nocedit 0x005ee490
CDemonActor *CWeapon::getCarrier() {
    return carried_by_actor_;
}

// nocedit 0x005ee3e0
// nocturne 0x00554300
// bw1 0x005ada50
// bw2 0x00589f00
// bw3 0x0057b4f0
void CWeapon::pickup(CDemonActor *carrier) {
    carried_by_actor_ = carrier;
}

// nocedit 0x005ee650
// nocturne 0x00554570
// bw1 0x005add60
// bw2 0x0058a210
// bw3 0x0057b800
void CWeapon::onPickup(CDemonActor *owner) {
    CDemonActor::onPickup(owner);
}

// Put back into the physics where it is, lying around, thrown at the given velocity if any; it
// falls for five seconds, then rests.
// nocedit 0x005ee3f0
// nocturne 0x00554310
// bw1 0x005ada60
// bw2 0x00589f10
// bw3 0x0057b500
void CWeapon::onDropped(common::CVector3f *drop_position) {
    carried_by_actor_ = nullptr;
    setupPhysicsBox();
    if (drop_position != nullptr) {
        physics_box_.setLinearVelocity(*drop_position);
    }
    setWeaponState(static_cast<int>(EWeaponState::kLyingAround));
    sim_timer_ = kFallSeconds;
}

// nocedit 0x005ee640
// nocturne 0x00554560
void CWeapon::setWeaponState(int weapon_state) {
    weapon_state_ = static_cast<EWeaponState>(weapon_state);
}

// nocedit 0x005ee860
// nocturne 0x00554780
void CWeapon::onFired() {}

// Empty, it can't fire again for 0.3 seconds, so a held fire button clicks at a rate rather than
// every frame; the original clicked every frame (the decomp's NOCTURNE_AUTHENTIC_INPUT_REPEAT).
// deferred: BW3's, which spends a shot's rounds from the carrying hero's mana or bullets, never
//   from an infinite weapon, with BW3's hero ammunition
// nocedit 0x005ee6e0
// nocturne 0x00554600
// bw1 0x005adde0
int CWeapon::fire() {
    if (ammo_count_ > 0) {
        --ammo_count_;
        return 1;
    }
    fire_cooldown_timer_ = kEmptyClickSeconds;
    return 0;
}

// deferred: BW3's, which also waits out a hero's mana lock, and with too little of the hero's
//   mana or bullets for a shot refuses, the mana's empty sound playing and a second's wait set,
//   with BW3's hero ammunition
// nocedit 0x005ee710
// nocturne 0x00554630
int CWeapon::isReadyToFire() {
    return static_cast<int>(fire_cooldown_timer_ == 0.0F);
}

// nocedit 0x005ee730
// nocturne 0x00554650
float CWeapon::getDamage() {
    return 0.0F;
}

// nocedit 0x005ee330
// nocturne 0x00554250
// bw1 0x005ad990
// bw2 0x00589e40
// bw3 0x0057b430
ECollisionType CWeapon::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kNone;
}

void CWeapon::setModelName(std::string_view filename) {
    model_.setModelName(filename);
}

const CKeyFramedModelInstance &CWeapon::getModel() const {
    return model_;
}

CKeyFramedModelInstance &CWeapon::getModel() {
    return model_;
}

EWeaponState CWeapon::getWeaponState() const {
    return weapon_state_;
}

int CWeapon::getAmmoCount() const {
    return ammo_count_;
}

EAmmoType CWeapon::getAmmoType() const {
    return ammo_type_;
}

float CWeapon::getSimTimer() const {
    return sim_timer_;
}

const CBox &CWeapon::getPhysicsBox() const {
    return physics_box_;
}

CBox &CWeapon::getPhysicsBox() {
    return physics_box_;
}

float CWeapon::getWeight() const {
    return weight_;
}

void CWeapon::setWeight(float weight) {
    weight_ = weight;
}

bool CWeapon::canAttachLight() const {
    return can_attach_light_;
}

void CWeapon::setCanAttachLight(bool can_attach_light) {
    can_attach_light_ = can_attach_light;
}

void CWeapon::setAmmoCount(int ammo_count) {
    ammo_count_ = ammo_count;
}

EWeaponType CWeapon::getWeaponType() const {
    return weapon_type_;
}

void CWeapon::setWeaponType(EWeaponType weapon_type) {
    weapon_type_ = weapon_type;
}

EFireMode CWeapon::getFireMode() const {
    return fire_mode_;
}

void CWeapon::setFireMode(EFireMode fire_mode) {
    fire_mode_ = fire_mode;
}

bool CWeapon::canPenetrate() const {
    return can_penetrate_;
}

void CWeapon::setCanPenetrate(bool can_penetrate) {
    can_penetrate_ = can_penetrate;
}

float CWeapon::getBoltVelocity() const {
    return bolt_velocity_;
}

void CWeapon::setBoltVelocity(float bolt_velocity) {
    bolt_velocity_ = bolt_velocity;
}

void CWeapon::setFireCooldownTimer(float seconds) {
    fire_cooldown_timer_ = seconds;
}

CActor &CWeapon::getClasses() const {
    return classes_;
}

float CWeapon::getFireCooldownTimer() const {
    return fire_cooldown_timer_;
}

} // namespace nocturne::core
