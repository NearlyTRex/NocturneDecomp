#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/actor/notported.h"
#include "core/charactr/deathstate.h"
#include "core/cloth/cloth.h"
#include "core/cloth/clothlist.h"
#include "core/lever/lever.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/stranger/stranger.h"
#include "core/stranger/stranger_functions.h"
#include "core/stranger/strangerstates.h"
#include "core/vecdir/vecdir.h"
#include "core/xform/xform.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>
#include <string_view>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;
using stranger::EStrangerState;
using stranger::kStandPose;

// A layer action blended by no more than this is left off, as a double.
constexpr double kLeastLayerBlend = 0.0001;
// An arm turned to its side, as the original's float holds a quarter turn.
constexpr float kQuarterTurn = 1.5707964F;
// How far toward its side an aimed upper arm turns from its parent.
constexpr float kUpperArmTowardSide = 0.95F;
constexpr common::CQuaternion4f kNoTurn{.w = 1.0F, .x = 0.0F, .y = 0.0F, .z = 0.0F};
// His upper body's share of a turn at its bone, and at the bone one below.
constexpr float kAtTheBoneShare = 0.4F;
constexpr float kOneBelowShare = 0.7F;
// His pistols' pitch leans his spine past these, by its share of the way on to their limits, up
// to kMostLean of the way.
constexpr float kLeanDownFrom = -0.3490658F;
constexpr float kLeanDownTo = -1.047198F;
constexpr float kLeanUpFrom = 0.2617994F;
constexpr float kLeanUpTo = 1.22173F;
constexpr float kMostLean = 0.6F;
// The states he turns toward what he reaches for in, besides pulling a lever: picking up and
// putting down at his waist, and a crate.
constexpr auto kReachingStates = std::to_array(
    {EStrangerState::kPickUp, EStrangerState::kPickUpWaist, EStrangerState::kPutDownWaist,
     EStrangerState::kPickUpCrate, EStrangerState::kPickUpCrateShelf, EStrangerState::kPutDownCrate,
     EStrangerState::kPutDownCrateShelf});
// How long his arm is, and the frames of his pull it reaches the handle over, from the first, and
// lets go of it over, from kLetGoFrame.
constexpr float kArmLength = 2.7F;
constexpr float kReachedFrame = 10.0F;
constexpr double kReachPerFrame = 0.10000000000000001;
constexpr float kLetGoFrame = 15.0F;
constexpr double kLetGoPerFrame = 0.066666666666666693;
// The layer actions his upper body turns to his right arm's aim in.
constexpr auto kAimingLayerActions = std::to_array(
    {stranger::kCoatPocketToAimShotgunLayerAction,
     stranger::kCoatPocketToAimFlameThrowerLayerAction, stranger::kStandToTossAimLayerAction,
     stranger::kTossAimToStandLayerAction, stranger::kShotgunRecoilLayerAction,
     stranger::kCoatPocketToAimTommyLayerAction});

// A stretch of a layer action, between two places in it, not at either.
struct SLayerSpan {
    int layer_action = 0;
    double after = 0.0;
    double before = 0.0;
};
constexpr double kFromStart = -std::numeric_limits<double>::infinity();
constexpr double kToEnd = std::numeric_limits<double>::infinity();
// His forearms hold his coat's sleeves up toward the end of reaching his holsters and the start of
// leaving them for his pistols' aim.
constexpr auto kHolsterSpans = std::to_array<SLayerSpan>(
    {{.layer_action = stranger::kStandToHolstersLayerAction, .after = 0.7F, .before = kToEnd},
     {.layer_action = stranger::kHolstersToAimPistolsLayerAction,
      .after = kFromStart,
      .before = 0.3F}});
// His left forearm holds his coat's pocket open over the middle of reaching into it: going to it
// from his stand or holsters, leaving it for an aim, and taking his gas mask from it. The
// original compares the gas mask's end as a double, which no float place can tell from 0.8F.
constexpr auto kPocketSpans = std::to_array<SLayerSpan>(
    {{.layer_action = stranger::kStandToCoatPocketLayerAction, .after = 0.5F, .before = kToEnd},
     {.layer_action = stranger::kCoatPocketToAimShotgunLayerAction,
      .after = kFromStart,
      .before = 0.5F},
     {.layer_action = stranger::kCoatPocketToAimFlameThrowerLayerAction,
      .after = kFromStart,
      .before = 0.4F},
     {.layer_action = stranger::kHolstersToCoatPocketLayerAction, .after = 0.6F, .before = kToEnd},
     {.layer_action = stranger::kCoatPocketToAimTommyLayerAction,
      .after = kFromStart,
      .before = 0.4F},
     {.layer_action = stranger::kCoatPocketToGasMaskLayerAction, .after = 0.3F, .before = 0.8F}});
constexpr std::string_view kLeftForearm = "Bip01 L Forearm";
constexpr std::string_view kRightForearm = "Bip01 R Forearm";
// His coat's points: its sleeves' ends, left and right, and its pocket's.
constexpr auto kLeftSleeve = std::to_array({50, 51, 52, 53, 54, 55});
constexpr auto kRightSleeve = std::to_array({32, 33, 34, 35, 36, 37});
constexpr auto kPocket = std::to_array({47, 50});
// How fast the air blows down his coat as he climbs up, and up it as he climbs down.
constexpr float kClimbingWind = 20.0F;

bool inSpan(std::span<const SLayerSpan> spans, int layer_action, float through) {
    return std::ranges::any_of(spans, [layer_action, through](const SLayerSpan &span) {
        return span.layer_action == layer_action && through > span.after && through < span.before;
    });
}

float leverReachWeight(float frame) {
    if (frame < kReachedFrame) {
        return static_cast<float>(static_cast<double>(frame) * kReachPerFrame);
    }
    if (frame < kLetGoFrame) {
        return 1.0F;
    }
    const auto weight = static_cast<float>(
        1.0 - ((static_cast<double>(frame) - static_cast<double>(kLetGoFrame)) * kLetGoPerFrame));
    return std::max(weight, 0.0F);
}

} // namespace

// deferred: his turn on the spot blended into his pose (blendWithPoseData), with
//   CStranger::updateTurnBlending and CStranger::extractTurnPose
// deferred: his head pitched to his right arm's aim while the goggles are on (the decomp's
//   NOCTURNE_AUTHENTIC_GOGGLE_LOOK: always, where the original did only with his guns drawn and a
//   weapon), with the goggles
// deferred: his body turned toward what he reaches for while picking up or putting down, by the
//   carried object's height (getCarriedObjectVerticalOffset), with the code that carries, his
//   pose quitting in those states until then
// deferred: draw_holsters2aimPistols blended into his upper body by the share he looks toward a
//   nearby actor, with CHero::tryApproachNearbyActor
// deferred: BW1 and BW2's, which are longer, with a read of their bodies
// nocedit 0x005be520
// nocturne 0x005384d0
// bw1 0x00588ad0
// bw2 0x00565ff0
void CStranger::updateProceduralAnimation() {
    CDeformableModelInstance &model = getModel();
    model.updateAnimation();
    makeDrawDecision();
    const EStrangerState state = currentState();
    if (state == EStrangerState::kPullLever) {
        reachForLever();
    } else if (std::ranges::contains(kReachingStates, state)) {
        quitNotPorted("CStranger", "turning toward what he reaches for");
    }
}

// Part of updateProceduralAnimation in the original. A handle nearer than his arm is long bends
// his elbow. The original's lever last reached for is any hero's; one no longer in the set is
// let be here.
void CStranger::reachForLever() {
    if (getLeverToPull() != nullptr) {
        pulled_lever_ = getLeverToPull();
    }
    const auto actors = classes_.getSet().getActors();
    const auto found = std::ranges::find(actors, pulled_lever_);
    auto *const lever = found == actors.end() ? nullptr : castToClass<CLever>(*found);
    if (lever == nullptr) {
        return;
    }
    CDeformableModelInstance &model = getModel();
    const int upper_arm = bones_.bones.right_upper_arm;
    common::CVector3f world;
    common::CVector3f handle;
    worldToLocalPoint(&handle, lever->getHandlePosition(&world));
    common::CVector3f shoulder;
    model.getBoneModelPosition(&shoulder, upper_arm);
    const common::CVector3f way{
        .x = handle.x - shoulder.x, .y = handle.y - shoulder.y, .z = handle.z - shoulder.z};
    const common::CVector3f angles = convertDirectionVectorToEulerAngles(way);
    const float weight = leverReachWeight(model.getCurrentFrameNumber());
    const auto turn = [&model, weight](const common::CQuaternion4f &rotation, int bone) {
        model.applyRotationToHierarchy(rotation, weight, bone, blendWeightCallback);
    };
    const float distance = way.length();
    if (distance < kArmLength) {
        const auto bend = static_cast<float>(
            std::acos(static_cast<double>(distance) / static_cast<double>(kArmLength)));
        turn(quaternionFromAngleY(bend), upper_arm);
        turn(quaternionFromAngleY(-bend), bones_.bones.right_forearm);
    }
    turn(quaternionFromAngleX(angles.x), upper_arm);
    turn(quaternionFromAngleY(angles.y), upper_arm);
}

// A layer action from his stand is blended by how far through it he is, one back to it by how far
// he has to go, and a share of being grabbed, hurt, dying or dead takes as much away; summed at
// the x87's precision. A NaN blend is left off. Over his spine1 and the bones below it. Reaching
// his holsters, his hands turn with his forearms as far as he is through it.
// Drawing his pistols his spine leans to their pitch and his arms turn to their aims, his hands
// with his forearms. Aiming another
// weapon his upper body turns to his right arm's aim, less as he is at his coat's pocket. With
// his tommy gun aimed, a shot this frame plays its recoil from a random place.
// An index past his last is fatal.
// deferred: BW1 and BW2's, which have more layer actions, with a read of their bodies
// deferred: the quit's pose holding a crate, its weight by his motion's marker
//   (frameToMarkerPosition) and his arms turned round its width (applyRotationToHierarchy), with
//   the code that carries
// nocedit 0x005bfb60
// nocturne 0x00539b10
// bw1 0x0058a360
// bw2 0x00567880
void CStranger::makeDrawDecision() {
    const int index = getLayerActionIndex();
    if (index < 0 || index > stranger::kLastLayerAction) {
        common::displayErrorAndQuit("CStranger::makeDrawDecision - draw motion out of range!");
    }
    const SLayerAction &action = getLayerAction(index);
    const float through = getLayerActionT();
    float weight = 1.0F;
    if (action.from_pose == kStandPose) {
        weight = through;
    }
    if (action.to_pose == kStandPose) {
        weight = static_cast<float>((1.0 - through) * weight);
    }
    const float dying =
        stateBlendWeight(EStrangerState::kDie) + stateBlendWeight(EStrangerState::kDead);
    const float hurt = stateBlendWeight(EStrangerState::kHurt) + dying;
    const CExtendedFloat taken =
        CExtendedFloat(stateBlendWeight(EStrangerState::kGetGrabbed)) + CExtendedFloat(hurt);
    weight = ((CExtendedFloat(1.0) - taken) * CExtendedFloat(weight)).toFloat();
    weight = std::max(weight, 0.0F);
    if (!(weight > kLeastLayerBlend)) {
        return;
    }
    weight = std::min(weight, 1.0F);
    if (index == stranger::kTakeUpLayerAction) {
        quitNotPorted("CStranger", "holding a crate");
    }
    CDeformableModelInstance &model = getModel();
    int motion = model.getMotionList()->findMotionIndex(action.motion_name, true);
    float frame = model.markerPositionToFrame(motion, through);
    if (index == stranger::kCoatPocketToAimTommyLayerAction && through >= 1.0F && fired_) {
        motion = model.getMotionList()->findMotionIndex(
            getLayerAction(stranger::kTommyRecoilLayerAction).motion_name, true);
        frame = model.markerPositionToFrame(motion, classes_.getRandomFloatFromRange(0.0F, 1.0F));
    }
    model.blendMotion(motion, frame, weight, bones_.spine1, blendWeightCallback);
    const auto rotationOf = [&model](int bone) {
        return model.getPose().pose_data.bone_rotations.at(static_cast<std::size_t>(bone));
    };
    if (index == stranger::kStandToHolstersLayerAction) {
        const auto turnWithForearm = [&](int hand, int forearm) {
            model.setBoneRotation(hand,
                                  slerpQuaternion(rotationOf(hand), rotationOf(forearm), through));
        };
        turnWithForearm(bones_.bones.right_hand, bones_.bones.right_forearm);
        turnWithForearm(bones_.bones.left_hand, bones_.bones.left_forearm);
    }
    if (index == stranger::kHolstersToAimPistolsLayerAction) {
        leanToPistolsPitch(weight);
        applyArmAimRotation(EArmSide::kLeft);
        applyArmAimRotation(EArmSide::kRight);
        model.setBoneRotation(bones_.bones.right_hand, rotationOf(bones_.bones.right_forearm));
        model.setBoneRotation(bones_.bones.left_hand, rotationOf(bones_.bones.left_forearm));
    }
    if (std::ranges::contains(kAimingLayerActions, index)) {
        const float turned =
            ((CExtendedFloat(1.0) -
              CExtendedFloat(getLayerActionBlendWeight(stranger::kCoatPocketPose))) *
             CExtendedFloat(weight))
                .toFloat();
        model.applyRotationToHierarchy(quaternionFromAngleX(right_arm_aim_.target_pitch), turned,
                                       bones_.spine1, stranger::blendWeightCallback);
        model.applyRotationToHierarchy(quaternionFromAngleY(right_arm_aim_.target_yaw), turned,
                                       bones_.spine1, stranger::blendWeightCallback);
    }
}

// Part of makeDrawDecision in the original: by his pistols' mean pitch, less as he is at his
// coat's pocket, summed at the x87's precision. Whether the mean is below 0 is asked of it before
// it is stored as a float, the rest of the stored float, as the original's code does; the
// decomp's double bounds above are floats there.
void CStranger::leanToPistolsPitch(float weight) {
    const CExtendedFloat mean =
        (CExtendedFloat(right_arm_aim_.target_pitch) + CExtendedFloat(left_arm_aim_.target_pitch)) *
        CExtendedFloat(0.5);
    const float pitch = mean.toFloat();
    float lean = 0.0F;
    if (mean < CExtendedFloat(0.0)) {
        lean = ((CExtendedFloat(pitch) - CExtendedFloat(kLeanDownFrom)) /
                (CExtendedFloat(kLeanDownTo) - CExtendedFloat(kLeanDownFrom)) *
                CExtendedFloat(kMostLean))
                   .toFloat();
    }
    if (pitch > 0.0F) {
        lean =
            ((CExtendedFloat(pitch) - CExtendedFloat(kLeanUpFrom)) /
             (CExtendedFloat(kLeanUpTo) - CExtendedFloat(kLeanUpFrom)) * CExtendedFloat(kMostLean))
                .toFloat();
    }
    const CExtendedFloat leaned =
        (CExtendedFloat(1.0) -
         CExtendedFloat(getLayerActionBlendWeight(stranger::kCoatPocketPose))) *
        CExtendedFloat(weight) * CExtendedFloat(lean);
    if (leaned > CExtendedFloat(0.0)) {
        getModel().applyRotationToHierarchy(quaternionFromAngleX(pitch), leaned.toFloat(),
                                            bones_.spine1, stranger::blendWeightCallback);
    }
}

// The weight, as far through the draw as he is, less the kickback's share of it, is summed at
// the x87's precision. His upper arm turns to its aim from nineteen twentieths of the way
// toward his side, his forearm from all the way and on round to point ahead.
// deferred: his upper arm raised by his gun's recoil (arm_recoil_blend), with
//   CStranger::updateArmRecoilBlend, which raises it
// nocedit 0x005c02b0
// nocturne 0x0053a260
// bw1 0x0058aab0
// bw2 0x00567fd0
void CStranger::applyArmAimRotation(EArmSide side) {
    const bool left = side == EArmSide::kLeft;
    const int upper_arm = left ? bones_.bones.left_upper_arm : bones_.bones.right_upper_arm;
    const int forearm = left ? bones_.bones.left_forearm : bones_.bones.right_forearm;
    const float quarter_turn = left ? kQuarterTurn : -kQuarterTurn;
    const SArmAim &aim = left ? left_arm_aim_ : right_arm_aim_;
    const common::CQuaternion4f to_side = quaternionFromAngleY(quarter_turn);
    const common::CQuaternion4f ahead = quaternionFromAngleZ(quarter_turn);
    const CExtendedFloat through(getLayerActionT());
    const float weight =
        ((CExtendedFloat(1.0) -
          ((CExtendedFloat(1.0) - CExtendedFloat(aim.kickback_factor)) * through)) *
         through)
            .toFloat();
    if (!(weight > 0.0F)) {
        return;
    }
    CDeformableModelInstance &model = getModel();
    const SLayerAction &action = getLayerAction(getLayerActionIndex());
    const int motion = model.getMotionList()->findMotionIndex(action.motion_name, true);
    model.blendMotion(motion, model.markerPositionToFrame(motion, getLayerActionT()), weight,
                      upper_arm, blendWeightCallback);
    const common::CQuaternion4f turn = multiplyQuaternion(quaternionFromAngleX(aim.target_pitch),
                                                          quaternionFromAngleY(aim.target_yaw));
    const common::CQuaternion4f nearly_to_side =
        slerpQuaternion(kNoTurn, to_side, kUpperArmTowardSide);
    const auto upper = static_cast<std::size_t>(upper_arm);
    model.setBoneRotation(upper_arm,
                          slerpQuaternion(model.getPose().pose_data.bone_rotations.at(upper),
                                          multiplyQuaternion(nearly_to_side, turn), weight));
    model.blendBoneRotations(multiplyQuaternion(multiplyQuaternion(to_side, ahead), turn), weight,
                             forearm, blendWeightCallback);
}

// nocedit 0x005baee0
// nocturne 0x00534e90
// bw1 0x00585040
// bw2 0x005625c0
float stranger::blendWeightCallback(int /*current_bone_index*/, int /*target_bone_index*/,
                                    float blend_weight, int hierarchy_distance,
                                    CDeformableModelInstance & /*instance*/) {
    if (hierarchy_distance <= 0) {
        return static_cast<float>(static_cast<double>(blend_weight) *
                                  static_cast<double>(kAtTheBoneShare));
    }
    if (hierarchy_distance == 1) {
        return static_cast<float>(static_cast<double>(blend_weight) *
                                  static_cast<double>(kOneBelowShare));
    }
    return blend_weight;
}

// Only his first cloth, his coat, and only while he isn't dead. The pocket's points are held or
// let go after the sleeves', so the one they share is held by either only as the pocket's is.
// nocedit 0x005c6220
// nocturne 0x005402f0
// bw1 0x005917b0
// bw2 0x0056eb60
void CStranger::updateClothSimulation() {
    const auto cloths = getClothList().getCloths();
    if (cloths.empty()) {
        return;
    }
    bool sleeves_held = false;
    bool pocket_held = false;
    if (getDeathState() != EDeathState::DEATH_STATE_DEAD) {
        const int layer_action = getLayerActionIndex();
        const float through = getLayerActionT();
        sleeves_held = inSpan(kHolsterSpans, layer_action, through);
        pocket_held = inSpan(kPocketSpans, layer_action, through);
    }
    CCloth &coat = *cloths.front();
    const auto hold = [&coat](std::span<const int> points, std::string_view bone, bool held) {
        for (const int point : points) {
            if (held) {
                coat.grabCloth(bone, point);
            } else {
                coat.resetState(point);
            }
        }
    };
    hold(kLeftSleeve, kLeftForearm, sleeves_held);
    hold(kRightSleeve, kRightForearm, sleeves_held);
    hold(kPocket, kLeftForearm, pocket_held);
    const EStrangerState state = currentState();
    if (state == EStrangerState::kLadderUp) {
        coat.setWindVelocity({.z = -kClimbingWind});
    } else if (state == EStrangerState::kLadderDown) {
        coat.setWindVelocity({.z = kClimbingWind});
    }
}

} // namespace nocturne::core
