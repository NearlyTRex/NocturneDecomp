#include "core/gun/gun.h"

#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/actor/actorsounds.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/ammo/ammotype.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/crate/crate.h"
#include "core/dmodel/keyframedmodels.h"
#include "core/fire/fireeffects.h"
#include "core/flamecan/flamecan.h"
#include "core/game/game.h"
#include "core/glass/glass.h"
#include "core/trigger/trigger.h"
#include "core/weapon/weaponspecs.h"
#include "engine/package/gamecontent.h"

#include <memory>
#include <numbers>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;
constexpr float kBoltVelocity = 50.0F;
// What a shot does where the game's weapons don't say.
constexpr float kDamageMin = 10.0F;
constexpr float kDamageMax = 15.0F;
constexpr float kDismemberChance = 0.15F;
constexpr float kSecondsBetweenShots = 0.333F;
constexpr float kGore = 0.4F;
// How hard a shot pushes who it hits.
constexpr float kPush = 10.0F;
// How far behind the muzzle a shot starts, and the most it meets.
constexpr float kBehindMuzzle = 1.5F;
constexpr int kMostMet = 4;
constexpr float kFlashBelowMuzzle = 0.125F;
constexpr common::CVector3f kShellVelocity{.x = 3.0F, .y = 3.0F, .z = -4.0F};
// The most a shell's way out turns, an eighth of a half turn.
constexpr float kShellTurn = std::numbers::pi_v<float> / 8.0F;

// The point a share of the way along the line from it.
common::CVector3f moveAlong(const common::CVector3f &from, const common::CVector3f &way,
                            float share) {
    return {.x = from.x + (way.x * share),
            .y = from.y + (way.y * share),
            .z = from.z + (way.z * share)};
}

} // namespace

// nocedit 0x004f0280
constinit const CDemonActorType CGun::kType =
    makeActorType("CGun", &CWeapon::kType, &CGun::create, kVersion);

// One shot a press, going on through the first character it hits, at 50 units a second. The
// original also zeroed is_spread_weapon, which nothing reads.
// deferred: fire_cooldown, zeroed, with CGabriella::process, which reads it
// deferred: BW2's, which loads it with 6 rounds, with BW2's weapons
// nocedit 0x004f02f0
// nocturne 0x004b2760
CGun::CGun(CActor &classes) : CWeapon(classes) {
    setModelName("gat.kfm");
    setFireMode(EFireMode::kSingle);
    setCanPenetrate(true);
    setBoltVelocity(kBoltVelocity);
}

// nocedit 0x004f0b50
CGun::~CGun() = default;

// nocedit 0x004f02e0
const CDemonActorType &CGun::getActorType() const {
    return kType;
}

// nocedit 0x004f02b0
// bw1 0x004e85a0
// bw2 0x004cbd20
// bw3 0x004d0f30
std::unique_ptr<CDemonActor> CGun::create(CActor &classes) {
    return std::make_unique<CGun>(classes);
}

// deferred: glass that can break shattering, and stopping the shot when it can't, with
//   CGlass::checkBreakableCondition and CGlass::shatter; a crate bursting, with CCrate::explode;
//   and a flame can lit, with CFlameCan::ignite. Each quits naming it until then
// nocedit 0x004f0350
// nocturne 0x004b27c0
// bw1 0x004e8630
// bw2 0x004cbdc0
// bw3 0x004d0fc0
int CGun::fire() {
    const CActor &classes = getClasses();
    common::CVector3f in_gun;
    getMuzzlePoint(&in_gun);
    common::CVector3f muzzle;
    localToWorldPoint(&muzzle, &in_gun);
    if (CWeapon::fire() == 0) {
        classes.getSounds().playActorSound(this, "45-dry-!.wav", muzzle);
        return 0;
    }
    const bool let_off = shoot(muzzle);
    classes.getSet().init();
    if (!let_off) {
        setAmmoCount(getAmmoCount() + 1);
        return 0;
    }
    classes.getFireEffects().createMuzzleFlash(
        {.x = muzzle.x, .y = muzzle.y - kFlashBelowMuzzle, .z = muzzle.z}, getOrientationMatrix());
    classes.getSounds().playActorSound(this, "45.wav", muzzle);
    setFireCooldownTimer(getWeaponNumber(classes.getGame().getContent(), *this,
                                         &engine::SWeaponSpec::seconds_between_shots,
                                         kSecondsBetweenShots));
    throwShell();
    return 1;
}

bool CGun::shoot(const common::CVector3f &muzzle) {
    IActorSet &set = getClasses().getSet();
    common::CVector3f along{.x = 0.0F, .y = 0.0F, .z = getBoltVelocity()};
    common::CVector3f shot;
    transformVector(&shot, &along);
    const common::CVector3f target = moveAlong(muzzle, shot, 1.0F);
    const common::CVector3f origin = moveAlong(muzzle, shot, -kBehindMuzzle / getBoltVelocity());
    set.init();
    set.setRayType(ERayType::kShot);
    set.ignore(this);
    if (CDemonActor *carrier = getCarrier()) {
        set.ignore(carrier);
    }
    for (int met = 0; met < kMostMet; ++met) {
        const float reached = set.raycast(origin, target);
        if (reached < 0.0F || reached > 1.0F) {
            return true;
        }
        const EShotResult result = strike(set.getCollisionActor(), met == 0);
        if (result != EShotResult::GoesOn) {
            return result == EShotResult::Stops;
        }
    }
    return true;
}

// The dead are met as the set's geometry is.
CGun::EShotResult CGun::strike(CDemonActor *target, bool first) {
    if (auto *character = castToClass<CCharacter>(target);
        character != nullptr && character->getDeathState() == EDeathState::DEATH_STATE_ALIVE) {
        return strikeCharacter(*character, first);
    }
    if (isOfClassHash(target, CGlass::kType.name_hash)) {
        quitNotPorted("CGlass", "checkBreakableCondition");
    }
    if (auto *trigger = castToClass<CTrigger>(target)) {
        strikeTrigger(*trigger);
        return EShotResult::GoesOn;
    }
    if (isOfClassHash(target, CCrate::kType.name_hash)) {
        quitNotPorted("CCrate", "explode");
    }
    if (isOfClassHash(target, CFlameCan::kType.name_hash)) {
        quitNotPorted("CFlameCan", "ignite");
    }
    const IActorSet &set = getClasses().getSet();
    getClasses().getFireEffects().createBulletImpact(
        set.getImpactPosition(), set.getCollisionNormal(), set.getCollisionGroundType(), target);
    return EShotResult::Stops;
}

CGun::EShotResult CGun::strikeCharacter(CCharacter &character, bool first) {
    if (character.isInvulnerable() != 0) {
        return first ? EShotResult::Refused : EShotResult::Stops;
    }
    IActorSet &set = getClasses().getSet();
    const common::CVector3f ray = moveAlong(set.getRayTarget(), set.getRayOrigin(), -1.0F);
    common::CVector3f impact = set.getImpactPosition();
    SDamageInfo damage;
    damage.hit_part_index = set.getCollisionPart();
    damage.damage_amount = getDamage();
    damage.gore_multiplier = kGore;
    damage.impact_point = moveAlong({}, ray, kPush / ray.length());
    character.worldToLocalPoint(&damage.impact_direction, &impact);
    damage.ammo_type = getAmmoType();
    damage.dismember_prob =
        getWeaponNumber(getClasses().getGame().getContent(), *this,
                        &engine::SWeaponSpec::dismember_chance, kDismemberChance);
    damage.damage_type = EDamageType::kAttackBullet;
    damage.attacker = this;
    damage.wielder = getCarrier();
    character.processDamage(&damage);
    if (!canPenetrate()) {
        return EShotResult::Stops;
    }
    set.ignore(&character);
    return EShotResult::GoesOn;
}

void CGun::strikeTrigger(CTrigger &trigger) {
    trigger.onProjectileHit();
    if (trigger.acceptsDamageFrom(this)) {
        trigger.applyDamage(getDamage());
    }
    getClasses().getSet().ignore(&trigger);
}

// Out to the right, up and back, a little off at random.
void CGun::throwShell() {
    CActor &classes = getClasses();
    const float pitch = classes.getRandomFloatFromRange(-kShellTurn, kShellTurn);
    const float yaw = classes.getRandomFloatFromRange(-kShellTurn, kShellTurn);
    common::CMatrix3x3f turn;
    turn.buildRotationMatrix({.x = pitch, .y = yaw, .z = 0.0F});
    common::CVector3f in_gun = turn.transformVector(kShellVelocity);
    common::CVector3f velocity;
    transformVector(&velocity, &in_gun);
    classes.getFireEffects().createShell(getLocation().position, getOrientation(), velocity,
                                         classes.getKeyFramedModels().loadModel("gatbullet.kfm"));
}

// deferred: BW1's shots doing twice the damage in its point-and-click controls, with that control
//   mode
// nocedit 0x004f0b20
// nocturne 0x004b2fc0
// bw1 0x004e8ef0
// bw2 0x004cc680
// bw3 0x004d1880
float CGun::getDamage() {
    const engine::SGameContent &content = getClasses().getGame().getContent();
    if (getAmmoType() == EAmmoType::kBlanks && areBlanksHarmless(content, *this)) {
        return 0.0F;
    }
    const float least =
        getWeaponNumber(content, *this, &engine::SWeaponSpec::damage_min, kDamageMin);
    const float most =
        getWeaponNumber(content, *this, &engine::SWeaponSpec::damage_max, kDamageMax);
    return getClasses().getRandomFloatFromRange(least, most);
}

} // namespace nocturne::core
