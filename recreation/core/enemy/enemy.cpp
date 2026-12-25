#include "core/enemy/enemy.h"

#include "common/math/vector3i.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"

#include <string>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 10;
// Before this version CCharacter's fields weren't saved.
constexpr int kCharacterVersion = 4;
// The versions that first held each field, before CCharacter's were saved and after.
constexpr int kOldSpeedVersion = 2;
constexpr int kOldHitPointsVersion = 3;
constexpr int kRandomizeVersion = 5;
constexpr int kScriptVictimVersion = 6;
constexpr int kPatrolVersion = 7;
constexpr int kGuardVersion = 8;
constexpr int kVictimHeightVersion = 9;
constexpr int kVictimVersion = 10;
// How far an enemy's speed and its size along each axis, in 16.16, are from its kind's.
constexpr float kSlowestSpeed = 0.9F;
constexpr float kFastestSpeed = 1.1F;
constexpr int kScaleVariation = 0x1fff;

int drawScale(CActor &classes) {
    return classes.getRandomInt(-kScaleVariation, kScaleVariation) + CDemonActor::kUnitScale;
}

} // namespace

// nocedit 0x004a94d0
constinit const CDemonActorType CEnemy::kType =
    makeActorType("CEnemy", &CCharacter::kType, nullptr, kVersion);

// deferred: the special form, with CMimic::beginMorph, which gives it
// dropped: counting the enemies of its class attacking the hero, or the one netplay gives it to
//   chase (the decomp's nocturne_net_sim_target_for), CEnemy::countSameClassAttackingHero, which
//   nothing calls
// nocedit 0x004a9500
CEnemy::CEnemy(CActor &classes)
    : CCharacter(classes), classes_(classes),
      speed_(classes.getRandomFloatFromRange(kSlowestSpeed, kFastestSpeed)) {
    const int scale_x = drawScale(classes);
    const int scale_y = drawScale(classes);
    const int scale_z = drawScale(classes);
    setScale({.x = scale_x, .y = scale_y, .z = scale_z});
    setFootstepSoundCode("ene");
}

// nocedit 0x004125c0
// bw1 0x0040ed50
// bw2 0x0040f1c0
// bw3 0x0041aba0
CEnemy::~CEnemy() = default;

// nocedit 0x004a9650
void CEnemy::setup() {
    CCharacter::setup();
}

// A body left lying where it fell is drawn into the camera's backdrop.
// nocedit 0x004a9fa0
void CEnemy::renderBackground(int layer_flag, const SActorRenderOwners &owners) {
    if (!left_blood_pool_) {
        return;
    }
    if (layer_flag != 0) {
        setRenderActive(true);
    }
    CCharacter::renderBackground(layer_flag, owners);
}

// nocedit 0x004a9660
// bw1 0x004a0520
// bw2 0x00487ec0
void CEnemy::archive(CActorArchive &actor_archive) {
    const int version = actor_archive.getSavedVersion(kType);
    if (version < kCharacterVersion) {
        archiveDemonActorFields(actor_archive);
        if (version >= kOldSpeedVersion) {
            archiveSpeed(actor_archive);
        }
        if (version >= kOldHitPointsVersion) {
            archiveHitPoints(actor_archive);
            actor_archive.archiveFlag(left_blood_pool_, "poolMe");
        }
        return;
    }
    CCharacter::archive(actor_archive);
    archiveSpeed(actor_archive);
    actor_archive.archiveFlag(left_blood_pool_, "poolMe");
    if (version >= kRandomizeVersion) {
        actor_archive.archiveFlag(randomizable_, "randomizeMe");
    }
    if (version >= kScriptVictimVersion) {
        actor_archive.archiveActorOrMarker(script_victim_, kept_from_victims_, "scriptVictim");
    }
    if (version >= kPatrolVersion) {
        actor_archive.archiveString(patrol_name_pattern_, "patrolNamePattern");
    }
    if (version >= kGuardVersion) {
        archiveGuardDistance(actor_archive);
    }
    if (version >= kVictimHeightVersion) {
        actor_archive.archiveFloat(victim_height_, "victimHeight");
    }
    if (version >= kVictimVersion) {
        actor_archive.archiveActor(victim_, "victim");
    }
}

void CEnemy::archiveSpeed(CActorArchive &actor_archive) {
    actor_archive.archiveFloat(speed_, "speed");
}

void CEnemy::archiveGuardDistance(CActorArchive &actor_archive) {
    actor_archive.archiveFloat(guard_distance_, "guardDistance");
}

void CEnemy::setVictimHeight(float victim_height) {
    victim_height_ = victim_height;
}

void CEnemy::setPathsToNewTargets(bool paths_to_new_targets) {
    paths_to_new_targets_ = paths_to_new_targets;
}

bool CEnemy::isKeptFromVictims() const {
    return kept_from_victims_;
}

bool CEnemy::isInCombat() const {
    return in_combat_;
}

float CEnemy::getSpeed() const {
    return speed_;
}

bool CEnemy::hasLeftBloodPool() const {
    return left_blood_pool_;
}

bool CEnemy::isRandomizable() const {
    return randomizable_;
}

CDemonActor *CEnemy::getScriptVictim() const {
    return script_victim_;
}

const std::string &CEnemy::getPatrolNamePattern() const {
    return patrol_name_pattern_;
}

float CEnemy::getGuardDistance() const {
    return guard_distance_;
}

float CEnemy::getVictimHeight() const {
    return victim_height_;
}

CDemonActor *CEnemy::getVictim() const {
    return victim_;
}

CCharacter *CEnemy::getVictimCharacter() const {
    return castToClass<CCharacter>(victim_);
}

void CEnemy::clearVictim() {
    victim_ = nullptr;
}

void CEnemy::turnOn(CCharacter &victim) {
    victim_ = &victim;
}

void CEnemy::setGuardDistance(float guard_distance) {
    guard_distance_ = guard_distance;
}

void CEnemy::leaveBloodPool() {
    if (left_blood_pool_ || getStandingPlatform() != nullptr) {
        return;
    }
    classes_.getGoreEffects().createBloodPool(getBoneWorldPosition(kRootBone), EBloodType::kRed);
    left_blood_pool_ = true;
}

bool CEnemy::isAttackCoolingDown() const {
    return attack_cooldown_ > 0.0F;
}

void CEnemy::setAttackCooldown(float seconds) {
    attack_cooldown_ = seconds;
}

void CEnemy::passAttackCooldown(float delta_time) {
    if (isAttackCoolingDown()) {
        attack_cooldown_ -= delta_time;
    }
}

} // namespace nocturne::core
