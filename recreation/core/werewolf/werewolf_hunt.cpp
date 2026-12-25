#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actormission.h"
#include "core/actor/actorset.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/hero/hero.h"
#include "core/hero/herosteering.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/vecdir/vecdir.h"
#include "core/werewolf/werewolf.h"
#include "core/werewolf/werewolfstates.h"
#include "core/werewolf/werewolftype.h"
#include "engine/console/console.h"

#include <cmath>
#include <format>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// How near a claw or its jaw comes to strike, and in a jump.
constexpr float kStrikeRadius = 0.4F;
constexpr float kJumpStrikeRadius = 1.0F;
// A forest's fight goes round four phases: hunting for 10 seconds, then off to one of its two
// waypoints, twice over.
constexpr int kFirstRetreatPhase = 1;
constexpr int kSecondRetreatPhase = 3;
constexpr float kPhaseSeconds = 10.0F;

[[nodiscard]] CExtendedFloat distanceBetween(const CDemonActor &from, const CDemonActor &to) {
    return extendedLengthOf(towards(from, to));
}

[[nodiscard]] bool isBehind(CDemonActor &actor, const CDemonActor &other) {
    common::CVector3f there = other.getLocation().position;
    common::CVector3f local;
    actor.worldToLocalPoint(&local, &there);
    return local.z < 0.0F;
}

} // namespace

// Whatever it is doing, alive it strikes the local hero with its jaw and both claws; the blows of
// its attacks are for any other victim, but for the right claw's.
void CWerewolf::act(float delta_time, int state) {
    const bool hunts_hero = getVictim() == classes_.getMission().getLocalHero();
    if (hunts_hero && getDeathState() == EDeathState::DEATH_STATE_ALIVE) {
        SDamageInfo blow;
        for (const int bone : {bones_.jaw, bones_.right_finger, bones_.left_finger}) {
            drawBlow(blow);
            strikeFrom(bone, getSizeScale(), blow);
        }
    }
    switch (state) {
    case werewolf::kStandState:
    case werewolf::kStandOnFoursState:
        stand(delta_time, state);
        break;
    case werewolf::kWalkState:
    case werewolf::kWalkOnFoursState:
        chase(delta_time, state);
        break;
    case werewolf::kBiteState:
    case werewolf::kLeftClawState:
    case werewolf::kRightClawState:
    case werewolf::kJumpState:
        attack(state, hunts_hero);
        break;
    case werewolf::kDeadState:
        leaveBloodPool();
        break;
    case werewolf::kEatingState:
        getModel().setAccumulatedRootMotion({});
        break;
    default:
        break;
    }
}

// Its victim dead, it howls. A jump's three strikes share one blow, spent by the first to miss,
// and are followed by a bite.
void CWerewolf::attack(int state, bool hunts_hero) {
    SDamageInfo blow;
    if (!hunts_hero && state == werewolf::kJumpState) {
        drawBlow(blow);
        for (const int bone : {bones_.jaw, bones_.right_finger, bones_.left_finger}) {
            strikeFrom(bone, kJumpStrikeRadius, blow);
        }
    }
    if (state == werewolf::kRightClawState) {
        drawBlow(blow);
        strikeFrom(bones_.right_finger, kStrikeRadius, blow);
    } else if (!hunts_hero) {
        blow = {};
        drawBlow(blow);
        strikeFrom(state == werewolf::kLeftClawState ? bones_.left_finger : bones_.jaw,
                   kStrikeRadius, blow);
    }
    CCharacter *victim = getVictimCharacter();
    if (victim != nullptr && victim->getDeathState() != EDeathState::DEATH_STATE_ALIVE) {
        sendTo(werewolf::kHowlState);
    }
}

void CWerewolf::drawBlow(SDamageInfo &blow) {
    constexpr float kLeastHarm = 7.0F;
    constexpr float kMostHarm = 15.0F;
    blow.damage_amount = classes_.getRandomFloatFromRange(kLeastHarm, kMostHarm);
    blow.attacker = this;
    blow.wielder = this;
}

void CWerewolf::strikeFrom(int bone_index, float radius, SDamageInfo &blow) {
    common::CVector3f bone;
    getModel().getBoneCachedModelPosition(&bone, bone_index);
    common::CVector3f at;
    localToWorldPoint(&at, &bone);
    static_cast<void>(testAttackRadius(&at, radius, &blow));
}

// It patrols, or goes after a victim it finds, often with a howl. Chained to a trap, it stands up
// first.
void CWerewolf::stand(float delta_time, int state) {
    constexpr float kHowlChance = 0.4F;
    if (!updatePatrol(delta_time)) {
        updateVictim(delta_time);
        const CCharacter *victim = getVictimCharacter();
        if (victim == nullptr) {
            return;
        }
        if (isPastChain(*victim)) {
            clearVictim();
            return;
        }
        if (isTrapped() && state == werewolf::kStandOnFoursState) {
            sendTo(werewolf::kStandState);
            return;
        }
        if (classes_.randomChance(kHowlChance) != 0) {
            playHowl();
        }
    }
    sendTo(state == werewolf::kStandOnFoursState ? werewolf::kWalkOnFoursState
                                                 : werewolf::kWalkState);
}

void CWerewolf::chase(float delta_time, int state) {
    updateVictim(delta_time);
    CCharacter *victim = getVictimCharacter();
    if (victim == nullptr) {
        if (!updatePatrol(delta_time)) {
            sendTo(werewolf::kStandState);
        }
        return;
    }
    if (isPastChain(*victim)) {
        clearVictim();
        sendTo(werewolf::kStandState);
        return;
    }
    if (isTrapped() && state == werewolf::kWalkOnFoursState) {
        sendTo(werewolf::kStandState);
        return;
    }
    closeIn(chooseGoal(*victim), state);
    howl_cooldown_ -= delta_time;
    if (howl_cooldown_ < 0.0F) {
        playHowl();
    }
}

// A forest's heads for a waypoint in the phases it retreats, the next phase starting as it nears
// it; the others end with their time.
CDemonActor &CWerewolf::chooseGoal(CCharacter &victim) {
    constexpr float kAtWayPoint = 5.0F;
    if (werewolf_type_ != EWerewolfType::kForest) {
        return victim;
    }
    if (first_alpha_ == nullptr || second_alpha_ == nullptr) {
        common::displayErrorAndQuit("Alpha werewolf requires 2 waypoints");
    }
    classes_.getConsole().printf(std::format("Phase: {}, Timer: {:f}\n", phase_, phase_timer_));
    if (!isRetreating()) {
        if (phase_timer_ <= 0.0F) {
            startNextPhase();
        }
        return victim;
    }
    CDemonActor &waypoint = chooseWayPoint(victim);
    if (distanceBetween(*this, waypoint) < CExtendedFloat(kAtWayPoint)) {
        startNextPhase();
        phase_timer_ = kPhaseSeconds;
    }
    return waypoint;
}

// One behind its victim, the first if both are, or with neither the further from it.
CDemonActor &CWerewolf::chooseWayPoint(CCharacter &victim) {
    if (isBehind(victim, *first_alpha_)) {
        return *first_alpha_;
    }
    if (isBehind(victim, *second_alpha_)) {
        return *second_alpha_;
    }
    return distanceBetween(*second_alpha_, victim) < distanceBetween(*first_alpha_, victim)
               ? *first_alpha_
               : *second_alpha_;
}

bool CWerewolf::isRetreating() const {
    return werewolf_type_ == EWerewolfType::kForest &&
           (phase_ == kFirstRetreatPhase || phase_ == kSecondRetreatPhase);
}

void CWerewolf::startNextPhase() {
    ++phase_;
    if (phase_ > kSecondRetreatPhase) {
        phase_ = 0;
    }
}

// Beside it, it attacks one of three ways once it has recovered from its last attack.
void CWerewolf::closeIn(CDemonActor &goal, int state) {
    constexpr float kNearEnough = 0.5F;
    constexpr float kFacing = 0.17453292F;
    constexpr int kLastAttackChoice = 2;
    constexpr float kAttackSeconds = 1.0F;
    constexpr float kHowlChance = 0.6F;
    getModel().setAccumulatedRootMotion({});
    common::CVector3f there = goal.getLocation().position;
    common::CVector3f no_direction;
    if (walkToPoint(&there, goal.getPathMap(), &no_direction, kNearEnough, kFacing) < 1) {
        if (!isTrapped()) {
            approach(goal, state);
        }
        return;
    }
    if (isRetreating() || isAttackCoolingDown()) {
        return;
    }
    sendTo(werewolf::kBiteState + classes_.getRandomInt(0, kLastAttackChoice));
    setAttackCooldown(kAttackSeconds);
    if (classes_.randomChance(kHowlChance) != 0) {
        playHowl();
    }
}

// Far off and facing it, it jumps, likely howling; near it on all fours, it stands up.
void CWerewolf::approach(const CDemonActor &goal, int state) {
    constexpr float kTrainJump = 20.0F;
    constexpr float kAlphaJump = 10.0F;
    constexpr float kNear = 6.0F;
    constexpr double kFacing = 0.39269908168750001;
    constexpr float kHowlChance = 0.85F;
    const common::CVector3f way = towards(*this, goal);
    const float distance = lengthOf(way);
    if (distance > (werewolf_type_ == EWerewolfType::kTrain ? kTrainJump : kAlphaJump)) {
        const float off =
            normalizeAngleToPi(convertDirectionVectorToEulerAngles(way).y - getOrientation().y);
        if (std::abs(static_cast<double>(off)) < kFacing) {
            sendTo(werewolf::kJumpState);
            if (classes_.randomChance(kHowlChance) != 0) {
                playHowl();
            }
            spreadOut();
        }
    } else if (distance < kNear && state == werewolf::kWalkOnFoursState) {
        sendTo(werewolf::kStandState);
    }
}

// Jumping as another does, it turns a twelfth of a half turn to either side, or neither.
void CWerewolf::spreadOut() {
    constexpr int kLastChoice = 2;
    constexpr float kSpread = 0.2617994F;
    for (CEnemy *enemy : classes_.getSet().getEnemies()) {
        auto *other = castToClass<CWerewolf>(enemy);
        if (other == nullptr || other == this ||
            other->getModel().getCurrentMotion().state_index != werewolf::kJumpState) {
            continue;
        }
        const int choice = classes_.getRandomInt(0, kLastChoice);
        common::CVector3f turn = getOrientation();
        if (choice == 1) {
            turn.y += kSpread;
        } else if (choice == 2) {
            turn.y -= kSpread;
        }
        setOrientation(turn);
        return;
    }
}

// Chained, it goes for nothing further off than it guards, or than 32.
bool CWerewolf::isPastChain(const CDemonActor &victim) const {
    constexpr float kMostChased = 32.0F;
    if (chain_anchor_ == nullptr) {
        return false;
    }
    const CExtendedFloat distance = distanceBetween(*this, victim);
    return distance > CExtendedFloat(getGuardDistance()) || distance > CExtendedFloat(kMostChased);
}

bool CWerewolf::isTrapped() const {
    return isOfClass(chain_anchor_, "CTrap");
}

} // namespace nocturne::core
