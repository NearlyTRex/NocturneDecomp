#include "core/actor/actor.h"
#include "core/charactr/character.h"
#include "core/gabriela/gabriella.h"
#include "core/game/game.h"
#include "core/game/herotype.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <set>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::AllOf;
using ::testing::Eq;
using ::testing::Ge;
using ::testing::Le;

constexpr int kHurt = 8;
constexpr int kFirstWayToDie = 9;
constexpr int kSecondWayToDie = 10;
constexpr int kDying = 11;
constexpr int kDead = 12;

class CGabriellaDamageTest : public CDamageFixture {
protected:
    CGabriellaDamageTest() {
        givenStates(gabriella_, kDead + 1);
    }

    // From a quarter to four tenths of a second after.
    void expectCry(std::string_view sound, int times = 1) {
        EXPECT_CALL(actor_sounds_, playActorPositionalSoundWithDelay(&gabriella_, Eq(sound), _,
                                                                     AllOf(Ge(0.25F), Le(0.4F))))
            .Times(times);
    }

    CGabriella gabriella_{classes_};
};

TEST_F(CGabriellaDamageTest, ABlowHurtsHerAndSheCriesOutAMomentLater) {
    expectCry("gb-hit[1,6].wav");
    strike(gabriella_, 10.0F);
    EXPECT_EQ(wanted(gabriella_), kHurt);
    // Invincible now.
    play(gabriella_, 0);
    strike(gabriella_, 10.0F);
    EXPECT_EQ(wanted(gabriella_), -1);
}

TEST_F(CGabriellaDamageTest, OnTheWayToALadderSheOnlyCriesOut) {
    CTestActor ladder{kTestBaseType};
    ladder.setActorName("Ladder");
    CTestFieldsArchive archive(gabriella_, CGabriella::kType, 3,
                               "\"(none)\"\n\"(none)\"\n\"(none)\"\n\"Ladder\"\n");
    archive.getClasses().setSavedVersion(CHero::kType, 1);
    archive.addActor(ladder);
    gabriella_.archive(archive.get());
    ASSERT_EQ(gabriella_.getLadderToClimb(), &ladder);
    expectCry("gb-hit[1,6].wav");
    strike(gabriella_, 10.0F);
    EXPECT_EQ(wanted(gabriella_), -1);
}

TEST_F(CGabriellaDamageTest, SheIsSilentWhenTheStrangerIsPlayed) {
    game_parts_.getGame().hero_number = EHeroType::HERO_TYPE_STRANGER;
    EXPECT_CALL(actor_sounds_, playActorPositionalSoundWithDelay).Times(0);
    strike(gabriella_, 10.0F);
    EXPECT_EQ(wanted(gabriella_), kHurt);
}

// Killed anew each time, she comes to both ways of dying.
TEST_F(CGabriellaDamageTest, SheDiesOneWayOrTheOther) {
    constexpr int kDeaths = 30;
    expectCry("gb-die[1,6].wav", kDeaths);
    expectFlies(gabriella_, 50, 50.0F, kDeaths);
    std::set<int> ways;
    for (int death = 0; death < kDeaths; ++death) {
        play(gabriella_, 0);
        strike(gabriella_, 200.0F);
        ways.insert(wanted(gabriella_));
    }
    EXPECT_THAT(ways, ::testing::ElementsAre(kFirstWayToDie, kSecondWayToDie));
}

TEST_F(CGabriellaDamageTest, DyingOrDeadSheDiesNoMore) {
    expectCry("gb-die[1,6].wav", 0);
    expectFlies(gabriella_, 50, 50.0F, 0);
    for (const int state : {kDying, kDead}) {
        play(gabriella_, state);
        strike(gabriella_, 200.0F);
    }
}

} // namespace
} // namespace nocturne::core
