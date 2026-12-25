#include "common/math/vector3f.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/enemy.h"
#include "core/game/game.h"
#include "core/ghoul/ghoulstates.h"
#include "core/waypoint/waypoint.h"
#include "tests/mocks/core/ghoulfixture.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <map>
#include <set>
#include <string_view>
#include <tuple>

namespace nocturne::core {
namespace {

using namespace ghoul;
using ::testing::_;
using ::testing::Eq;
using ::testing::Return;

constexpr std::string_view kAlert = "ghoul-alert-?.wav";
constexpr std::string_view kMad = "ghoul-mad-!-?.wav";
constexpr std::string_view kHit = "gh-hits?.wav";
constexpr std::string_view kBurp = "burp[1,2].wav";
constexpr std::string_view kScream = "ghoul-scream-!-?.wav";
constexpr int kSecond = 0x10000;
// Where it may attack from, and frames of a swipe before, in and after its strike.
constexpr common::CVector3f kInReach{.z = 2.5F};
constexpr float kRaising = 2.0F;
constexpr float kStriking = 6.0F;
constexpr float kDone = 15.0F;

class CGhoulStatesTest : public CGhoulFixture {
protected:
    // On patrol to a waypoint.
    void givenPatrol() {
        CTestFieldsArchive archive(ghoul_, CEnemy::kType, 10,
                                   "60\n1\n0\n1\n\"(none)\"\n\"WP_*\"\n100\n6\n\"(none)\"\n");
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        ghoul_.CEnemy::archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        setUp(ghoul_);
        patrolled_.setActorName("WP_Hall");
        patrolled_.setLocation({.position = {.z = 25.0F}});
        patrolled_.setup();
        actor_set_.setWaypoints({&patrolled_});
    }

    // What it does beside its victim over many frames, each ready to attack.
    [[nodiscard]] std::map<int, int> countAttacks(int frames) {
        std::map<int, int> attacks;
        for (int i = 0; i < frames; ++i) {
            ghoul_.setLocation({});
            ghoul_.setAttackCooldown(0.0F);
            ++attacks[frame(kWalkState)];
        }
        return attacks;
    }

    // The sounds that still play are those just played.
    void keepSoundsPlaying() {
        ON_CALL(actor_sounds_, isSoundPlaying(kCry)).WillByDefault(Return(true));
    }

    CWayPoint patrolled_{classes_};
};

TEST_F(CGhoulStatesTest, StandingItWaitsForAVictim) {
    givenNoVictim();
    EXPECT_EQ(frame(kStandState), -1);
}

TEST_F(CGhoulStatesTest, StandingItGoesAfterAVictimWithACryOfAlarm) {
    givenVictim({.z = 20.0F});
    keepSoundsPlaying();
    expectSound(ghoul_, kAlert, 2);
    EXPECT_EQ(frame(kStandState), kWalkState);
    EXPECT_EQ(frame(kStandState), kWalkState);
}

TEST_F(CGhoulStatesTest, CryingOutBothWaysItDoesntCryAgain) {
    givenVictim({.z = 20.0F});
    keepSoundsPlaying();
    expectSound(ghoul_, kMad);
    expectSound(ghoul_, kAlert);
    strike(ghoul_, 0.0F);
    EXPECT_EQ(frame(kStandState), kWalkState);
    EXPECT_EQ(frame(kStandState), kWalkState);
}

TEST_F(CGhoulStatesTest, ItWalksItsPatrol) {
    givenPatrol();
    givenNoVictim();
    EXPECT_EQ(frame(kStandState), kWalkState);
    EXPECT_EQ(frame(kWalkState), -1);
}

TEST_F(CGhoulStatesTest, WithNoVictimOrPatrolItStops) {
    givenNoVictim();
    EXPECT_EQ(frame(kWalkState), kStandState);
    EXPECT_EQ(frame(kRunState), kStandState);
}

// Four seconds.
TEST_F(CGhoulStatesTest, ABurnStopsItAWhile) {
    givenVictim({.z = 20.0F});
    strike(ghoul_, 0.0F, EDamageType::kBurn);
    EXPECT_EQ(frame(kWalkState), kStandState);
    for (int i = 0; i < 8; ++i) {
        EXPECT_EQ(frame(kStandState, 0.0F, 0.5F), -1) << i;
    }
    EXPECT_EQ(frame(kStandState), kWalkState);
}

// Its left arm less likely than its right, as it stands at the right's reach.
TEST_F(CGhoulStatesTest, BesideItsVictimItSwipesOrGrabs) {
    constexpr int kFrames = 1000;
    givenVictim(kInReach);
    std::map<int, int> attacks = countAttacks(kFrames);
    EXPECT_EQ(attacks.size(), 3U);
    constexpr double kLeft = (1.0 - (0.9 / 3.4)) * 0.3;
    constexpr double kAll = kLeft + 0.4 + 0.3;
    EXPECT_NEAR(attacks[kLeftSwipeState], kFrames * kLeft / kAll, 60);
    EXPECT_NEAR(attacks[kRightSwipeState], kFrames * 0.4 / kAll, 60);
    EXPECT_NEAR(attacks[kGrabState], kFrames * 0.3 / kAll, 60);
}

TEST_F(CGhoulStatesTest, ItAttacksOnlyAsItCan) {
    constexpr int kFrames = 100;
    const auto ways = [this] {
        std::set<int> states;
        for (const auto &[state, count] : countAttacks(kFrames)) {
            states.insert(state);
        }
        return states;
    };
    givenVictim(kInReach);
    hero_.can_be_grabbed = false;
    EXPECT_THAT(ways(), ::testing::ElementsAre(kLeftSwipeState, kRightSwipeState));
    lose(kLeftForearmPart);
    EXPECT_THAT(ways(), ::testing::ElementsAre(kRightSwipeState));
    ghoul_.getModel().showAllParts();
    lose(kRightForearmPart);
    EXPECT_THAT(ways(), ::testing::ElementsAre(kLeftSwipeState));
    lose(kLeftForearmPart);
    hero_.can_be_grabbed = true;
    EXPECT_THAT(ways(), ::testing::ElementsAre(-1));
}

TEST_F(CGhoulStatesTest, ItWaitsSevenTenthsOfASecondBetweenAttacks) {
    givenVictim(kInReach);
    EXPECT_GE(frame(kWalkState), kLeftSwipeState);
    EXPECT_TRUE(ghoul_.isAttackCoolingDown());
    EXPECT_EQ(frame(kWalkState), -1);
    frame(kGrabState, 0.0F, 0.6F);
    EXPECT_TRUE(ghoul_.isAttackCoolingDown());
    frame(kGrabState, 0.0F, 0.1F);
    EXPECT_FALSE(ghoul_.isAttackCoolingDown());
}

TEST_F(CGhoulStatesTest, ItDoesntAttackAVictimHeldOutOfReachOrWhileItFlinches) {
    givenVictim(kInReach);
    hero_.grabber = &hero_;
    EXPECT_EQ(frame(kWalkState), -1);
    hero_.grabber = nullptr;
    givenVictim({.z = 20.0F});
    EXPECT_EQ(frame(kWalkState), -1);
    givenVictim(kInReach);
    makeFlinch();
    EXPECT_EQ(frame(kWalkState), -1);
}

// Its left arm by its right hand's bone, and the other way about.
TEST_F(CGhoulStatesTest, ASwipeStrikesBetweenItsMarkers) {
    for (const auto &[state, x] :
         {std::tuple{kLeftSwipeState, 1.6F}, std::tuple{kRightSwipeState, -1.6F}}) {
        hero_.blows.clear();
        givenVictim({.x = x, .z = 1.5F});
        expectSound(ghoul_, kHit);
        frame(state, kRaising);
        frame(state, kDone);
        EXPECT_TRUE(hero_.blows.empty()) << state;
        frame(state, kStriking);
        ASSERT_EQ(hero_.blows.size(), 1U) << state;
        EXPECT_GE(hero_.blows[0].damage_amount, 7.0F);
        EXPECT_LE(hero_.blows[0].damage_amount, 15.0F);
        EXPECT_EQ(hero_.blows[0].attacker, &ghoul_);
        EXPECT_EQ(hero_.blows[0].wielder, &ghoul_);
        EXPECT_TRUE(ghoul_.isAttackCoolingDown());
        ::testing::Mock::VerifyAndClearExpectations(&actor_sounds_);
    }
}

// The right arm's reaches further about its hand: 0.4 against 0.2, past the hero's 0.9.
TEST_F(CGhoulStatesTest, ASwipeMissesAVictimPastIt) {
    expectSound(ghoul_, kHit, 1);
    givenVictim({.x = 1.6F, .z = 2.7F});
    frame(kLeftSwipeState, kStriking);
    EXPECT_TRUE(hero_.blows.empty());
    givenVictim({.x = -1.6F, .z = 2.7F});
    frame(kRightSwipeState, kStriking);
    EXPECT_EQ(hero_.blows.size(), 1U);
}

TEST_F(CGhoulStatesTest, AnArmItLostStrikesNothing) {
    lose(kLeftForearmPart);
    lose(kRightForearmPart);
    for (const auto &[state, x] :
         {std::tuple{kLeftSwipeState, 1.6F}, std::tuple{kRightSwipeState, -1.6F}}) {
        givenVictim({.x = x, .z = 1.5F});
        EXPECT_EQ(frame(state, kStriking), -1) << state;
    }
    EXPECT_TRUE(hero_.blows.empty());
}

TEST_F(CGhoulStatesTest, WithNoVictimOfItsOwnItStopsAttacking) {
    for (const int state : {kLeftSwipeState, kRightSwipeState, kGrabState}) {
        givenNoVictim();
        EXPECT_EQ(frame(state), kWalkState) << state;
        givenVictim(kInReach);
        hero_.grabber = &hero_;
        EXPECT_EQ(frame(state), kWalkState) << state;
        hero_.grabber = nullptr;
    }
}

// Within 3 of its reach, 3.4 for its left arm and 2.5 for the rest, facing it; done swiping or
// holding its victim it doesn't look.
TEST_F(CGhoulStatesTest, OutOfReachOfItsVictimItWalksOn) {
    const auto keeps_on = [this](int state, const common::CVector3f &position,
                                 float motion_frame = kRaising) {
        ghoul_.setLocation({});
        givenVictim(position);
        const int sent_to = frame(state, motion_frame);
        EXPECT_EQ(ghoul_.getOrientation().y == 0.0F, sent_to == kWalkState || position.x == 0.0F);
        return sent_to == -1;
    };
    EXPECT_TRUE(keeps_on(kLeftSwipeState, {.z = 6.2F}));
    EXPECT_FALSE(keeps_on(kLeftSwipeState, {.z = 6.8F}));
    EXPECT_TRUE(keeps_on(kLeftSwipeState, {.z = 6.8F}, kDone));
    for (const int state : {kRightSwipeState, kGrabState}) {
        const float start = state == kGrabState ? 0.0F : kRaising;
        EXPECT_TRUE(keeps_on(state, {.z = 5.2F}, start)) << state;
        EXPECT_FALSE(keeps_on(state, {.z = 5.8F}, start)) << state;
        EXPECT_FALSE(keeps_on(state, {.x = 2.5F}, start)) << state;
    }
    hero_.grabber = &ghoul_;
    EXPECT_TRUE(keeps_on(kGrabState, {.z = 5.8F}, 0.0F));
}

TEST_F(CGhoulStatesTest, FlinchingItDoesntMindItsReach) {
    makeFlinch();
    givenVictim({.z = 20.0F});
    EXPECT_EQ(frame(kGrabState), -1);
}

// The hero down, near enough beside his body to eat.
class CGhoulEatTest : public CGhoulStatesTest {
protected:
    static constexpr common::CVector3f kBesideBody{.z = 2.0F};
    static constexpr common::CVector3f kBesideBodyOneArmed{.z = 5.5F};

    void givenBody(const common::CVector3f &position) {
        placeHero(position);
        hero_.death_state = EDeathState::DEATH_STATE_DEAD;
    }
};

// Either way, chosen once; one of them with a scream half a second to 1.2 later.
TEST_F(CGhoulEatTest, WithBothArmsItEatsOneWayOrTheOther) {
    constexpr int kGhouls = 20;
    std::set<int> ways;
    int screams = 0;
    int two_handed = 0;
    ON_CALL(actor_sounds_, playActorPositionalSoundWithDelay(_, Eq(kScream), _, _))
        .WillByDefault([&screams](const CDemonActor *, std::string_view, const common::CVector3f &,
                                  float delay) {
            EXPECT_GE(delay, 0.5F);
            EXPECT_LE(delay, 1.2F);
            ++screams;
            return kCry;
        });
    for (int i = 0; i < kGhouls; ++i) {
        CTestGhoul ghoul(classes_);
        setUp(ghoul);
        const auto eats_at = [&](const common::CVector3f &position) {
            givenBody(position);
            ghoul.setLocation({});
            play(ghoul, kWalkState);
            ghoul.process(kStep);
            return wanted(ghoul);
        };
        const int near = eats_at(kBesideBody);
        const int way = near >= 0 ? near : eats_at(kBesideBodyOneArmed);
        EXPECT_EQ(way, near >= 0 ? kEatState : kEatOneArmedState);
        two_handed += way == kEatState ? 1 : 0;
        ways.insert(way);
    }
    EXPECT_EQ(ways.size(), 2U);
    EXPECT_EQ(screams, two_handed);
}

TEST_F(CGhoulEatTest, WithOneArmItEatsFromFurtherOff) {
    lose(kLeftForearmPart);
    givenBody(kBesideBody);
    EXPECT_EQ(frame(kWalkState), -1);
    ghoul_.setLocation({});
    givenBody(kBesideBodyOneArmed);
    EXPECT_EQ(frame(kWalkState), kEatOneArmedState);
}

TEST_F(CGhoulEatTest, WithNoArmsItOnlyStands) {
    lose(kLeftForearmPart);
    lose(kRightForearmPart);
    givenBody(kBesideBody);
    EXPECT_EQ(frame(kWalkState), kStandState);
    // Chosen for good.
    ghoul_.getModel().showAllParts();
    EXPECT_EQ(frame(kRunState), kStandState);
}

TEST_F(CGhoulEatTest, ItWaitsForAHeroToDie) {
    lose(kLeftForearmPart);
    givenBody(kBesideBodyOneArmed);
    hero_.death_state = EDeathState::DEATH_STATE_DYING;
    EXPECT_EQ(frame(kWalkState), -1);
    hero_.death_state = EDeathState::DEATH_STATE_DEAD;
    EXPECT_EQ(frame(kWalkState), kEatOneArmedState);
}

// Every 15 to 30 seconds after its first.
TEST_F(CGhoulEatTest, EatingItBurps) {
    givenNoVictim();
    CGame &game = game_parts_.getGame();
    const int left = ghoul_.getBurpTimer();
    game.slamDT(1.0F);
    EXPECT_EQ(frame(kEatState), -1);
    EXPECT_EQ(ghoul_.getBurpTimer(), left - kSecond);
    expectSound(ghoul_, kBurp);
    game.slamDT(35.0F);
    EXPECT_EQ(frame(kEatOneArmedState), -1);
    EXPECT_GE(ghoul_.getBurpTimer(), 15 * kSecond);
    EXPECT_LE(ghoul_.getBurpTimer(), 30 * kSecond);
}

TEST_F(CGhoulEatTest, ItLeavesItsMealForAVictim) {
    givenVictim({.z = 20.0F});
    EXPECT_EQ(frame(kEatState), kStandState);
}

} // namespace
} // namespace nocturne::core
