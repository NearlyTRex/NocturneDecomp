#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/quaternion4f.h"
#include "core/actor/notported.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/xform/xform.h"

#include <algorithm>
#include <array>
#include <cstddef>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;
using stranger::kStandPose;

// A layer action blended by no more than this is left off, as a double.
constexpr double kLeastLayerBlend = 0.0001;
// The states he turns toward what he reaches for in: picking up and putting down at his waist, a
// crate, and pulling a lever.
constexpr auto kReachingStates = std::to_array(
    {stranger::kPickUpState, stranger::kPickUpWaistState, stranger::kPutDownWaistState,
     stranger::kPickUpCrateState, stranger::kPickUpCrateShelfState, stranger::kPutDownCrateState,
     stranger::kPutDownCrateShelfState, stranger::kPullLeverState});
// The layer actions his upper body turns to his right arm's aim in.
constexpr auto kAimingLayerActions = std::to_array(
    {stranger::kCoatPocketToAimShotgunLayerAction,
     stranger::kCoatPocketToAimFlameThrowerLayerAction, stranger::kStandToTossAimLayerAction,
     stranger::kTossAimToStandLayerAction, stranger::kShotgunRecoilLayerAction,
     stranger::kCoatPocketToAimTommyLayerAction});

} // namespace

// deferred: his turn on the spot blended into his pose, with CStranger::updateTurnBlending and
//   CStranger::extractTurnPose
// deferred: his head pitched to his right arm's aim while the goggles are on (the decomp's
//   GOGGLE_LOOK: always, where the original did only with his guns drawn and a weapon), with the
//   goggles
// deferred: draw_holsters2aimPistols blended into his upper body by the share he looks toward a
//   nearby actor, with CHero::tryApproachNearbyActor
// deferred: BW1 and BW2's, whose states differ, with a read of their bodies
// nocedit 0x005be520
// nocturne 0x005384d0
// bw1 0x00588ad0
// bw2 0x00565ff0
void CStranger::updateProceduralAnimation() {
    CDeformableModelInstance &model = getModel();
    model.updateAnimation();
    makeDrawDecision();
    if (std::ranges::contains(kReachingStates, model.getCurrentMotion().state_index)) {
        quitNotPorted("CStranger", "turning toward what he reaches for");
    }
}

// A layer action from his stand is blended by how far through it he is, one back to it by how far
// he has to go, and a share of being grabbed, hurt, dying or dead takes as much away; summed at
// the x87's precision. A NaN blend is left off. Over his spine1 and the bones below it. Reaching
// his holsters, his hands turn with his forearms as far as he is through it.
// An index past his last is fatal.
// deferred: BW1 and BW2's, which have more layer actions and states, with a read of their bodies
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
    CDeformableModelInstance &model = getModel();
    const float dying = model.getStateBlendWeight(stranger::kDieState) +
                        model.getStateBlendWeight(stranger::kDeadState);
    const float hurt = model.getStateBlendWeight(stranger::kHurtState) + dying;
    const CExtendedFloat taken =
        CExtendedFloat(model.getStateBlendWeight(stranger::kGetGrabbedState)) +
        CExtendedFloat(hurt);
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

} // namespace nocturne::core
