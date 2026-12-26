#pragma once

namespace nocturne::core::zombie {

// Of its motions' states, as the zombies' skeletons number them. Chasing, any of the three chases
// after the last is asked for by its own number, and plays in the one chase state.
constexpr int kStandState = 0;
constexpr int kChaseState = 1;
constexpr int kSwingState = 2;
constexpr int kGrabState = 3;
constexpr int kHurtState = 4;
constexpr int kDyingState = 6;
constexpr int kFirstDeadState = 7;
constexpr int kDeadState = 8;
constexpr int kLookForHeadState = 9;
constexpr int kPickUpState = 10;
constexpr int kTossState = 11;
constexpr int kInGraveState = 14;
constexpr int kRiseState = 15;
constexpr int kPickAssState = 16;
constexpr int kFirstBangDoorState = 18;
constexpr int kSecondBangDoorState = 19;
constexpr int kEatJohnState = 20;
constexpr int kFirstChaseState = 21;
constexpr int kFastChaseState = 22;
constexpr int kFirstMunchState = 24;
constexpr int kSecondMunchState = 25;
constexpr int kWaitToGetUpState = 28;

} // namespace nocturne::core::zombie
