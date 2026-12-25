#include "core/hero/hero.h"

#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorset.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/deathstate.h"
#include "core/charactr/healthbarmode.h"
#include "core/enemy/enemy.h"
#include "core/game/game.h"
#include "core/gun/gun.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herotask.h"
#include "core/mobster/mobster.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "engine/package/gamecontent.h"

#include <array>
#include <cstddef>
#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 12;
// The versions that first held the motion state, the parts, grabber and hit points, all of
// CCharacter's fields, how the hero is steered, its inventory, what it was on the way to, its
// task and its gas mask.
constexpr int kMotionVersion = 2;
constexpr int kPartsVersion = 3;
constexpr int kCharacterVersion = 4;
constexpr int kControlVersion = 5;
constexpr int kInventoryVersion = 6;
constexpr int kInteractionVersion = 7;
constexpr int kTaskVersion = 9;
constexpr int kGasMaskVersion = 12;
// The versions that dropped a second grabber, that held the keys as a count, and that dropped
// the names of the keys, which came in the version that dropped the grabber.
constexpr int kNoSecondGrabberVersion = 8;
constexpr int kKeyCountVersion = 10;
constexpr int kNoKeyNamesVersion = 11;
constexpr int kKeyNameCount = 32;
// A hero's own cylinder, 6 units tall.
constexpr CCharacter::SCollisionCylinder kHeroCylinder{.radius = 0.9F, .bottom = 1.6F, .top = 6.0F};
constexpr float kHeroGroundProbeRadius = 0.6F;
// The states a skeleton is held in, whichever side the grabber is on, or one for each.
constexpr std::string_view kGrabbedState = "GETGRABBED";
constexpr std::string_view kGrabbedFrontState = "GETGRABBED_FRONT";
constexpr std::string_view kGrabbedBackState = "GETGRABBED_BACK";
// A hero is always near enough a hero to move.
constexpr CCharacter::SDetectionRange kHeroDetectionRange{.min = 1e6F, .max = 1e6F};
// closestEnemy's distance when it finds none, the most points an actor gives to aim at, and how
// much more a difference in height counts than one across.
constexpr float kNoEnemyDistance = 9999.9F;
constexpr std::size_t kMaxTargetPoints = 10;
constexpr double kHeightWeight = 2.0;
// The gun every hero starts with.
constexpr std::string_view kDefaultWeaponName = "Your_weapon";
constexpr int kDefaultWeaponRounds = 100;

} // namespace

// nocedit 0x004f2120
constinit const CDemonActorType CHero::kType =
    makeActorType("CHero", &CCharacter::kType, nullptr, kVersion);

// deferred: the path map and input, and the defaults the constructor gives aiming, nearby actor,
//   target and flame fields, with the steps that read them
// deferred: a hero breaking out of a non-scripted grab after 1.5 s held, steered through STAND
//   into GETGRABBED, then ESCAPEGRAB or PUSHOFF, released once neither is blended in, with fire
//   consumed while held (the decomp's hero_grab.h nocturne_hero_grab_escape), with
//   CColonel::process, CGabriella::process, CHaystack::process, CIcePick::process,
//   CMoloch::process, CScat::process and CSvetlana::process
// deferred: a sentinel carrying a grabbed hero to its claws through CCharacter::moveAndCollide,
//   where the original writes the position through walls and out of the level (the decomp's
//   hero_grab.h nocturne_grab_carry_move), with CSentinel::attractActorToward
// deferred: a player hero's use_item spending a selected health item, and the health bar's timer
//   ticking (the decomp's hero_items.h nocturne_hero_items_process), with CColonel::process,
//   CGabriella::process, CHaystack::process, CIcePick::process, CMoloch::process,
//   CScat::process and CSvetlana::process
// deferred: a player hero at zero hit points that reads alive and no longer wants DIE or DEAD
//   jumped into DIE (the decomp's hero_death.h nocturne_hero_check_death), with
//   CColonel::process, CGabriella::process, CHaystack::process, CIcePick::process,
//   CScat::process and CSvetlana::process
// deferred: the Stranger's landing damage for a player hero: (speed - 20) * 5 from 20 units/s
//   and fatal over 100, none in god mode or with damage off (the decomp's hero_fall.h
//   nocturne_hero_fall_move), with CColonel::process, CGabriella::process, CHaystack::process,
//   CIcePick::process and CScat::process
// deferred: cold breath for a player hero standing idle in fog under 32 degrees (the decomp's
//   hero_breath.h), with CCharacter::processSmoking, CColonel::process, CGabriella::process,
//   CHaystack::process, CIcePick::process and CScat::process
// deferred: what a player hero may hold by class (the Stranger anything, Gabriella guns, ammo,
//   dynamite and the Baron, the rest health items, keys and plain items for all) and weapons not
//   in hand put back in the inventory each frame (the decomp's hero_weapon.h), with CInventory's
//   items
// deferred: each network player's own flashlight switch, beam, lens glow, goggles flag and
//   battery drain, another hero's beam giving way when the dynamic lights are full (the decomp's
//   hero_light.h), with CNetGame and the weapons' lights
// deferred: the light button toggling a player Gabriella's, Scat's or the Colonel's gun light by
//   the Stranger's rules: only while the selected weapon takes a light, drawing it when switched
//   on with the weapon away, and off with a click on holstering (the decomp's gun_flashlight.h),
//   with CNetGame::applySimFrameHistory
// The inventory starts in the description view where the game's [hud.inventory] says, as BW1's
// and BW3's constructors set it. It carries what it takes, and starts with its own gun.
// nocedit 0x004f2340
CHero::CHero(CActor &classes)
    : CCharacter(classes), classes_(classes), path_map_(classes.getPathMaps()),
      inventory_(classes.getGame().getContent().inventory_detail_view.value_or(false), this) {
    setHealthBarMode(EHealthBarMode::kWhenHurt);
    setCollisionCylinder(kHeroCylinder);
    setGroundProbeRadius(kHeroGroundProbeRadius);
    setDetectionRange(kHeroDetectionRange);
    CHero::createDefaultWeapon();
}

// A pistol named Your_weapon with 100 rounds, in an emptied inventory, and held. The original
// made it by class name, and asked addItem to say what was found, which it says only to the
// local hero; a hero being made isn't him yet.
// deferred: BW2's and BW3's, which give none, the inventory only emptied, with BW2's and BW3's
//   heroes
// nocedit 0x004f2a30
// nocturne 0x004b4dd0
// bw1 0x004eafd0
void CHero::createDefaultWeapon() {
    inventory_.initialize(classes_);
    auto gun = std::make_unique<CGun>(classes_);
    CGun &weapon = *gun;
    weapon.setActorName(kDefaultWeaponName);
    static_cast<void>(inventory_.addItem(std::move(gun), false));
    inventory_.selectWeapon(nullptr, CInventory::kAnyWeaponGroup, 1);
    weapon.setAmmoCount(kDefaultWeaponRounds);
}

// The model is found before the character is set up, and so found twice.
// nocedit 0x004f2540
void CHero::setup() {
    getModel().preCache();
    CCharacter::setup();
    invincibility_timer_ = 0.0F;
    inventory_.setupItems();
}

// A hero is met as every actor is, but not while invincible.
// deferred: nor in god mode, with the god mode cheat
// nocedit 0x004f2580
// nocturne 0x004b4910
// bw1 0x004eaa70
// bw2 0x004ce500
// bw3 0x004d2720
int CHero::testCylinderCollision(SCollisionReturnInfo *collision_info, float tolerance) {
    return isInvincible() ? 0 : CDemonActor::testCylinderCollision(collision_info, tolerance);
}

// deferred: nor in god mode, with the god mode cheat
// nocedit 0x004f25c0
// nocturne 0x004b4950
// bw1 0x004eaab0
// bw2 0x004ce540
// bw3 0x004d2760
int CHero::testLineIntersection(common::CVector3f *line_start, common::CVector3f *line_end,
                                common::CVector3f *out_intersection_point) {
    return isInvincible()
               ? 0
               : CDemonActor::testLineIntersection(line_start, line_end, out_intersection_point);
}

// deferred: BW2's hero, whom one kind of its enemies can't have, with CBasicEnemy
// deferred: BW3's hero, whom its bugs can't have, with BW3's bugs
// nocedit 0x004f2880
// nocturne 0x004b4c10
// bw1 0x004ead90
// bw2 0x004ce9d0
// bw3 0x004d2a80
int CHero::isGrabbable(CDemonActor * /*grabber*/) {
    return 1;
}

void CHero::clearLadderToClimb() {
    ladder_to_climb_ = nullptr;
}

void CHero::clearObjectToPickUp() {
    object_to_pick_up_ = nullptr;
}

void CHero::setGasMaskState(EGasMaskState gas_mask_state) {
    gas_mask_state_ = gas_mask_state;
}

void CHero::clearPushLeverAndLadder() {
    pushed_object_ = nullptr;
    lever_to_pull_ = nullptr;
    ladder_to_climb_ = nullptr;
}

// What the hero was heading for and what it carried go, as a mission ends. The original also
// forgot the actor it was near and its target, which the hero doesn't keep yet.
// deferred: every key taken from the inventory, and the weapon put away, with
//   CInventory::removeMatchingKeys and each hero's drawWeapon
// nocedit 0x004f3b20
// bw1 0x004ec570
// bw2 0x004d02e0
// bw3 0x004d4410
void CHero::reset() {
    door_to_open_ = nullptr;
    object_to_pick_up_ = nullptr;
    clearPushLeverAndLadder();
    forgetGrabAndCarried();
}

// The original also took the hero off the mission's heroes, which the mission does here as it
// destroys one.
// nocedit 0x004f2470
// bw1 0x004ea980
// bw2 0x004ce3d0
// bw3 0x004d2620
CHero::~CHero() = default;

// Before version 4 a hero held only CDemonActor's fields of CCharacter's, with the motion state
// from 2 and the parts, grabber and hit points from 3. The keys, and their names, are read and
// dropped.
// nocedit 0x004f2610
void CHero::archive(CActorArchive &actor_archive) {
    const int saved_version = actor_archive.getSavedVersion(kType);
    if (saved_version < kCharacterVersion) {
        archiveDemonActorFields(actor_archive);
        if (saved_version >= kMotionVersion) {
            actor_archive.archiveMotionState(getModel(), "motion state");
        }
        if (saved_version >= kPartsVersion) {
            actor_archive.archivePartStatus(getModel(), "partStatus");
            archiveGrabbedBy(actor_archive);
            archiveHitPoints(actor_archive);
        }
        return;
    }
    CCharacter::archive(actor_archive);
    actor_archive.archiveMotionState(getModel(), "motion state");
    actor_archive.archivePartStatus(getModel(), "partStatus");
    if (saved_version < kNoSecondGrabberVersion) {
        archiveGrabbedBy(actor_archive);
        clearGrabbedType();
    }
    if (saved_version >= kControlVersion) {
        actor_archive.archiveEnum(control_type_, "controlType");
    }
    if (saved_version >= kInteractionVersion) {
        archiveInteractionTargets(actor_archive);
        actor_archive.archiveActor(pushed_object_, "pushedObject");
    }
    if (saved_version == kKeyCountVersion) {
        int keys = 0;
        actor_archive.archiveInteger(keys, "keys");
    }
    if (saved_version >= kNoSecondGrabberVersion && saved_version < kNoKeyNamesVersion) {
        for (int i = 0; i < kKeyNameCount; ++i) {
            std::string key_name;
            actor_archive.archiveString(key_name, std::format("keyNameList[{}]", i));
        }
    }
    if (saved_version >= kTaskVersion) {
        actor_archive.archiveEnum(ai_task_, "AITask");
    }
    if (saved_version >= kGasMaskVersion) {
        actor_archive.archiveEnum(gas_mask_state_, "isWearingGasMask");
    }
    if (saved_version < kInventoryVersion) {
        return;
    }
    if (actor_archive.isWriting()) {
        inventory_.save(actor_archive);
    } else {
        inventory_.load(actor_archive);
    }
}

void CHero::archiveInteractionTargets(CActorArchive &actor_archive) {
    actor_archive.archiveActor(object_to_pick_up_, "objectToPickUp");
    actor_archive.archiveActor(door_to_open_, "doorToOpen");
    actor_archive.archiveActor(lever_to_pull_, "leverToPull");
    actor_archive.archiveActor(ladder_to_climb_, "ladderToClimb");
}

CInventory &CHero::getInventory() {
    return inventory_;
}

bool CHero::isFlashlightOn() const {
    return false;
}

SPlayerInput &CHero::getPlayerInput() {
    return player_input_;
}

EHeroControlType CHero::getControlType() const {
    return control_type_;
}

CDemonActor *CHero::getObjectToPickUp() const {
    return object_to_pick_up_;
}

CDemonActor *CHero::getDoorToOpen() const {
    return door_to_open_;
}

CDemonActor *CHero::getLeverToPull() const {
    return lever_to_pull_;
}

CDemonActor *CHero::getLadderToClimb() const {
    return ladder_to_climb_;
}

CDemonActor *CHero::getPushedObject() const {
    return pushed_object_;
}

EHeroTask CHero::getAiTask() const {
    return ai_task_;
}

// nocedit 0x004f2870
// nocturne 0x004b4c00
// bw1 0x004ead80
// bw2 0x004ce9c0
// bw3 0x004d2a70
CPathMap *CHero::getPathMap() {
    return &path_map_;
}

// nocedit 0x004f2890
// nocturne 0x004b4c20
// bw1 0x004eada0
// bw2 0x004cea00
// bw3 0x004d2aa0
int CHero::canBeGrabbed(CDemonActor * /*grabber*/, int grab_type) {
    return grab_type != kOrdinaryGrab || hasMotionState(kGrabbedState) ? 1 : 0;
}

// A skeleton posed apart for each side is grabbed from the front by a grabber ahead of it.
// dropped: BW1-3's notes on the console of who grabs it
// nocedit 0x004f28d0
// nocturne 0x004b4c70
// bw1 0x004eadf0
// bw2 0x004cea50
// bw3 0x004d2af0
int CHero::getGrabbed(CDemonActor *grabber, int grab_type) {
    if (grab_type == kOrdinaryGrab) {
        if (!hasMotionState(kGrabbedState)) {
            return 0;
        }
        std::string_view state = kGrabbedState;
        if (hasMotionState(kGrabbedFrontState)) {
            common::CVector3f there = grabber->getLocation().position;
            common::CVector3f local;
            worldToLocalPoint(&local, &there);
            state = local.z <= 0.0F ? kGrabbedBackState : kGrabbedFrontState;
        }
        getModel().setDesiredStateByName(state, true);
    }
    setGrabbedBy(grabber, grab_type);
    return 1;
}

bool CHero::hasMotionState(std::string_view state_name) {
    const CMotionList *motions = getModel().getMotionList();
    return motions != nullptr && motions->findStateIndex(state_name, false) >= 0;
}

// A hero being grabbed is stood up, then let go of; one whose model isn't loaded is only let go
// of. The original also checked the hero was still a live actor. BW1 also printed who had held
// it.
// nocedit 0x004f29b0
// nocturne 0x004b4d50
// bw1 0x004eaf20
// bw2 0x004ceb80
// bw3 0x004d2c20
void CHero::releaseFromGrab() {
    CDeformableModelInstance &model = getModel();
    if (const CMotionList *motions = model.getMotionList(); motions != nullptr) {
        const int grabbed = motions->findStateIndex(kGrabbedState, false);
        if (grabbed >= 0 && model.getStateBlendWeight(grabbed) > 0.0F) {
            model.setDesiredStateByName("STAND", true);
        }
    }
    CCharacter::releaseFromGrab();
}

// nocedit 0x004f3930
// nocturne 0x004b5cd0
// bw1 0x004ec320
// bw2 0x004d0090
// bw3 0x004d4200
void CHero::setAiTask(EHeroTask ai_task) {
    ai_task_ = ai_task;
    player_input_ = {};
}

void CHero::setControlType(EHeroControlType control_type) {
    control_type_ = control_type;
}

// A mobster in a car is passed over. The original also passed over vehicles, which the set's
// enemies never are. The squared distance is held to the 9999.9 the search starts at.
// unverified: BW1-3 round each difference to a float before squaring it, where nocedit keeps the
//   height's and depth's unrounded; which lands nearer the exact distance, with the machine-code
//   oracle
// nocedit 0x004f3960
// bw1 0x004ec350
// bw2 0x004d00c0
// bw3 0x004d4230
CEnemy *CHero::closestEnemy(float *out_distance) {
    *out_distance = kNoEnemyDistance;
    CEnemy *closest = nullptr;
    const common::CVector3f &here = getLocation().position;
    for (CEnemy *enemy : classes_.getSet().getEnemies()) {
        const auto *mobster = castToClass<CMobster>(enemy);
        if ((mobster != nullptr && mobster->getVehicle() != nullptr) ||
            enemy->getDeathState() != EDeathState::DEATH_STATE_ALIVE ||
            enemy->shouldIgnoreForTargeting() != 0) {
            continue;
        }
        std::array<common::CVector3f, kMaxTargetPoints> target_points{};
        if (enemy->getTargetPoints(target_points.data()) <= 0) {
            continue;
        }
        const common::CVector3f &there = enemy->getLocation().position;
        const auto across = common::CExtendedFloat(
            (common::CExtendedFloat(here.x) - common::CExtendedFloat(there.x)).toFloat());
        const common::CExtendedFloat height =
            (common::CExtendedFloat(here.y) - common::CExtendedFloat(there.y)) *
            common::CExtendedFloat(kHeightWeight);
        const common::CExtendedFloat depth =
            common::CExtendedFloat(here.z) - common::CExtendedFloat(there.z);
        const common::CExtendedFloat squared = (height * common::CExtendedFloat(height.toFloat())) +
                                               (across * across) +
                                               (depth * common::CExtendedFloat(depth.toFloat()));
        if (!(squared >= common::CExtendedFloat(*out_distance))) {
            *out_distance = squared.toFloat();
            closest = enemy;
        }
    }
    if (closest != nullptr) {
        *out_distance = common::CExtendedFloat(*out_distance).sqrt().toFloat();
    }
    return closest;
}

// To the shots of others' guns, which stop at a hero.
// nocedit 0x004f28a0
// nocturne 0x004b4c30
// bw1 0x004eadb0
// bw2 0x004cea10
// bw3 0x004d2ab0
int CHero::isInvulnerable() {
    return 1;
}

EGasMaskState CHero::getGasMaskState() const {
    return gas_mask_state_;
}

} // namespace nocturne::core
