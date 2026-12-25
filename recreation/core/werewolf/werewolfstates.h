#pragma once

namespace nocturne::core::werewolf {

// Of its motions' states, as WEREWOLF.SKL numbers them. On all fours it has a stand, a walk and
// hurts of its own, each three hurts to choose from.
constexpr int kStandState = 0;
constexpr int kWalkState = 1;
constexpr int kBiteState = 2;
constexpr int kLeftClawState = 3;
constexpr int kRightClawState = 4;
constexpr int kHowlState = 7;
constexpr int kJumpState = 8;
constexpr int kFirstHurtOnFoursState = 9;
constexpr int kDyingState = 12;
constexpr int kDeadState = 13;
constexpr int kStandOnFoursState = 14;
constexpr int kWalkOnFoursState = 15;
constexpr int kFirstHurtState = 16;
constexpr int kEatingState = 19;
constexpr int kKillHiramState = 20;
constexpr int kBlindState = 22;

[[nodiscard]] constexpr bool isOnFours(int state) {
    return state == kStandOnFoursState || state == kWalkOnFoursState;
}

} // namespace nocturne::core::werewolf
