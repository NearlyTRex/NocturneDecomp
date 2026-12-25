#include "core/actor/actor.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/deathstate.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/werewolf/werewolf.h"
#include "core/werewolf/werewolfstates.h"
#include "core/werewolf/werewolftype.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/drawncharacterfixture.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

// The bones a werewolf's set-up and glow look for.
constexpr auto kWerewolfBones = std::to_array<std::string_view>(
    {"Bip01 Head", "Bip01jaw2", "Bip01 Spine3", "Bip01 L Finger1", "Bip01 R Finger1"});

TEST(CWerewolf, DerivesFromCEnemy) {
    static_assert(std::is_base_of_v<CEnemy, CWerewolf>);
}

TEST(CWerewolf, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CWerewolf>);
}

TEST(CWerewolf, IsConcrete) {
    static_assert(!std::is_abstract_v<CWerewolf>);
}

TEST(CWerewolf, Constructors) {
    static_assert(std::is_constructible_v<CWerewolf, CActor &>);
}

TEST(CWerewolf, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CWerewolf::setup), void (CWerewolf::*)()>);
    static_assert(std::is_same_v<decltype(&CWerewolf::process), void (CWerewolf::*)(float)>);
    static_assert(std::is_same_v<decltype(&CWerewolf::renderTransparent),
                                 int (CWerewolf::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CWerewolf::getTargetPoints),
                                 int (CWerewolf::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CWerewolf::getActorType),
                                 const CDemonActorType &(CWerewolf::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CWerewolf::archive), void (CWerewolf::*)(CActorArchive &)>);
    static_assert(
        std::is_same_v<decltype(&CWerewolf::processDamage), void (CWerewolf::*)(SDamageInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CWerewolf::getDeathState), EDeathState (CWerewolf::*)()>);
    static_assert(std::is_same_v<decltype(&CWerewolf::setWalkTarget),
                                 void (CWerewolf::*)(CDemonActor *, float, float)>);
}

TEST(CWerewolf, ItsRecordIsVersion6UnderCEnemyAndMissionsCanCreateOne) {
    EXPECT_EQ(CWerewolf::kType.class_name, "CWerewolf");
    EXPECT_EQ(CWerewolf::kType.parent_type, &CEnemy::kType);
    EXPECT_EQ(CWerewolf::kType.latest_version, 6);
    ASSERT_NE(CWerewolf::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CWerewolf::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CWerewolf::kType);
}

TEST(CWerewolf, AWerewolfLooksForItsGroundAUnitAboutAndMovesForAHeroFiftyByAHundred) {
    CTestClasses classes;
    const CWerewolf werewolf(classes.get());
    EXPECT_EQ(werewolf.getGroundProbeRadius(), 1.0F);
    EXPECT_EQ(werewolf.getDetectionRange().min, 50.0F);
    EXPECT_EQ(werewolf.getDetectionRange().max, 100.0F);
}

TEST(CWerewolf, AWerewolfIsATrainWolfWithItsEyesAlightOnAFiveUnitChain) {
    CTestClasses classes;
    CWerewolf werewolf(classes.get());
    EXPECT_EQ(werewolf.getModel().getModelName(), "wolfbrn.dfm");
    EXPECT_EQ(werewolf.getWerewolfType(), EWerewolfType::kTrain);
    EXPECT_TRUE(werewolf.areEyesLit());
    EXPECT_EQ(werewolf.getChainAnchor(), nullptr);
    EXPECT_EQ(werewolf.getChainLength(), 5.0F);
    EXPECT_EQ(werewolf.getPhase(), 0);
    EXPECT_EQ(werewolf.getPhaseTimer(), 10.0F);
    EXPECT_EQ(werewolf.getFirstAlpha(), nullptr);
    EXPECT_EQ(werewolf.getSecondAlpha(), nullptr);
}

// A version 1 CCharacter's hit points, then a version 4 CEnemy's speed and blood pool.
class CWerewolfArchiveTest : public ::testing::Test {
protected:
    CWerewolfArchiveTest() {
        post_.setActorName("Post");
        alpha_.setActorName("Alpha");
    }

    void read(int saved_version, std::string_view fields) {
        CTestFieldsArchive archive(werewolf_, CWerewolf::kType, saved_version,
                                   std::string("100\n1.1\n0\n") + std::string(fields));
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        archive.addActor(post_);
        archive.addActor(alpha_);
        werewolf_.archive(archive.get());
        EXPECT_EQ(werewolf_.getLocation().area_id, CTestFieldsArchive::kArea);
        EXPECT_TRUE(archive.isFinished());
    }

    CTestClasses classes_;
    CWerewolf werewolf_{classes_.get()};
    CTestActor post_{kTestBaseType};
    CTestActor alpha_{kTestBaseType};
};

// Werewolf0 of HQ-ACT1.MSN, but chained, a forest alpha and in its fight.
TEST_F(CWerewolfArchiveTest, AWerewolfIsReadWithItsChainAndPack) {
    read(6, "\t1.03326    // speed\n\t\"wolfbrn.dfm\"    // modelName\n\t{ // motion state\n"
            "\t\t\"dead\",0 // current motion name, curFrameNumber\n\t}\n\t0    // lightUpEyes\n"
            "\t\"Post\"\t\t// chainAnchor\n\t8    // chainLength\n\t2    // type\n"
            "\t3    // phase\n\t4.5    // phaseTimer\n\t\"Alpha\"\t\t// alpha1\n"
            "\t\"(none)\"\t\t// alpha2\n");
    EXPECT_EQ(werewolf_.getSpeed(), 1.03326F);
    EXPECT_FALSE(werewolf_.areEyesLit());
    EXPECT_EQ(werewolf_.getChainAnchor(), &post_);
    EXPECT_EQ(werewolf_.getChainLength(), 8.0F);
    EXPECT_EQ(werewolf_.getWerewolfType(), EWerewolfType::kForest);
    EXPECT_EQ(werewolf_.getPhase(), 3);
    EXPECT_EQ(werewolf_.getPhaseTimer(), 4.5F);
    EXPECT_EQ(werewolf_.getFirstAlpha(), &alpha_);
    EXPECT_EQ(werewolf_.getSecondAlpha(), nullptr);
}

// Version 1 held the guard distance again, before the motion.
TEST_F(CWerewolfArchiveTest, AVersionOneWerewolfHasItsGuardDistanceAndMotion) {
    read(1, "1\n\"w.dfm\"\n25 // guardDistance\n{\n\"run\",0\n}\n");
    EXPECT_EQ(werewolf_.getGuardDistance(), 25.0F);
    EXPECT_TRUE(werewolf_.areEyesLit());
    EXPECT_EQ(werewolf_.getWerewolfType(), EWerewolfType::kTrain);
}

// A werewolf whose motions each take the state of their number, from 1 to 19, past the dead one.
class CWerewolfDeathStateTest : public CCharacterModelFixture {
protected:
    static constexpr auto kMotions = std::to_array<std::string_view>(
        {"m1", "m2", "m3", "m4", "m5", "m6", "m7", "m8", "m9", "m10", "m11", "m12", "m13", "m14",
         "m15", "m16", "m17", "m18", "m19"});

    CWerewolfDeathStateTest() {
        givenCharacterModel("wolfbrn.dfm", kWerewolfBones, kOnePart, "", kMotions);
        werewolf_.setup();
    }

    EDeathState deathStateIn(int state) {
        werewolf_.getModel().jumpToMotion(state - 1, 0.0F);
        return werewolf_.getDeathState();
    }

    CWerewolf werewolf_{classes_};
};

// State 12 is falling dead and 13 lying dead, whatever their names; any other is alive.
TEST_F(CWerewolfDeathStateTest, ItsMotionsStateNumberSaysHowFarThroughDyingItIs) {
    EXPECT_EQ(deathStateIn(11), EDeathState::DEATH_STATE_ALIVE);
    EXPECT_EQ(deathStateIn(12), EDeathState::DEATH_STATE_DYING);
    EXPECT_EQ(deathStateIn(13), EDeathState::DEATH_STATE_DEAD);
    EXPECT_EQ(deathStateIn(14), EDeathState::DEATH_STATE_ALIVE);
}

// State 19 is of eating.
TEST_F(CWerewolfDeathStateTest, EatingItIsSentNowhere) {
    constexpr int kEating = 19;
    CTestActor target(kTestBaseType);
    werewolf_.getModel().jumpToMotion(kEating - 1, 0.0F);
    werewolf_.setWalkTarget(&target, 1.0F, 5.0F);
    EXPECT_EQ(werewolf_.getWalkTarget(), nullptr);
    werewolf_.getModel().jumpToMotion(0, 0.0F);
    werewolf_.setWalkTarget(&target, 1.0F, 5.0F);
    EXPECT_EQ(werewolf_.getWalkTarget(), &target);
}

TEST_F(CWerewolfDeathStateTest, ADestroyedWerewolfIsDeadWhateverItsMotion) {
    werewolf_.setLifecycleState(EActorLifecycleState::kDestroyed);
    EXPECT_EQ(deathStateIn(1), EDeathState::DEATH_STATE_DEAD);
}

// A werewolf on a model of its bones, its eyes' glow on disk; a glow drawn leaves its corners a
// quarter opaque.
class CWerewolfDrawTest : public CDrawnModelledCharacterFixture<CWerewolf> {
protected:
    static constexpr int kUnlit = -1;
    static constexpr int kQuarterOpaque = 0x4000;
    static constexpr float kGlowsUntil = 0.8F;

    CWerewolfDrawTest() {
        givenDrawableModel("wolfbrn.dfm", kWerewolfBones);
        givenTexture("REDSPARK.RAW");
    }

    // Set up until the random phase its eyes start at has them glowing, or not.
    void setUpWithEyes(bool glowing) {
        constexpr int kTries = 64;
        for (int i = 0; i < kTries; ++i) {
            character_.setup();
            if ((character_.getEyeGlowPhase() <= kGlowsUntil) == glowing) {
                return;
            }
        }
        FAIL() << "no phase of that side in " << kTries << " set-ups";
    }

    void drawBody() {
        ASSERT_EQ(character_.renderOpaque(render_owners_), 1);
        vertex_buffer_[0].a = kUnlit;
    }

    [[nodiscard]] bool eyesGlowed() const {
        return vertex_buffer_[0].a == kQuarterOpaque;
    }
};

TEST_F(CWerewolfDrawTest, ItsEyesGlowRedThroughMostOfTheirPhase) {
    setUpWithEyes(true);
    drawBody();
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_TRUE(eyesGlowed());
    EXPECT_EQ(vertex_buffer_[3].r, 0xffff);
    EXPECT_EQ(vertex_buffer_[3].g, 0);
    EXPECT_EQ(vertex_buffer_[3].a, kQuarterOpaque);
}

TEST_F(CWerewolfDrawTest, ItsEyesAreDarkForTheRest) {
    setUpWithEyes(false);
    drawBody();
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_FALSE(eyesGlowed());
}

// Two seconds turn it once, which its drawing takes back off.
TEST_F(CWerewolfDrawTest, ItsEyesPhaseStartsOver) {
    CTestHero hero(classes_);
    actor_mission_.setHeroes({&hero});
    setUpWithEyes(true);
    const float phase = character_.getEyeGlowPhase();
    character_.process(2.0F);
    drawBody();
    EXPECT_NEAR(character_.getEyeGlowPhase(), phase + 1.0F, 1e-6F);
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_NEAR(character_.getEyeGlowPhase(), phase, 1e-6F);
    EXPECT_TRUE(eyesGlowed());
}

// Once drawn, and stopped as it does something else.
TEST_F(CWerewolfDrawTest, SeenEatingItIsHeard) {
    constexpr std::uint32_t kSound = 7;
    CTestHero hero(classes_);
    actor_mission_.setHeroes({&hero});
    first_motion_in_state_zero_ = true;
    givenDrawableModel("eater.dfm", kWerewolfBones,
                       std::to_array<std::string_view>(
                           {"m0",  "m1",  "m2",  "m3",  "m4",  "m5",  "m6",  "m7",  "m8",  "m9",
                            "m10", "m11", "m12", "m13", "m14", "m15", "m16", "m17", "m18", "m19"}));
    character_.getModel().init("eater.dfm");
    setUpWithEyes(true);
    const auto eat = [this] {
        character_.getModel().jumpToMotion(werewolf::kEatingState, 0.0F);
        character_.process(0.01F);
    };
    EXPECT_CALL(actor_sounds_, playActorSound).Times(0);
    eat();
    ::testing::Mock::VerifyAndClearExpectations(&actor_sounds_);
    drawBody();
    EXPECT_CALL(actor_sounds_,
                playActorSound(&character_, ::testing::Eq("werewolf-eat.wav"), ::testing::_))
        .WillOnce(::testing::Return(kSound));
    eat();
    EXPECT_CALL(actor_sounds_, killSound(kSound));
    character_.getModel().jumpToMotion(werewolf::kHowlState, 0.0F);
    character_.process(0.01F);
}

TEST_F(CWerewolfDrawTest, AWerewolfTheOpaquePassLeftOutIsNotDrawn) {
    setUpWithEyes(true);
    vertex_buffer_[0].a = kUnlit;
    EXPECT_EQ(character_.renderTransparent(render_owners_), 0);
    EXPECT_FALSE(eyesGlowed());
}

// A version 1 werewolf of the model whose enemy fields leave it a pool of blood.
TEST_F(CWerewolfDrawTest, APoolOfBloodHasNoEyes) {
    CTestFieldsArchive archive(character_, CWerewolf::kType, 1,
                               "100\n1.1\n1 // poolMe\n1\n\"wolfbrn.dfm\"\n25\n{\n0,0\n}\n");
    archive.getClasses().setSavedVersion(CEnemy::kType, 4);
    character_.archive(archive.get());
    setUpWithEyes(true);
    drawBody();
    EXPECT_EQ(character_.renderTransparent(render_owners_), 0);
    EXPECT_FALSE(eyesGlowed());
}

} // namespace
} // namespace nocturne::core
