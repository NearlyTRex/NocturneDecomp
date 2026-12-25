#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/actorsounds.h"
#include "core/charactr/walkstate.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"
#include "core/hero/herosteering.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/werewolf/werewolf.h"
#include "core/werewolf/werewolfstates.h"
#include "core/werewolf/werewolftype.h"
#include "core/xform/xform.h"
#include "engine/console/console.h"

#include <cmath>
#include <cstddef>
#include <format>
#include <optional>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// The signals of its motions: a mouthful as it eats, and done with Hiram.
constexpr int kEatSignal = 10;
constexpr int kDeleteSignal = 666;

} // namespace

// Its motion plays on at its own speed, each signal acted on. On a walk it is given it walks as
// that goes; otherwise it does what its state has it do. Standing, dead or killing Hiram, on no
// platform, it stays where it is. Last its chain holds it back.
// deferred: hunting the hero netplay gives it rather than the local one (the decomp's
//   nocturne_net_sim_target_for, NOCTURNE_AUTHENTIC_NETPLAY), with netplay's sim targets
// deferred: BW3's frame's start by class (processCharacter), with BW's characters
// dropped: giving up a chase with no way there, which walkToPoint never says
// dropped: the wait for its next howl held for the one frame a forest's starts a retreat beside
//   its victim
// nocedit 0x005efde0
// nocturne 0x00555c60
// bw1 0x005af4a0
// bw2 0x0058b950
// bw3 0x0057d720
void CWerewolf::process(float delta_time) {
    // The eyes' phase turns once in 2 seconds.
    constexpr double kGlowRate = 0.5;
    if (!processCharacter(delta_time)) {
        classes_.getSounds().killSound(eat_sound_);
        return;
    }
    if (werewolf_type_ == EWerewolfType::kForest && 0.0F <= phase_timer_) {
        phase_timer_ -= delta_time;
    }
    CDeformableModelInstance &model = getModel();
    model.setAccumulatedRootMotion({});
    advanceMotion(delta_time);
    takeWalkSteps(delta_time);
    const int state = model.getCurrentMotion().state_index;
    if (processWalking(delta_time) != 0) {
        walkAsScripted(state);
    } else {
        act(delta_time, state);
    }
    soundEating(state);
    fitCylinder(state);
    passAttackCooldown(delta_time);
    moveInState(delta_time);
    preProcess();
    model.updateAnimation();
    applyGestureLookAt(delta_time);
    pullChain();
    eye_glow_phase_ =
        (CExtendedFloat(delta_time) * CExtendedFloat(kGlowRate) + CExtendedFloat(eye_glow_phase_))
            .toFloat();
}

void CWerewolf::advanceMotion(float delta_time) {
    float remaining = delta_time * getSpeed();
    while (0.0F < remaining) {
        const int signal = getModel().advance(remaining);
        if (signal == kEatSignal) {
            spillMouthful();
        } else if (signal == kDeleteSignal) {
            classes_.getMission().markActorToDelete(*this);
        } else {
            static_cast<void>(processMotion(signal));
        }
    }
}

void CWerewolf::spillMouthful() {
    constexpr float kLeastGore = 8.0F;
    constexpr float kMostGore = 12.0F;
    constexpr double kDropsPerGore = 0.25;
    const common::CVector3f at = getBoneWorldPosition(bones_.jaw);
    const double gore = classes_.getRandomFloatFromRange(kLeastGore, kMostGore);
    classes_.getGoreEffects().spawnBloodBurst(
        at, std::nullopt, common::truncateToInt(gore * kDropsPerGore), EBloodType::kRed);
}

// It steps as its motion does and turns half a turn a second, a forest's four times that.
void CWerewolf::takeWalkSteps(float delta_time) {
    constexpr double kHalfTurn = 3.1415926535;
    constexpr double kForestTurns = 4.0;
    float turn =
        (CExtendedFloat(delta_time) * CExtendedFloat(kHalfTurn) * CExtendedFloat(getSpeed()))
            .toFloat();
    if (werewolf_type_ == EWerewolfType::kForest) {
        turn = (CExtendedFloat(turn) * CExtendedFloat(kForestTurns)).toFloat();
    }
    setWalkSteps(getModel().getAccumulatedRootMotion().z, turn);
}

// Its motion's move is dropped: the walk moves it. Hurrying upright it bounds along, unless it is
// turning as fast as it can.
void CWerewolf::walkAsScripted(int state) {
    const EWalkState walk_state = getWalkState();
    if (walk_state == EWalkState::kWalking || walk_state == EWalkState::kRunning) {
        if (werewolf::isOnFours(state)) {
            sendTo(werewolf::kWalkOnFoursState);
        } else if (walk_state == EWalkState::kRunning &&
                   std::abs(getTurnAngleAccumulator()) < getTurnStep()) {
            sendTo(werewolf::kJumpState);
        } else {
            sendTo(werewolf::kWalkState);
        }
    } else {
        sendTo(werewolf::kStandState);
        if (walk_state == EWalkState::kNoPath) {
            noteLostWalk();
        }
    }
    getModel().setAccumulatedRootMotion({});
}

// Seen eating, it is heard; the sound stops with it.
void CWerewolf::soundEating(int state) {
    if (state == werewolf::kEatingState && wasRenderedOpaque()) {
        sayOnce(eat_sound_, "werewolf-eat.wav");
    } else {
        classes_.getSounds().killSound(eat_sound_);
    }
}

// Longer on all fours, and a train's narrower.
void CWerewolf::fitCylinder(int state) {
    constexpr float kUprightRadius = 2.0F;
    constexpr float kOnFoursRadius = 3.0F;
    constexpr float kTrainShare = 0.75F;
    const float radius = werewolf::isOnFours(state) ? kOnFoursRadius : kUprightRadius;
    setCollisionRadius(werewolf_type_ == EWerewolfType::kTrain ? radius * kTrainShare : radius);
}

void CWerewolf::moveInState(float delta_time) {
    switch (getModel().getCurrentMotion().state_index) {
    case werewolf::kStandState:
    case werewolf::kDeadState:
    case werewolf::kStandOnFoursState:
    case werewolf::kKillHiramState:
        if (getStandingPlatform() == nullptr) {
            return;
        }
        break;
    default:
        break;
    }
    moveForFrame(delta_time);
}

// Hunting, it is drawn straight under what it is chained to when that is less than 2 above it.
// Otherwise the chain, from its neck, pulls it back across by as far as it overreaches.
// nocedit 0x005f1e40
// nocturne 0x00557cc0
// bw1 0x005b1850
// bw2 0x0058dd00
// bw3 0x0057fad0
void CWerewolf::pullChain() {
    constexpr common::CVector3f kNeck{.x = 0.0F, .y = -0.3F, .z = 0.0F};
    constexpr float kLowAnchor = 2.0F;
    if (chain_anchor_ == nullptr || getVictim() == nullptr) {
        return;
    }
    const common::CVector3f neck = transformVector3x4(
        kNeck, getModel().getPose().bone_model_matrices.at(static_cast<std::size_t>(bones_.head)));
    common::CVector3f anchor = chain_anchor_->getLocation().position;
    common::CVector3f local;
    worldToLocalPoint(&local, &anchor);
    if (local.y < kLowAnchor) {
        moveAndCollide({.x = local.x, .y = 0.0F, .z = local.z});
        return;
    }
    const common::CVector3f chain{
        .x = local.x - neck.x, .y = local.y - neck.y, .z = local.z - neck.z};
    const float stretched = lengthOf(chain);
    classes_.getConsole().printf(std::format("Chain stretched to {:f}\n", stretched));
    const float reach_squared = (chain_length_ * chain_length_) - (chain.y * chain.y);
    if (stretched <= chain_length_ || reach_squared < 0.0F) {
        return;
    }
    // Longer than the reach, as the chain is overstretched and no higher than it is long.
    const float across = lengthOf({.x = chain.x, .y = 0.0F, .z = chain.z});
    const float share = (across - std::sqrt(reach_squared)) / across;
    moveAndCollide({.x = chain.x * share, .y = 0.0F, .z = chain.z * share});
}

} // namespace nocturne::core
