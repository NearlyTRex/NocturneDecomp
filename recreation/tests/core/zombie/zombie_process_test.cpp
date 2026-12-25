#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/zombie/zombie.h"
#include "core/zombie/zombiestates.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/core/zombiefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <map>
#include <string_view>
#include <tuple>

namespace nocturne::core {
namespace {

using namespace zombie;
using ::testing::_;
using ::testing::ElementsAre;

constexpr std::string_view kGroan = "zom-s0?.wav";
// A state in which it does nothing of its own.
constexpr int kIdleState = kPickAssState;
// Frames of a swing before, in and after its strike.
constexpr float kRaising = 2.0F;
constexpr float kStriking = 6.0F;
constexpr float kDone = 15.0F;

class CZombieProcessTest : public CZombieFixture {
protected:
    CZombieProcessTest() {
        givenZombie();
    }
};

TEST_F(CZombieProcessTest, WithNoHeroNearItWaits) {
    placeHero({.x = 200.0F});
    zombie_.setLocation({.position = {.y = 5.0F}});
    frame(kStandState);
    EXPECT_EQ(zombie_.getLocation().position.y, 5.0F);
}

// Drawn toward the point between the other's hands, five units a second.
TEST_F(CZombieProcessTest, HeldItIsOnlyDragged) {
    CTestZombie holder(classes_);
    holder.getModel().init("zombie1.dfm");
    holder.setup();
    play(holder, kGrabState);
    holder.getModel().updateAnimation();
    holder.setLocation({.position = {.z = 10.0F}});
    lose(kHeadPart);
    ASSERT_EQ(zombie_.getGrabbed(&holder, CZombie::kDraggingGrab), 1);
    EXPECT_EQ(frame(kStandState, 0.0F, 7.0F), -1);
    EXPECT_NEAR(zombie_.getLocation().position.z, 5.0F * kStep, 1e-5F);
    EXPECT_EQ(zombie_.getHitPoints(), 100.0F);
    EXPECT_EQ(zombie_.getGrabber(), &holder);
    play(holder, kStandState);
    frame(kStandState);
    EXPECT_EQ(zombie_.getGrabber(), nullptr);
}

TEST_F(CZombieProcessTest, WhatIsNoCharacterCantHoldIt) {
    CTestActor hook(kTestBaseType);
    zombie_.getGrabbed(&hook, CZombie::kDraggingGrab);
    frame(kStandState);
    EXPECT_EQ(zombie_.getGrabber(), nullptr);
}

// Two seconds after its last groan.
TEST_F(CZombieProcessTest, HurtAgainLaterItGroansAgain) {
    expectSound(zombie_, kGroan, 2);
    strike(zombie_, 1.0F);
    frame(kIdleState, 0.0F, 1.0F);
    strike(zombie_, 1.0F);
    frame(kIdleState, 0.0F, 1.0F);
    strike(zombie_, 1.0F);
}

// Six seconds without its head, or both forearms, once.
TEST_F(CZombieProcessTest, MaimedItBleedsToDeath) {
    const auto lives = [this] {
        frame(kIdleState, 0.0F, 3.0F);
        const bool lived = zombie_.getHitPoints() > 0.0F;
        zombie_.setHitPoints(100.0F);
        return lived;
    };
    lose(kLeftForearm);
    EXPECT_TRUE(lives());
    EXPECT_TRUE(lives());
    EXPECT_TRUE(lives());
    lose(kRightForearm);
    EXPECT_TRUE(lives());
    EXPECT_FALSE(lives());
    EXPECT_TRUE(lives());
    EXPECT_TRUE(lives());
    zombie_.setup();
    zombie_.getModel().showAllParts();
    lose(kHeadPart);
    EXPECT_TRUE(lives());
    EXPECT_FALSE(lives());
}

// On a walk it is given it chases as that goes, and stands with no way or once it stops.
TEST_F(CZombieProcessTest, OnAWalkItGoesAsTheWalkDoes) {
    CTestHero target{classes_};
    target.setActorName("Target");
    for (const auto &[height, least, most, state, move] :
         {std::tuple{0.0F, 1.0F, 20.0F, kGrabState, kChaseState},
          std::tuple{0.0F, 1.0F, 20.0F, kChaseState, -1},
          std::tuple{0.0F, 1.0F, 2.0F, kGrabState, kChaseState},
          std::tuple{0.0F, 20.0F, 30.0F, kGrabState, kStandState},
          std::tuple{30.0F, 1.0F, 20.0F, kGrabState, kStandState}}) {
        target.setLocation({.position = {.y = height, .z = 10.0F}});
        zombie_.setWalkTarget(&target, least, most);
        EXPECT_EQ(frame(state), move) << move;
    }
    EXPECT_THAT(consoleLines(), ElementsAre("Zombie confused while following Target",
                                            "Zombie confused while walking to scriptDest!"));
}

// Its motion moves it as it chases, and turns it half a half turn a second.
TEST_F(CZombieProcessTest, ItStepsAsItsMotionDoesTowardItsVictim) {
    givenVictim({.z = 40.0F});
    zombie_.getModel().setAccumulatedRootMotion({.z = 0.25F});
    frame(kChaseState);
    EXPECT_FLOAT_EQ(zombie_.getLocation().position.z, 0.25F);
    standAtOrigin();
    givenVictim({.x = 40.0F});
    frame(kChaseState);
    EXPECT_NEAR(zombie_.getOrientation().y, 1.5707963F * kStep, 1e-5F);
}

TEST_F(CZombieProcessTest, DeadItLeavesAPoolOfBloodAndBleedsNoMore) {
    constexpr int kFrames = 100;
    lose(kHeadPart);
    EXPECT_CALL(gore_effects_, createBloodPool);
    frame(kDeadState);
    EXPECT_TRUE(zombie_.hasLeftBloodPool());
    EXPECT_CALL(gore_effects_, spawnBloodParticles).Times(0);
    for (int i = 0; i < kFrames; ++i) {
        frame(kDeadState);
    }
}

// In its grave its motion moves it nowhere, and rising it goes where that does, by the way it
// faces, without falling.
TEST_F(CZombieProcessTest, InItsGraveItStaysAndRisingItFollowsItsMotion) {
    const auto moved_in = [this](int state) {
        zombie_.setLocation({.position = {.y = 5.0F}});
        zombie_.setOrientation({.y = 1.5707964F});
        zombie_.updateOrientationMatrix();
        zombie_.getModel().setAccumulatedRootMotion({.y = 1.0F, .z = 2.0F});
        frame(state);
        return zombie_.getLocation().position;
    };
    EXPECT_THAT(moved_in(kInGraveState), isAt({.y = 5.0F}));
    EXPECT_THAT(moved_in(kRiseState), isAt({.x = 2.0F, .y = 6.0F}));
    EXPECT_THAT(moved_in(kIdleState), isAt({.x = 2.0F, .y = 6.0F - (0.32F * kStep)}));
}

// One it runs into as it chases, that it faces: either of two ways.
TEST_F(CZombieProcessTest, ItBangsOnADoorInItsWay) {
    constexpr int kFrames = 200;
    CTestDoor door{classes_};
    const auto runs_into = [&](CDemonActor *met, const common::CVector3f &place, int state) {
        actor_set_ = CFakeActorSet();
        actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
        actor_set_.setSweepResults({{.along = 0.5F, .actor = met, .normal = {.z = -1.0F}}});
        door.setLocation({.position = place});
        standAtOrigin();
        zombie_.getModel().setAccumulatedRootMotion({.z = 0.5F});
        return frame(state);
    };
    givenVictim({.z = 40.0F});
    std::map<int, int> ways;
    for (int i = 0; i < kFrames; ++i) {
        ++ways[runs_into(&door, {.z = 3.0F}, kChaseState)];
    }
    EXPECT_EQ(ways.size(), 2U);
    EXPECT_NEAR(ways[kFirstBangDoorState], kFrames * 0.5, 30.0);
    EXPECT_NEAR(ways[kSecondBangDoorState], kFrames * 0.5, 30.0);
    EXPECT_EQ(runs_into(&door, {.x = 3.0F, .z = 3.0F}, kChaseState), -1);
    EXPECT_EQ(runs_into(&door, {.z = 3.0F}, kIdleState), -1);
    EXPECT_EQ(runs_into(&hero_, {.z = 3.0F}, kChaseState), -1);
}

// A swing's steps, three tenths of a unit a second; a grab's, three.
TEST_F(CZombieProcessTest, AttackingItStepsIntoReach) {
    givenVictim({.z = 3.0F});
    frame(kGrabState);
    EXPECT_NEAR(zombie_.getLocation().position.z, 3.0F * kStep, 1e-4F);
    givenHolding(kClub);
    givenVictim({.z = 5.0F});
    frame(kSwingState, kRaising);
    EXPECT_NEAR(zombie_.getLocation().position.z, 0.3F * kStep, 1e-4F);
}

TEST_F(CZombieProcessTest, OutOfReachItGivesUpItsAttack) {
    givenVictim({.z = 4.2F});
    EXPECT_EQ(frame(kGrabState), -1);
    standAtOrigin();
    givenVictim({.z = 4.5F});
    EXPECT_EQ(frame(kGrabState), kChaseState);
    standAtOrigin();
    givenVictim({.x = 1.3F});
    EXPECT_EQ(frame(kGrabState), kChaseState);
    EXPECT_EQ(zombie_.getOrientation().y, 0.0F);
    EXPECT_THAT(consoleLines(), ElementsAre("Zombie giving up attack", "Zombie giving up attack"));
}

TEST_F(CZombieProcessTest, ItsClubStrikesBetweenItsMarkers) {
    givenHolding(kClub);
    givenVictim({.z = 3.0F});
    frame(kSwingState, kRaising);
    frame(kSwingState, kDone);
    EXPECT_TRUE(thing_.strikes.empty());
    frame(kSwingState, kStriking);
    EXPECT_THAT(thing_.strikes, ElementsAre(2));
}

// How often it bleeds from under its torso, which it still has.
TEST_F(CZombieProcessTest, OnlyHalfAZombieBleedsFromUnderItsTorso) {
    constexpr int kFrames = 1000;
    const auto count_drops = [this] {
        int drops = 0;
        EXPECT_CALL(gore_effects_, spawnBloodParticles(isAt({.y = 2.0F}), _, _))
            .WillRepeatedly([&drops] { ++drops; });
        for (int i = 0; i < kFrames; ++i) {
            frame(kIdleState);
        }
        ::testing::Mock::VerifyAndClearExpectations(&gore_effects_);
        return drops;
    };
    EXPECT_EQ(count_drops(), 0);
    givenZombie({.model = "zombie2.dfm"}, "waist01");
    EXPECT_NEAR(count_drops(), kFrames * 0.2, kFrames * 0.05);
    EXPECT_EQ(zombie_.getModel().getPartVisibility(1), EPartVisibility::kShown);
    lose(kTorso);
    EXPECT_NEAR(count_drops(), kFrames * 0.5, kFrames * 0.06);
}

} // namespace
} // namespace nocturne::core
