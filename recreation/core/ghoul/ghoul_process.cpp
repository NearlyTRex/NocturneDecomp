#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/actor/actorsounds.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/charactr/walkstate.h"
#include "core/ghoul/ghoul.h"
#include "core/ghoul/ghoulstates.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"
#include "core/hero/herosteering.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <algorithm>
#include <cmath>
#include <format>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;
using ghoul::kDeadState;
using ghoul::kEatOneArmedState;
using ghoul::kEatState;
using ghoul::kGrabState;
using ghoul::kHeadPart;
using ghoul::kLeftForearmPart;
using ghoul::kLeftSwipeState;
using ghoul::kLeftUpperArmPart;
using ghoul::kRightForearmPart;
using ghoul::kRightSwipeState;
using ghoul::kRightUpperArmPart;
using ghoul::kRunState;
using ghoul::kStandState;
using ghoul::kUpperTorsoPart;
using ghoul::kWalkState;

// The signals of its motions: a grab closing and its bites, the hands that dig as it eats, its
// head as it does, once or either way, and those nothing comes of.
constexpr int kGrabSignal = 5;
constexpr int kBiteSignal = 10;
constexpr int kLeftDigSignal = 11;
constexpr int kRightDigSignal = 12;
constexpr int kEatSignal = 13;
constexpr int kFirstUnusedSignal = 14;
constexpr int kDigOrEatSignal = 16;
constexpr int kSecondUnusedSignal = 17;
constexpr int kThirdUnusedSignal = 18;
constexpr std::string_view kDigSound = "ghoul-dig-?.wav @1.3";
constexpr std::string_view kEatSound = "ghoul-eat-?.wav @1.3";
// It walks 3 units a second and turns a quarter turn, eight times each when running.
constexpr double kWalkRate = 3.0;
constexpr double kTurnRate = 1.57079632675;
constexpr double kRunRate = 8.0;
// How fast its fall quickens, in units a second each second.
constexpr float kGravity = 32.0F;
// A blow spills a drop for each four of its gore.
constexpr double kDropsPerGore = 0.25;

} // namespace

// Its motion plays on at its own speed, each signal acted on. On a walk it is given it walks as
// that goes; otherwise it does what its state has it do. It falls, moved by its motion, its steps
// and its velocity, passing by the victim it holds, unless it stands still on its ground.
// deferred: heading for the body of the hero netplay gives it rather than the local one (the
//   decomp's nocturne_net_sim_target_for, NOCTURNE_AUTHENTIC_NETPLAY), with netplay's sim targets
// deferred: BW1-3's turn rate by character and in a cutscene (updateTurnSpeed), a spectral
//   character's fall (applyGravity), and BW3's frame's start by class (processCharacter), with
//   BW's characters
// dropped: attacking in no way with no arm left or too far off for any, which it never is here
// dropped: the game's flag that a hero was hit, which nothing reads
// dropped: giving up on the dark with no way there, which walkToPoint never says
// dropped: its walk sounding for a turn too, which is always taken by then
// nocedit 0x004e6600
// nocturne 0x004a9270
// bw1 0x004de330
// bw2 0x004c1bb0
// bw3 0x004c6eb0
void CGhoul::process(float delta_time) {
    if (!processCharacter(delta_time)) {
        return;
    }
    CDeformableModelInstance &model = getModel();
    model.setAccumulatedRootMotion({});
    advanceMotion(delta_time);
    const int state = model.getCurrentMotion().state_index;
    takeWalkSteps(delta_time, state);
    if (processWalking(delta_time) != 0) {
        walkAsScripted();
    } else {
        act(delta_time, state);
    }
    passAttackCooldown(delta_time);
    preProcess();
    if (needsPhysicsUpdate()) {
        moveForFrame(delta_time);
    }
    poseForFrame(delta_time);
    soundWalk();
    if (!hasLeftBloodPool()) {
        bleed();
    }
    noticeStuck(delta_time, state);
    prev_position_ = getLocation().position;
}

void CGhoul::advanceMotion(float delta_time) {
    float remaining = delta_time * getSpeed();
    while (0.0F < remaining) {
        actOnSignal(getModel().advance(remaining));
    }
}

void CGhoul::actOnSignal(int signal) {
    switch (signal) {
    case kGrabSignal:
        grabVictim();
        break;
    case kBiteSignal:
        biteVictim();
        break;
    case kLeftDigSignal:
        splatter(bones_.left_hand, kDigSound);
        break;
    case kRightDigSignal:
        splatter(bones_.right_hand, kDigSound);
        break;
    case kEatSignal:
        splatter(bones_.head, kEatSound);
        break;
    case kDigOrEatSignal:
        splatter(bones_.head, {});
        say(classes_.randomChance(0.5F) == 0 ? kDigSound : kEatSound);
        break;
    case kFirstUnusedSignal:
    case kSecondUnusedSignal:
    case kThirdUnusedSignal:
        break;
    default:
        static_cast<void>(processMotion(signal));
    }
}

// A live victim nothing holds, that lets itself be, within a unit across and 4 up or down of
// where its arms close; otherwise it walks on.
void CGhoul::grabVictim() {
    constexpr float kMostAcross = 1.0F;
    constexpr float kMostHeight = 4.0F;
    CCharacter *victim = getVictimCharacter();
    if (victim != nullptr && victim->getDeathState() == EDeathState::DEATH_STATE_ALIVE &&
        victim->getGrabber() == nullptr && victim->canBeGrabbed(this, kOrdinaryGrab) != 0) {
        common::CVector3f embrace{.z = 2.5F};
        common::CVector3f at;
        localToWorldPoint(&at, &embrace);
        const common::CVector3f &there = victim->getLocation().position;
        if (std::abs(at.y - there.y) <= kMostHeight &&
            extendedLengthOf({.x = at.x - there.x, .y = 0.0F, .z = at.z - there.z}) <=
                CExtendedFloat(kMostAcross) &&
            victim->getGrabbed(this, kOrdinaryGrab) != 0) {
            return;
        }
    }
    sendTo(kWalkState);
}

// Seven tenths of the way up the victim it holds, let go of once it dies.
void CGhoul::biteVictim() {
    constexpr double kNeckHeight = 0.7;
    constexpr float kLeastHarm = 15.0F;
    constexpr float kMostHarm = 25.0F;
    constexpr double kGore = 2.5;
    CCharacter *victim = getVictimCharacter();
    if (victim == nullptr || victim->getGrabber() != this) {
        sendTo(kWalkState);
        return;
    }
    if (victim->getDeathState() != EDeathState::DEATH_STATE_ALIVE) {
        victim->releaseFromGrab();
        sendTo(kWalkState);
        return;
    }
    CBoundingBox3D box;
    victim->getBoundingBox(&box);
    common::CVector3f neck = victim->getLocation().position;
    neck.y =
        ((CExtendedFloat(box.max.y) - CExtendedFloat(box.min.y)) * CExtendedFloat(kNeckHeight) +
         CExtendedFloat(neck.y))
            .toFloat();
    SDamageInfo damage;
    damage.damage_amount = classes_.getRandomFloatFromRange(kLeastHarm, kMostHarm);
    victim->worldToLocalPoint(&damage.impact_direction, &neck);
    damage.attacker = this;
    damage.wielder = this;
    victim->processDamage(&damage);
    if (0.0F < damage.damage_amount) {
        const double drops = static_cast<double>(damage.damage_amount) * kGore * kDropsPerGore;
        classes_.getGoreEffects().spawnBloodBurst(neck, std::nullopt, common::truncateToInt(drops),
                                                  EBloodType::kRed);
    }
    if (victim->getHitPoints() <= 0.0F) {
        victim->releaseFromGrab();
        sendTo(kWalkState);
    }
    say("ghoul-eat-?.wav");
}

// Blood from the bone as it is now posed, and the sound, if any.
void CGhoul::splatter(int bone_index, std::string_view sound_name) {
    constexpr float kLeastGore = 8.0F;
    constexpr float kMostGore = 12.0F;
    getModel().updateAnimation();
    const common::CVector3f at = getBoneWorldPosition(bone_index);
    const double gore = classes_.getRandomFloatFromRange(kLeastGore, kMostGore);
    classes_.getGoreEffects().spawnBloodBurst(
        at, std::nullopt, common::truncateToInt(gore * kDropsPerGore), EBloodType::kRed);
    if (!sound_name.empty()) {
        say(sound_name);
    }
}

// It steps as far as its walk has the pose, and running, all the way.
void CGhoul::takeWalkSteps(float delta_time, int state) {
    const CExtendedFloat speed(getSpeed());
    const CExtendedFloat time(delta_time);
    float walk = (speed * CExtendedFloat(getModel().getStateBlendWeight(kWalkState)) *
                  CExtendedFloat(kWalkRate) * time)
                     .toFloat();
    float turn = (time * CExtendedFloat(kTurnRate) * speed).toFloat();
    if (state == kRunState) {
        walk = (time * CExtendedFloat(kRunRate) * speed).toFloat();
        turn = (CExtendedFloat(kRunRate) * CExtendedFloat(turn)).toFloat();
    }
    setWalkSteps(walk, turn);
}

// Its motion's move is dropped: the walk moves it.
void CGhoul::walkAsScripted() {
    const EWalkState walk_state = getWalkState();
    int state = kStandState;
    if (walk_state == EWalkState::kWalking) {
        state = kWalkState;
    } else if (walk_state == EWalkState::kRunning) {
        state = kRunState;
    } else if (walk_state == EWalkState::kNoPath) {
        noteLostWalk();
    }
    sendTo(state);
    getModel().setAccumulatedRootMotion({});
}

void CGhoul::act(float delta_time, int state) {
    std::optional<float> reach;
    switch (state) {
    case kStandState:
        stand(delta_time);
        break;
    case kWalkState:
    case kRunState:
        walk(delta_time, state);
        break;
    case kLeftSwipeState:
        reach = swipe(kLeftSwipe);
        break;
    case kRightSwipeState:
        reach = swipe(kRightSwipe);
        break;
    case kGrabState:
        reach = grab();
        break;
    case kDeadState:
        lieDead(delta_time);
        break;
    case kEatState:
    case kEatOneArmedState:
        eat(delta_time);
        break;
    default:
        break;
    }
    if (reach && flinch_left_ <= 0.0F) {
        keepReach(*reach);
    }
}

// Out of place for its attack, it walks on without turning.
void CGhoul::keepReach(float reach) {
    constexpr float kNearEnough = 3.0F;
    constexpr float kFacing = 0.5235988F;
    CCharacter &victim = *getVictimCharacter();
    common::CVector3f there = victim.getBoneWorldPosition(kRootBone);
    common::CVector3f off{.z = reach};
    if (walkToPoint(&there, victim.getPathMap(), &off, kNearEnough, kFacing) != 1) {
        sendTo(kWalkState);
        setTurnAngleAccumulator(0.0F);
    }
}

void CGhoul::moveForFrame(float delta_time) {
    CCharacter *victim = getVictimCharacter();
    if (victim != nullptr && victim->getGrabber() == this) {
        classes_.getSet().ignore(victim);
    }
    CDeformableModelInstance &model = getModel();
    common::CVector3f velocity = getVelocity();
    velocity.y -= delta_time * kGravity;
    setVelocity(velocity);
    const common::CVector3f &delta = getPositionDelta();
    const common::CVector3f &root = model.getAccumulatedRootMotion();
    const common::CVector3f move{.x = (velocity.x * delta_time) + delta.x + root.x,
                                 .y = (velocity.y * delta_time) + delta.y + root.y,
                                 .z = (velocity.z * delta_time) + delta.z + root.z};
    setPositionDelta({});
    model.setAccumulatedRootMotion({});
    moveAndCollide(move);
}

// A flinch plays its motion through over seven tenths of a second, up its spine, and fades.
void CGhoul::poseForFrame(float delta_time) {
    constexpr float kFlinchSeconds = 0.7F;
    CDeformableModelInstance &model = getModel();
    model.updateAnimation();
    if (0.0F < flinch_left_) {
        const float through = 1.0F - flinch_left_;
        const CExtendedFloat along(through);
        const float weight = (CExtendedFloat(1.0) - along * along * along).toFloat();
        model.blendMotion(flinch_motion_, model.markerPositionToFrame(flinch_motion_, through),
                          weight, bones_.spine, blendWeightCallback);
        flinch_left_ = std::max((CExtendedFloat(flinch_left_) -
                                 CExtendedFloat(delta_time) / CExtendedFloat(kFlinchSeconds))
                                    .toFloat(),
                                0.0F);
    }
    applyGestureLookAt(delta_time);
}

// A step is none once it has moved, so its walk sounds only while it steps as it stands still.
void CGhoul::soundWalk() {
    constexpr double kMoving = 0.01;
    IActorSounds &sounds = classes_.getSounds();
    if (extendedLengthOf(getPositionDelta()) <= CExtendedFloat(kMoving)) {
        sounds.killSound(walk_sound_);
        return;
    }
    if (!sounds.isSoundPlaying(walk_sound_)) {
        std::string sound = std::format("ghoul-walk-?.wav *{:f}", getSpeed());
        walk_sound_ = playAmbientSound(sound.data());
    }
}

// From where each part it lost was, an arm's stump only once.
void CGhoul::bleed() {
    constexpr float kArmChance = 0.2F;
    constexpr float kHeadChance = 0.7F;
    constexpr float kTorsoChance = 0.5F;
    if (!isPartShown(kUpperTorsoPart)) {
        spawnBloodAtBone(parts_[kUpperTorsoPart], bones_.spine2, kTorsoChance);
    } else {
        spawnGoreAtBone(parts_[kRightUpperArmPart], bones_.left_upper_arm, kArmChance);
        if (isPartShown(kRightUpperArmPart)) {
            spawnGoreAtBone(parts_[kRightForearmPart], bones_.left_forearm, kArmChance);
        }
        spawnGoreAtBone(parts_[kLeftUpperArmPart], bones_.right_upper_arm, kArmChance);
        if (isPartShown(kLeftUpperArmPart)) {
            spawnGoreAtBone(parts_[kLeftForearmPart], bones_.right_forearm, kArmChance);
        }
        spawnBloodAtBone(parts_[kHeadPart], bones_.head, kHeadChance);
    }
    processDamageDecals();
}

void CGhoul::noticeStuck(float delta_time, int state) {
    constexpr double kLeastSpeed = 0.5;
    if (dark_waypoint_ == nullptr || state != kRunState) {
        return;
    }
    const common::CVector3f &here = getLocation().position;
    const CExtendedFloat moved = extendedLengthOf(
        {.x = here.x - prev_position_.x, .y = 0.0F, .z = here.z - prev_position_.z});
    if (moved >= CExtendedFloat(delta_time) * CExtendedFloat(kLeastSpeed)) {
        stuck_timer_ = ghoul::kStuckSeconds;
        return;
    }
    stuck_timer_ -= delta_time;
    if (stuck_timer_ < 0.0F) {
        leaveDark();
        berserk_ = false;
    }
}

} // namespace nocturne::core
