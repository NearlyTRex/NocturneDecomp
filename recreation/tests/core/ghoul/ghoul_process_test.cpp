#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/ghoul/ghoulstates.h"
#include "core/gore/bloodtype.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "engine/console/console.h"
#include "tests/mocks/core/ghoulfixture.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
#include <tuple>
#include <vector>

namespace nocturne::core {
namespace {

using namespace ghoul;
using ::testing::_;
using ::testing::Eq;
using ::testing::Return;

constexpr int kStepSignal = 1;
constexpr int kGrabSignal = 5;
constexpr int kBiteSignal = 10;
// Where its arms close on a victim.
constexpr common::CVector3f kInItsArms{.z = 2.5F};

class CGhoulProcessTest : public CGhoulFixture {
protected:
    void expectBurst(const common::CVector3f &at) {
        EXPECT_CALL(gore_effects_,
                    spawnBloodBurst(isAt(at), Eq(std::nullopt), 2, EBloodType::kRed));
    }
};

TEST_F(CGhoulProcessTest, WithNoHeroNearItWaits) {
    placeHero({.x = 200.0F});
    ghoul_.setLocation({.position = {.y = 5.0F}});
    frame(kStandState);
    EXPECT_EQ(ghoul_.getLocation().position.y, 5.0F);
}

TEST_F(CGhoulProcessTest, ItsArmsCloseOnAVictimBetweenThem) {
    givenVictim({.x = 0.9F, .y = 4.0F, .z = 2.5F});
    EXPECT_EQ(signal(kGrabSignal), -1);
    EXPECT_EQ(hero_.grabber, &ghoul_);
}

TEST_F(CGhoulProcessTest, ItWalksOnFromAVictimItCantGrab) {
    const auto misses = [this] {
        const CDemonActor *grabber = hero_.grabber;
        const bool walks_on = signal(kGrabSignal) == kWalkState;
        return walks_on && hero_.grabber == grabber;
    };
    givenNoVictim();
    EXPECT_TRUE(misses()) << "with none";
    givenVictim({.x = 1.1F, .z = 2.5F});
    EXPECT_TRUE(misses()) << "too far across";
    givenVictim({.y = 4.1F, .z = 2.5F});
    EXPECT_TRUE(misses()) << "too high";
    givenVictim(kInItsArms);
    hero_.death_state = EDeathState::DEATH_STATE_DYING;
    EXPECT_TRUE(misses()) << "dying";
    hero_.death_state = EDeathState::DEATH_STATE_ALIVE;
    hero_.can_be_grabbed = false;
    EXPECT_TRUE(misses()) << "that can't be held";
    hero_.can_be_grabbed = true;
    hero_.lets_itself_be_grabbed = false;
    EXPECT_TRUE(misses()) << "that won't be held";
    hero_.lets_itself_be_grabbed = true;
    hero_.grabber = &hero_;
    EXPECT_TRUE(misses()) << "something else holds";
}

// At its neck, seven tenths of the way up its box, in its own space.
TEST_F(CGhoulProcessTest, ItBitesTheVictimItHolds) {
    givenVictim(kInItsArms);
    hero_.grabber = &ghoul_;
    EXPECT_CALL(gore_effects_,
                spawnBloodBurst(isAt({.y = 4.2F, .z = 2.5F}), Eq(std::nullopt),
                                ::testing::AllOf(::testing::Ge(9), ::testing::Le(15)),
                                EBloodType::kRed));
    expectSound(ghoul_, "ghoul-eat-?.wav");
    EXPECT_EQ(signal(kBiteSignal), -1);
    ASSERT_EQ(hero_.blows.size(), 1U);
    const SDamageInfo &bite = hero_.blows.front();
    EXPECT_GE(bite.damage_amount, 15.0F);
    EXPECT_LE(bite.damage_amount, 25.0F);
    EXPECT_EQ(bite.attacker, &ghoul_);
    EXPECT_EQ(bite.wielder, &ghoul_);
    EXPECT_NEAR(bite.impact_direction.y, 4.2F, 1e-5F);
    EXPECT_NEAR(bite.impact_direction.z, 0.0F, 1e-5F);
    EXPECT_EQ(hero_.grabber, &ghoul_);
}

TEST_F(CGhoulProcessTest, ABiteThatDoesNoHarmDrawsNoBlood) {
    givenVictim(kInItsArms);
    hero_.grabber = &ghoul_;
    hero_.most_harm = 0.0F;
    EXPECT_CALL(gore_effects_, spawnBloodBurst).Times(0);
    signal(kBiteSignal);
    EXPECT_EQ(hero_.blows.size(), 1U);
}

TEST_F(CGhoulProcessTest, ItLetsGoOfAVictimItKills) {
    givenVictim(kInItsArms);
    hero_.grabber = &ghoul_;
    hero_.setHitPoints(10.0F);
    EXPECT_EQ(signal(kBiteSignal), kWalkState);
    EXPECT_EQ(hero_.grabber, nullptr);
    hero_.grabber = &ghoul_;
    hero_.death_state = EDeathState::DEATH_STATE_DYING;
    EXPECT_EQ(signal(kBiteSignal), kWalkState);
    EXPECT_EQ(hero_.grabber, nullptr);
    EXPECT_EQ(hero_.blows.size(), 1U);
}

TEST_F(CGhoulProcessTest, ItBitesNoVictimItDoesntHold) {
    givenNoVictim();
    EXPECT_EQ(signal(kBiteSignal), kWalkState);
    givenVictim(kInItsArms);
    EXPECT_EQ(signal(kBiteSignal), kWalkState);
    EXPECT_TRUE(hero_.blows.empty());
}

TEST_F(CGhoulProcessTest, EatingItSpillsBloodFromItsHandsAndHead) {
    givenNoVictim();
    expectBurst(kLeftHand);
    expectBurst(kRightHand);
    expectBurst(kHead);
    expectSound(ghoul_, "ghoul-dig-?.wav @1.3", 2);
    expectSound(ghoul_, "ghoul-eat-?.wav @1.3");
    signal(11);
    signal(12);
    signal(13);
}

TEST_F(CGhoulProcessTest, ItsHeadMayDigOrEat) {
    constexpr int kSignals = 100;
    givenNoVictim();
    int digs = 0;
    int bites = 0;
    EXPECT_CALL(actor_sounds_, playActorSound(&ghoul_, _, _))
        .Times(kSignals)
        .WillRepeatedly(
            [&](const CDemonActor *, std::string_view sound, const common::CVector3f &) {
                ++(sound == "ghoul-dig-?.wav @1.3" ? digs : bites);
                return kCry;
            });
    EXPECT_CALL(gore_effects_, spawnBloodBurst(isAt(kHead), _, _, _)).Times(kSignals);
    for (int i = 0; i < kSignals; ++i) {
        signal(16);
    }
    EXPECT_NEAR(digs, kSignals * 0.5, 20.0);
    EXPECT_NEAR(bites, kSignals * 0.5, 20.0);
}

TEST_F(CGhoulProcessTest, SomeSignalsDoNothing) {
    givenNoVictim();
    EXPECT_CALL(actor_sounds_, playActorSound).Times(0);
    EXPECT_CALL(gore_effects_, spawnBloodBurst).Times(0);
    for (const int value : {14, 17, 18}) {
        EXPECT_EQ(signal(value), -1) << value;
    }
}

TEST_F(CGhoulProcessTest, ItsOtherSignalsAreItsSteps) {
    givenNoVictim();
    expectSound(ghoul_, "footstep-ene-!-df-?.wav @ 1.000000");
    signal(kStepSignal);
}

// Three units a second, or eight running, at its own speed.
TEST_F(CGhoulProcessTest, ItStepsTowardItsVictim) {
    constexpr float kTime = 0.02F;
    givenGhoul({.speed = 1.2F});
    givenVictim({.z = 40.0F});
    for (const auto &[state, rate] : {std::tuple{kWalkState, 3.0F}, std::tuple{kRunState, 8.0F}}) {
        ghoul_.setLocation({});
        frame(state, 0.0F, kTime);
        EXPECT_NEAR(ghoul_.getLocation().position.z, rate * kTime * 1.2F, 1e-3F) << state;
    }
}

// A quarter turn a second, or eight times that.
TEST_F(CGhoulProcessTest, ItTurnsTowardItsVictim) {
    givenVictim({.x = 40.0F});
    for (const auto &[state, rate] :
         {std::tuple{kWalkState, 1.5707963F}, std::tuple{kRunState, 12.566371F}}) {
        ghoul_.setLocation({});
        ghoul_.setOrientation({});
        ghoul_.updateOrientationMatrix();
        frame(state);
        EXPECT_NEAR(ghoul_.getOrientation().y, rate * kStep, 1e-5F) << state;
    }
}

// On a walk it is given it goes as that goes, and stands with no way or once it stops.
TEST_F(CGhoulProcessTest, OnAWalkItGoesAsTheWalkDoes) {
    ghoul_.setActorName("Ghoul");
    CTestHero target{classes_};
    target.setActorName("Target");
    for (const auto &[height, least, most, move] :
         {std::tuple{0.0F, 1.0F, 20.0F, kWalkState}, std::tuple{0.0F, 20.0F, 30.0F, kStandState},
          std::tuple{0.0F, 1.0F, 2.0F, kRunState}, std::tuple{30.0F, 1.0F, 20.0F, kStandState}}) {
        target.setLocation({.position = {.y = height, .z = 10.0F}});
        ghoul_.setWalkTarget(&target, least, most);
        EXPECT_EQ(frame(kGrabState), move) << move;
    }
    const engine::CConsole &console = game_parts_.getConsole();
    EXPECT_EQ(console.getRow(0), "Ghoul confused while following Target");
    EXPECT_EQ(console.getRow(1), "Ghoul confused while walking to scriptDest!");
}

TEST_F(CGhoulProcessTest, AboveTheGroundItFalls) {
    actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
    ghoul_.setup();
    givenNoVictim();
    frame(kStandState);
    EXPECT_NEAR(ghoul_.getVelocity().y, -0.32F, 1e-5F);
    EXPECT_NEAR(ghoul_.getLocation().position.y, -0.0032F, 1e-5F);
}

// Held, its victim doesn't stop it.
TEST_F(CGhoulProcessTest, ItMovesThroughTheVictimItHolds) {
    actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
    ghoul_.setup();
    const auto passes_by_hero = [this] {
        frame(kGrabState);
        return std::ranges::contains(actor_set_.getSweeps().back().ignored,
                                     static_cast<CDemonActor *>(&hero_));
    };
    givenVictim(kInItsArms);
    EXPECT_FALSE(passes_by_hero());
    hero_.grabber = &ghoul_;
    EXPECT_TRUE(passes_by_hero());
}

// The flinch turns its spine, less and less over seven tenths of a second.
TEST_F(CGhoulProcessTest, AFlinchFadesFromItsSpine) {
    constexpr std::size_t kSpineBone = 1;
    const common::CQuaternion4f unturned{.w = 1.0F, .x = 0.0F, .y = 0.0F, .z = 0.0F};
    const auto spine = [this] {
        return ghoul_.getModel().getPose().pose_data.bone_rotations.at(kSpineBone);
    };
    givenNoVictim();
    makeFlinch();
    frame(kGrabState);
    EXPECT_NEAR(std::abs(spine().y), 1.0F, 1e-3F);
    frame(kGrabState, 0.0F, 0.5F);
    frame(kGrabState);
    EXPECT_LT(std::abs(spine().y), 0.95F);
    EXPECT_GT(std::abs(spine().y), 0.1F);
    frame(kGrabState, 0.0F, 0.3F);
    frame(kGrabState);
    EXPECT_EQ(spine(), unturned);
}

// Fast as it is, its first step is made while it still all but stands.
TEST_F(CGhoulProcessTest, ItsWalkSoundsWhileItStepsStandingStill) {
    CTestHero target{classes_};
    target.setLocation({.position = {.z = 10.0F}});
    givenGhoul({.speed = 10.0F});
    ghoul_.setWalkTarget(&target, 1.0F, 20.0F);
    EXPECT_CALL(actor_sounds_, playTrackedActorSound(&ghoul_, Eq("ghoul-walk-?.wav *10.000000"), _))
        .WillOnce(Return(kCry));
    EXPECT_CALL(actor_sounds_, isSoundPlaying(_)).WillRepeatedly([](std::uint32_t handle) {
        return handle == kCry;
    });
    const auto step_off = [this] {
        play(ghoul_, kStandState);
        ghoul_.getModel().setDesiredState(kWalkState, true);
        ghoul_.process(kStep);
    };
    step_off();
    step_off();
    EXPECT_CALL(actor_sounds_, killSound(kCry));
    ghoul_.process(kStep);
}

// Where each part was, and what hung from an arm that is gone only with it.
TEST_F(CGhoulProcessTest, ItBleedsWhereItsPartsWere) {
    constexpr int kFrames = 1000;
    struct SWound {
        std::vector<std::size_t> lost;
        common::CVector3f bone;
        double chance = 0.0;
    };
    const std::vector<SWound> wounds = {
        {.lost = {kRightUpperArmPart, kRightForearmPart},
         .bone = {.x = -1.0F, .y = 2.0F, .z = 0.5F},
         .chance = 0.2},
        {.lost = {kRightForearmPart}, .bone = {.x = -1.0F, .y = 2.0F, .z = 1.0F}, .chance = 0.2},
        {.lost = {kLeftUpperArmPart, kLeftForearmPart},
         .bone = {.x = 1.0F, .y = 2.0F, .z = 0.5F},
         .chance = 0.2},
        {.lost = {kLeftForearmPart}, .bone = {.x = 1.0F, .y = 2.0F, .z = 1.0F}, .chance = 0.2},
        {.lost = {kHeadPart}, .bone = kHead, .chance = 0.7},
        {.lost = {kUpperTorsoPart, kHeadPart, kLeftForearmPart, kRightForearmPart},
         .bone = {.y = 2.0F},
         .chance = 0.5}};
    givenNoVictim();
    for (const SWound &wound : wounds) {
        ghoul_.getModel().showAllParts();
        for (const std::size_t part : wound.lost) {
            lose(part);
        }
        int drops = 0;
        EXPECT_CALL(gore_effects_, spawnBloodParticles(isAt(wound.bone), _, _))
            .WillRepeatedly([&drops] { ++drops; });
        for (int i = 0; i < kFrames; ++i) {
            frame(kStandState);
        }
        EXPECT_NEAR(drops, kFrames * wound.chance, kFrames * 0.06) << wound.lost.front();
        ::testing::Mock::VerifyAndClearExpectations(&gore_effects_);
    }
}

TEST_F(CGhoulProcessTest, OnceItLeavesItsPoolItBleedsNoMore) {
    givenGhoul({.spasm_count = 0, .lives_left = 0});
    givenNoVictim();
    lose(kHeadPart);
    frame(kDeadState);
    ASSERT_TRUE(ghoul_.hasLeftBloodPool());
    EXPECT_CALL(gore_effects_, spawnBloodParticles).Times(0);
    for (int i = 0; i < 100; ++i) {
        frame(kDeadState);
    }
}

// A second without moving, then it looks for nowhere dark for half a minute.
TEST_F(CGhoulProcessTest, StuckOnItsWayToTheDarkItGivesUp) {
    constexpr float kTenth = 0.1F;
    givenDarkWayPoint({.z = 60.0F});
    givenGhoul({.hit_points = 20.0F});
    givenVictim({.z = 60.0F});
    // Moving, however slowly it gets there.
    for (int i = 0; i < 3; ++i) {
        frame(kRunState, 0.0F, kTenth);
        ASSERT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_);
    }
    // It meets something straight ahead of it from now on.
    const std::vector<CFakeActorSet::SSweepResult> blocked(actor_set_.getSweeps().size() + 1000,
                                                           {.along = 0.0F, .normal = {.z = -1.0F}});
    actor_set_.setSweepResults(blocked);
    for (int i = 0; i < 9; ++i) {
        frame(kRunState, 0.0F, kTenth);
        EXPECT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_) << i;
    }
    frame(kRunState, 0.0F, kTenth);
    frame(kRunState, 0.0F, kTenth);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
    ghoul_.findDarkWayPoint(29.0F);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), nullptr);
    ghoul_.findDarkWayPoint(1.1F);
    EXPECT_EQ(ghoul_.getDarkWayPoint(), &dark_waypoint_);
}

} // namespace
} // namespace nocturne::core
