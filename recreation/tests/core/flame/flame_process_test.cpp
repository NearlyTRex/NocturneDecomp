#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/charactr/character.h"
#include "core/charactr/deathstate.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/flame/flame.h"
#include "core/flame/flametype.h"
#include "engine/package/gamecontent.h"
#include "sound/sndmain/sampleinfo.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <format>
#include <functional>
#include <optional>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::InSequence;
using ::testing::Return;
using ::testing::StartsWith;
using ::testing::StrEq;

constexpr std::uint32_t kTorchHandle = 9;

// A hero and an enemy whose cylinders the test gives them.
class CBurnableHero : public CTestHero {
public:
    using CCharacter::setCollisionCylinder;
    using CTestHero::CTestHero;
};

class CBurnableEnemy : public CTestEnemy {
public:
    using CCharacter::setCollisionCylinder;
    using CTestEnemy::CTestEnemy;
};

// A flame at the origin, lit, its fields as the test reads them, with a hero and two enemies of
// cylinders half a unit across and two high, none of them listed until the test says.
class CFlameProcessTest : public CActorRenderFixture {
protected:
    CFlameProcessTest() {
        for (CCharacter *character :
             {static_cast<CCharacter *>(&hero_), static_cast<CCharacter *>(&first_enemy_),
              static_cast<CCharacter *>(&second_enemy_)}) {
            character->setLocation({.position = {.x = 100.0F}});
        }
        hero_.setCollisionCylinder(kCylinder);
        first_enemy_.setCollisionCylinder(kCylinder);
        second_enemy_.setCollisionCylinder(kCylinder);
    }

    struct SFields {
        std::string_view size = "1,2,1";
        int which_flame = 0;
        const char *on_event = "";
        const char *off_event = "";
        int lit = 1;
        int burn_hero = 0;
        int burn_enemy = 0;
    };

    void read(const SFields &fields) {
        CTestFieldsArchive archive(flame_, CFlame::kType, 7,
                                   std::format("{}\n{}\n1\n\"{}\"\n\"{}\"\n{}\n0.5\n0.05\n{}\n{}\n",
                                               fields.size, fields.which_flame, fields.on_event,
                                               fields.off_event, fields.lit, fields.burn_hero,
                                               fields.burn_enemy));
        flame_.archive(archive.get());
    }

    // Its box wholly in view, so a backdrop gives a torch its corona.
    void giveCorona() {
        flame_.setLocation({.position = {.x = 0.0F, .y = -1.5F, .z = 2.2F}, .area_id = 0});
        flame_.renderBackground(1, render_owners_);
        ASSERT_TRUE(flame_.hasCorona());
    }

    void takeCorona() {
        hideEverything();
        flame_.renderBackground(1, render_owners_);
        ASSERT_FALSE(flame_.hasCorona());
    }

    void listHero() {
        classes_.getMission().setHeroes({&hero_});
    }

    void listEnemies() {
        classes_.getSet().setEnemies({&first_enemy_, &second_enemy_});
    }

    // Where a character stands, the flame's place plus the offset.
    static void standAt(CCharacter &character, const common::CVector3f &offset) {
        character.setLocation({.position = offset});
    }

    static void expectIgnites(const std::function<void()> &call) {
        EXPECT_THAT(call, ::testing::ThrowsMessage<common::CFatalError>(
                              StrEq("CCharacter::igniteBone is not ported yet")));
    }

    static constexpr CCharacter::SCollisionCylinder kCylinder{
        .radius = 0.5F, .bottom = 0.0F, .top = 2.0F};

    CTestClasses classes_;
    CFlame flame_{classes_.get()};
    CBurnableHero hero_{classes_.get()};
    CBurnableEnemy first_enemy_{classes_.get()};
    CBurnableEnemy second_enemy_{classes_.get()};
};

// A sixteenth of a second short of the eighth frame.
TEST_F(CFlameProcessTest, ALitFlamesAnimationRunsSixteenFramesASecond) {
    const float start = flame_.getAnimationTime();
    const float step = (7.0F - start) / 16.0F;
    flame_.process(step);
    EXPECT_FLOAT_EQ(flame_.getAnimationTime(), 7.0F);
}

// From 8 on, it takes 8 off.
TEST_F(CFlameProcessTest, ItsAnimationWrapsAtEightFrames) {
    const float start = flame_.getAnimationTime();
    flame_.process(0.5F);
    EXPECT_FLOAT_EQ(flame_.getAnimationTime(), start);
}

TEST_F(CFlameProcessTest, ALitFlameStandsUpright) {
    flame_.setOrientation({.x = 1.0F, .y = 2.0F, .z = 3.0F});
    flame_.process(0.0F);
    EXPECT_TRUE(flame_.getOrientation().equals({}));
}

// Lit, its globe sits halfway up it and reaches twice its height by its globe scalar, its light
// the flame's intensity of 0.5 flickering by 0.05 and its corona's intensity that over 1024; its
// corona is a flame's.
TEST_F(CFlameProcessTest, ALitFlamesGlobeSitsHalfwayUpAndFlickers) {
    read({.size = "1,3,1"});
    flame_.setLocation({.position = {.x = 3.0F, .y = 4.0F, .z = 5.0F}});
    flame_.process(0.0F);
    const CDemonGlobe &globe = flame_.getGlobe();
    EXPECT_TRUE(common::isSameVector(globe.getPosition(), {.x = 3.0F, .y = 5.5F, .z = 5.0F}));
    EXPECT_EQ(globe.getRadius(), 6.0F);
    EXPECT_EQ(globe.getCoronaMode(), EGlobeCorona::kFlame);
    EXPECT_GE(globe.getIntensityMultiplier(), static_cast<int>(0.45 * 65535.0));
    EXPECT_LE(globe.getIntensityMultiplier(), static_cast<int>(0.55 * 65535.0) + 1);
    EXPECT_EQ(globe.getIntensity(), globe.getIntensityMultiplier() / 1024);
}

// The flicker is the cosmetic stream's next draw, so it never moves the sim stream.
TEST_F(CFlameProcessTest, TheGlobesFlickerIsACosmeticDraw) {
    CTestClasses expected;
    const CFlame flame(expected.get());
    const CBurnableHero hero(expected.get());
    const CBurnableEnemy first_enemy(expected.get());
    const CBurnableEnemy second_enemy(expected.get());
    const float flicker = expected.get().getCosmeticFloatFromRange(-0.05F, 0.05F);
    flame_.process(0.0F);
    EXPECT_EQ(flame_.getGlobe().getIntensityMultiplier(),
              static_cast<int>(std::nearbyint((double{flicker} + 0.5) * 65535.0)));
}

TEST_F(CFlameProcessTest, AnUnlitFlameStaysAsItIs) {
    read({.lit = 0, .burn_hero = 1, .burn_enemy = 1});
    flame_.setOrientation({.y = 2.0F});
    const float start = flame_.getAnimationTime();
    EXPECT_CALL(classes_.getSounds(), killSound).Times(0);
    flame_.process(0.25F);
    EXPECT_EQ(flame_.getAnimationTime(), start);
    EXPECT_EQ(flame_.getOrientation().y, 2.0F);
}

TEST_F(CFlameProcessTest, ItsOnEventLightsAnUnlitFlameAndShowsIt) {
    read({.on_event = "FlameOn", .lit = 0});
    flame_.hide();
    EXPECT_CALL(classes_.getEvents(), evaluateCondition(StrEq("FlameOn")))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    flame_.process(0.0F);
    EXPECT_FALSE(flame_.isFlameOn());
    EXPECT_FALSE(flame_.isVisible());
    flame_.process(0.0F);
    EXPECT_TRUE(flame_.isFlameOn());
    EXPECT_TRUE(flame_.isVisible());
}

// Neither a candle nor a flame of no kind sparks as it is lit.
TEST_F(CFlameProcessTest, LightingAFlameThrowsTenSparksButACandlesNone) {
    for (const auto &[which_flame, sparks] :
         {std::pair{EFlameType::kTorch, 10}, std::pair{EFlameType::kCandle, 0},
          std::pair{EFlameType::kNone, 0}}) {
        read({.which_flame = static_cast<int>(which_flame), .on_event = "FlameOn", .lit = 0});
        EXPECT_CALL(classes_.getEvents(), evaluateCondition).WillOnce(Return(true));
        EXPECT_CALL(classes_.getFireEffects(), createSpark(_, ::testing::Eq(std::nullopt), _, 1))
            .Times(sparks);
        flame_.process(0.0F);
        ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
        ::testing::Mock::VerifyAndClearExpectations(&classes_.getFireEffects());
    }
}

// Half its height across, and as solid as the game's smoke.
TEST_F(CFlameProcessTest, PuttingAFlameOutLeavesAPuffOfSmokeButOneOfNoKindNone) {
    ON_CALL(classes_.getEvents(), evaluateCondition).WillByDefault(Return(true));
    read({.size = "1,3,1", .off_event = "FlameOff"});
    EXPECT_CALL(classes_.getFireEffects(), createSmokeParticle(_, 1.5F, _, 0xffff));
    flame_.process(0.0F);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getFireEffects());
    classes_.getContent().smoke = engine::SSmoke{.opacity = 0x4000};
    read({.size = "1,3,1", .off_event = "FlameOff"});
    EXPECT_CALL(classes_.getFireEffects(), createSmokeParticle(_, 1.5F, _, 0x4000));
    flame_.process(0.0F);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getFireEffects());
    read({.which_flame = static_cast<int>(EFlameType::kNone), .off_event = "FlameOff"});
    EXPECT_CALL(classes_.getFireEffects(), createSmokeParticle).Times(0);
    flame_.process(0.0F);
}

// Each event is asked about only while it could change the flame.
TEST_F(CFlameProcessTest, ALitFlameIsNotAskedAboutItsOnEventNorAnUnlitOneItsOffEvent) {
    read({.on_event = "FlameOn", .off_event = "FlameOff"});
    {
        InSequence order;
        EXPECT_CALL(classes_.getEvents(), evaluateCondition(StrEq("FlameOff")))
            .WillOnce(Return(false));
        EXPECT_CALL(classes_.getEvents(), evaluateCondition(StrEq("FlameOff")))
            .WillOnce(Return(true));
        EXPECT_CALL(classes_.getEvents(), evaluateCondition(StrEq("FlameOn")))
            .WillOnce(Return(false));
    }
    flame_.process(0.0F);
    EXPECT_TRUE(flame_.isFlameOn());
    flame_.process(0.0F);
    EXPECT_FALSE(flame_.isFlameOn());
    flame_.process(0.0F);
    EXPECT_FALSE(flame_.isFlameOn());
}

TEST_F(CFlameProcessTest, AFlameWithoutEventsIsNeverAskedAbout) {
    read({.lit = 0});
    EXPECT_CALL(classes_.getEvents(), evaluateCondition).Times(0);
    flame_.process(0.0F);
    read({});
    flame_.process(0.0F);
}

TEST_F(CFlameProcessTest, AnOffEventThatComesAsItsOnEventLightsItPutsItStraightOut) {
    read({.on_event = "FlameOn", .off_event = "FlameOff", .lit = 0});
    ON_CALL(classes_.getEvents(), evaluateCondition).WillByDefault(Return(true));
    const float start = flame_.getAnimationTime();
    flame_.process(0.25F);
    EXPECT_FALSE(flame_.isFlameOn());
    EXPECT_TRUE(flame_.isVisible());
    EXPECT_EQ(flame_.getAnimationTime(), start);
}

// The pitch and the start in its sample are drawn in that order off the CRT's stream, past what
// the flame and the characters drew as they were made.
TEST_F(CFlameProcessTest, ATorchWithACoronaStartsItsSoundAtACosmeticPitchAndPoint) {
    giveCorona();
    CTestClasses expected;
    const CFlame flame(expected.get());
    const CBurnableHero hero(expected.get());
    const CBurnableEnemy first_enemy(expected.get());
    const CBurnableEnemy second_enemy(expected.get());
    static_cast<void>(expected.get().getCosmeticFloatFromRange(-0.05F, 0.05F));
    const float expected_pitch = expected.get().getCosmeticFloatFromRange(0.95F, 1.05F);
    const float expected_start = expected.get().getCosmeticFloatFromRange(0.0F, 1.0F);
    {
        InSequence order;
        EXPECT_CALL(classes_.getSounds(), isSoundPlaying(0U)).WillOnce(Return(false));
        EXPECT_CALL(classes_.getSfx(), pushSfxOptions());
        EXPECT_CALL(classes_.getSfx(), setNextSfxTriggerTime(static_cast<double>(expected_start),
                                                             sound::EPlaybackPosType::Relative));
        EXPECT_CALL(classes_.getSounds(),
                    playActorSound(
                        &flame_,
                        StrEq(std::format("torch.wav * {:f}", static_cast<double>(expected_pitch))),
                        _))
            .WillOnce(Return(kTorchHandle));
        EXPECT_CALL(classes_.getSfx(), popSfxOptions());
        EXPECT_CALL(classes_.getSounds(), isSoundPlaying(kTorchHandle)).WillOnce(Return(true));
    }
    flame_.process(0.0F);
    flame_.process(0.0F);
}

// Whether the sound still plays differs between machines, so it never moves the sim stream.
TEST_F(CFlameProcessTest, StartingTheTorchSoundLeavesTheSimStreamAlone) {
    giveCorona();
    CTestClasses expected;
    for (CTestClasses *each : {&classes_, &expected}) {
        each->getGame().is_processing = 1;
        each->get().setRandomSeed(3);
    }
    flame_.process(0.0F);
    EXPECT_EQ(classes_.get().getRandomInt(0, 1000), expected.get().getRandomInt(0, 1000));
}

TEST_F(CFlameProcessTest, ATorchThatLosesItsCoronaStopsItsSoundOnce) {
    giveCorona();
    ON_CALL(classes_.getSounds(), playActorSound).WillByDefault(Return(kTorchHandle));
    flame_.process(0.0F);
    takeCorona();
    EXPECT_CALL(classes_.getSounds(), killSound(kTorchHandle));
    flame_.process(0.0F);
    flame_.process(0.0F);
}

// BW3's manifest names env-torch.wav.
TEST_F(CFlameProcessTest, ATorchPlaysTheSoundTheGamesManifestNames) {
    classes_.getContent().flame = engine::SFlame{.torch_sound = "env-torch.wav"};
    giveCorona();
    EXPECT_CALL(classes_.getSounds(), playActorSound(&flame_, StartsWith("env-torch.wav * "), _));
    flame_.process(0.0F);
}

TEST_F(CFlameProcessTest, AFlameWithoutACoronaPlaysNoSound) {
    EXPECT_CALL(classes_.getSounds(), isSoundPlaying).Times(0);
    EXPECT_CALL(classes_.getSounds(), killSound).Times(0);
    flame_.process(0.0F);
}

TEST_F(CFlameProcessTest, AFlameThatBurnsHeroesSetsAlightTheHeroStandingInIt) {
    read({.burn_hero = 1});
    listHero();
    flame_.process(0.0F);
    standAt(hero_, {});
    expectIgnites([this] { flame_.process(0.0F); });
}

TEST_F(CFlameProcessTest, AFlameThatDoesNotBurnHeroesLeavesThemBe) {
    listHero();
    standAt(hero_, {});
    flame_.process(0.0F);
    EXPECT_TRUE(flame_.isFlameOn());
}

// From half a unit below its base to the top of the hero's cylinder.
TEST_F(CFlameProcessTest, TheFlameReachesTheHeroFromHalfAUnitBelowItToHisCylindersTop) {
    read({.burn_hero = 1});
    listHero();
    for (const float y : {-0.5F, 2.0F}) {
        standAt(hero_, {.y = y});
        flame_.process(0.0F);
    }
    standAt(hero_, {.y = -0.49F});
    expectIgnites([this] { flame_.process(0.0F); });
    standAt(hero_, {.y = 1.99F});
    expectIgnites([this] { flame_.process(0.0F); });
}

// Within the cylinder's radius along x and z, plus a quarter of the flame's width and depth
// together, in whole units: none for the 1 by 1 torch, 2 for a 4 by 4 one.
TEST_F(CFlameProcessTest, TheFlameReachesTheHeroWithinHisRadiusAndItsOwnWholeUnits) {
    read({.burn_hero = 1});
    listHero();
    for (const common::CVector3f offset :
         {common::CVector3f{.x = 0.5F}, common::CVector3f{.z = -0.5F}}) {
        standAt(hero_, offset);
        flame_.process(0.0F);
    }
    standAt(hero_, {.x = 0.49F, .z = -0.49F});
    expectIgnites([this] { flame_.process(0.0F); });
    read({.size = "4,2,3.99", .burn_hero = 1});
    standAt(hero_, {.x = 1.6F});
    flame_.process(0.0F);
    read({.size = "4,2,4", .burn_hero = 1});
    standAt(hero_, {.x = 2.49F});
    expectIgnites([this] { flame_.process(0.0F); });
}

TEST_F(CFlameProcessTest, ADeadHeroHasNoCylinderToReach) {
    read({.burn_hero = 1});
    listHero();
    standAt(hero_, {});
    hero_.death_state = EDeathState::DEATH_STATE_DEAD;
    flame_.process(0.0F);
    EXPECT_TRUE(flame_.isFlameOn());
}

TEST_F(CFlameProcessTest, AFlameThatBurnsEnemiesWithNoneInTheSetDoesNothing) {
    read({.burn_enemy = 1});
    flame_.process(0.0F);
    EXPECT_TRUE(flame_.isFlameOn());
}

// One enemy a frame, in the set's order.
TEST_F(CFlameProcessTest, AFlameTestsOneEnemyAFrameInTurn) {
    read({.burn_enemy = 1});
    listEnemies();
    standAt(second_enemy_, {});
    flame_.process(0.0F);
    expectIgnites([this] { flame_.process(0.0F); });
}

// After the last, the first again; three frames in, the second is next.
TEST_F(CFlameProcessTest, AfterTheLastEnemyTheFlameTestsTheFirstAgain) {
    read({.burn_enemy = 1});
    listEnemies();
    for (int frame = 0; frame < 3; ++frame) {
        flame_.process(0.0F);
    }
    standAt(first_enemy_, {});
    flame_.process(0.0F);
    expectIgnites([this] { flame_.process(0.0F); });
}

// An enemy gone from the set's end sends the flame back to the first.
TEST_F(CFlameProcessTest, WhenTheEnemiesDwindleTheFlameStartsAgainFromTheFirst) {
    read({.burn_enemy = 1});
    listEnemies();
    flame_.process(0.0F);
    classes_.getSet().setEnemies({&first_enemy_});
    standAt(first_enemy_, {});
    expectIgnites([this] { flame_.process(0.0F); });
}

TEST_F(CFlameProcessTest, AFlameThatDoesNotBurnEnemiesLeavesThemBe) {
    listEnemies();
    standAt(first_enemy_, {});
    flame_.process(0.0F);
    EXPECT_TRUE(flame_.isFlameOn());
}

} // namespace
} // namespace nocturne::core
