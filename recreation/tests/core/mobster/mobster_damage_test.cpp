#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/mobster/mobster.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/tommygun/tommygun.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr int kHurt = 3;
constexpr int kDying = 4;
constexpr int kDead = 5;
constexpr std::string_view kHitCry = "mobster-hit-?.wav";
constexpr std::string_view kDeathCry = "mobster-die-?.wav";

constexpr auto kBones = std::to_array<std::string_view>(
    {"Bip01 Spine", "Bip01 Spine1", "Bip01 Spine2", "Bip01 Head", "Bip01 L UpperArm",
     "Bip01 R UpperArm", "Bip01 L ForeArm", "Bip01 R ForeArm", "Bip01 L Hand", "Bip01 R Hand",
     "Bip01 L Foot", "Bip01 R Foot"});
constexpr auto kParts =
    std::to_array<std::string_view>({"head01", "torso01", "waist01", "larm01", "l4arm01", "rarm01",
                                     "r4arm01", "rthigh01", "rshin01", "lthigh01", "lshin01"});
constexpr std::size_t kLeftForearmPart = 4;
constexpr std::size_t kRightForearmPart = 6;
constexpr auto kMotions = std::to_array<std::string_view>({"m0", "m1", "m2", "m3", "m4", "m5"});

class CMobsterDamageTest : public CDamageFixture {
protected:
    CMobsterDamageTest() {
        first_motion_in_state_zero_ = true;
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        givenCharacterModel("mobster1.dfm", kBones, kParts, "", kMotions);
        mobster_.setup();
        play(mobster_, 0);
    }

    CMobster mobster_{classes_};
};

TEST_F(CMobsterDamageTest, ABlowHurtsItAndItCriesOut) {
    expectSound(mobster_, kHitCry);
    strike(mobster_, 10.0F);
    EXPECT_EQ(mobster_.getHitPoints(), 90.0F);
    EXPECT_EQ(wanted(mobster_), kHurt);
}

TEST_F(CMobsterDamageTest, ATommyGunStaggersItHalfTheTime) {
    constexpr int kShots = 200;
    CTestActor tommy_gun{CTommyGun::kType};
    int staggers = 0;
    for (int shot = 0; shot < kShots; ++shot) {
        play(mobster_, 0);
        SDamageInfo damage;
        damage.damage_amount = 0.1F;
        damage.attacker = &tommy_gun;
        mobster_.processDamage(&damage);
        staggers += wanted(mobster_) >= 0 ? 1 : 0;
    }
    EXPECT_GT(staggers, kShots * 3 / 10);
    EXPECT_LT(staggers, kShots * 7 / 10);
}

// It cries out once ever, though it is killed anew.
TEST_F(CMobsterDamageTest, ItDiesOnce) {
    expectSound(mobster_, kDeathCry);
    strike(mobster_, 200.0F);
    EXPECT_EQ(mobster_.getHitPoints(), 0.0F);
    EXPECT_EQ(wanted(mobster_), kDying);
    for (const int state : {kDying, kDead}) {
        play(mobster_, state);
        strike(mobster_, 200.0F);
        EXPECT_EQ(wanted(mobster_), -1);
    }
    play(mobster_, 0);
    strike(mobster_, 200.0F);
    EXPECT_EQ(wanted(mobster_), kDying);
}

TEST_F(CMobsterDamageTest, WithoutEitherForearmAnyBlowKillsIt) {
    mobster_.getModel().setPartVisibility(kLeftForearmPart, EPartVisibility::kHidden);
    strike(mobster_, 1.0F);
    EXPECT_EQ(mobster_.getHitPoints(), 99.0F);
    mobster_.getModel().setPartVisibility(kRightForearmPart, EPartVisibility::kHidden);
    EXPECT_EQ(strike(mobster_, 1.0F).damage_amount, 9999.9F);
    EXPECT_EQ(mobster_.getHitPoints(), 0.0F);
}

} // namespace
} // namespace nocturne::core
