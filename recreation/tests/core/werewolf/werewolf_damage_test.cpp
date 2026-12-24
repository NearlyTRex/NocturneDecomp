#include "common/math/vector3f.h"
#include "core/ammo/ammotype.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/enemy/enemy.h"
#include "core/werewolf/werewolf.h"
#include "core/werewolf/werewolftype.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <format>
#include <initializer_list>
#include <optional>
#include <set>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Eq;
using ::testing::Return;

constexpr int kBurning = 22;
constexpr int kDying = 12;
constexpr int kDead = 13;
constexpr int kStateCount = 23;
constexpr float kQuarterTurn = 1.5707964F;
constexpr std::string_view kHurtCry = "werewolf-hurt?.wav";

class CWerewolfDamageTest : public CDamageFixture {
protected:
    CWerewolfDamageTest() {
        givenStates(werewolf_, kStateCount);
    }

    void givenType(EWerewolfType type) {
        CTestFieldsArchive archive(
            werewolf_, CWerewolf::kType, 5,
            std::format("100\n1.1\n0\n1\n\"wolfbrn.dfm\"\n{{\n0,0\n}}\n1\n\"(none)\"\n5\n{}\n",
                        static_cast<int>(type)));
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        werewolf_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        ASSERT_EQ(werewolf_.getWerewolfType(), type);
    }

    // The states blows send it to from the state.
    std::set<int> flinchesFrom(int state) {
        std::set<int> states;
        for (int blow = 0; blow < 40; ++blow) {
            play(werewolf_, state);
            strike(werewolf_, 0.1F);
            states.insert(wanted(werewolf_));
        }
        return states;
    }

    CWerewolf werewolf_{classes_};
};

TEST_F(CWerewolfDamageTest, ABlowHurtsItAndItCriesOut) {
    expectSound(werewolf_, kHurtCry);
    strike(werewolf_, 10.0F);
    EXPECT_EQ(werewolf_.getHitPoints(), 90.0F);
}

// One of three ways, as it was moving or eating.
TEST_F(CWerewolfDamageTest, ItFlinchesByWhatItWasDoing) {
    for (const int state : {0, 4, 19}) {
        EXPECT_THAT(flinchesFrom(state), ::testing::ElementsAre(16, 17, 18)) << state;
    }
    for (const int state : {14, 15}) {
        EXPECT_THAT(flinchesFrom(state), ::testing::ElementsAre(9, 10, 11)) << state;
    }
    for (const int state : {5, 20}) {
        EXPECT_THAT(flinchesFrom(state), ::testing::ElementsAre(-1)) << state;
    }
}

TEST_F(CWerewolfDamageTest, AForestsWerewolfDoesntFlinch) {
    givenType(EWerewolfType::kForest);
    EXPECT_THAT(flinchesFrom(0), ::testing::ElementsAre(-1));
}

TEST_F(CWerewolfDamageTest, SilverHurtsItTwiceAsMuchWithSparks) {
    EXPECT_CALL(fire_effects_, createSpark(_, Eq(std::nullopt), _, 0)).Times(5);
    SDamageInfo damage;
    damage.damage_amount = 10.0F;
    damage.ammo_type = EAmmoType::kSilver;
    werewolf_.processDamage(&damage);
    EXPECT_EQ(werewolf_.getHitPoints(), 80.0F);
}

// It howls but takes no harm, and holds back while a howl still sounds.
TEST_F(CWerewolfDamageTest, BurningSetsItHowling) {
    expectSound(werewolf_, "were?.wav");
    strike(werewolf_, 10.0F, EDamageType::kBurn);
    EXPECT_EQ(wanted(werewolf_), kBurning);
    EXPECT_EQ(werewolf_.getHitPoints(), 100.0F);
    EXPECT_EQ(werewolf_.getHowlCooldown(), 20.0F);
    EXPECT_CALL(actor_sounds_, killSound(kCry));
    EXPECT_CALL(actor_sounds_, isSoundPlaying(kCry)).WillOnce(Return(true));
    strike(werewolf_, 10.0F, EDamageType::kBurn);
    EXPECT_EQ(werewolf_.getHowlCooldown(), 10.0F);
}

TEST_F(CWerewolfDamageTest, ItDiesOnce) {
    expectSound(werewolf_, "werewolf-die?.wav");
    expectFlies(werewolf_, 50, 25.0F);
    strike(werewolf_, 200.0F);
    EXPECT_EQ(werewolf_.getHitPoints(), 0.0F);
    EXPECT_EQ(wanted(werewolf_), kDying);
    for (const int state : {kDying, kDead}) {
        play(werewolf_, state);
        strike(werewolf_, 200.0F);
    }
}

// Only a train's, and only with the hero in no switch area.
TEST_F(CWerewolfDamageTest, BesideTheTrainItFallsFacingIt) {
    struct SCase {
        EWerewolfType type = EWerewolfType::kTrain;
        bool outside = true;
        float across = 0.0F;
        float turn = 0.25F;
    };
    for (const SCase &test : {SCase{.across = 5.5F, .turn = -kQuarterTurn},
                              SCase{.across = -5.5F, .turn = kQuarterTurn}, SCase{.across = 5.0F},
                              SCase{.across = -5.0F}, SCase{.outside = false, .across = 5.5F},
                              SCase{.type = EWerewolfType::kTrainAlpha, .across = 5.5F}}) {
        givenType(test.type);
        actor_set_.setLastSwitchAreaInvalid(test.outside);
        common::CVector3f place{.x = test.across};
        common::CVector3f turn{.y = 0.25F};
        werewolf_.setPositionAndOrientation(&place, &turn);
        play(werewolf_, 0);
        strike(werewolf_, 200.0F);
        EXPECT_EQ(werewolf_.getOrientation().y, test.turn) << test.across;
    }
}

} // namespace
} // namespace nocturne::core
