#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/notported.h"
#include "core/charactr/damageinfo.h"
#include "core/enemy/enemy.h"
#include "core/gore/goreeffects.h"
#include "core/location.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"

#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

using stranger::EStrangerState;
using stranger::kNoAction;
using stranger::kOpenDoorAction;
using stranger::kPickUpAction;

// The signals his motions give.
constexpr int kLeftStepSignal = 1;
constexpr int kTakeInHandSignal = 2;
constexpr int kPutDownSignal = 3;
constexpr int kKickGrabberSignal = 6;
constexpr int kRightStepSignal = 7;
constexpr int kGrabberBlowSignal = 15;
constexpr int kFallSignal = 17;
constexpr int kPickupCompleteSignal = 19;
constexpr int kStowSignal = 21;
constexpr int kOpenDoorSignal = 22;
constexpr int kPullLeverSignal = 23;
// Answered with nothing, though the signals each side are: one after the fall's, one after the
// lever's.
constexpr int kAfterFallSignal = 18;
constexpr int kAfterLeverSignal = 24;
constexpr int kRunJumpSignal = 666;
constexpr int kStandJumpSignal = 667;

// The speed each jump leaves the ground at.
constexpr float kRunJumpSpeed = 10.0F;
constexpr float kStandJumpSpeed = 8.0F;

// His steps sound walking, backing up and running, louder running, and only while more than 0.4
// of his motion.
constexpr double kStepping = 0.4;
constexpr float kStepVolume = 1.0F;
constexpr float kRunStepVolume = 1.7F;

// What canPickup answers for an object that can't be.
constexpr int kCannotPickUp = 0;

// A kick does 10 to 15.
constexpr float kLeastKick = 10.0F;
constexpr float kMostKick = 15.0F;
// The drops of blood it draws for each point of harm, over the first.
constexpr double kKickDropsPerDamage = 0.2;
constexpr std::string_view kKickSound = "kick1.wav";
constexpr std::string_view kGruntSound = "hit-gh[4,7].wav";
constexpr std::string_view kFallSound = "fall-1.wav";

} // namespace

// The original ends the loop once the time left is no more than none, so a NaN ends it too.
// deferred: the rest of BW1's, whose body is longer, with a read of it
// deferred: the editor's warnings when the action waiting isn't the one a signal ends, or a door
//   or object to pick up is gone, with editor tools the actor classes reach
// deferred: an object picked up into the inventory taking the action waiting, and one carried
//   in hand its layer action, with CHero::executeObjectPickup
// deferred: the signals that quit until their callees come: putting down what his right hand
//   holds (dropRightHandObject), a pick-up finishing (processPickupComplete) and stowing what he
//   carries, his weapon let go if it was that (CHero::addCarriedItemToInventory), each ending the
//   action waiting, with those functions
// nocedit 0x005bdd20
// nocturne 0x00537cd0
// bw1 0x005881d0
// bw2 0x005656f0
void CStranger::processMotionEvents(float delta_time) {
    float remaining = delta_time;
    do {
        handleMotionSignal(getModel().advance(remaining));
    } while (0.0F < remaining);
}

void CStranger::handleMotionSignal(int signal) {
    switch (signal) {
    case kLeftStepSignal:
        stepWith(getBones().bones.left_foot);
        return;
    case kRightStepSignal:
        stepWith(getBones().bones.right_foot);
        return;
    case kTakeInHandSignal:
        takeInHand();
        return;
    case kPutDownSignal:
        quitNotPorted("CStranger", "dropRightHandObject");
    case kKickGrabberSignal:
        kickGrabber();
        return;
    case kGrabberBlowSignal:
        gruntAtGrabber();
        return;
    case kFallSignal: {
        std::string sound(kFallSound);
        static_cast<void>(playSound(sound.data()));
        return;
    }
    case kAfterFallSignal:
    case kAfterLeverSignal:
        return;
    case kPickupCompleteSignal:
        quitNotPorted("CStranger", "processPickupComplete");
    case kStowSignal:
        quitNotPorted("CHero", "addCarriedItemToInventory");
    case kOpenDoorSignal:
        if (action_pending_ == kOpenDoorAction) {
            action_pending_ = kNoAction;
        }
        if (!tryOpenDoor()) {
            setDesiredState(EStrangerState::kStand, true);
        }
        return;
    case kPullLeverSignal:
        static_cast<void>(executeLeverPull());
        return;
    case kRunJumpSignal:
        jump(kRunJumpSpeed);
        return;
    case kStandJumpSignal:
        jump(kStandJumpSpeed);
        return;
    default:
        static_cast<void>(processMotion(signal));
        return;
    }
}

void CStranger::stepWith(int foot_bone) {
    common::CVector3f foot;
    getModel().getBoneModelPosition(&foot, foot_bone);
    CDemonActor *ladder = getLadderToClimb();
    if (ladder == nullptr) {
        ladder = ladder_to_descend_;
    }
    if (ladder != nullptr) {
        const EGroundType ground_type = ladder->getGroundType();
        common::CVector3f at;
        localToWorldPoint(&at, &foot);
        static_cast<void>(handleFootstep(at, ground_type, kStepVolume));
        return;
    }
    if (!isOnGround()) {
        return;
    }
    if (static_cast<double>(stateBlendWeight(EStrangerState::kRun)) > kStepping) {
        static_cast<void>(processFootstepAtOffset(foot, kRunStepVolume));
    } else if (static_cast<double>(stateBlendWeight(EStrangerState::kWalk)) > kStepping ||
               static_cast<double>(stateBlendWeight(EStrangerState::kBackUp)) > kStepping) {
        static_cast<void>(processFootstepAtOffset(foot, kStepVolume));
    }
}

void CStranger::takeInHand() {
    if (action_pending_ == kPickUpAction) {
        action_pending_ = kNoAction;
    }
    CDemonActor *object = getObjectToPickUp();
    if (object == nullptr) {
        return;
    }
    if (object->canPickup(this) == kCannotPickUp) {
        clearObjectToPickUp();
        return;
    }
    quitNotPorted("CHero", "executeObjectPickup");
}

// The kick lands from his right calf, struck by him with his own leg; one that does harm draws
// blood and is heard. The original's blood was red whatever the enemy bleeds.
void CStranger::kickGrabber() {
    auto *const enemy = castToClass<CEnemy>(getGrabber());
    if (enemy != nullptr) {
        common::CVector3f calf;
        getModel().getBoneModelPosition(&calf, getBones().bones.right_calf);
        common::CVector3f at;
        localToWorldPoint(&at, &calf);
        SDamageInfo damage;
        damage.damage_amount = classes_.getRandomFloatFromRange(kLeastKick, kMostKick);
        enemy->worldToLocalPoint(&damage.impact_direction, &at);
        damage.attacker = this;
        damage.wielder = this;
        enemy->processDamage(&damage);
        if (0.0F < damage.damage_amount) {
            const int drops = common::truncateToInt(static_cast<double>(damage.damage_amount) *
                                                    kKickDropsPerDamage) +
                              1;
            classes_.getGoreEffects().spawnBloodBurst(at, std::nullopt, drops,
                                                      enemy->getBloodType());
            std::string sound(kKickSound);
            static_cast<void>(playSound(sound.data()));
        }
    }
    clearGrabbedBy();
}

void CStranger::gruntAtGrabber() {
    const CDemonActor *grabber = getGrabber();
    if (grabber == nullptr) {
        return;
    }
    common::CVector3f grabber_position = grabber->getLocation().position;
    common::CVector3f local;
    worldToLocalPoint(&local, &grabber_position);
    if (0.0F < local.z) {
        std::string sound(kGruntSound);
        static_cast<void>(playSound(sound.data()));
    }
}

void CStranger::jump(float speed) {
    const common::CVector3f &velocity = getVelocity();
    setVelocity({.x = velocity.x, .y = speed, .z = velocity.z});
}

} // namespace nocturne::core
