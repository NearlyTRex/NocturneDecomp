#include "common/math/vector3f.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/gore/bloodtype.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/zombie/zombiestates.h"
#include "tests/mocks/core/zombiefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <optional>
#include <string_view>

namespace nocturne::core {
namespace {

using namespace zombie;
using ::testing::_;
using ::testing::ElementsAre;
using ::testing::Eq;

constexpr int kStepSignal = 1;
constexpr int kPickUpSignal = 2;
constexpr int kGrabSignal = 5;
constexpr int kBiteSignal = 10;
constexpr int kTossSignal = 12;
constexpr int kBangDoorSignal = 13;
constexpr int kFallSignal = 101;
constexpr int kDigOrEatSignal = 666;
constexpr std::string_view kEat = "ghoul-eat-?.wav";
constexpr std::string_view kThrow = "zom-h0?.wav";
// Where its arms close on a victim.
constexpr common::CVector3f kInItsArms{.z = 1.3F};
constexpr common::CVector3f kItsHead{.y = 3.0F};

class CZombieSignalsTest : public CZombieFixture {
protected:
    CZombieSignalsTest() {
        givenZombie();
    }

    static void expectNear(const common::CVector3f &actual, const common::CVector3f &expected) {
        EXPECT_NEAR(actual.x, expected.x, 1e-3F);
        EXPECT_NEAR(actual.y, expected.y, 1e-3F);
        EXPECT_NEAR(actual.z, expected.z, 1e-3F);
    }
};

TEST_F(CZombieSignalsTest, ItTakesUpWhatItCameFor) {
    givenThing(kClub);
    givenVictim({.z = 60.0F});
    frame(kChaseState);
    static_cast<void>(consoleLines());
    signal(kPickUpSignal);
    EXPECT_EQ(thing_.carrier, &zombie_);
    EXPECT_EQ(zombie_.getCarriedActor(1), &thing_);
    EXPECT_THAT(consoleLines(), ElementsAre("Zombie picked up Thing using hand 1"));
    // It has come for nothing more.
    signal(kPickUpSignal);
    EXPECT_EQ(thing_.drops, 0);
}

// Changed on its way into a model that holds nothing.
TEST_F(CZombieSignalsTest, WithoutAHandForItItTakesUpNothing) {
    givenThing(kClub);
    givenVictim({.z = 60.0F});
    frame(kChaseState);
    givenCuttableModel("jeff.dfm", kZombieBones, kZombieParts, "", kMotions);
    zombie_.getModel().init("jeff.dfm");
    zombie_.getModel().preCache();
    signal(kPickUpSignal);
    EXPECT_FALSE(zombie_.isCarryingAnything());
}

TEST_F(CZombieSignalsTest, ItsArmsCloseOnAVictimBetweenThem) {
    givenVictim({.x = 0.9F, .z = 1.3F});
    EXPECT_EQ(signal(kGrabSignal), -1);
    EXPECT_EQ(hero_.grabber, &zombie_);
    // Four units up, from it to its victim, past them both.
    ASSERT_EQ(actor_set_.getTestedLines().size(), 1U);
    EXPECT_THAT(actor_set_.getTestedLines()[0].first, isAt({.y = 4.0F}));
    EXPECT_THAT(actor_set_.getTestedLines()[0].second, isAt({.x = 0.9F, .y = 4.0F, .z = 1.3F}));
}

TEST_F(CZombieSignalsTest, ItChasesOnFromAVictimItCantGrab) {
    givenNoVictim();
    EXPECT_EQ(signal(kGrabSignal), kChaseState) << "none";
    givenVictim({.x = 1.1F, .z = 1.3F});
    EXPECT_EQ(signal(kGrabSignal), kChaseState) << "too far across";
    givenVictim(kInItsArms);
    actor_set_.setBlockedEnds({{.y = 4.0F, .z = 1.3F}});
    EXPECT_EQ(signal(kGrabSignal), kChaseState) << "behind something";
    actor_set_.setBlockedEnds({});
    hero_.lets_itself_be_grabbed = false;
    EXPECT_EQ(signal(kGrabSignal), kChaseState) << "one that won't be held";
    EXPECT_EQ(hero_.grabber, nullptr);
}

TEST_F(CZombieSignalsTest, ItBitesTheVictimItHolds) {
    givenVictim(kInItsArms);
    hero_.grabber = &zombie_;
    EXPECT_CALL(gore_effects_,
                spawnBloodBurst(isAt(kItsHead), Eq(std::nullopt),
                                ::testing::AllOf(::testing::Ge(9), ::testing::Le(15)),
                                EBloodType::kRed));
    expectSound(zombie_, kEat);
    EXPECT_EQ(signal(kBiteSignal), -1);
    ASSERT_EQ(hero_.blows.size(), 1U);
    const SDamageInfo &bite = hero_.blows.front();
    EXPECT_GE(bite.damage_amount, 15.0F);
    EXPECT_LE(bite.damage_amount, 25.0F);
    EXPECT_EQ(bite.attacker, &zombie_);
    EXPECT_EQ(bite.wielder, &zombie_);
    EXPECT_EQ(hero_.grabber, &zombie_);
}

TEST_F(CZombieSignalsTest, ABiteThatDoesNoHarmDrawsNoBlood) {
    givenVictim(kInItsArms);
    hero_.grabber = &zombie_;
    hero_.most_harm = 0.0F;
    EXPECT_CALL(gore_effects_, spawnBloodBurst).Times(0);
    signal(kBiteSignal);
    EXPECT_EQ(hero_.blows.size(), 1U);
}

TEST_F(CZombieSignalsTest, ItLetsGoOfADeadVictim) {
    givenVictim(kInItsArms);
    hero_.grabber = &zombie_;
    hero_.death_state = EDeathState::DEATH_STATE_DYING;
    expectSound(zombie_, kEat);
    EXPECT_EQ(signal(kBiteSignal), kChaseState);
    EXPECT_EQ(hero_.grabber, nullptr);
}

TEST_F(CZombieSignalsTest, ItBitesNoVictimItDoesntHold) {
    givenNoVictim();
    EXPECT_EQ(signal(kBiteSignal), kChaseState);
    givenVictim(kInItsArms);
    EXPECT_EQ(signal(kBiteSignal), kChaseState);
    EXPECT_TRUE(hero_.blows.empty());
}

// By where its head is, within one and a half units across.
TEST_F(CZombieSignalsTest, HalfAZombieBitesAVictimItDoesntHold) {
    givenZombie({.model = "zombie2.dfm"}, "waist01");
    givenVictim({.x = 1.6F});
    EXPECT_EQ(signal(kBiteSignal), kChaseState);
    EXPECT_TRUE(hero_.blows.empty());
    givenVictim({.x = 1.4F});
    EXPECT_EQ(signal(kBiteSignal), -1);
    EXPECT_EQ(hero_.blows.size(), 1U);
}

// From the middle of what it holds to the middle of its victim's box, 27 units a second and 5 up.
TEST_F(CZombieSignalsTest, ItTossesWhatItHoldsAtItsVictim) {
    givenHolding(kBrick);
    thing_.setLocation({});
    thing_.setOrientation({});
    thing_.updateOrientationMatrix();
    givenVictim({.y = -3.0F, .z = 20.75F});
    expectSound(zombie_, kThrow);
    signal(kTossSignal);
    EXPECT_FALSE(zombie_.isCarryingAnything());
    ASSERT_TRUE(thing_.thrown.has_value());
    expectNear(thing_.thrown.value_or(common::CVector3f{}), {.y = 5.0F, .z = 27.0F});
    EXPECT_THAT(consoleLines(), ElementsAre("Zombie tossing Thing"));
    signal(kTossSignal);
    EXPECT_EQ(thing_.drops, 1);
}

// Turned a quarter turn, that is along x.
TEST_F(CZombieSignalsTest, WithNothingToAimAtItTossesAhead) {
    const auto tossed = [this] {
        signal(kTossSignal);
        return thing_.thrown.value_or(common::CVector3f{});
    };
    givenHolding(kBrick);
    givenNoVictim();
    zombie_.setOrientation({.y = 1.5707964F});
    zombie_.updateOrientationMatrix();
    expectNear(tossed(), {.x = 27.0F, .y = 5.0F});
    givenHolding(kBrick);
    thing_.setLocation({.position = {.z = -0.75F}});
    thing_.setOrientation({});
    thing_.updateOrientationMatrix();
    givenVictim({.y = -3.0F});
    expectNear(tossed(), {.y = 5.0F, .z = 27.0F});
}

// The door it ran into gives, once.
TEST_F(CZombieSignalsTest, ItBangsOnTheDoorItRanInto) {
    CTestDoor door{classes_};
    givenVictim({.z = 40.0F});
    actor_set_.setSweepResults({{.along = 0.5F, .actor = &door, .normal = {.z = -1.0F}}});
    door.setLocation({.position = {.z = 3.0F}});
    zombie_.getModel().setAccumulatedRootMotion({.z = 0.5F});
    ASSERT_GE(frame(kChaseState), kFirstBangDoorState);
    door.setSwingRange(1.0F);
    EXPECT_CALL(actor_sounds_, playActorSound(&door, Eq("zombie-bang-door?.wav"), _));
    signal(kBangDoorSignal);
    EXPECT_EQ(door.getSwingRange(), 0.3F);
    signal(kBangDoorSignal);
}

TEST_F(CZombieSignalsTest, ItFallsAloud) {
    expectSound(zombie_, "fall-?.wav");
    signal(kFallSignal);
}

TEST_F(CZombieSignalsTest, ItsHeadDigsOrEats) {
    constexpr int kSignals = 100;
    int digs = 0;
    int bites = 0;
    EXPECT_CALL(actor_sounds_, playActorSound(&zombie_, _, _))
        .Times(kSignals)
        .WillRepeatedly(
            [&](const CDemonActor *, std::string_view sound, const common::CVector3f &) {
                ++(sound == "ghoul-dig-?.wav" ? digs : bites);
                return kCry;
            });
    EXPECT_CALL(gore_effects_,
                spawnBloodBurst(isAt(kItsHead), Eq(std::nullopt), 3, EBloodType::kRed))
        .Times(kSignals);
    for (int i = 0; i < kSignals; ++i) {
        signal(kDigOrEatSignal);
    }
    EXPECT_NEAR(digs, kSignals * 0.5, 20.0);
    EXPECT_NEAR(bites, kSignals * 0.5, 20.0);
}

TEST_F(CZombieSignalsTest, ItsOtherSignalsAreItsSteps) {
    expectSound(zombie_, "footstep-ene-!-df-?.wav @ 1.000000");
    signal(kStepSignal);
}

} // namespace
} // namespace nocturne::core
