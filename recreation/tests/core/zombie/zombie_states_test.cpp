#include "common/math/vector3f.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/enemy.h"
#include "core/waypoint/waypoint.h"
#include "core/zombie/zombiestates.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/zombiefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <map>
#include <string_view>

namespace nocturne::core {
namespace {

using namespace zombie;
using ::testing::ElementsAre;
using ::testing::Eq;
using ::testing::Return;

constexpr std::string_view kAlert = "zom-a0?.wav";
constexpr common::CVector3f kInReach{.z = 1.3F};
constexpr common::CVector3f kFar{.z = 40.0F};

class CZombieStatesTest : public CZombieFixture {
protected:
    // On patrol to a waypoint.
    void givenPatrol() {
        CTestFieldsArchive archive(zombie_, CEnemy::kType, 10,
                                   "60\n1\n0\n1\n\"(none)\"\n\"WP_*\"\n100\n6\n\"(none)\"\n");
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        zombie_.CEnemy::archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        patrolled_.setActorName("WP_Hall");
        patrolled_.setLocation({.position = {.z = 25.0F}});
        patrolled_.setup();
        actor_set_.setWaypoints({&patrolled_});
    }

    // How often each state follows, ready to attack each time.
    [[nodiscard]] std::map<int, int> countStates(int from, int frames) {
        std::map<int, int> states;
        for (int i = 0; i < frames; ++i) {
            standAtOrigin();
            zombie_.setAttackCooldown(0.0F);
            ++states[frame(from)];
        }
        return states;
    }

    // The hero down, and no one its victim.
    void givenDeadHero(const common::CVector3f &position) {
        placeHero(position);
        hero_.death_state = EDeathState::DEATH_STATE_DEAD;
        zombie_.clearVictim();
    }

    CWayPoint patrolled_{classes_};
};

TEST_F(CZombieStatesTest, StandingItWaitsForAVictim) {
    givenZombie();
    givenNoVictim();
    EXPECT_EQ(frame(kStandState), -1);
    hero_.death_state = EDeathState::DEATH_STATE_DEAD;
    EXPECT_EQ(frame(kStandState), -1);
}

TEST_F(CZombieStatesTest, StandingItGoesAfterAVictimWithACryOfAlarm) {
    givenZombie();
    givenVictim(kFar);
    ON_CALL(actor_sounds_, isSoundPlaying(kCry)).WillByDefault(Return(true));
    expectSound(zombie_, kAlert);
    EXPECT_EQ(frame(kStandState), kChaseState);
    EXPECT_EQ(frame(kStandState), kChaseState);
}

TEST_F(CZombieStatesTest, AWomansAlarmIsHerOwn) {
    givenZombie({.model = "newzchik.dfm"});
    givenVictim(kFar);
    expectSound(zombie_, "f-zombie-alert?.wav");
    frame(kStandState);
}

// Sure to after eight seconds.
constexpr float kEightSeconds = 8.0F;

TEST_F(CZombieStatesTest, StandingItScratches) {
    givenZombie();
    givenVictim(kFar);
    EXPECT_EQ(frame(kStandState, 0.0F, kEightSeconds), kPickAssState);
}

TEST_F(CZombieStatesTest, WithoutTheMotionItDoesntScratch) {
    givenZombie(SSaved{}, "pickass");
    givenVictim(kFar);
    EXPECT_EQ(frame(kStandState, 0.0F, kEightSeconds), kChaseState);
}

TEST_F(CZombieStatesTest, ItWalksItsPatrol) {
    givenZombie();
    givenPatrol();
    givenNoVictim();
    EXPECT_EQ(frame(kStandState), kChaseState);
    EXPECT_EQ(frame(kChaseState), -1);
}

TEST_F(CZombieStatesTest, WithNoVictimOrPatrolItStops) {
    givenZombie();
    givenNoVictim();
    EXPECT_EQ(frame(kChaseState), kStandState);
}

TEST_F(CZombieStatesTest, FindingAVictimOnItsPatrolItCriesOut) {
    givenZombie();
    placeHero(kFar);
    zombie_.clearVictim();
    zombie_.setVictim(&hero_);
    ASSERT_EQ(zombie_.getVictim(), nullptr);
    expectSound(zombie_, kAlert);
    EXPECT_EQ(frame(kChaseState), kChaseState);
    EXPECT_EQ(frame(kChaseState), -1);
}

TEST_F(CZombieStatesTest, AFastOneChasesOneOfThreeWays) {
    constexpr int kFrames = 300;
    givenFastZombie();
    givenVictim(kFar);
    std::map<int, int> ways = countStates(kStandState, kFrames);
    ways.erase(kPickAssState);
    EXPECT_EQ(ways.size(), 3U);
    for (const int way : {kFirstChaseState, kFastChaseState, kFastChaseState + 1}) {
        EXPECT_NEAR(ways[way], kFrames / 3.0, 35.0) << way;
    }
}

TEST_F(CZombieStatesTest, OneSetToAlwaysChasesFastest) {
    givenFastZombie(true);
    givenVictim(kFar);
    std::map<int, int> ways = countStates(kStandState, 50);
    ways.erase(kPickAssState);
    EXPECT_THAT(ways, ElementsAre(::testing::Pair(kFastChaseState, ::testing::Ge(45))));
}

TEST_F(CZombieStatesTest, AFastOneGoesForADeadHero) {
    givenFastZombie(true);
    givenDeadHero(kFar);
    EXPECT_EQ(frame(kStandState), kFastChaseState);
    EXPECT_EQ(zombie_.getVictim(), &hero_);
    givenDeadHero(kFar);
    EXPECT_EQ(frame(kChaseState), kFastChaseState);
    EXPECT_EQ(zombie_.getVictim(), &hero_);
}

TEST_F(CZombieStatesTest, AFastOneLeavesALiveHeroItHasntFound) {
    givenFastZombie(true);
    givenNoVictim();
    EXPECT_EQ(frame(kStandState), -1);
    EXPECT_EQ(zombie_.getVictim(), nullptr);
}

TEST_F(CZombieStatesTest, BesideItsVictimItGrabsOnceItCan) {
    givenZombie();
    givenVictim(kInReach);
    EXPECT_EQ(frame(kChaseState), kGrabState);
    EXPECT_EQ(frame(kChaseState), -1) << "just after its last";
    frame(kGrabState, 0.0F, 0.75F);
    EXPECT_TRUE(zombie_.isAttackCoolingDown());
    frame(kGrabState, 0.0F, 0.1F);
    EXPECT_FALSE(zombie_.isAttackCoolingDown());
    hero_.grabber = &hero_;
    EXPECT_EQ(frame(kChaseState), -1) << "held by something else";
    hero_.grabber = nullptr;
    lose(kLeftForearm);
    EXPECT_EQ(frame(kChaseState), kGrabState) << "with one arm";
    zombie_.setAttackCooldown(0.0F);
    lose(kRightForearm);
    EXPECT_EQ(frame(kChaseState), -1) << "with none";
}

TEST_F(CZombieStatesTest, AFastOneEatsTheDead) {
    constexpr int kFrames = 200;
    givenFastZombie(true);
    givenVictim(kInReach);
    EXPECT_EQ(frame(kChaseState), kGrabState);
    hero_.death_state = EDeathState::DEATH_STATE_DEAD;
    std::map<int, int> ways = countStates(kChaseState, kFrames);
    EXPECT_NEAR(ways[kFirstMunchState], kFrames * 0.5, 30.0);
    EXPECT_NEAR(ways[kSecondMunchState], kFrames * 0.5, 30.0);
}

// Three units off with a club four long; with a brick as near as with nothing.
TEST_F(CZombieStatesTest, ItSwingsWhatItHolds) {
    givenZombie();
    givenHolding(kClub);
    zombie_.setAttackCooldown(0.0F);
    givenVictim({.z = 3.0F});
    EXPECT_EQ(frame(kChaseState), kSwingState);
    zombie_.dropCarriedObject(1, nullptr);
    givenHolding(kBrick);
    zombie_.setAttackCooldown(0.0F);
    givenVictim(kInReach);
    EXPECT_EQ(frame(kChaseState), kSwingState);
}

TEST_F(CZombieStatesTest, ItTossesABrickFromAfar) {
    givenZombie();
    givenHolding(kBrick);
    givenVictim({.z = 19.0F});
    EXPECT_EQ(frame(kChaseState), kTossState);
    EXPECT_THAT(consoleLines(), ElementsAre("Zombie tossing"));
    standAtOrigin();
    givenVictim({.z = 21.0F});
    EXPECT_EQ(frame(kChaseState), -1) << "too far";
    givenVictim({.x = 10.0F, .z = 10.0F});
    EXPECT_EQ(frame(kChaseState), -1) << "to its side";
    zombie_.dropCarriedObject(1, nullptr);
    thing_.pickup_type = 0;
    standAtOrigin();
    givenVictim({.z = 19.0F});
    EXPECT_EQ(frame(kChaseState), -1) << "with nothing in its hand";
}

TEST_F(CZombieStatesTest, ItGivesUpASwingItCantMake) {
    givenZombie();
    givenVictim(kInReach);
    EXPECT_EQ(frame(kSwingState), kChaseState) << "with nothing";
    givenHolding(kClub);
    givenVictim({.z = 3.0F});
    EXPECT_EQ(frame(kSwingState), -1);
    hero_.grabber = &hero_;
    EXPECT_EQ(frame(kSwingState), kChaseState) << "at one held";
    hero_.grabber = nullptr;
    hero_.death_state = EDeathState::DEATH_STATE_DEAD;
    EXPECT_EQ(frame(kSwingState), kChaseState) << "at the dead";
    EXPECT_THAT(consoleLines(), ElementsAre("Zombie gave up swing", "Zombie gave up swing"));
    givenNoVictim();
    EXPECT_EQ(frame(kSwingState), kChaseState) << "at none";
}

TEST_F(CZombieStatesTest, ItGrabsOnlyALiveVictimNothingElseHolds) {
    givenZombie();
    givenNoVictim();
    EXPECT_EQ(frame(kGrabState), kChaseState);
    givenVictim(kInReach);
    EXPECT_EQ(frame(kGrabState), -1);
    hero_.grabber = &hero_;
    EXPECT_EQ(frame(kGrabState), kChaseState);
    hero_.grabber = &zombie_;
    placeHero(kFar);
    EXPECT_EQ(frame(kGrabState), -1) << "holding it, wherever it is";
    hero_.death_state = EDeathState::DEATH_STATE_DYING;
    EXPECT_EQ(frame(kGrabState), kChaseState);
}

// Three units across and two up or down.
TEST_F(CZombieStatesTest, EatingJohnItMindsOnlyAVictimNearIt) {
    givenZombie();
    givenNoVictim();
    EXPECT_EQ(frame(kEatJohnState), -1);
    givenVictim({.z = 3.1F});
    EXPECT_EQ(frame(kEatJohnState), -1);
    givenVictim({.y = 2.1F, .z = 1.0F});
    EXPECT_EQ(frame(kEatJohnState), -1);
    givenVictim({.y = 1.9F, .z = 2.9F});
    EXPECT_EQ(frame(kEatJohnState), kStandState);
}

TEST_F(CZombieStatesTest, ItMunchesUntilTheHeroLivesAndItHasAVictim) {
    givenZombie();
    for (const int state : {kFirstMunchState, kSecondMunchState}) {
        givenVictim(kFar);
        hero_.death_state = EDeathState::DEATH_STATE_DEAD;
        EXPECT_EQ(frame(state), -1) << state;
        hero_.death_state = EDeathState::DEATH_STATE_ALIVE;
        EXPECT_EQ(frame(state), kStandState) << state;
        givenNoVictim();
        EXPECT_EQ(frame(state), -1) << state;
    }
}

class CZombieGraveTest : public CZombieStatesTest {
protected:
    // Due to look about once its condition holds.
    void givenInGrave(bool condition, std::string_view grave = "(none)") {
        givenZombie({.grave = grave});
        ON_CALL(actor_events_, evaluateCondition(Eq("@rise"))).WillByDefault(Return(condition));
        actor_set_.setCharacters({&zombie_, &hero_});
        zombie_.setGuardDistance(20.0F);
    }

    int lookAbout(const common::CVector3f &hero) {
        placeHero(hero);
        return frame(kInGraveState, 0.0F, 1.0F);
    }
};

TEST_F(CZombieGraveTest, ItRisesForAHeroNearIt) {
    givenInGrave(true);
    EXPECT_EQ(lookAbout({.y = 9.0F, .z = 19.0F}), kRiseState);
    EXPECT_EQ(zombie_.getGuardDistance(), 100.0F);
    EXPECT_THAT(consoleLines(), ElementsAre("Zombie rising from the grave"));
}

TEST_F(CZombieGraveTest, ItLiesStillForAHeroOutOfReach) {
    givenInGrave(true);
    EXPECT_EQ(lookAbout({.z = 21.0F}), -1);
    EXPECT_EQ(lookAbout({.y = 11.0F, .z = 1.0F}), -1);
}

TEST_F(CZombieGraveTest, ItLiesStillUntilItsConditionHolds) {
    givenInGrave(false);
    EXPECT_EQ(lookAbout({.z = 1.0F}), -1);
}

// It waits up to a second at first, then a second between.
TEST_F(CZombieGraveTest, ItLooksAboutOnceASecond) {
    givenInGrave(true);
    EXPECT_EQ(lookAbout({.z = 21.0F}), -1);
    const float left = zombie_.getRiseDelay();
    placeHero({.z = 1.0F});
    EXPECT_EQ(frame(kInGraveState, 0.0F, left * 0.5F), -1);
    EXPECT_EQ(frame(kInGraveState, 0.0F, left), kRiseState);
}

TEST_F(CZombieGraveTest, AGraveIsntPortedYet) {
    givenInGrave(true, "Thing");
    expectEachQuitsNotPorted("CGrave", {{"startAnimation", [this] { lookAbout({.z = 1.0F}); }}});
}

class CZombieGetUpTest : public CZombieStatesTest {
protected:
    // Nothing in its way but what the sweeps find.
    void sweep(float along) {
        actor_set_ = CFakeActorSet();
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_set_.setSweepResults({{.along = along, .normal = {}}});
    }
};

// Within eight units.
TEST_F(CZombieGetUpTest, ItGetsUpForAVictimNearIt) {
    givenZombie();
    givenNoVictim();
    EXPECT_EQ(frame(kWaitToGetUpState), -1);
    givenVictim({.z = 8.5F});
    EXPECT_EQ(frame(kWaitToGetUpState), -1);
    givenVictim({.z = 6.0F});
    EXPECT_EQ(frame(kWaitToGetUpState), kStandState);
}

TEST_F(CZombieGetUpTest, WithNoRoomItWaitsThreeSeconds) {
    givenZombie();
    givenVictim({.z = 6.0F});
    sweep(0.5F);
    EXPECT_EQ(frame(kWaitToGetUpState), -1);
    EXPECT_EQ(zombie_.getVictim(), nullptr);
    sweep(1.0F);
    givenVictim({.z = 6.0F});
    EXPECT_EQ(frame(kWaitToGetUpState, 0.0F, 2.5F), -1);
    EXPECT_EQ(frame(kWaitToGetUpState, 0.0F, 0.5F), kStandState);
}

} // namespace
} // namespace nocturne::core
