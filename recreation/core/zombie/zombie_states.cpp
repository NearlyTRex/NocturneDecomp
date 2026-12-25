#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/actorset.h"
#include "core/actor/notported.h"
#include "core/chain/chain_functions.h"
#include "core/charactr/character.h"
#include "core/charactr/deathstate.h"
#include "core/event/eventconditions.h"
#include "core/hero/hero.h"
#include "core/hero/herosteering.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/zombie/zombie.h"
#include "core/zombie/zombiestates.h"
#include "engine/console/console.h"

#include <cmath>
#include <format>
#include <optional>

// What a zombie does in each of its states.

namespace nocturne::core {
namespace {

// How far off its victim it stands to grab it.
constexpr float kGrabReach = 1.3F;

} // namespace

bool CZombie::isFast() {
    return getModel().getMotionList()->findStateIndex("CHASE_2", false) == zombie::kFastChaseState;
}

// One that is fast chases one of three ways, always the fastest if it is set to.
// nocedit 0x005fca10
// nocturne 0x005624e0
// bw1 0x005bed80
// bw2 0x00599d00
// bw3 0x0058cc20
void CZombie::resetChaseState() {
    constexpr int kLastChase = 2;
    if (!isFast()) {
        sendTo(zombie::kChaseState);
    } else if (always_chase_fast_) {
        sendTo(zombie::kFastChaseState);
    } else {
        sendTo(zombie::kFirstChaseState + classes_.getRandomInt(0, kLastChase));
    }
}

void CZombie::raiseAlarm() {
    sayOnce(alert_sound_, female_ ? "f-zombie-alert?.wav" : "zom-a0?.wav");
}

void CZombie::turnOnDeadHero() {
    if (getVictimCharacter() != nullptr || !isFast()) {
        return;
    }
    CHero &hero = *classes_.getMission().getLocalHero();
    if (hero.getDeathState() != EDeathState::DEATH_STATE_ALIVE) {
        turnOn(hero);
    }
}

// Now and then it scratches, where its skeleton has the motion.
void CZombie::stand(float delta_time) {
    constexpr float kScratchesPerSecond = 0.125F;
    if (classes_.randomChance(delta_time * kScratchesPerSecond) != 0 &&
        getModel().getMotionList()->findMotionIndex("pickass", false) >= 0) {
        sendTo(zombie::kPickAssState);
        return;
    }
    if (updatePatrol(delta_time)) {
        resetChaseState();
    }
    updateVictim(delta_time);
    turnOnDeadHero();
    if (getVictimCharacter() != nullptr) {
        resetChaseState();
        raiseAlarm();
    }
}

void CZombie::chase(float delta_time) {
    const bool chasing = getVictimCharacter() != nullptr;
    updateVictim(delta_time);
    turnOnDeadHero();
    if (getVictimCharacter() == nullptr) {
        if (!updatePatrol(delta_time)) {
            sendTo(zombie::kStandState);
        }
    } else if (!chasing) {
        raiseAlarm();
        resetChaseState();
    } else {
        getModel().setAccumulatedRootMotion({});
        if (!processPickup(delta_time)) {
            closeIn();
        }
    }
}

// Beside its victim it attacks, once it has recovered from its last attack.
void CZombie::closeIn() {
    constexpr float kNearEnough = 1.1F;
    constexpr float kFacing = 0.34906584F;
    constexpr float kAttackSeconds = 0.8F;
    CCharacter &victim = *getVictimCharacter();
    CDemonActor *held = getHeldObject();
    common::CVector3f off{.z = held != nullptr && object_shape_ == EObjectShape::kClub
                                   ? getClubReach(*held)
                                   : kGrabReach};
    common::CVector3f there = victim.getLocation().position;
    if (walkToPoint(&there, victim.getPathMap(), &off, kNearEnough, kFacing) != 1) {
        tossFromAfar(victim);
        return;
    }
    const bool has_forearm = isPartShown(kLeftForearm) || isPartShown(kRightForearm);
    if (has_forearm && !isAttackCoolingDown() && victim.getGrabber() == nullptr) {
        sendTo(chooseAttack(victim));
        setAttackCooldown(kAttackSeconds);
    }
}

void CZombie::tossFromAfar(const CCharacter &victim) {
    constexpr float kFarthest = 20.0F;
    constexpr double kFacing = 0.261799387791667;
    if (object_shape_ != EObjectShape::kMissile || getHeldObject() == nullptr ||
        lengthOf(towards(*this, victim)) >= kFarthest ||
        !isFacing(victim.getLocation().position, kFacing)) {
        return;
    }
    classes_.getConsole().printf(std::format("{} tossing\n", getActorName()));
    sendTo(zombie::kTossState);
}

// What it holds it swings; a fast one eats the dead.
int CZombie::chooseAttack(CCharacter &victim) {
    if (getHeldObject() != nullptr) {
        return zombie::kSwingState;
    }
    if (!isFast() || victim.getDeathState() == EDeathState::DEATH_STATE_ALIVE) {
        return zombie::kGrabState;
    }
    return classes_.randomChance(0.5F) != 0 ? zombie::kFirstMunchState : zombie::kSecondMunchState;
}

// It strikes between its motion's first two markers, every frame until then.
std::optional<CZombie::SAttack> CZombie::swing() {
    constexpr float kStepRate = 0.3F;
    constexpr float kStrikeStart = 1.0F;
    constexpr float kStrikeEnd = 2.0F;
    CCharacter *victim = getVictimCharacter();
    if (victim == nullptr) {
        resetChaseState();
        return std::nullopt;
    }
    CDemonActor *club = getHeldObject();
    if (club == nullptr || victim->getDeathState() != EDeathState::DEATH_STATE_ALIVE ||
        victim->getGrabber() != nullptr) {
        classes_.getConsole().printf(std::format("{} gave up swing\n", getActorName()));
        resetChaseState();
        return std::nullopt;
    }
    const float along = getModel().frameToMarkerPosition();
    const bool strikes = kStrikeStart <= along && along <= kStrikeEnd;
    return SAttack{
        .reach = getClubReach(*club), .step_rate = kStepRate, .club = strikes ? club : nullptr};
}

// It keeps in reach until it holds its victim, and gives up on one something else holds.
std::optional<CZombie::SAttack> CZombie::grab() {
    constexpr float kStepRate = 3.0F;
    CCharacter *victim = getVictimCharacter();
    if (victim != nullptr && victim->getDeathState() == EDeathState::DEATH_STATE_ALIVE) {
        const CDemonActor *grabber = victim->getGrabber();
        if (grabber == nullptr) {
            return SAttack{.reach = kGrabReach, .step_rate = kStepRate};
        }
        if (grabber == this) {
            return std::nullopt;
        }
    }
    resetChaseState();
    return std::nullopt;
}

// Until a victim comes near.
void CZombie::eatJohn(float delta_time) {
    constexpr float kMostAcross = 3.0F;
    constexpr float kMostHeight = 2.0F;
    updateVictim(delta_time);
    const CCharacter *victim = getVictimCharacter();
    if (victim == nullptr) {
        return;
    }
    common::CVector3f way = towards(*this, *victim);
    const float height = std::abs(way.y);
    way.y = 0.0F;
    if (lengthOf(way) <= kMostAcross && height <= kMostHeight) {
        sendTo(zombie::kStandState);
    }
}

// On the local hero, until he lives again and it finds a victim.
void CZombie::munch(float delta_time) {
    if (classes_.getMission().getLocalHero()->getDeathState() != EDeathState::DEATH_STATE_ALIVE) {
        return;
    }
    updateVictim(delta_time);
    if (getVictimCharacter() != nullptr) {
        sendTo(zombie::kStandState);
    }
}

// Once its condition holds, it looks about once a second.
void CZombie::waitInGrave(float delta_time) {
    constexpr float kLookSeconds = 1.0F;
    constexpr float kMostHeight = 10.0F;
    if (!classes_.getEvents().evaluateCondition(rise_from_grave_condition_)) {
        return;
    }
    rise_delay_ -= delta_time;
    if (rise_delay_ >= 0.0F) {
        return;
    }
    rise_delay_ += kLookSeconds;
    for (CCharacter *prey : classes_.getSet().getCharacters()) {
        common::CVector3f way = towards(*this, *prey);
        const float height = std::abs(way.y);
        way.y = 0.0F;
        if (prey->isGrabbable(this) != 0 && height <= kMostHeight &&
            lengthOf(way) <= getGuardDistance()) {
            riseFromGrave();
            return;
        }
    }
}

// Out of it, it chases as far as any enemy.
void CZombie::riseFromGrave() {
    constexpr float kGuardDistance = 100.0F;
    classes_.getConsole().printf(std::format("{} rising from the grave\n", getActorName()));
    sendTo(zombie::kRiseState);
    if (grave_actor_ != nullptr) {
        quitNotPorted("CGrave", "startAnimation");
    }
    setGuardDistance(kGuardDistance);
}

// With a victim near, once it has room; without the room it waits again.
void CZombie::waitToGetUp(float delta_time) {
    constexpr float kFarthest = 8.0F;
    constexpr float kWaitSeconds = 3.0F;
    buried_timer_ -= delta_time;
    if (buried_timer_ > 0.0F) {
        return;
    }
    buried_timer_ = 0.0F;
    updateVictim(delta_time);
    const CCharacter *victim = getVictimCharacter();
    if (victim == nullptr) {
        return;
    }
    const common::CVector3f way = towards(*this, *victim);
    if (fastSqrt((way.z * way.z) + (way.x * way.x) + (way.y * way.y)) > kFarthest) {
        return;
    }
    if (hasRoomToRise()) {
        sendTo(zombie::kStandState);
    } else {
        buried_timer_ = kWaitSeconds;
        clearVictim();
    }
}

} // namespace nocturne::core
