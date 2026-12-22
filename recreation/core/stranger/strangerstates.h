#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace nocturne::core::stranger {

// His states, in Nocturne's STRANGER.SKL's order. A skeleton numbers them its own way: BW1's puts
// running and walking strafes after his back-up and door pushes and pulls after his door
// slides, so they are found by name. The order is kept for the runs of states his code
// takes together, as his jumps.
enum class EStrangerState : std::uint8_t {
    kStand,
    kWalk,
    kBackUp,
    kRun,
    kStrafeLeft,
    kStrafeRight,
    kPush,
    // His jumps: the start, the rise, the descent he lands from, and the landing.
    kRunJumpStart,
    kRunJumpMiddle,
    kRunJumpLand,
    kRunJumpEnd,
    kStandJumpStart,
    kStandJumpMiddle,
    kStandJumpLand,
    kStandJumpEnd,
    // A fall, and its landing: softly, hurt, or dead.
    kFalling,
    kFallEnd,
    kFallEndHurt,
    kFallEndSplat,
    // His pick-ups and put-downs: from the ground, at his waist, and of a crate, from a shelf too.
    kPickUp,
    kPutDown,
    kPickUpWaist,
    kPutDownWaist,
    kPickUpCrate,
    kPickUpCrateShelf,
    kPutDownCrate,
    kPutDownCrateShelf,
    kRummage,
    kOpenDoor,
    kOpenDoorSlideLeft,
    kOpenDoorSlideRight,
    kPullLever,
    kGetGrabbedFront,
    kGetGrabbedBack,
    kGetGrabbed,
    kEscapeGrab,
    kHurt,
    kDie1,
    kDie2,
    kDieDrown,
    kDie,
    kDead,
    kLadderUp,
    kLadderDown,
    kAxePickUpWall,
    kAxeSwing,
    kSitting,
    kDumbWaiterUp,
    kDumbWaiterDown,
    kManhole,
    kSitGesture1,
    kSitGesture2,
    kSitGesture3,
    // A state of his skeleton's that isn't one of these.
    kOther,
};

// The names his skeleton gives his states, in their order.
constexpr auto kStateNames = std::to_array<std::string_view>({"STAND",
                                                              "WALK",
                                                              "BACKUP",
                                                              "RUN",
                                                              "STRAFE_L",
                                                              "STRAFE_R",
                                                              "PUSH",
                                                              "RUNJUMPSTART",
                                                              "RUNJUMPMIDDLE",
                                                              "RUNJUMPLAND",
                                                              "RUNJUMPEND",
                                                              "STANDJUMPSTART",
                                                              "STANDJUMPMIDDLE",
                                                              "STANDJUMPLAND",
                                                              "STANDJUMPEND",
                                                              "FALLING",
                                                              "FALLEND",
                                                              "FALLEND_HURT",
                                                              "FALLEND_SPLAT",
                                                              "PICKUP",
                                                              "PUTDOWN",
                                                              "PICKUP_WAIST",
                                                              "PUTDOWN_WAIST",
                                                              "PICKUP_CRATE",
                                                              "PICKUP_CRATE_SHELF",
                                                              "PUTDOWN_CRATE",
                                                              "PUTDOWN_CRATE_SHELF",
                                                              "RUMMAGE",
                                                              "OPEN_DOOR",
                                                              "OPEN_DOOR_SLIDE_LEFT",
                                                              "OPEN_DOOR_SLIDE_RIGHT",
                                                              "PULL_LEVER",
                                                              "GETGRABBED_FRONT",
                                                              "GETGRABBED_BACK",
                                                              "GETGRABBED",
                                                              "ESCAPEGRAB",
                                                              "HURT",
                                                              "DIE_1",
                                                              "DIE_2",
                                                              "DIE_DROWN",
                                                              "DIE",
                                                              "DEAD",
                                                              "LADDER_UP",
                                                              "LADDER_DOWN",
                                                              "AXEPICKUPWALL",
                                                              "AXESWING",
                                                              "SITTING",
                                                              "DUMBWAITER_UP",
                                                              "DUMBWAITER_DOWN",
                                                              "MANHOLE",
                                                              "SITGES1",
                                                              "SITGES2",
                                                              "SITGES3"});
static_assert(kStateNames.size() == static_cast<std::size_t>(EStrangerState::kOther));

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
constexpr int kTommyRecoilLayerAction = 10;
constexpr int kStandToSpearHoldLayerAction = 11;
constexpr int kSpearStabLayerAction = 12;
constexpr int kSpearSwingLayerAction = 13;
// The layer action of an object taken up in hand.
constexpr int kTakeUpLayerAction = 14;
constexpr int kCoatPocketToGasMaskLayerAction = 15;
// His last layer action.
constexpr int kLastLayerAction = 16;

} // namespace nocturne::core::stranger
