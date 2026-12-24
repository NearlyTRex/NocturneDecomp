#include "core/bodypart/bodypart.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/game/game.h"
#include "core/mobster/mobster.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/tommygun/tommygun.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <map>
#include <string_view>
#include <vector>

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
constexpr int kHeadPart = 0;
constexpr int kTorsoPart = 1;
constexpr int kWaistPart = 2;
constexpr int kLeftArmPart = 3;
constexpr int kLeftForearmPart = 4;
constexpr int kRightArmPart = 5;
constexpr int kRightForearmPart = 6;
constexpr int kShinPart = 8;
constexpr auto kMotions = std::to_array<std::string_view>({"m0", "m1", "m2", "m3", "m4", "m5"});

class CMobsterDamageTest : public CDamageFixture {
protected:
    CMobsterDamageTest() {
        first_motion_in_state_zero_ = true;
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        givenCuttableModel("mobster1.dfm", kBones, kParts, "", kMotions);
        mobster_.setup();
        play(mobster_, 0);
    }

    // Whole again, a blow of 1 that lands on the part, sure to take off a limb unless told.
    SDamageInfo cut(int part, float chance = 1.0F) {
        mobster_.getModel().showAllParts();
        mobster_.setHitPoints(100.0F);
        SDamageInfo blow;
        blow.damage_amount = 1.0F;
        blow.gore_multiplier = 0.5F;
        blow.hit_part_index = part;
        blow.dismember_prob = chance;
        blow.impact_point = {.z = 3.0F};
        mobster_.processDamage(&blow);
        return blow;
    }

    [[nodiscard]] bool isGone(int part) {
        return mobster_.getModel().getPartVisibility(static_cast<std::size_t>(part)) ==
               EPartVisibility::kHidden;
    }

    // The faces of each body part it has left.
    [[nodiscard]] std::vector<std::size_t> countFaces() const {
        std::vector<std::size_t> faces;
        for (const auto &actor : actor_mission_.getAddedActors()) {
            faces.push_back(dynamic_cast<const CBodyPart &>(*actor).getFaces().size());
        }
        return faces;
    }

    // A crate in its left hand and a hook in its right.
    void givenBothCarried() {
        CTestFieldsArchive archive(mobster_, CCharacter::kType, 2,
                                   "100\n2\n0\n\"Crate\"\n1\n\"Hook\"\n");
        crate_.setActorName("Crate");
        hook_.setActorName("Hook");
        archive.addActor(crate_);
        archive.addActor(hook_);
        mobster_.CCharacter::archive(archive.get());
        ASSERT_EQ(mobster_.getCarriedActor(1), &hook_);
    }

    CMobster mobster_{classes_};
    CTestActor crate_{kTestBaseType};
    CTestActor hook_{kTestBaseType};
};

// A blow that met neither head nor body does half its harm.
TEST_F(CMobsterDamageTest, ABlowHurtsItAndItCriesOut) {
    expectSound(mobster_, kHitCry);
    strike(mobster_, 10.0F);
    EXPECT_EQ(mobster_.getHitPoints(), 95.0F);
    EXPECT_EQ(wanted(mobster_), kHurt);
}

TEST_F(CMobsterDamageTest, WhereABlowLandsWeighsItsHarm) {
    EXPECT_EQ(cut(kHeadPart, 0.0F).damage_amount, 2.5F);
    EXPECT_EQ(cut(kWaistPart, 0.0F).damage_amount, 1.0F);
    EXPECT_EQ(cut(kShinPart).damage_amount, 0.5F);
    EXPECT_FALSE(isGone(kShinPart));
}

TEST_F(CMobsterDamageTest, AnArmComesOffWithItsForearm) {
    EXPECT_CALL(actor_sounds_, playActorSound(&mobster_, ::testing::Eq(kHitCry), ::testing::_))
        .Times(::testing::AnyNumber());
    expectSound(mobster_, "limb?.wav");
    EXPECT_FLOAT_EQ(cut(kLeftArmPart).gore_multiplier, 3.5F);
    EXPECT_TRUE(isGone(kLeftArmPart));
    EXPECT_TRUE(isGone(kLeftForearmPart));
    EXPECT_FALSE(isGone(kRightArmPart));
    cut(kRightArmPart);
    EXPECT_TRUE(isGone(kRightArmPart));
    EXPECT_TRUE(isGone(kRightForearmPart));
    cut(kLeftForearmPart);
    EXPECT_FALSE(isGone(kLeftArmPart));
    EXPECT_TRUE(isGone(kLeftForearmPart));
    cut(kRightForearmPart);
    EXPECT_TRUE(isGone(kRightForearmPart));
    EXPECT_THAT(countFaces(), ::testing::ElementsAre(2, 2, 1, 1));
    EXPECT_TRUE(dynamic_cast<const CBodyPart &>(*actor_mission_.getAddedActors().front())
                    .getInitialVelocity()
                    .equals({.z = 3.0F}));
}

// Losing the left it drops what that hand held; losing the right, what both did.
TEST_F(CMobsterDamageTest, LosingALimbItDropsWhatItHeld) {
    givenBothCarried();
    cut(kLeftForearmPart);
    EXPECT_EQ(mobster_.getCarriedActor(0), nullptr);
    EXPECT_EQ(mobster_.getCarriedActor(1), &hook_);
    for (const int part : {kRightArmPart, kRightForearmPart}) {
        givenBothCarried();
        cut(part);
        EXPECT_FALSE(mobster_.isCarryingAnything());
    }
}

TEST_F(CMobsterDamageTest, WithoutBloodNothingComesOff) {
    game_parts_.getGame().blood_flag = 0;
    EXPECT_EQ(cut(kLeftArmPart).gore_multiplier, 0.5F);
    EXPECT_FALSE(isGone(kLeftArmPart));
}

// The arms, the forearms and the head, and the torso, which gives a third of its to each arm.
TEST_F(CMobsterDamageTest, ACuttingBlowThatMetNoPartFindsOne) {
    std::map<int, int> met;
    for (int blow = 0; blow < 1800; ++blow) {
        ++met[cut(SDamageInfo::kNoPart, 1e-9F).hit_part_index];
    }
    EXPECT_EQ(met.size(), 6U);
    for (const int part : {kLeftForearmPart, kRightForearmPart, kHeadPart}) {
        EXPECT_NEAR(met[part], 300, 75) << part;
    }
    for (const int part : {kLeftArmPart, kRightArmPart}) {
        EXPECT_NEAR(met[part], 400, 85) << part;
    }
    EXPECT_NEAR(met[kTorsoPart], 100, 45);
}

// One blow in twenty to it, however it cuts.
TEST_F(CMobsterDamageTest, ItsHeadComesOffNowAndThenAndThatKillsIt) {
    int lost = 0;
    for (int blow = 0; blow < 1000; ++blow) {
        const SDamageInfo dealt = cut(kHeadPart);
        if (isGone(kHeadPart)) {
            ++lost;
            EXPECT_EQ(dealt.damage_amount, 9999.0F * 2.5F);
            EXPECT_EQ(mobster_.getHitPoints(), 0.0F);
        }
    }
    EXPECT_NEAR(lost, 50, 25);
}

// Six in a hundred of the third that stay on the torso.
TEST_F(CMobsterDamageTest, ItsTorsoComesOffWithAllItHoldsEachOnItsOwn) {
    int lost = 0;
    for (int blow = 0; blow < 1000; ++blow) {
        givenBothCarried();
        const std::size_t before = countFaces().size();
        // The arms its blows are given are never cut.
        const SDamageInfo dealt = cut(kTorsoPart, 0.0F);
        if (!isGone(kTorsoPart)) {
            continue;
        }
        ++lost;
        EXPECT_EQ(dealt.damage_amount, 9999.9F);
        EXPECT_EQ(countFaces().size(), before + 6);
        for (const int part :
             {kHeadPart, kLeftArmPart, kLeftForearmPart, kRightArmPart, kRightForearmPart}) {
            EXPECT_TRUE(isGone(part)) << part;
        }
        EXPECT_FALSE(mobster_.isCarryingAnything());
    }
    EXPECT_NEAR(lost, 20, 15);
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
    EXPECT_EQ(mobster_.getHitPoints(), 99.5F);
    mobster_.getModel().setPartVisibility(kRightForearmPart, EPartVisibility::kHidden);
    EXPECT_EQ(strike(mobster_, 1.0F).damage_amount, 9999.9F);
    EXPECT_EQ(mobster_.getHitPoints(), 0.0F);
}

} // namespace
} // namespace nocturne::core
