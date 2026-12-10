#include "core/actor/actor.h"
#include "core/actor/demonactortype.h"
#include "core/ghoul/ghoul.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CGhoul, DerivesFromCEnemy) {
    static_assert(std::is_base_of_v<CEnemy, CGhoul>);
}

TEST(CGhoul, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CGhoul>);
}

TEST(CGhoul, IsConcrete) {
    static_assert(!std::is_abstract_v<CGhoul>);
}

TEST(CGhoul, Constructors) {
    static_assert(std::is_constructible_v<CGhoul, CActor &>);
}

TEST(CGhoul, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CGhoul::setup), void (CGhoul::*)()>);
    static_assert(std::is_same_v<decltype(&CGhoul::process), void (CGhoul::*)(float)>);
    static_assert(std::is_same_v<decltype(&CGhoul::renderBackground),
                                 void (CGhoul::*)(int, const SActorRenderOwners &)>);
    static_assert(
        std::is_same_v<decltype(&CGhoul::getTargetPoints), int (CGhoul::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CGhoul::getActorType),
                                 const CDemonActorType &(CGhoul::*)() const>);
    static_assert(std::is_same_v<decltype(&CGhoul::archive), void (CGhoul::*)(CActorArchive &)>);
    static_assert(
        std::is_same_v<decltype(&CGhoul::processDamage), void (CGhoul::*)(SDamageInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CGhoul::canBeAttracted), int (CGhoul::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CGhoul::getTargetPoint),
                                 common::CVector3f *(CGhoul::*)(common::CVector3f *)>);
}

TEST(CGhoul, ItsRecordIsVersion7UnderCEnemyAndMissionsCanCreateOne) {
    EXPECT_EQ(CGhoul::kType.class_name, "CGhoul");
    EXPECT_EQ(CGhoul::kType.parent_type, &CEnemy::kType);
    EXPECT_EQ(CGhoul::kType.latest_version, 7);
    ASSERT_NE(CGhoul::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CGhoul::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CGhoul::kType);
}

// After CEnemy's draws, the burp, the spasm and the lives, the timers chopped to 16.16.
TEST(CGhoul, AGhoulsTimersAndLivesAreDrawnAfterTheEnemys) {
    CTestClasses classes;
    CTestClasses same;
    classes.get().setRandomSeed(5);
    same.get().setRandomSeed(5);
    const CGhoul ghoul(classes.get());
    for (int i = 0; i < 4; ++i) {
        static_cast<void>(same.get().getRandomInt(0, 1));
    }
    const float burp = same.get().getRandomFloatFromRange(20.0F, 35.0F);
    const float spasm = same.get().getRandomFloatFromRange(4.0F, 10.0F);
    EXPECT_EQ(ghoul.getBurpTimer(), static_cast<int>(static_cast<double>(burp) * 65536.0));
    EXPECT_EQ(ghoul.getSpasmTimer(), static_cast<int>(static_cast<double>(spasm) * 65536.0));
    EXPECT_EQ(ghoul.getLivesLeft(), same.get().getRandomInt(1, 3));
    EXPECT_GE(ghoul.getBurpTimer(), 20 * 0x10000);
    EXPECT_LE(ghoul.getLivesLeft(), 3);
}

TEST(CGhoul, AGhoulSpasmsTwiceAndTakesTenSecondsToRise) {
    CTestClasses classes;
    CGhoul ghoul(classes.get());
    EXPECT_EQ(ghoul.getModel().getModelName(), "guul.dfm");
    EXPECT_EQ(ghoul.getSpasmCount(), 2);
    EXPECT_EQ(ghoul.getAriseTimer(), 10 * 0x10000);
}

// A version 1 CCharacter's hit points, then a version 4 CEnemy's speed and blood pool.
class CGhoulArchiveTest : public ::testing::Test {
protected:
    void read(int saved_version, std::string_view fields) {
        CTestFieldsArchive archive(ghoul_, CGhoul::kType, saved_version,
                                   std::string("100\n1.1\n0\n") + std::string(fields));
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        ghoul_.archive(archive.get());
        EXPECT_EQ(ghoul_.getLocation().area_id, CTestFieldsArchive::kArea);
        EXPECT_TRUE(archive.isFinished());
    }

    CTestClasses classes_;
    CGhoul ghoul_{classes_.get()};
};

// The lives come twice; the second is the one kept.
TEST_F(CGhoulArchiveTest, AGhoulIsReadWithItsPartsLivesAndRise) {
    read(7, "\t\"GUUL.DFM\"    // modelName\n\t3    // livesLeft\n\t{ // motion state\n"
            "\t\t\"sleep\",0 // current motion name, curFrameNumber\n\t}\n\t{ // partStatus\n"
            "\t\t1\n\t\t0 \n\t\t2 \n\t}\n\t5    // spasmCount\n\t2    // livesLeft\n"
            "\t327680    // ariseTimer\n");
    EXPECT_EQ(ghoul_.getModel().getModelName(), "GUUL.DFM");
    EXPECT_EQ(ghoul_.getModel().getPartVisibility(0), EPartVisibility::kHidden);
    EXPECT_EQ(ghoul_.getSpasmCount(), 5);
    EXPECT_EQ(ghoul_.getLivesLeft(), 2);
    EXPECT_EQ(ghoul_.getAriseTimer(), 5 * 0x10000);
}

// Before version 4 the speed came again, and from 2 to 6 the guard distance.
TEST_F(CGhoulArchiveTest, AVersionThreeGhoulHasItsSpeedGuardDistanceAndLives) {
    read(3, "0.75 // speed\n\"g.dfm\"\n20 // guardDistance\n1 // livesLeft\n");
    EXPECT_EQ(ghoul_.getSpeed(), 0.75F);
    EXPECT_EQ(ghoul_.getGuardDistance(), 20.0F);
    EXPECT_EQ(ghoul_.getLivesLeft(), 1);
}

TEST_F(CGhoulArchiveTest, AVersionOneGhoulHasItsSpeedAndModel) {
    const int lives = ghoul_.getLivesLeft();
    read(1, "0.75\n\"g.dfm\"\n");
    EXPECT_EQ(ghoul_.getModel().getModelName(), "g.dfm");
    EXPECT_EQ(ghoul_.getLivesLeft(), lives);
}

// A ghoul at the origin over ground two below, as its first frame finds it.
class CGhoulProcessTest : public ::testing::Test {
protected:
    CGhoulProcessTest() {
        classes_.getSet().setGround(-2.0F, nullptr, {.y = 1.0F});
        classes_.getMission().setHeroes({&hero_});
    }

    CTestClasses classes_;
    CGhoul ghoul_{classes_.get()};
    CTestHero hero_{classes_.get()};
};

TEST_F(CGhoulProcessTest, AGhoulMovesForAHeroFiftyByAHundred) {
    EXPECT_EQ(ghoul_.getDetectionRange().min, 50.0F);
    EXPECT_EQ(ghoul_.getDetectionRange().max, 100.0F);
}

// Its ground is looked for three quarters of a unit about it.
TEST_F(CGhoulProcessTest, AGhoulWithNoHeroNearWaitsHavingFoundItsGround) {
    hero_.setLocation({.position = {.x = 100.0F}});
    ghoul_.process(0.1F);
    ASSERT_EQ(classes_.getSet().getGroundProbes().size(), 1U);
    EXPECT_EQ(classes_.getSet().getGroundProbes()[0].radius, 0.75F);
    EXPECT_EQ(ghoul_.getGroundHeight(), -2.0F);
    EXPECT_FALSE(ghoul_.isOnGround());
}

TEST_F(CGhoulProcessTest, AGhoulWithAHeroFiftyAboveWaits) {
    hero_.setLocation({.position = {.y = 50.5F}});
    ghoul_.process(0.1F);
    EXPECT_EQ(ghoul_.getGroundHeight(), -2.0F);
}

TEST_F(CGhoulProcessTest, AGhoulWithAHeroNearMovesOn) {
    hero_.setLocation({.position = {.x = 99.0F, .y = 50.0F}});
    expectEachQuitsNotPorted("CGhoul", {{"process", [&] { ghoul_.process(0.1F); }}});
}

TEST(CGhoul, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CGhoul ghoul(classes.get());
    const NotPortedCalls calls = {
        {"getTargetPoints", [&] { static_cast<void>(ghoul.getTargetPoints(nullptr)); }},
        {"processDamage", [&] { ghoul.processDamage(nullptr); }},
        {"canBeAttracted", [&] { static_cast<void>(ghoul.canBeAttracted(nullptr)); }},
        {"getTargetPoint", [&] { static_cast<void>(ghoul.getTargetPoint(nullptr)); }},
    };
    expectEachQuitsNotPorted("CGhoul", calls);
}

// A ghoul from a version 7 file that left its body, in view, whose box is tested only once it is
// drawn.
class CGhoulBackgroundTest : public CActorRenderFixture {
protected:
    void readGhoul(int spasm_count, int lives_left) {
        CTestFieldsArchive archive(
            ghoul_, CGhoul::kType, 7,
            std::format(
                "100\n1.1\n1\n\t\"GUUL.DFM\"    // modelName\n\t3    // livesLeft\n"
                "\t{{ // motion state\n\t\t\"sleep\",0\n\t}}\n\t{{ // partStatus\n\t\t0\n\t}}\n"
                "\t{}    // spasmCount\n\t{}    // livesLeft\n\t0    // ariseTimer\n",
                spasm_count, lives_left));
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        ghoul_.archive(archive.get());
        placeInView(ghoul_);
        markBoxUntested();
    }

    CTestClasses classes_;
    CGhoul ghoul_{classes_.get()};
};

TEST_F(CGhoulBackgroundTest, AGhoulDownForGoodIsDrawnIntoTheBackdrop) {
    readGhoul(0, 0);
    ghoul_.renderBackground(1, render_owners_);
    EXPECT_TRUE(boxTested());
}

TEST_F(CGhoulBackgroundTest, AGhoulWithASpasmOrALifeLeftIsLeftOut) {
    readGhoul(1, 0);
    ghoul_.renderBackground(1, render_owners_);
    EXPECT_FALSE(boxTested());
    readGhoul(0, 1);
    ghoul_.renderBackground(1, render_owners_);
    EXPECT_FALSE(boxTested());
}

} // namespace
} // namespace nocturne::core
