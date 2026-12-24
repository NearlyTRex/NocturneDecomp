#include "core/charactr/character.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/zombie/zombie.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"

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
constexpr std::size_t kLeftArmPart = 3;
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

    void givenZombie(std::string_view model = "zombie1.dfm", std::string_view missing_motion = "") {
        givenCharacterModel(model, kBones, kParts, missing_motion, kMotions);
        zombie_.getModel().init(model);
        zombie_.setup();
        play(zombie_, 0);
    }

    void lose(std::size_t part) {
        zombie_.getModel().setPartVisibility(part, EPartVisibility::kHidden);
    }

    CZombie zombie_{classes_};
};

TEST_F(CZombieDamageTest, ABlowHurtsItAndItGroansOnce) {
    givenZombie();
    expectSound(zombie_, kGroan);
    strike(zombie_, 10.0F);
    EXPECT_EQ(zombie_.getHitPoints(), 90.0F);
    EXPECT_EQ(wanted(zombie_), kHurt);
    strike(zombie_, 10.0F);
    EXPECT_EQ(zombie_.getHitPoints(), 80.0F);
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
