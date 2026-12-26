#include "common/math/vector3f.h"
#include "core/ghoul/ghoulstates.h"
#include "core/waypoint/waypoint.h"
#include "tests/mocks/core/ghoulfixture.h"
#include "tests/mocks/core/testenemy.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>

namespace nocturne::core {
namespace {

using namespace ghoul;

class CGhoulHideTest : public CGhoulFixture {
protected:
    // Hiding there, a second or two before it leaves.
    void hideAt(const common::CVector3f &position) {
        givenDarkWayPoint(position);
        ghoul_.findDarkWayPoint(0.0F);
        ASSERT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_);
    }

    CWayPoint other_waypoint_{classes_};
};

TEST_F(CGhoulHideTest, TheLastWaypointNamedAsDarkIsItsHidingPlace) {
    CWayPoint lit(classes_);
    lit.setActorName("LightPoint");
    givenDarkWayPoint({.z = 10.0F});
    other_waypoint_.setActorName("DARKPOINT_cellar");
    actor_set_.setActors({&dark_waypoint_, &other_waypoint_, &lit, &hero_});
    ghoul_.findDarkWayPoint(kStep);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), &other_waypoint_);
}

TEST_F(CGhoulHideTest, ItLooksEverySecondOrTwo) {
    ghoul_.findDarkWayPoint(kStep);
    ASSERT_EQ(ghoul_.getDarkWayPoint(), nullptr);
    givenDarkWayPoint({.z = 10.0F});
    ghoul_.findDarkWayPoint(0.9F);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
    ghoul_.findDarkWayPoint(1.2F);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_);
}

TEST_F(CGhoulHideTest, NoTwoGhoulsHideInOnePlace) {
    CTestGhoul first(classes_);
    givenDarkWayPoint({.z = 10.0F});
    actor_set_.setEnemies({&ghoul_, &first});
    first.findDarkWayPoint(kStep);
    ASSERT_EQ(first.getDarkWayPoint(), &dark_waypoint_);
    ghoul_.findDarkWayPoint(kStep);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
    // Its own place is still its own.
    first.findDarkWayPoint(3.0F);
    EXPECT_EQ(first.getDarkWayPoint(), &dark_waypoint_);
}

TEST_F(CGhoulHideTest, OnlyAnotherGhoulTakesAHidingPlace) {
    CTestEnemy other(classes_);
    givenDarkWayPoint({.z = 10.0F});
    actor_set_.setEnemies({&other});
    ghoul_.findDarkWayPoint(kStep);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_);
}

TEST_F(CGhoulHideTest, BadlyHurtItRunsForTheDark) {
    givenDarkWayPoint({.z = 60.0F});
    givenVictim({.z = -20.0F});
    ghoul_.setHitPoints(25.0F);
    frame(kWalkState);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
    ghoul_.setHitPoints(24.0F);
    EXPECT_EQ(frame(kWalkState), kRunState);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_);
    const float before = ghoul_.getLocation().position.z;
    EXPECT_EQ(frame(kRunState), -1);
    EXPECT_GT(ghoul_.getLocation().position.z, before);
}

TEST_F(CGhoulHideTest, WithNoArmsItDoesntHide) {
    givenDarkWayPoint({.z = 60.0F});
    givenVictim({.z = 20.0F});
    ghoul_.setHitPoints(10.0F);
    lose(kLeftForearmPart);
    lose(kRightForearmPart);
    frame(kWalkState);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
}

// Ten seconds to thirty; a walk there runs on a frame more.
TEST_F(CGhoulHideTest, OnceThereItHidesAWhile) {
    givenVictim({.z = 20.0F});
    hideAt({.z = 2.5F});
    EXPECT_EQ(frame(kWalkState), kRunState);
    EXPECT_EQ(frame(kRunState), kStandState);
    EXPECT_EQ(frame(kStandState, 0.0F, 9.9F), -1);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_);
    frame(kStandState, 0.0F, 20.2F);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
}

TEST_F(CGhoulHideTest, HidingItHealsUpToAHundred) {
    givenVictim({.z = 20.0F});
    hideAt({.z = 3.9F});
    ghoul_.setHitPoints(50.0F);
    EXPECT_EQ(frame(kStandState, 0.0F, 0.5F), -1);
    EXPECT_EQ(ghoul_.getHitPoints(), 50.5F);
    ghoul_.setHitPoints(99.9F);
    frame(kStandState, 0.0F, 0.4F);
    EXPECT_EQ(ghoul_.getHitPoints(), 100.0F);
}

TEST_F(CGhoulHideTest, AwayFromItsHidingPlaceItDoesntHeal) {
    hideAt({.z = 4.0F});
    ghoul_.setHitPoints(50.0F);
    EXPECT_EQ(frame(kStandState, 0.0F, 5.0F), -1);
    EXPECT_EQ(ghoul_.getHitPoints(), 50.0F);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_);
}

// Running, hitting twice as hard and hiding no more, until it lies dead.
TEST_F(CGhoulHideTest, StruckInHidingItGoesBerserk) {
    givenVictim({.x = 1.6F, .z = 1.5F});
    hideAt({.z = 3.0F});
    play(ghoul_, kWalkState);
    strike(ghoul_, 0.0F);
    EXPECT_FALSE(ghoul_.isBerserk());
    play(ghoul_, kStandState);
    strike(ghoul_, 0.0F);
    EXPECT_TRUE(ghoul_.isBerserk());
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
    EXPECT_EQ(game_parts_.getConsole().getRow(0), "go berzerk");
    ghoul_.findDarkWayPoint(100.0F);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
    float hardest = 0.0F;
    for (int i = 0; i < 50; ++i) {
        ghoul_.setLocation({});
        ghoul_.setOrientation({});
        ghoul_.updateOrientationMatrix();
        frame(kLeftSwipeState, 6.0F);
        ASSERT_FALSE(hero_.blows.empty());
        EXPECT_GE(hero_.blows.back().damage_amount, 14.0F);
        hardest = std::max(hardest, hero_.blows.back().damage_amount);
    }
    EXPECT_GT(hardest, 20.0F);
    givenVictim({.z = 20.0F});
    EXPECT_EQ(frame(kWalkState), kRunState);
    EXPECT_EQ(frame(kRunState), -1);
    frame(kDeadState);
    EXPECT_FALSE(ghoul_.isBerserk());
}

} // namespace
} // namespace nocturne::core
