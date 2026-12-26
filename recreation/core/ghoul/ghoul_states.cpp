#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/actorsounds.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/bipedbones.h"
#include "core/game/game.h"
#include "core/ghoul/ghoul.h"
#include "core/ghoul/ghoulstates.h"
#include "core/hero/hero.h"
#include "core/hero/herosteering.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/xform/xform.h"

#include <cmath>
#include <cstddef>
#include <optional>
#include <string>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;
using ghoul::kEatOneArmedState;
using ghoul::kEatState;
using ghoul::kGrabState;
using ghoul::kLeftForearmPart;
using ghoul::kLeftSwipeState;
using ghoul::kRightForearmPart;
using ghoul::kRightSwipeState;
using ghoul::kRunState;
using ghoul::kStandState;
using ghoul::kWalkState;

// How far off its victim it stands to swipe with its left arm, and with its right or to grab.
constexpr float kLeftReach = 3.4F;
constexpr float kRightReach = 2.5F;

// How likely an attack is among the others: its share, less the further off its reach the victim.
float weighAttack(float distance, float reach, double share) {
    const CExtendedFloat off(std::abs(static_cast<double>(distance) - static_cast<double>(reach)));
    return ((CExtendedFloat(1.0) - off / CExtendedFloat(reach)) * CExtendedFloat(share)).toFloat();
}

} // namespace

const CGhoul::SSwipe CGhoul::kLeftSwipe{.forearm = kLeftForearmPart,
                                        .hand = &SBipedBones::right_hand,
                                        .offset = {.x = 0.6F},
                                        .radius = 0.2F,
                                        .reach = kLeftReach};
const CGhoul::SSwipe CGhoul::kRightSwipe{.forearm = kRightForearmPart,
                                         .hand = &SBipedBones::left_hand,
                                         .offset = {.x = -0.6F},
                                         .radius = 0.4F,
                                         .reach = kRightReach};

// It patrols, or goes after a victim it finds, with a cry of alarm unless it is already crying
// out; hiding, it stays put.
void CGhoul::stand(float delta_time) {
    if (0.0F < stun_timer_) {
        stun_timer_ -= delta_time;
        return;
    }
    if (dark_waypoint_ != nullptr) {
        hide(delta_time);
        return;
    }
    if (updatePatrol(delta_time)) {
        sendTo(kWalkState);
        return;
    }
    updateVictim(delta_time);
    if (getVictimCharacter() == nullptr) {
        return;
    }
    sendTo(kWalkState);
    IActorSounds &sounds = classes_.getSounds();
    if (!sounds.isSoundPlaying(alert_sound_) || !sounds.isSoundPlaying(mad_sound_)) {
        std::string sound = "ghoul-alert-?.wav";
        alert_sound_ = playSound(sound.data());
    }
}

void CGhoul::walk(float delta_time, int state) {
    if (berserk_ && state == kWalkState) {
        sendTo(kRunState);
    }
    if (0.0F < stun_timer_) {
        stun_timer_ -= delta_time;
        sendTo(kStandState);
        return;
    }
    getModel().setAccumulatedRootMotion({});
    CHero &hero = *classes_.getMission().getLocalHero();
    if (hero.getDeathState() == EDeathState::DEATH_STATE_ALIVE) {
        hunt(delta_time, state);
    } else {
        goToEat(hero);
    }
}

// Badly hurt but with an arm left, it looks for somewhere dark to hide.
void CGhoul::hunt(float delta_time, int state) {
    constexpr float kBadlyHurt = 25.0F;
    updateVictim(delta_time);
    if (getVictimCharacter() == nullptr) {
        if (!updatePatrol(delta_time)) {
            sendTo(kStandState);
        }
        return;
    }
    if (getHitPoints() < kBadlyHurt && countForearms() > 0 && dark_waypoint_ == nullptr) {
        findDarkWayPoint(delta_time);
    }
    if (dark_waypoint_ != nullptr) {
        goToDark(state);
    } else {
        closeIn();
    }
}

// Beside its victim, it attacks once it has recovered from its last attack and any flinch.
void CGhoul::closeIn() {
    constexpr float kNearEnough = 1.0F;
    constexpr float kFacing = 0.17453292F;
    CCharacter &victim = *getVictimCharacter();
    common::CVector3f there = victim.getLocation().position;
    const common::CVector3f &here = getLocation().position;
    const float distance = lengthOf({.x = there.x - here.x, .y = 0.0F, .z = there.z - here.z});
    common::CVector3f off{.z = kRightReach};
    if (walkToPoint(&there, victim.getPathMap(), &off, kNearEnough, kFacing) > 0 &&
        countForearms() > 0 && !isAttackCoolingDown() && victim.getGrabber() == nullptr &&
        flinch_left_ <= 0.0F) {
        chooseAttack(distance);
    }
}

// Each arm it has left may swipe, and a victim that can be held may be grabbed.
void CGhoul::chooseAttack(float distance) {
    constexpr double kLeftShare = 0.3;
    constexpr double kRightShare = 0.4;
    constexpr double kGrabShare = 0.3;
    constexpr float kAttackSeconds = 0.7F;
    const float left =
        isPartShown(kLeftForearmPart) ? weighAttack(distance, kLeftReach, kLeftShare) : 0.0F;
    const float right =
        isPartShown(kRightForearmPart) ? weighAttack(distance, kRightReach, kRightShare) : 0.0F;
    const float held = getVictimCharacter()->canBeGrabbed(this, kOrdinaryGrab) != 0
                           ? weighAttack(distance, kRightReach, kGrabShare)
                           : 0.0F;
    const float swipes = left + right;
    const float all = swipes + held;
    const float drawn = classes_.getRandomFloatFromRange(0.0F, all);
    if (drawn < left) {
        sendTo(kLeftSwipeState);
    } else {
        sendTo(drawn < swipes ? kRightSwipeState : kGrabState);
    }
    setAttackCooldown(kAttackSeconds);
}

// It goes to the dead hero's body, and waits by a dying one's.
void CGhoul::goToEat(CHero &hero) {
    constexpr float kNearEnough = 0.5F;
    constexpr float kFacing = 0.0872665F;
    constexpr float kBesideBody = 2.0F;
    constexpr float kBesideBodyOneArmed = 5.5F;
    constexpr float kSoonestScream = 0.5F;
    constexpr float kLatestScream = 1.2F;
    if (pending_eat_state_ == kEatUndecided) {
        pending_eat_state_ = chooseEating();
    }
    if (pending_eat_state_ == kStandState) {
        sendTo(kStandState);
        return;
    }
    common::CVector3f body = hero.getBoneWorldPosition(kRootBone);
    common::CVector3f off{.z = pending_eat_state_ == kEatOneArmedState ? kBesideBodyOneArmed
                                                                       : kBesideBody};
    if (walkToPoint(&body, hero.getPathMap(), &off, kNearEnough, kFacing) <= 0 ||
        hero.getDeathState() != EDeathState::DEATH_STATE_DEAD) {
        return;
    }
    sendTo(pending_eat_state_);
    if (pending_eat_state_ == kEatState) {
        std::string sound = "ghoul-scream-!-?.wav";
        static_cast<void>(playSoundWithDelay(
            sound.data(), classes_.getRandomFloatFromRange(kSoonestScream, kLatestScream)));
    }
}

// Without an arm it can't, and with one it eats one way.
int CGhoul::chooseEating() {
    switch (countForearms()) {
    case 0:
        return kStandState;
    case 1:
        return kEatOneArmedState;
    default:
        return classes_.randomChance(0.5F) != 0 ? kEatState : kEatOneArmedState;
    }
}

// Until it finds a victim, it burps now and then.
void CGhoul::eat(float delta_time) {
    constexpr float kSoonestBurp = 15.0F;
    constexpr float kLatestBurp = 30.0F;
    burp_timer_ -= classes_.getGame().getDeltaTimeInt();
    if (burp_timer_ <= 0) {
        say("burp[1,2].wav");
        burp_timer_ = ghoul::drawFixedSeconds(classes_, kSoonestBurp, kLatestBurp);
    }
    updateVictim(delta_time);
    if (getVictimCharacter() != nullptr) {
        sendTo(kStandState);
    }
}

// It strikes between its motion's first two markers, every frame until then; none once past them.
std::optional<float> CGhoul::swipe(const SSwipe &swipe) {
    constexpr float kLeastSeconds = 0.2F;
    constexpr float kMostSeconds = 0.5F;
    constexpr float kStrikeStart = 1.0F;
    constexpr float kStrikeEnd = 2.0F;
    constexpr float kLeastHarm = 7.0F;
    constexpr float kMostHarm = 15.0F;
    constexpr float kBerserkHarm = 2.0F;
    if (CCharacter *victim = getVictimCharacter();
        victim == nullptr || victim->getGrabber() != nullptr) {
        sendTo(kWalkState);
        return std::nullopt;
    }
    setAttackCooldown(classes_.getRandomFloatFromRange(kLeastSeconds, kMostSeconds));
    if (!isPartShown(swipe.forearm)) {
        return std::nullopt;
    }
    const float along = getModel().frameToMarkerPosition();
    if (along > kStrikeEnd) {
        return std::nullopt;
    }
    if (along < kStrikeStart) {
        return swipe.reach;
    }
    SDamageInfo damage;
    damage.damage_amount = classes_.getRandomFloatFromRange(kLeastHarm, kMostHarm);
    if (berserk_) {
        damage.damage_amount *= kBerserkHarm;
    }
    damage.attacker = this;
    damage.wielder = this;
    common::CVector3f claws = transformVector3x4(
        swipe.offset,
        getModel().getPose().bone_model_matrices.at(static_cast<std::size_t>(bones_.*swipe.hand)));
    common::CVector3f at;
    localToWorldPoint(&at, &claws);
    if (testAttackRadius(&at, swipe.radius, &damage)) {
        say("gh-hits?.wav");
    }
    return swipe.reach;
}

// It keeps in reach until it holds its victim, and gives up on one something else holds.
std::optional<float> CGhoul::grab() {
    CCharacter *victim = getVictimCharacter();
    if (victim != nullptr) {
        const CDemonActor *grabber = victim->getGrabber();
        if (grabber == nullptr) {
            return kRightReach;
        }
        if (grabber == this) {
            return std::nullopt;
        }
    }
    sendTo(kWalkState);
    return std::nullopt;
}

} // namespace nocturne::core
