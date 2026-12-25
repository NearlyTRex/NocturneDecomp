#include "common/math/vector3f.h"
#include "core/game/game.h"
#include "core/ghoul/ghoulstates.h"
#include "core/gore/bloodtype.h"
#include "core/platfrm/platform.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/ghoulfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <tuple>
#include <vector>

namespace nocturne::core {
namespace {

using namespace ghoul;

constexpr int kSecond = 0x10000;

class CGhoulRiseTest : public CGhoulFixture {
protected:
    // A frame lying dead, which takes the seconds.
    int lie(float seconds) {
        game_parts_.getGame().slamDT(seconds);
        return frame(kDeadState);
    }

    // Due to rise by now.
    void givenDueToRise(int lives_left = 1) {
        givenGhoul({.lives_left = lives_left, .arise_timer = -1});
        givenVictim({.z = 50.0F});
    }
};

TEST_F(CGhoulRiseTest, DownForGoodItLeavesOnePool) {
    givenGhoul({.lives_left = 0});
    ghoul_.setLocation({.position = {.x = 2.0F}});
    EXPECT_CALL(gore_effects_, createBloodPool(isAt({.x = 2.0F}), EBloodType::kRed));
    lie(kStep);
    EXPECT_TRUE(ghoul_.hasLeftBloodPool());
    lie(kStep);
}

TEST_F(CGhoulRiseTest, WithALifeLeftOrOnAPlatformItLeavesNoPool) {
    EXPECT_CALL(gore_effects_, createBloodPool).Times(0);
    lie(kStep);
    CPlatform platform{classes_};
    actor_set_.setGround(0.0F, &platform, {.y = 1.0F});
    givenGhoul({.lives_left = 0});
    lie(kStep);
    ASSERT_EQ(ghoul_.getStandingPlatform(), &platform);
    EXPECT_FALSE(ghoul_.hasLeftBloodPool());
}

TEST_F(CGhoulRiseTest, DownForGoodItSpasmsOnlyAsOftenAsItHasLeft) {
    givenGhoul({.spasm_count = 2, .lives_left = 0});
    const int left = ghoul_.getSpasmTimer();
    EXPECT_EQ(lie(1.0F), -1);
    EXPECT_EQ(ghoul_.getSpasmTimer(), left - kSecond);
    EXPECT_EQ(lie(20.0F), kSpasmState);
    EXPECT_EQ(ghoul_.getSpasmCount(), 1);
    EXPECT_GE(ghoul_.getSpasmTimer(), kSecond);
    EXPECT_LE(ghoul_.getSpasmTimer(), 12 * kSecond);
    EXPECT_EQ(lie(20.0F), -1);
    EXPECT_EQ(ghoul_.getSpasmCount(), 0);
    const int stopped = ghoul_.getSpasmTimer();
    EXPECT_EQ(lie(20.0F), -1);
    EXPECT_EQ(ghoul_.getSpasmTimer(), stopped);
}

TEST_F(CGhoulRiseTest, WithALifeLeftItSpasmsWithoutEnd) {
    givenGhoul({.spasm_count = 0, .lives_left = 1, .arise_timer = 100 * kSecond});
    EXPECT_EQ(lie(20.0F), kSpasmState);
    EXPECT_EQ(lie(20.0F), kSpasmState);
    EXPECT_EQ(ghoul_.getSpasmCount(), 0);
}

// Its time runs down, then up from as much as half a minute below.
TEST_F(CGhoulRiseTest, WithALifeLeftItRisesInItsTime) {
    givenGhoul({.lives_left = 1, .arise_timer = 2 * kSecond});
    givenVictim({.z = 50.0F});
    lie(1.0F);
    EXPECT_EQ(ghoul_.getAriseTimer(), kSecond);
    lie(1.0F);
    const int wait = ghoul_.getAriseTimer();
    EXPECT_LT(wait, 0);
    EXPECT_GE(wait, -30 * kSecond);
    EXPECT_NE(lie(kStep), kRiseState);
    EXPECT_GT(ghoul_.getAriseTimer(), wait);
    EXPECT_EQ(lie(30.0F), kRiseState);
    EXPECT_EQ(ghoul_.getAriseTimer(), 0);
}

TEST_F(CGhoulRiseTest, WithNoneLeftItDoesntRise) {
    givenGhoul({.spasm_count = 0, .lives_left = 0, .arise_timer = -1});
    EXPECT_EQ(lie(1.0F), -1);
    EXPECT_EQ(ghoul_.getAriseTimer(), -1);
}

TEST_F(CGhoulRiseTest, ItRisesEarlyForAVictimNearIt) {
    const auto rises = [this] { return lie(kStep) == kRiseState; };
    givenGhoul({.arise_timer = -20 * kSecond});
    givenNoVictim();
    EXPECT_FALSE(rises());
    givenVictim({.x = 6.0F, .y = 2.0F, .z = 6.0F});
    EXPECT_FALSE(rises());
    givenVictim({.x = 4.0F, .y = 2.0F, .z = 4.0F});
    EXPECT_TRUE(rises());
}

// Up to ten for each life and one more.
TEST_F(CGhoulRiseTest, ItRisesWithHitPointsForItsLives) {
    float most = 0.0F;
    for (int i = 0; i < 40; ++i) {
        givenDueToRise(3);
        ghoul_.setHitPoints(0.0F);
        ASSERT_EQ(lie(kStep), kRiseState);
        EXPECT_GE(ghoul_.getHitPoints(), 10.0F);
        EXPECT_LE(ghoul_.getHitPoints(), 40.0F);
        most = std::max(most, ghoul_.getHitPoints());
    }
    EXPECT_GT(most, 25.0F);
}

// A little each of four ways, by its cylinder where it lies.
TEST_F(CGhoulRiseTest, ItRisesOnlyWhereThereIsRoom) {
    givenDueToRise();
    actor_set_.setSweepResults({{.along = 1.0F, .normal = {}},
                                {.along = 1.0F, .normal = {}},
                                {.along = 0.5F, .normal = {}}});
    EXPECT_EQ(lie(kStep), -1);
    EXPECT_EQ(actor_set_.getSweeps().size(), 3U);
    EXPECT_EQ(ghoul_.getAriseTimer(), 3);
    EXPECT_EQ(ghoul_.getVictim(), nullptr);
    actor_set_ = CFakeActorSet();
    actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
    givenDueToRise();
    EXPECT_EQ(lie(kStep), kRiseState);
    const std::vector<CFakeActorSet::SSweep> &sweeps = actor_set_.getSweeps();
    ASSERT_EQ(sweeps.size(), 4U);
    for (const auto &[way, x, z] : {std::tuple{0U, 0.0F, 0.05F}, std::tuple{1U, 0.05F, 0.0F},
                                    std::tuple{2U, 0.0F, -0.05F}, std::tuple{3U, -0.05F, 0.0F}}) {
        EXPECT_NEAR(sweeps[way].dir_x, x, 1e-6F) << way;
        EXPECT_NEAR(sweeps[way].dir_z, z, 1e-6F) << way;
        EXPECT_EQ(sweeps[way].radius, 1.5F);
        EXPECT_EQ(sweeps[way].bottom_y, 2.0F);
    }
}

// Its own, or its model's below its bottom, or half a unit when that is too.
TEST_F(CGhoulRiseTest, TheRoomItNeedsIsAsTallAsItIs) {
    const auto top_with = [this](float bottom, float top) {
        actor_set_ = CFakeActorSet();
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        givenDueToRise();
        ghoul_.setCollisionCylinder({.radius = 1.0F, .bottom = bottom, .top = top});
        lie(kStep);
        return actor_set_.getSweeps().at(0).top_y;
    };
    EXPECT_EQ(top_with(1.0F, 7.0F), 7.0F);
    const float model_top = ghoul_.getModel().getBoundingBox().max.y;
    EXPECT_GT(model_top, 1.0F);
    EXPECT_EQ(top_with(1.0F, CCharacter::kNoCylinderTop), model_top);
    EXPECT_EQ(top_with(20.0F, CCharacter::kNoCylinderTop), 20.5F);
}

} // namespace
} // namespace nocturne::core
