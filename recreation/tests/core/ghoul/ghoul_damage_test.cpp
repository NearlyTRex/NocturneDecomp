#include "common/math/vector3f.h"
#include "core/charactr/damageinfo.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/ghoul/ghoulstates.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/ghoulfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <set>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using namespace ghoul;
using ::testing::_;
using ::testing::Return;

constexpr std::string_view kMad = "ghoul-mad-!-?.wav";
constexpr std::string_view kDie = "ghoul-die-!-?.wav @1.6";
constexpr int kSecond = 0x10000;

class CGhoulDamageTest : public CGhoulFixture {
protected:
    CGhoulDamageTest() {
        ON_CALL(keyframed_models_, loadModel).WillByDefault(::testing::ReturnRef(stake_));
    }

    // Whole again and unhurt, a blow of 10 that lands on the part, sure to take off a limb unless
    // told.
    SDamageInfo cut(std::size_t part, float chance = 1.0F) {
        ghoul_.getModel().showAllParts();
        ghoul_.setHitPoints(100.0F);
        play(ghoul_, kStandState);
        SDamageInfo blow;
        blow.damage_amount = 10.0F;
        blow.hit_part_index = ghoul_.getParts()[part];
        blow.dismember_prob = chance;
        ghoul_.processDamage(&blow);
        return blow;
    }

    // A stake left in the part.
    void stake(std::size_t part) {
        // The set gives each ray its own result.
        actor_set_.setRayResults(std::vector<CFakeActorSet::SRayResult>(
            actor_set_.getRaycasts().size() + 1,
            {.impact = {.y = 1.0F}, .part = ghoul_.getParts()[part]}));
        static_cast<void>(actor_set_.raycast({.y = 1.0F, .z = -5.0F}, {.y = 1.0F, .z = 5.0F}));
        ghoul_.addDamageDecal();
    }

    // The way it dies of a blow.
    int die() {
        play(ghoul_, kStandState);
        strike(ghoul_, 1000.0F);
        return wanted(ghoul_);
    }

    CKeyFramedModel stake_{dosio_};
};

// A blow that met no part does half its harm.
TEST_F(CGhoulDamageTest, ABlowStopsItStandingOrAttacking) {
    for (const int state : {kStandState, kGrabState, kRightSwipeState, kLeftSwipeState}) {
        std::set<int> hurts;
        for (int i = 0; i < 30; ++i) {
            play(ghoul_, state);
            strike(ghoul_, 0.0F);
            hurts.insert(wanted(ghoul_));
        }
        EXPECT_THAT(hurts, ::testing::ElementsAre(kFirstHurtState, kSecondHurtState)) << state;
    }
    strike(ghoul_, 10.0F);
    EXPECT_EQ(ghoul_.getHitPoints(), 95.0F);
}

TEST_F(CGhoulDamageTest, WalkingABlowStopsItOneTimeInFour) {
    constexpr int kBlows = 1000;
    int stops = 0;
    for (int i = 0; i < kBlows; ++i) {
        play(ghoul_, kWalkState);
        strike(ghoul_, 0.0F);
        stops += wanted(ghoul_) >= 0 ? 1 : 0;
    }
    EXPECT_NEAR(stops, kBlows * 0.25, 60.0);
}

TEST_F(CGhoulDamageTest, ItCriesOutOnceAtATimeAndCutsOffItsAlarm) {
    constexpr std::uint32_t kAlarm = 9;
    givenVictim({.z = 20.0F});
    EXPECT_CALL(actor_sounds_, playActorSound(&ghoul_, ::testing::Eq("ghoul-alert-?.wav"), _))
        .WillOnce(Return(kAlarm));
    frame(kStandState);
    ON_CALL(actor_sounds_, isSoundPlaying(kCry)).WillByDefault(Return(true));
    EXPECT_CALL(actor_sounds_, killSound(kAlarm)).Times(2);
    expectSound(ghoul_, kMad);
    strike(ghoul_, 1.0F);
    strike(ghoul_, 1.0F);
}

TEST_F(CGhoulDamageTest, StruckItLetsGoOfItsVictim) {
    givenVictim({.z = 2.5F});
    hero_.grabber = &hero_;
    strike(ghoul_, 0.0F);
    EXPECT_EQ(hero_.grabber, &hero_);
    hero_.grabber = &ghoul_;
    strike(ghoul_, 0.0F);
    EXPECT_EQ(hero_.grabber, nullptr);
}

// Its flies come once, with its cry.
TEST_F(CGhoulDamageTest, KilledItLosesALifeAndFalls) {
    givenGhoul({.lives_left = 2, .arise_timer = 5});
    expectSound(ghoul_, kDie);
    expectFlies(ghoul_, 50, 25.0F);
    EXPECT_GE(die(), kFirstDeathState);
    EXPECT_EQ(ghoul_.getHitPoints(), 0.0F);
    EXPECT_EQ(ghoul_.getLivesLeft(), 1);
    EXPECT_EQ(ghoul_.getAriseTimer(), 10 * kSecond);
    EXPECT_GE(ghoul_.getSpasmTimer(), 4 * kSecond);
    EXPECT_LE(ghoul_.getSpasmTimer(), 10 * kSecond);
    for (const int state : {kDyingState, kDeadState}) {
        play(ghoul_, state);
        strike(ghoul_, 1000.0F);
        EXPECT_EQ(wanted(ghoul_), -1) << state;
    }
    EXPECT_EQ(ghoul_.getLivesLeft(), 1);
}

TEST_F(CGhoulDamageTest, ItDiesOneWayOrTheOther) {
    std::set<int> ways;
    for (int i = 0; i < 30; ++i) {
        ways.insert(die());
    }
    EXPECT_THAT(ways, ::testing::ElementsAre(kFirstDeathState, kSecondDeathState));
}

TEST_F(CGhoulDamageTest, StakedThroughItsChestItDiesItsOwnWay) {
    stake(kLowerTorsoPart);
    for (int i = 0; i < 20; ++i) {
        EXPECT_EQ(die(), kFirstDeathState);
    }
    stake(kUpperTorsoPart);
    EXPECT_EQ(die(), kStakedDeathState);
}

TEST_F(CGhoulDamageTest, WithoutItsHeadAnyBlowKillsItForGood) {
    givenGhoul({.lives_left = 3});
    lose(kHeadPart);
    play(ghoul_, kStandState);
    strike(ghoul_, 1.0F);
    EXPECT_EQ(ghoul_.getHitPoints(), 0.0F);
    EXPECT_EQ(ghoul_.getLivesLeft(), 0);
}

TEST_F(CGhoulDamageTest, AnArmComesOffWithItsForearm) {
    cut(kRightUpperArmPart);
    EXPECT_TRUE(isGone(kRightUpperArmPart));
    EXPECT_TRUE(isGone(kRightForearmPart));
    EXPECT_FALSE(isGone(kLeftUpperArmPart));
    cut(kLeftUpperArmPart);
    EXPECT_TRUE(isGone(kLeftUpperArmPart));
    EXPECT_TRUE(isGone(kLeftForearmPart));
    cut(kRightForearmPart);
    EXPECT_TRUE(isGone(kRightForearmPart));
    EXPECT_FALSE(isGone(kRightUpperArmPart));
    cut(kLeftForearmPart);
    EXPECT_TRUE(isGone(kLeftForearmPart));
    EXPECT_FALSE(isGone(kLeftUpperArmPart));
}

TEST_F(CGhoulDamageTest, WhereABlowLandsWeighsItsHarm) {
    EXPECT_EQ(cut(kHeadPart, 0.0F).damage_amount, 25.0F);
    EXPECT_EQ(cut(kLowerTorsoPart).damage_amount, 10.0F);
    EXPECT_EQ(cut(kRightForearmPart, 0.0F).damage_amount, 5.0F);
}

// Two blows in a hundred to it, however they cut.
TEST_F(CGhoulDamageTest, ItsTorsoComesOffNowAndThen) {
    constexpr int kBlows = 2000;
    int lost = 0;
    for (int i = 0; i < kBlows; ++i) {
        cut(kUpperTorsoPart);
        lost += isGone(kUpperTorsoPart) ? 1 : 0;
    }
    EXPECT_NEAR(lost, kBlows * 0.02, 25.0);
}

} // namespace
} // namespace nocturne::core
