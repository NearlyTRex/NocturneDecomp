#include "core/bodypart/bodypart.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/zombie/zombie.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/zombiefixture.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr int kHurt = 4;
constexpr int kDying = 6;
constexpr int kFirstDead = 7;
constexpr int kSecondDead = 8;
constexpr int kLookForHead = 9;
constexpr std::string_view kGroan = "zom-s0?.wav";
constexpr std::string_view kDeathGroan = "zom-d0?.wav";

constexpr auto kBones = std::to_array<std::string_view>(
    {"Bip01 Spine", "Bip01 Spine2", "Bip01 Head", "Bip01 L UpperArm", "Bip01 R UpperArm",
     "Bip01 L ForeArm", "Bip01 R ForeArm", "Bip01 L Hand", "Bip01 R Hand", "Bip01 L Foot",
     "Bip01 R Foot"});
constexpr auto kParts = std::to_array<std::string_view>(
    {"head01", "torso01", "waist01", "larm01", "l4arm01", "rarm01", "r4arm01"});
constexpr std::size_t kHeadPart = 0;
constexpr std::size_t kTorsoPart = 1;
constexpr std::size_t kWaistPart = 2;
constexpr std::size_t kLeftArmPart = 3;
constexpr std::size_t kLeftForearmPart = 4;
constexpr std::size_t kRightArmPart = 5;
// Its last is of feeling about for its head.
constexpr auto kMotions = std::to_array<std::string_view>(
    {"m0", "m1", "m2", "m3", "m4", "m5", "m6", "m7", "m8", "lookForHead"});

class CZombieDamageTest : public CDamageFixture {
protected:
    CZombieDamageTest() {
        first_motion_in_state_zero_ = true;
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
    }

    // One without the motion or part named, if any.
    void givenZombie(std::string_view model = "zombie1.dfm", std::string_view missing = "") {
        givenCuttableModel(model, kBones, kParts, missing, kMotions);
        zombie_.getModel().init(model);
        zombie_.setup();
        play(zombie_, 0);
    }

    void lose(std::size_t part) {
        zombie_.getModel().setPartVisibility(part, EPartVisibility::kHidden);
    }

    [[nodiscard]] bool isGone(std::size_t part) {
        return zombie_.getModel().getPartVisibility(part) == EPartVisibility::kHidden;
    }

    // A blow of 1 that lands on the part, sure to take off a limb.
    SDamageInfo cut(std::size_t part) {
        SDamageInfo blow;
        blow.damage_amount = 1.0F;
        blow.hit_part_index = static_cast<int>(part);
        blow.dismember_prob = 1.0F;
        zombie_.processDamage(&blow);
        return blow;
    }

    CTestZombie zombie_{classes_};
};

// A blow that met neither head nor body does half its harm.
TEST_F(CZombieDamageTest, ABlowHurtsItAndItGroansOnce) {
    givenZombie();
    expectSound(zombie_, kGroan);
    strike(zombie_, 10.0F);
    EXPECT_EQ(zombie_.getHitPoints(), 95.0F);
    EXPECT_EQ(wanted(zombie_), kHurt);
    strike(zombie_, 10.0F);
    EXPECT_EQ(zombie_.getHitPoints(), 90.0F);
}

TEST_F(CZombieDamageTest, HurtItAttacksNoOneForAWhile) {
    givenZombie();
    ASSERT_FALSE(zombie_.isAttackCoolingDown());
    strike(zombie_, 10.0F);
    EXPECT_TRUE(zombie_.isAttackCoolingDown());
}

TEST_F(CZombieDamageTest, AnArmComesOffWithItsForearm) {
    givenZombie();
    EXPECT_EQ(cut(kLeftArmPart).damage_amount, 0.5F);
    EXPECT_TRUE(isGone(kLeftArmPart));
    EXPECT_TRUE(isGone(kLeftForearmPart));
    ASSERT_EQ(actor_mission_.getAddedActors().size(), 1U);
    EXPECT_EQ(
        dynamic_cast<const CBodyPart &>(*actor_mission_.getAddedActors()[0]).getFaces().size(), 2U);
    EXPECT_EQ(zombie_.getHitPoints(), 99.5F);
}

TEST_F(CZombieDamageTest, HalfAZombieDiesOfLosingALimb) {
    givenZombie("zombie1.dfm", "waist01");
    // Without the waist, every part after it is one earlier.
    EXPECT_EQ(cut(kLeftArmPart - 1).damage_amount, 999.0F / 2.0F);
    EXPECT_EQ(zombie_.getHitPoints(), 0.0F);
}

TEST_F(CZombieDamageTest, OnlyARareBlowTakesItsTorsoWithAllItHolds) {
    constexpr int kBlows = 1000;
    givenZombie();
    int lost = 0;
    for (int blow = 0; blow < kBlows; ++blow) {
        zombie_.getModel().showAllParts();
        zombie_.setHitPoints(100.0F);
        const SDamageInfo dealt = cut(kTorsoPart);
        if (isGone(kTorsoPart)) {
            ++lost;
            EXPECT_EQ(dealt.damage_amount, 9999.0F);
            EXPECT_TRUE(isGone(kHeadPart));
            EXPECT_TRUE(isGone(kLeftForearmPart));
            EXPECT_FALSE(isGone(kWaistPart));
        }
    }
    EXPECT_NEAR(lost, kBlows * 0.02, 15);
}

TEST_F(CZombieDamageTest, AWomansGroansAreHerOwn) {
    givenZombie("newzchik.dfm");
    expectSound(zombie_, "f-zombie-hit?.wav");
    strike(zombie_, 10.0F);
    expectSound(zombie_, "f-zombie-die?.wav");
    strike(zombie_, 200.0F);
}

TEST_F(CZombieDamageTest, ItDiesOnce) {
    givenZombie();
    expectSound(zombie_, kDeathGroan);
    expectFlies(zombie_, 50, 25.0F);
    strike(zombie_, 200.0F);
    EXPECT_EQ(zombie_.getHitPoints(), 0.0F);
    EXPECT_EQ(wanted(zombie_), kDying);
    for (const int state : {kFirstDead, kSecondDead}) {
        play(zombie_, state);
        strike(zombie_, 10.0F);
    }
}

TEST_F(CZombieDamageTest, ItDiesWithoutItsHeadFeelingAboutForIt) {
    for (const std::size_t arm : {kLeftArmPart, kRightArmPart}) {
        givenZombie();
        zombie_.setHitPoints(100.0F);
        for (const std::size_t part : {kLeftArmPart, kRightArmPart}) {
            zombie_.getModel().setPartVisibility(part, EPartVisibility::kShown);
        }
        lose(kHeadPart);
        lose(arm);
        strike(zombie_, 1.0F);
        EXPECT_EQ(zombie_.getHitPoints(), 0.0F);
        EXPECT_EQ(wanted(zombie_), kLookForHead);
    }
}

TEST_F(CZombieDamageTest, WithNoArmsItCantFeelAbout) {
    givenZombie();
    lose(kHeadPart);
    lose(kLeftArmPart);
    lose(kRightArmPart);
    strike(zombie_, 1.0F);
    EXPECT_EQ(wanted(zombie_), kDying);
}

TEST_F(CZombieDamageTest, WithNoMotionForItItCantFeelAbout) {
    givenZombie("zombie1.dfm", "lookForHead");
    lose(kHeadPart);
    strike(zombie_, 1.0F);
    EXPECT_EQ(wanted(zombie_), kDying);
}

} // namespace
} // namespace nocturne::core
