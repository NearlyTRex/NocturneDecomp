#pragma once

#include "core/fwd.h"

#include <cstddef>

namespace nocturne::core::ghoul {

// Of its motions' states, as GUUL.SKL numbers them. A hurt or a way to die is asked for by its
// own number, and plays in the state after the hurts or the deaths.
constexpr int kStandState = 0;
constexpr int kWalkState = 1;
constexpr int kLeftSwipeState = 2;
constexpr int kFirstHurtState = 3;
constexpr int kSecondHurtState = 4;
constexpr int kFirstDeathState = 6;
constexpr int kSecondDeathState = 7;
constexpr int kStakedDeathState = 8;
constexpr int kDyingState = 9;
constexpr int kDeadState = 10;
constexpr int kGrabState = 11;
constexpr int kRightSwipeState = 12;
constexpr int kEatState = 13;
constexpr int kEatOneArmedState = 14;
constexpr int kSpasmState = 15;
constexpr int kRiseState = 16;
constexpr int kRunState = 17;

// Of its parts, as getParts gives them.
constexpr std::size_t kRightUpperArmPart = 0;
constexpr std::size_t kRightForearmPart = 1;
constexpr std::size_t kLeftUpperArmPart = 2;
constexpr std::size_t kLeftForearmPart = 3;
constexpr std::size_t kLowerTorsoPart = 8;
constexpr std::size_t kUpperTorsoPart = 9;
constexpr std::size_t kHeadPart = 10;

// How long it may be stuck on its way to the dark.
constexpr float kStuckSeconds = 1.0F;
// How long after it falls dead it first spasms.
constexpr float kSoonestSpasm = 4.0F;
constexpr float kLatestSpasm = 10.0F;

// A time drawn between the two, in 16.16.
[[nodiscard]] int drawFixedSeconds(CActor &classes, float soonest, float latest);

} // namespace nocturne::core::ghoul
