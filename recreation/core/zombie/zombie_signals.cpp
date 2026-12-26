#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/door/door.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"
#include "core/hero/herosteering.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/zombie/zombie.h"
#include "engine/console/console.h"

#include <format>
#include <optional>
#include <string>

// What the signals of a zombie's motions have it do.

namespace nocturne::core {
namespace {

constexpr int kPickUpSignal = 2;
constexpr int kGrabSignal = 5;
constexpr int kBiteSignal = 10;
constexpr int kTossSignal = 12;
constexpr int kBangDoorSignal = 13;
constexpr int kFallSignal = 101;
constexpr int kDigOrEatSignal = 666;

common::CVector3f getWorldCentre(CDemonActor &actor) {
    CBoundingBox3D box;
    common::CVector3f centre = actor.getBoundingBox(&box)->getCentre();
    common::CVector3f there;
    actor.localToWorldPoint(&there, &centre);
    return there;
}

} // namespace

void CZombie::advanceMotion(float delta_time) {
    float remaining = delta_time * getSpeed();
    while (0.0F < remaining) {
        actOnSignal(getModel().advance(remaining));
    }
}

void CZombie::actOnSignal(int signal) {
    switch (signal) {
    case kPickUpSignal:
        takeUpTarget();
        break;
    case kGrabSignal:
        grabVictim();
        break;
    case kBiteSignal:
        biteVictim();
        break;
    case kTossSignal:
        toss();
        break;
    case kBangDoorSignal:
        bangDoor();
        break;
    case kFallSignal:
        say("fall-?.wav");
        break;
    case kDigOrEatSignal:
        digOrEat();
        break;
    default:
        static_cast<void>(processMotion(signal));
    }
}

void CZombie::takeUpTarget() {
    // How long the thing takes to come into its hand.
    constexpr float kTakeSeconds = 0.2F;
    CDemonActor *target = pickup_target_;
    pickup_target_ = nullptr;
    if (target == nullptr || !hasPickupHand()) {
        return;
    }
    pickupObjectNow(kRightHand, target, kTakeSeconds);
    classes_.getConsole().printf(std::format("{} picked up {} using hand {}\n", getActorName(),
                                             target->getActorName(), kRightHand));
}

// A victim within its arms, with nothing between them, that lets itself be; otherwise it chases on.
void CZombie::grabVictim() {
    CCharacter *victim = getVictimCharacter();
    if (victim == nullptr || !isInArms(*victim) || isBlockedFrom(*victim) ||
        victim->getGrabbed(this, kOrdinaryGrab) == 0) {
        resetChaseState();
    }
}

bool CZombie::isInArms(const CCharacter &victim) {
    constexpr float kMostAcross = 1.0F;
    common::CVector3f embrace{.z = 1.3F};
    common::CVector3f at;
    localToWorldPoint(&at, &embrace);
    const common::CVector3f &there = victim.getLocation().position;
    return lengthOf({.x = at.x - there.x, .y = 0.0F, .z = at.z - there.z}) <= kMostAcross;
}

bool CZombie::isBlockedFrom(CCharacter &victim) {
    common::CVector3f up{.y = 4.0F};
    common::CVector3f from;
    localToWorldPoint(&from, &up);
    const common::CVector3f &there = victim.getLocation().position;
    IActorSet &set = classes_.getSet();
    set.init();
    set.ignore(this);
    set.ignore(&victim);
    const bool blocked = set.testLineOcclusion(from, {.x = there.x, .y = from.y, .z = there.z});
    set.init();
    return blocked;
}

// Half a zombie, without a waist, holds nothing: it bites a victim near its head.
bool CZombie::canBite(CCharacter &victim, const common::CVector3f &head) {
    constexpr float kMostAcross = 1.5F;
    if (parts_[kWaist] >= 0) {
        return victim.getGrabber() == this;
    }
    const common::CVector3f &there = victim.getLocation().position;
    return lengthOf({.x = head.x - there.x, .y = 0.0F, .z = head.z - there.z}) <= kMostAcross;
}

// Its victim is let go of once it dies.
void CZombie::biteVictim() {
    constexpr float kLeastHarm = 15.0F;
    constexpr float kMostHarm = 25.0F;
    constexpr double kGore = 2.5;
    constexpr double kDropsPerGore = 0.25;
    CCharacter *victim = getVictimCharacter();
    const common::CVector3f head = getBoneWorldPosition(bones_.head);
    if (victim == nullptr || !canBite(*victim, head)) {
        resetChaseState();
        return;
    }
    SDamageInfo damage;
    damage.damage_amount = classes_.getRandomFloatFromRange(kLeastHarm, kMostHarm);
    damage.attacker = this;
    damage.wielder = this;
    victim->processDamage(&damage);
    if (0.0F < damage.damage_amount) {
        const double drops = static_cast<double>(damage.damage_amount) * kGore * kDropsPerGore;
        classes_.getGoreEffects().spawnBloodBurst(head, std::nullopt, common::truncateToInt(drops),
                                                  EBloodType::kRed);
    }
    if (victim->getDeathState() != EDeathState::DEATH_STATE_ALIVE) {
        victim->releaseFromGrab();
        resetChaseState();
    }
    say("ghoul-eat-?.wav");
}

void CZombie::toss() {
    constexpr float kTossSpeed = 27.0F;
    constexpr float kTossUp = 5.0F;
    CDemonActor *missile = getHeldObject();
    if (missile == nullptr) {
        return;
    }
    classes_.getConsole().printf(
        std::format("{} tossing {}\n", getActorName(), missile->getActorName()));
    const common::CVector3f way = aim(*missile);
    common::CVector3f thrown{
        .x = way.x * kTossSpeed, .y = (way.y * kTossSpeed) + kTossUp, .z = way.z * kTossSpeed};
    dropCarriedObject(kRightHand, &thrown);
    say("zom-h0?.wav");
}

common::CVector3f CZombie::aim(CDemonActor &missile) {
    constexpr common::CVector3f kAhead{.z = 1.0F};
    CCharacter *victim = getVictimCharacter();
    if (victim == nullptr) {
        return kAhead;
    }
    const common::CVector3f from = getWorldCentre(missile);
    const common::CVector3f to = getWorldCentre(*victim);
    common::CVector3f way{.x = to.x - from.x, .y = to.y - from.y, .z = to.z - from.z};
    const float length = lengthOf(way);
    if (length <= 0.0F) {
        return kAhead;
    }
    common::CVector3f local;
    inverseTransformVector(&local, &way);
    const float share = 1.0F / length;
    return {.x = local.x * share, .y = local.y * share, .z = local.z * share};
}

// The door gives a little.
void CZombie::bangDoor() {
    constexpr float kGive = 0.3F;
    if (target_door_ == nullptr) {
        return;
    }
    target_door_->setSwingRange(kGive);
    std::string sound = "zombie-bang-door?.wav";
    static_cast<void>(target_door_->playSound(sound.data()));
    target_door_ = nullptr;
}

void CZombie::digOrEat() {
    constexpr int kDrops = 3;
    classes_.getGoreEffects().spawnBloodBurst(getBoneWorldPosition(bones_.head), std::nullopt,
                                              kDrops, EBloodType::kRed);
    say(classes_.randomChance(0.5F) == 0 ? "ghoul-dig-?.wav" : "ghoul-eat-?.wav");
}

} // namespace nocturne::core
