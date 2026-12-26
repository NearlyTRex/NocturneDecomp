#include "common/math/vector3f.h"
#include "core/charactr/walkstate.h"
#include "core/gore/bloodtype.h"
#include "core/path/pathmap.h"
#include "core/platfrm/platform.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/werewolf/werewolfstates.h"
#include "core/werewolf/werewolftype.h"
#include "engine/console/console.h"
#include "tests/mocks/core/wolffixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <optional>
#include <tuple>

namespace nocturne::core {
namespace {

using namespace werewolf;
using ::testing::_;
using ::testing::ElementsAre;
using ::testing::Eq;

using CWerewolfProcessTest = CWolfFixture;

TEST_F(CWerewolfProcessTest, WithNoHeroNearItWaitsAndStopsEating) {
    hero_.setLocation({.position = {.x = 1000.0F}});
    wolf_.setLocation({.position = {.y = 5.0F}});
    EXPECT_CALL(actor_sounds_, killSound(0U));
    frame(kStandState);
    EXPECT_EQ(position().y, 5.0F);
}

TEST_F(CWerewolfProcessTest, AForestsPhaseRunsOutOfTime) {
    givenNoVictim();
    frame(kStandState);
    EXPECT_EQ(wolf_.getPhaseTimer(), 10.0F);
    givenWolf({.type = EWerewolfType::kForest, .phase_timer = 0.015F});
    givenNoVictim();
    for (int i = 0; i < 4; ++i) {
        frame(kStandState);
    }
    EXPECT_NEAR(wolf_.getPhaseTimer(), -0.005F, 1e-6F);
}

TEST_F(CWerewolfProcessTest, EatingItSpillsAMouthful) {
    givenNoVictim();
    EXPECT_CALL(gore_effects_, spawnBloodBurst(isAt(kJaw), Eq(std::nullopt),
                                               ::testing::AllOf(::testing::Ge(2), ::testing::Le(3)),
                                               EBloodType::kRed));
    frame(kEatSignal);
}

TEST_F(CWerewolfProcessTest, DoneWithHiramItIsDeleted) {
    givenNoVictim();
    frame(kStandState);
    EXPECT_TRUE(actor_mission_.getMarkedActors().empty());
    frame(kDeleteSignal);
    EXPECT_THAT(actor_mission_.getMarkedActors(), ElementsAre(&wolf_));
}

TEST_F(CWerewolfProcessTest, ItsOtherSignalsAreItsSteps) {
    givenNoVictim();
    EXPECT_CALL(actor_sounds_, playActorSound(&wolf_, ::testing::HasSubstr("footstep"), _));
    frame(kStepSignal);
}

// Upright it bounds along when left behind, but for where it must turn as fast as it can.
TEST_F(CWerewolfProcessTest, OnAScriptsWalkItGoesAsTheWalkDoes) {
    struct SCase {
        int from = kStandState;
        common::CVector3f to;
        EWalkState walk = EWalkState::kWalking;
        int sent = kWalkState;
    };
    for (const SCase &test :
         {SCase{.to = {.z = 15.0F}},
          SCase{.from = kStandOnFoursState, .to = {.z = 15.0F}, .sent = kWalkOnFoursState},
          SCase{.to = {.z = 40.0F}, .walk = EWalkState::kRunning, .sent = kJumpState},
          SCase{.from = kWalkOnFoursState,
                .to = {.z = 40.0F},
                .walk = EWalkState::kRunning,
                .sent = kWalkOnFoursState},
          SCase{.to = {.x = 40.0F}, .walk = EWalkState::kRunning},
          SCase{.from = kWalkState,
                .to = {.z = 1.0F},
                .walk = EWalkState::kIdle,
                .sent = kStandState}}) {
        standAtOrigin();
        other_hero_.setLocation({.position = test.to});
        other_hero_.getPathMap()->updateIfNeeded(test.to, true);
        wolf_.setWalkTarget(&other_hero_, 5.0F, 20.0F);
        EXPECT_EQ(frame(test.from), test.sent) << test.to.x << " " << test.to.z;
        EXPECT_EQ(wolf_.getWalkState(), test.walk) << test.to.x << " " << test.to.z;
    }
}

TEST_F(CWerewolfProcessTest, WithNoWayOnAScriptsWalkItStandsAndSaysSo) {
    other_hero_.setLocation({.position = {.y = 30.0F, .z = 15.0F}});
    wolf_.setWalkTarget(&other_hero_, 5.0F, 20.0F);
    EXPECT_EQ(frame(kWalkState), kStandState);
    EXPECT_EQ(game_parts_.getConsole().getRow(1), "Wolf confused while walking to scriptDest!");
}

TEST_F(CWerewolfProcessTest, OnAllFoursItIsLonger) {
    givenNoVictim();
    for (const auto &[type, state, radius] :
         {std::tuple{EWerewolfType::kTrain, kStandState, 1.5F},
          std::tuple{EWerewolfType::kTrain, kStandOnFoursState, 2.25F},
          std::tuple{EWerewolfType::kTrainAlpha, kStandState, 2.0F},
          std::tuple{EWerewolfType::kTrainAlpha, kWalkOnFoursState, 3.0F}}) {
        givenWolf({.type = type});
        frame(state);
        EXPECT_EQ(wolf_.getCollisionCylinder().radius, radius) << state;
    }
}

// It doesn't even fall, but on a platform it goes with it.
TEST_F(CWerewolfProcessTest, StandingDeadOrWithHiramItStaysWhereItIs) {
    givenNoVictim();
    const auto falls = [this](int state) {
        wolf_.setLocation({.position = {.y = 5.0F}});
        frame(state, 0.02F);
        return position().y < 5.0F;
    };
    for (const int state : {kStandState, kDeadState, kStandOnFoursState, kKillHiramState}) {
        EXPECT_FALSE(falls(state)) << state;
    }
    EXPECT_TRUE(falls(kHowlState));
    CPlatform platform{classes_};
    actor_set_.setGround(0.0F, &platform, {.y = 1.0F});
    common::CVector3f place;
    common::CVector3f turn;
    wolf_.setPositionAndOrientation(&place, &turn);
    frame(kHowlState);
    ASSERT_EQ(wolf_.getStandingPlatform(), &platform);
    const std::size_t sweeps = actor_set_.getSweeps().size();
    frame(kKillHiramState);
    EXPECT_GT(actor_set_.getSweeps().size(), sweeps);
}

TEST_F(CWerewolfProcessTest, ItsEyesPhaseTurnsInTwoSeconds) {
    givenNoVictim();
    const float start = wolf_.getEyeGlowPhase();
    frame(kStandState, 0.02F);
    EXPECT_NEAR(wolf_.getEyeGlowPhase(), start + 0.01F, 1e-6F);
}

// From its neck, 2.7 up, a chain of 5 reaches 3.7565 across at 3.3 above it.
TEST_F(CWerewolfProcessTest, ItsChainPullsItBack) {
    givenWolf({.anchor = "Post"});
    givenVictim({.z = -40.0F});
    post_.setLocation({.position = {.y = 6.0F, .z = 8.0F}});
    frame(kHowlState);
    EXPECT_NEAR(position().z, 4.2435F, 1e-3F);
    EXPECT_EQ(position().x, 0.0F);
}

TEST_F(CWerewolfProcessTest, UnderALowAnchorItIsDrawnToIt) {
    givenWolf({.anchor = "Post"});
    givenVictim({.z = -40.0F});
    post_.setLocation({.position = {.x = 1.0F, .y = 1.9F, .z = 3.0F}});
    frame(kHowlState);
    EXPECT_NEAR(position().x, 1.0F, 1e-4F);
    EXPECT_NEAR(position().z, 3.0F, 1e-4F);
}

TEST_F(CWerewolfProcessTest, AChainPullsOnlyAsItHuntsAndOverreaches) {
    givenWolf({.anchor = "Post"});
    const auto pulls = [this](const common::CVector3f &anchor) {
        standAtOrigin();
        post_.setLocation({.position = anchor});
        frame(kHowlState);
        return position().z != 0.0F;
    };
    givenNoVictim();
    EXPECT_FALSE(pulls({.y = 6.0F, .z = 8.0F})) << "hunting no one";
    givenVictim({.z = -40.0F});
    EXPECT_FALSE(pulls({.y = 4.0F, .z = 2.0F})) << "in reach";
    EXPECT_FALSE(pulls({.y = 20.0F, .z = 1.0F})) << "from above its length";
    EXPECT_TRUE(pulls({.y = 6.0F, .z = 8.0F}));
}

TEST_F(CWerewolfProcessTest, ItIsAimedAtByItsUpperSpine) {
    common::CVector3f point;
    EXPECT_EQ(wolf_.getTargetPoints(&point), 1);
    EXPECT_THAT(point, isAt({.y = 2.0F}));
}

} // namespace
} // namespace nocturne::core
