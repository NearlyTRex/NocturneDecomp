#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/quaternion4f.h"
#include "core/actor/notported.h"
#include "core/charactr/deathstate.h"
#include "core/cloth/cloth.h"
#include "core/cloth/clothlist.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/xform/xform.h"

#include <algorithm>
#include <array>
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
// The states he turns toward what he reaches for in: picking up and putting down at his waist, a
// crate, and pulling a lever.
constexpr auto kReachingStates = std::to_array(
    {EStrangerState::kPickUp, EStrangerState::kPickUpWaist, EStrangerState::kPutDownWaist,
     EStrangerState::kPickUpCrate, EStrangerState::kPickUpCrateShelf, EStrangerState::kPutDownCrate,
     EStrangerState::kPutDownCrateShelf, EStrangerState::kPullLever});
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

} // namespace

// deferred: his turn on the spot blended into his pose (blendWithPoseData), with
//   CStranger::updateTurnBlending and CStranger::extractTurnPose
// deferred: his head pitched to his right arm's aim while the goggles are on (the decomp's
//   NOCTURNE_AUTHENTIC_GOGGLE_LOOK: always, where the original did only with his guns drawn and a
//   weapon), with the goggles
// deferred: his body turned toward what he reaches for while picking up, putting down or pulling
//   a lever (applyRotationToHierarchy), toward the lever's handle (CLever::getHandlePosition) and
//   by the carried object's height (getCarriedObjectVerticalOffset), with CLever and the code
//   that carries, his pose quitting in those states until then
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
    if (std::ranges::contains(kReachingStates, currentState())) {
        quitNotPorted("CStranger", "turning toward what he reaches for");
    }
}

// A layer action from his stand is blended by how far through it he is, one back to it by how far
// he has to go, and a share of being grabbed, hurt, dying or dead takes as much away; summed at
// the x87's precision. A NaN blend is left off. Over his spine1 and the bones below it. Reaching
// his holsters, his hands turn with his forearms as far as he is through it.
// An index past his last is fatal.
// deferred: BW1 and BW2's, which have more layer actions, with a read of their bodies
// deferred: the quits' poses: holding a crate, its weight by his motion's marker
//   (frameToMarkerPosition) and his arms turned round its width (applyRotationToHierarchy); his
//   arms turned to their aims drawing his pistols (applyArmAimRotation); and his upper body turned
//   to his aim by the aiming layer action's weight (getLayerActionBlendWeight), with
//   CStranger::applyArmAimRotation and the code that carries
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
    if (index == stranger::kHolstersToAimPistolsLayerAction) {
        quitNotPorted("CStranger", "applyArmAimRotation");
    }
    if (std::ranges::contains(kAimingLayerActions, index)) {
        quitNotPorted("CStranger", "turning his upper body to his aim");
    }
    CDeformableModelInstance &model = getModel();
    const int motion = model.getMotionList()->findMotionIndex(action.motion_name, true);
    model.blendMotion(motion, model.markerPositionToFrame(motion, through), weight, bones_.spine1,
                      blendWeightCallback);
    if (index == stranger::kStandToHolstersLayerAction) {
        const auto turnWithForearm = [&model, through](int hand, int forearm) {
            const auto &rotations = model.getPose().pose_data.bone_rotations;
            model.setBoneRotation(
                hand, slerpQuaternion(rotations.at(static_cast<std::size_t>(hand)),
                                      rotations.at(static_cast<std::size_t>(forearm)), through));
        };
        turnWithForearm(bones_.bones.right_hand, bones_.bones.right_forearm);
        turnWithForearm(bones_.bones.left_hand, bones_.bones.left_forearm);
    }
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
