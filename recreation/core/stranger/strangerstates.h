#pragma once

namespace nocturne::core::stranger {

// His states, as STRANGER.SKL numbers them.
constexpr int kStandState = 0;
constexpr int kWalkState = 1;
constexpr int kBackUpState = 2;
constexpr int kRunState = 3;
constexpr int kStrafeLeftState = 4;
constexpr int kStrafeRightState = 5;
// His jumps: the start, the rise, the descent he lands from, and the landing.
constexpr int kRunJumpStartState = 7;
constexpr int kRunJumpMiddleState = 8;
constexpr int kRunJumpLandState = 9;
constexpr int kRunJumpEndState = 10;
constexpr int kStandJumpStartState = 11;
constexpr int kStandJumpMiddleState = 12;
constexpr int kStandJumpLandState = 13;
// The last state of his jumps, all off the ground.
constexpr int kStandJumpEndState = 14;
// A fall, and its landing: softly, hurt, or dead.
constexpr int kFallingState = 15;
constexpr int kFallEndState = 16;
constexpr int kFallEndHurtState = 17;
constexpr int kFallEndSplatState = 18;
// His pick-ups and put-downs: from the ground, at his waist, and of a crate, from a shelf too.
constexpr int kPickUpState = 19;
constexpr int kPickUpWaistState = 21;
constexpr int kPutDownWaistState = 22;
constexpr int kPickUpCrateState = 23;
constexpr int kPickUpCrateShelfState = 24;
constexpr int kPutDownCrateState = 25;
constexpr int kPutDownCrateShelfState = 26;
constexpr int kRummageState = 27;
constexpr int kOpenDoorState = 28;
constexpr int kOpenDoorSlideLeftState = 29;
constexpr int kOpenDoorSlideRightState = 30;
constexpr int kPullLeverState = 31;
constexpr int kGetGrabbedState = 34;
constexpr int kHurtState = 36;
constexpr int kDieState = 40;
constexpr int kDeadState = 41;
constexpr int kLadderUpState = 42;
constexpr int kLadderDownState = 43;
constexpr int kSittingState = 46;

// The actions that wait on a motion's signal, and none.
constexpr int kNoAction = 0;
constexpr int kStashAction = 1;
constexpr int kPlaceAction = 2;
constexpr int kTossAction = 3;
constexpr int kPickUpAction = 4;
constexpr int kOpenDoorAction = 5;
constexpr int kPutDownAction = 6;
constexpr int kMeleeAction = 7;

// The poses his arms are drawn between by his layer actions.
constexpr int kStandPose = 0;
constexpr int kHolstersPose = 1;
constexpr int kAimPistolsPose = 2;
constexpr int kCoatPocketPose = 3;
constexpr int kAimShotgunPose = 4;
constexpr int kAimFlameThrowerPose = 5;
constexpr int kTossAimPose = 6;
constexpr int kAimTommyPose = 7;
constexpr int kSpearHoldPose = 8;
constexpr int kHoldCratePose = 9;
constexpr int kGasMaskPose = 10;
constexpr int kShotgunRecoilPose = 11;
constexpr int kSpearSwingPose = 12;

// His layer actions, in the order he has them, as their motions name them.
constexpr int kStandToHolstersLayerAction = 0;
constexpr int kHolstersToAimPistolsLayerAction = 1;
constexpr int kStandToCoatPocketLayerAction = 2;
constexpr int kCoatPocketToAimShotgunLayerAction = 3;
constexpr int kCoatPocketToAimFlameThrowerLayerAction = 4;
constexpr int kHolstersToCoatPocketLayerAction = 5;
constexpr int kStandToTossAimLayerAction = 6;
constexpr int kTossAimToStandLayerAction = 7;
constexpr int kShotgunRecoilLayerAction = 8;
constexpr int kCoatPocketToAimTommyLayerAction = 9;
constexpr int kSpearStabLayerAction = 12;
constexpr int kSpearSwingLayerAction = 13;
// The layer action of an object taken up in hand.
constexpr int kTakeUpLayerAction = 14;
constexpr int kCoatPocketToGasMaskLayerAction = 15;
// His last layer action.
constexpr int kLastLayerAction = 16;

} // namespace nocturne::core::stranger
