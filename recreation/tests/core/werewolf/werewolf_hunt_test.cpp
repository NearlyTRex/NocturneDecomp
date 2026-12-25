#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/enemy.h"
#include "core/ghoul/ghoul.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/waypoint/waypoint.h"
#include "core/werewolf/werewolfstates.h"
#include "core/werewolf/werewolftype.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/wolffixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <map>
#include <set>
#include <string_view>

namespace nocturne::core {
namespace {

using namespace werewolf;
using ::testing::_;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

// Before its jaw and between its claws, and beside each claw alone.
constexpr common::CVector3f kBeforeIt{.z = 2.2F};
constexpr common::CVector3f kAtItsLeft{.x = -2.2F, .z = 1.5F};
constexpr common::CVector3f kAtItsRight{.x = 2.2F, .z = 1.5F};
// Where it may attack from.
constexpr common::CVector3f kInReach{.z = 0.3F};
// Enough frames that a likely thing is seen to happen, and not to.
constexpr int kManyFrames = 200;

class CWerewolfHuntTest : public CWolfFixture {
protected:
    // How many blows the victim takes in a frame of the state.
    int blowsIn(int state) {
        standAtOrigin();
        hero_.blows.clear();
        frame(state);
        return static_cast<int>(hero_.blows.size());
    }

    // On patrol to a waypoint.
    void givenPatrol() {
        CTestFieldsArchive archive(wolf_, CEnemy::kType, 10,
                                   "60\n1\n0\n1\n\"(none)\"\n\"WP_*\"\n100\n6\n\"(none)\"\n");
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        wolf_.CEnemy::archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        standAtOrigin();
        patrolled_.setActorName("WP_Hall");
        patrolled_.setLocation({.position = {.z = 25.0F}});
        patrolled_.setup();
        actor_set_.setWaypoints({&patrolled_});
    }

    // The howls heard over many frames of the state, each from the origin.
    int howlsIn(int state) {
        int howls = 0;
        ON_CALL(actor_sounds_, playActorSound(&wolf_, ::testing::Eq("were?.wav"), _))
            .WillByDefault(
                [&howls](const CDemonActor *, std::string_view, const common::CVector3f &) {
                    ++howls;
                    return kCry;
                });
        for (int i = 0; i < kManyFrames; ++i) {
            standAtOrigin();
            wolf_.setAttackCooldown(0.0F);
            frame(state);
        }
        return howls;
    }

    CWayPoint patrolled_{classes_};
};

// Each strike its own harm, whatever it is doing, while it lives.
TEST_F(CWerewolfHuntTest, ItsJawAndClawsStrikeTheLocalHeroAllTheWhile) {
    givenVictim(kBeforeIt);
    ASSERT_EQ(blowsIn(kHowlState), 3);
    std::set<float> harms;
    for (const SDamageInfo &blow : hero_.blows) {
        EXPECT_GE(blow.damage_amount, 7.0F);
        EXPECT_LE(blow.damage_amount, 15.0F);
        EXPECT_EQ(blow.attacker, &wolf_);
        EXPECT_EQ(blow.wielder, &wolf_);
        harms.insert(blow.damage_amount);
    }
    EXPECT_EQ(harms.size(), 3U);
    EXPECT_EQ(blowsIn(kDyingState), 0);
}

TEST_F(CWerewolfHuntTest, AnotherVictimIsStruckByItsAttacksAlone) {
    givenOthersVictim(kBeforeIt);
    EXPECT_EQ(blowsIn(kHowlState), 0);
    EXPECT_EQ(blowsIn(kBiteState), 1);
    givenOthersVictim(kAtItsLeft);
    EXPECT_EQ(blowsIn(kLeftClawState), 1);
    EXPECT_EQ(blowsIn(kRightClawState), 0);
    EXPECT_EQ(blowsIn(kBiteState), 0);
    givenOthersVictim(kAtItsRight);
    EXPECT_EQ(blowsIn(kLeftClawState), 0);
    EXPECT_EQ(blowsIn(kRightClawState), 1);
}

// Only the right claw's own strike is added to those the local hero takes all the while.
TEST_F(CWerewolfHuntTest, TheLocalHeroIsStruckTwiceByItsRightClaw) {
    givenVictim(kAtItsRight);
    EXPECT_EQ(blowsIn(kRightClawState), 2);
    EXPECT_EQ(blowsIn(kBiteState), 1);
    EXPECT_EQ(blowsIn(kLeftClawState), 1);
    EXPECT_EQ(blowsIn(kJumpState), 1);
}

// Three strikes of one harm, then a bite's.
TEST_F(CWerewolfHuntTest, AJumpStrikesWithAllThreeAndABite) {
    givenOthersVictim(kBeforeIt);
    ASSERT_EQ(blowsIn(kJumpState), 4);
    EXPECT_EQ(hero_.blows[0].damage_amount, hero_.blows[1].damage_amount);
    EXPECT_EQ(hero_.blows[0].damage_amount, hero_.blows[2].damage_amount);
    EXPECT_NE(hero_.blows[0].damage_amount, hero_.blows[3].damage_amount);
}

TEST_F(CWerewolfHuntTest, ItsVictimDeadItHowls) {
    givenVictim(kBeforeIt);
    for (const int state : {kBiteState, kLeftClawState, kRightClawState, kJumpState}) {
        hero_.death_state = EDeathState::DEATH_STATE_ALIVE;
        EXPECT_EQ(frame(state), -1) << state;
        hero_.death_state = EDeathState::DEATH_STATE_DYING;
        EXPECT_EQ(frame(state), kHowlState) << state;
    }
    givenNoVictim();
    EXPECT_EQ(frame(kBiteState), -1);
}

TEST_F(CWerewolfHuntTest, DeadItLeavesABloodPool) {
    givenNoVictim();
    EXPECT_CALL(gore_effects_, createBloodPool);
    frame(kDeadState);
    frame(kDeadState);
}

TEST_F(CWerewolfHuntTest, EatingItStaysWhereItIs) {
    givenVictim({.z = 30.0F});
    EXPECT_EQ(frame(kEatingState), -1);
    EXPECT_EQ(position().z, 0.0F);
}

TEST_F(CWerewolfHuntTest, StandingItWaitsForAVictim) {
    givenNoVictim();
    EXPECT_EQ(frame(kStandState), -1);
    givenVictim({.z = 30.0F});
    EXPECT_EQ(frame(kStandState), kWalkState);
    EXPECT_EQ(frame(kStandOnFoursState), kWalkOnFoursState);
    const int howls = howlsIn(kStandState);
    EXPECT_GT(howls, kManyFrames / 5);
    EXPECT_LT(howls, kManyFrames * 3 / 5);
}

TEST_F(CWerewolfHuntTest, ItPatrolsWithNoVictim) {
    givenPatrol();
    EXPECT_EQ(frame(kStandState), kWalkState);
    EXPECT_EQ(frame(kStandOnFoursState), kWalkOnFoursState);
    EXPECT_EQ(frame(kWalkState), -1);
    actor_set_.setWaypoints({});
    givenWolf({});
    givenNoVictim();
}

TEST_F(CWerewolfHuntTest, ItStandsWhenItsVictimIsGone) {
    givenNoVictim();
    EXPECT_EQ(frame(kWalkState), kStandState);
}

// No further than it guards, nor than 32.
TEST_F(CWerewolfHuntTest, ChainedItLetsAFarVictimBe) {
    givenWolf({.anchor = "Post"});
    post_.setLocation({.position = {.y = 4.0F}});
    wolf_.setGuardDistance(100.0F);
    givenVictim({.z = 33.0F});
    EXPECT_EQ(frame(kStandState), -1);
    EXPECT_EQ(wolf_.getVictim(), nullptr);
    EXPECT_EQ(frame(kWalkState), kStandState);
    EXPECT_EQ(wolf_.getVictim(), nullptr);
    givenVictim({.z = 31.0F});
    EXPECT_EQ(frame(kStandState), kWalkState);
    wolf_.setGuardDistance(30.0F);
    EXPECT_EQ(frame(kStandState), -1);
}

TEST_F(CWerewolfHuntTest, InATrapItGetsOffAllFours) {
    givenWolf({.anchor = "Trap"});
    trap_.setLocation({.position = {.y = 4.0F}});
    givenVictim({.z = 15.0F});
    EXPECT_EQ(frame(kStandOnFoursState), kStandState);
    EXPECT_EQ(frame(kWalkOnFoursState), kStandState);
    EXPECT_EQ(frame(kStandState), kWalkState);
    // Nor does it jump.
    givenVictim({.z = 25.0F});
    EXPECT_EQ(frame(kWalkState), -1);
}

TEST_F(CWerewolfHuntTest, FarFromAVictimItFacesItJumps) {
    givenVictim({.z = 25.0F});
    EXPECT_EQ(frame(kWalkState), kJumpState);
    const int howls = howlsIn(kWalkState);
    EXPECT_GT(howls, kManyFrames * 7 / 10);
    EXPECT_LT(howls, kManyFrames);
    standAtOrigin();
    givenVictim({.x = 25.0F});
    EXPECT_EQ(frame(kWalkState), -1);
    standAtOrigin();
    givenVictim({.z = 15.0F});
    EXPECT_EQ(frame(kWalkState), -1);
    givenWolf({.type = EWerewolfType::kTrainAlpha});
    givenVictim({.z = 15.0F});
    EXPECT_EQ(frame(kWalkState), kJumpState);
}

TEST_F(CWerewolfHuntTest, NearItsVictimItGetsOffAllFours) {
    givenVictim({.z = 5.9F});
    EXPECT_EQ(frame(kWalkOnFoursState), kStandState);
    standAtOrigin();
    EXPECT_EQ(frame(kWalkState), -1);
    standAtOrigin();
    givenVictim({.z = 8.0F});
    EXPECT_EQ(frame(kWalkOnFoursState), -1);
}

// Past those that aren't, and itself.
TEST_F(CWerewolfHuntTest, JumpingAsAnotherDoesItMayTurnAside) {
    CTestWolf other(classes_);
    other.getModel().preCache();
    CGhoul ghoul(classes_);
    actor_set_.setEnemies({&ghoul, &wolf_, &other});
    givenVictim({.z = 25.0F});
    const auto turns = [this] {
        std::map<int, int> seen;
        for (int i = 0; i < kManyFrames; ++i) {
            standAtOrigin();
            frame(kWalkState);
            ++seen[static_cast<int>(std::lround(wolf_.getOrientation().y * 1000.0F))];
        }
        return seen;
    };
    play(other, kWalkState);
    EXPECT_EQ(turns().size(), 1U);
    play(other, kJumpState);
    const std::map<int, int> seen = turns();
    ASSERT_EQ(seen.size(), 3U);
    EXPECT_GT(seen.at(262), kManyFrames / 6);
    EXPECT_GT(seen.at(-262), kManyFrames / 6);
    EXPECT_GT(seen.at(0), kManyFrames / 6);
}

TEST_F(CWerewolfHuntTest, BesideItsVictimItAttacksThreeWays) {
    givenVictim(kInReach);
    std::set<int> attacks;
    for (int i = 0; i < kManyFrames; ++i) {
        standAtOrigin();
        wolf_.setAttackCooldown(0.0F);
        attacks.insert(frame(kWalkState));
        EXPECT_TRUE(wolf_.isAttackCoolingDown());
    }
    EXPECT_THAT(attacks, ::testing::ElementsAre(kBiteState, kLeftClawState, kRightClawState));
    standAtOrigin();
    EXPECT_EQ(frame(kWalkState), -1) << "before it has recovered";
    const int howls = howlsIn(kWalkState);
    EXPECT_GT(howls, kManyFrames * 2 / 5);
    EXPECT_LT(howls, kManyFrames * 4 / 5);
}

// From 10 to 30 seconds after it is set up, and 20 after that.
TEST_F(CWerewolfHuntTest, ChasingItHowlsNowAndThen) {
    constexpr int kThirtySeconds = 3001;
    givenVictim({.z = 15.0F});
    expectSound(wolf_, "were?.wav");
    int frames = 0;
    for (float left = wolf_.getHowlCooldown(); wolf_.getHowlCooldown() <= left; ++frames) {
        ASSERT_LT(frames, kThirtySeconds);
        left = wolf_.getHowlCooldown();
        standAtOrigin();
        frame(kWalkState);
    }
    EXPECT_EQ(wolf_.getHowlCooldown(), 20.0F);
}

class CForestWolfTest : public CWerewolfHuntTest {
protected:
    // The phase after a frame's chase of a victim, from the phase, the waypoints there.
    int phaseAfter(int phase, float first_z, float second_z, float victim_z) {
        givenWolf({.type = EWerewolfType::kForest, .phase = phase, .phase_timer = timer_});
        first_alpha_.setLocation({.position = {.z = first_z}});
        second_alpha_.setLocation({.position = {.z = second_z}});
        givenVictim({.z = victim_z});
        frame(kWalkState);
        return wolf_.getPhase();
    }

    float timer_ = 10.0F;
};

TEST_F(CForestWolfTest, ItHuntsUntilItsTimeIsUp) {
    EXPECT_EQ(phaseAfter(0, 3.0F, 3.0F, 9.0F), 0);
    timer_ = 0.0F;
    EXPECT_EQ(phaseAfter(0, 3.0F, 3.0F, 9.0F), 1);
    EXPECT_EQ(phaseAfter(2, 3.0F, 3.0F, 9.0F), 3);
}

TEST_F(CForestWolfTest, ItRetreatsToAWayPointBehindItsVictim) {
    timer_ = 1.0F;
    EXPECT_EQ(phaseAfter(1, 3.0F, 50.0F, 30.0F), 2) << "the first";
    EXPECT_EQ(wolf_.getPhaseTimer(), 10.0F);
    EXPECT_EQ(phaseAfter(3, 50.0F, 3.0F, 30.0F), 0) << "the second";
    EXPECT_EQ(phaseAfter(1, 20.0F, 3.0F, 30.0F), 1) << "the first of both";
}

TEST_F(CForestWolfTest, WithNeitherBehindItsVictimItRetreatsToTheFurther) {
    EXPECT_EQ(phaseAfter(1, 3.0F, -10.0F, -30.0F), 2) << "the first";
    EXPECT_EQ(phaseAfter(1, -10.0F, 3.0F, -30.0F), 2) << "the second";
    EXPECT_EQ(phaseAfter(1, 3.0F, 20.0F, -30.0F), 1) << "not the nearer";
}

TEST_F(CForestWolfTest, BesideItsVictimAsItsTimeRunsOutItDoesntAttack) {
    EXPECT_EQ(phaseAfter(0, 20.0F, 20.0F, 0.3F), 0);
    EXPECT_GE(wanted(wolf_), kBiteState);
    timer_ = 0.0F;
    EXPECT_EQ(phaseAfter(0, 20.0F, 20.0F, 0.3F), 1);
    EXPECT_EQ(wanted(wolf_), -1);
}

TEST_F(CForestWolfTest, ItNeedsBothWayPoints) {
    for (const SSaved &saved : {SSaved{.type = EWerewolfType::kForest, .first_alpha = "(none)"},
                                SSaved{.type = EWerewolfType::kForest, .second_alpha = "(none)"}}) {
        givenWolf(saved);
        givenVictim({.z = 15.0F});
        EXPECT_THAT([this] { frame(kWalkState); }, ThrowsMessage<common::CFatalError>(StrEq(
                                                       "Alpha werewolf requires 2 waypoints")));
    }
}

} // namespace
} // namespace nocturne::core
