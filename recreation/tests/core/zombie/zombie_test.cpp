#include "common/math/vector3f.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/tentacle/tentacle.h"
#include "core/zombie/zombie.h"
#include "core/zombie/zombiestates.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/drawncharacterfixture.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/core/zombiefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CZombie, DerivesFromCEnemy) {
    static_assert(std::is_base_of_v<CEnemy, CZombie>);
}

TEST(CZombie, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CZombie>);
}

TEST(CZombie, IsConcrete) {
    static_assert(!std::is_abstract_v<CZombie>);
}

TEST(CZombie, Constructors) {
    static_assert(std::is_constructible_v<CZombie, CActor &>);
}

TEST(CZombie, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CZombie::setup), void (CZombie::*)()>);
    static_assert(std::is_same_v<decltype(&CZombie::process), void (CZombie::*)(float)>);
    static_assert(std::is_same_v<decltype(&CZombie::renderOpaque),
                                 int (CZombie::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CZombie::renderTransparent),
                                 int (CZombie::*)(const SActorRenderOwners &)>);
    static_assert(
        std::is_same_v<decltype(&CZombie::getTargetPoints), int (CZombie::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CZombie::shouldIgnoreForTargeting), int (CZombie::*)()>);
    static_assert(std::is_same_v<decltype(&CZombie::getActorType),
                                 const CDemonActorType &(CZombie::*)() const>);
    static_assert(std::is_same_v<decltype(&CZombie::archive), void (CZombie::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CZombie::isGrabbable), int (CZombie::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CZombie::canBeGrabbed), int (CZombie::*)(CDemonActor *, int)>);
    static_assert(
        std::is_same_v<decltype(&CZombie::getGrabbed), int (CZombie::*)(CDemonActor *, int)>);
    static_assert(
        std::is_same_v<decltype(&CZombie::processDamage), void (CZombie::*)(SDamageInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CZombie::canBeAttracted), int (CZombie::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CZombie::getCarryObjToBodyXForm),
                                 common::CMatrix3x4f *(CZombie::*)(int, common::CMatrix3x4f *)>);
}

TEST(CZombie, ItsRecordIsVersion11UnderCEnemyAndMissionsCanCreateOne) {
    EXPECT_EQ(CZombie::kType.class_name, "CZombie");
    EXPECT_EQ(CZombie::kType.parent_type, &CEnemy::kType);
    EXPECT_EQ(CZombie::kType.latest_version, 11);
    ASSERT_NE(CZombie::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CZombie::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CZombie::kType);
}

// After CEnemy's draws, the reach, then the seed.
TEST(CZombie, AZombiesReachAndSeedAreDrawnAfterTheEnemys) {
    CTestClasses classes;
    CTestClasses same;
    classes.get().setRandomSeed(3);
    same.get().setRandomSeed(3);
    const CZombie zombie(classes.get());
    for (int i = 0; i < 4; ++i) {
        static_cast<void>(same.get().getRandomInt(0, 1));
    }
    EXPECT_EQ(zombie.getPickupRangeFactor(), same.get().getRandomFloatFromRange(0.3F, 1.0F));
    EXPECT_EQ(zombie.getPickupSeed(), same.get().getRandomInt(0, 0xff));
}

TEST(CZombie, AZombieLooksForItsGroundHalfAUnitAboutAndMovesForAHeroFiftyByAHundred) {
    CTestClasses classes;
    const CZombie zombie(classes.get());
    EXPECT_EQ(zombie.getGroundProbeRadius(), 0.5F);
    EXPECT_EQ(zombie.getDetectionRange().min, 50.0F);
    EXPECT_EQ(zombie.getDetectionRange().max, 100.0F);
}

TEST(CZombie, AZombieRisesAlwaysAndChasesAtItsOwnPace) {
    CTestClasses classes;
    CZombie zombie(classes.get());
    EXPECT_EQ(zombie.getModel().getModelName(), "zombie1.dfm");
    EXPECT_EQ(zombie.getRiseFromGraveCondition(), "true");
    EXPECT_EQ(zombie.getGraveActor(), nullptr);
    EXPECT_FALSE(zombie.isMinerZombie());
    EXPECT_FALSE(zombie.alwaysChasesFast());
}

// A version 1 CCharacter's hit points, then a version 4 CEnemy's speed and blood pool.
class CZombieArchiveTest : public ::testing::Test {
protected:
    static constexpr std::string_view kEnemyFields = "100\n1.1\n0\n";

    CZombieArchiveTest() {
        grave_.setActorName("Grave1");
        carried_.setActorName("Brick");
    }

    void read(int saved_version, std::string_view fields) {
        CTestFieldsArchive archive(zombie_, CZombie::kType, saved_version,
                                   std::string(kEnemyFields) + std::string(fields));
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        archive.addActor(grave_);
        archive.addActor(carried_);
        zombie_.archive(archive.get());
        EXPECT_EQ(zombie_.getLocation().area_id, CTestFieldsArchive::kArea);
        EXPECT_TRUE(archive.isFinished());
    }

    CTestClasses classes_;
    CZombie zombie_{classes_.get()};
    CTestActor grave_{kTestBaseType};
    CTestActor carried_{kTestBaseType};
};

// Zombie0 of HQ-ACT1.MSN, but in a grave, a miner and always chasing fast.
TEST_F(CZombieArchiveTest, AZombieIsReadWithItsModelPartsAndGrave) {
    read(11, "\t0.970925    // speed\n\t\"NEWZOMB3.DFM\"    // modelName\n\t{ // motion state\n"
             "\t\t\"dead1\",0 // current motion name, curFrameNumber\n\t}\n\t{ // partStatus\n"
             "\t\t2\n\t\t1 0 \n\t\t0 3 \n\t}\n\t\"@flag\"    // riseFromGraveCondition\n"
             "\t\"Grave1\"\t\t// graveActor\n\t1    // isMinerZombie\n\t1    // alwaysChaseFast\n");
    EXPECT_EQ(zombie_.getSpeed(), 0.970925F);
    EXPECT_EQ(zombie_.getModel().getModelName(), "NEWZOMB3.DFM");
    EXPECT_EQ(zombie_.getModel().getPartVisibility(1), EPartVisibility::kHidden);
    EXPECT_EQ(zombie_.getModel().getPartTextureSet(1), 3);
    EXPECT_EQ(zombie_.getRiseFromGraveCondition(), "@flag");
    EXPECT_EQ(zombie_.getGraveActor(), &grave_);
    EXPECT_TRUE(zombie_.isMinerZombie());
    EXPECT_TRUE(zombie_.alwaysChasesFast());
}

TEST_F(CZombieArchiveTest, AVersionOneZombieHasOnlyItsSpeedAndModel) {
    read(1, "0.5\n\"z.dfm\"\n");
    EXPECT_EQ(zombie_.getSpeed(), 0.5F);
    EXPECT_EQ(zombie_.getModel().getModelName(), "z.dfm");
    EXPECT_EQ(zombie_.getRiseFromGraveCondition(), "true");
}

// Versions 3 to 6 held what the right hand carries, 6 to 8 the cloth, and up to 10 the guard
// distance again.
TEST_F(CZombieArchiveTest, AVersionSixZombieCarriesInItsRightHandAndWearsCloth) {
    read(6, "1\n\"z.dfm\"\n30 // guardDistance\n{\n\"walk\",0\n}\n{\n0\n\n\n}\n"
            "\"Brick\" // carriedActor\n\"true\"\n\"(none)\"\n{\n1\n\"rags.cls\"\n}\n");
    EXPECT_EQ(zombie_.getGuardDistance(), 30.0F);
    EXPECT_EQ(zombie_.getCarriedActor(1), &carried_);
    EXPECT_EQ(zombie_.getClothList().getFilenames().size(), 1U);
    EXPECT_FALSE(zombie_.isMinerZombie());
}

TEST(CZombie, OnlyATentacleHuntsAZombie) {
    CTestClasses classes;
    CZombie zombie(classes.get());
    CTestActor tentacle(CTentacle::kType);
    CTestActor other(kTestBaseType);
    EXPECT_EQ(zombie.isGrabbable(&tentacle), 1);
    EXPECT_EQ(zombie.isGrabbable(&other), 0);
}

TEST(CZombie, AZombieWithNoHeroNearWaitsHavingFoundItsGround) {
    CTestClasses classes;
    CZombie zombie(classes.get());
    CTestHero hero(classes.get());
    classes.getSet().setGround(-2.0F, nullptr, {.y = 1.0F});
    classes.getMission().setHeroes({&hero});
    hero.setLocation({.position = {.x = 1000.0F}});
    zombie.process(0.1F);
    EXPECT_EQ(classes.getSet().getGroundProbes().size(), 1U);
    EXPECT_EQ(zombie.getGroundHeight(), -2.0F);
}

class CZombieGrabTest : public CZombieFixture {
protected:
    CZombieGrabTest() {
        givenZombie();
    }
};

// Not as other characters are grabbed. It lets go of its own victim.
TEST_F(CZombieGrabTest, ItIsGrabbedOnlyToBeDragged) {
    givenVictim({.z = 1.0F});
    EXPECT_EQ(zombie_.canBeGrabbed(&thing_, CCharacter::kOrdinaryGrab), 0);
    EXPECT_EQ(zombie_.canBeGrabbed(&thing_, CZombie::kDraggingGrab), 1);
    hero_.grabber = &zombie_;
    EXPECT_EQ(zombie_.getGrabbed(&thing_, CCharacter::kOrdinaryGrab), 0);
    EXPECT_EQ(zombie_.getGrabber(), nullptr);
    EXPECT_EQ(hero_.grabber, &zombie_);
    EXPECT_EQ(zombie_.getGrabbed(&thing_, CZombie::kDraggingGrab), 1);
    EXPECT_EQ(zombie_.getGrabber(), &thing_);
    EXPECT_EQ(hero_.grabber, nullptr);
    hero_.grabber = &thing_;
    zombie_.getGrabbed(&thing_, CZombie::kDraggingGrab);
    EXPECT_EQ(hero_.grabber, &thing_) << "held by something else";
    givenNoVictim();
    EXPECT_EQ(zombie_.getGrabbed(&thing_, CZombie::kDraggingGrab), 1);
}

TEST_F(CZombieGrabTest, GrabbingItDrawsToBetweenItsHands) {
    common::CVector3f point;
    EXPECT_EQ(zombie_.canBeAttracted(&point), 0);
    play(zombie_, zombie::kGrabState);
    zombie_.setLocation({.position = {.x = 5.0F}});
    EXPECT_EQ(zombie_.canBeAttracted(&point), 1);
    EXPECT_THAT(point, isAt({.x = 5.0F, .y = 2.0F, .z = 1.5F}));
}

TEST_F(CZombieGrabTest, ItIsAimedAtByWhatItHasLeft) {
    std::array<common::CVector3f, 5> points{};
    EXPECT_EQ(zombie_.getTargetPoints(points.data()), 5);
    EXPECT_THAT(points[0], isAt({.y = 1.0F}));
    lose(kTorso);
    lose(kHeadPart);
    EXPECT_EQ(zombie_.getTargetPoints(points.data()), 3);
}

class CZombieDrawTest : public CActorRenderFixture {
protected:
    static constexpr int kInGrave = 14;

    CZombieDrawTest() {
        placeInView(zombie_);
        markBoxUntested();
        hideEverything();
    }

    // Its one motion, in the state given.
    void standIn(int state) {
        const std::string text =
            std::format("// version\n2\n// states\n1\nSTAND\n// motions\n1\n"
                        "// motion\n\"stand\",30,{},0,1\n// exit\n1,0,0\n// cmd\n1,0,0\n"
                        "// back\n0,0\n// transitions\n0\n// signals\n0\n// markers\n0\n",
                        state);
        common::CTextScanner scanner(text);
        motions_.load(scanner);
        zombie_.getModel().setMotionList(motions_);
    }

    CTestClasses classes_;
    CMotionList motions_;
    CZombie zombie_{classes_.get()};
};

TEST_F(CZombieDrawTest, AZombieInItsGraveIsNotDrawn) {
    standIn(kInGrave);
    EXPECT_EQ(zombie_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(boxTested());
}

TEST_F(CZombieDrawTest, OnlyAZombieInItsGraveIsNotThereToAimAt) {
    standIn(kInGrave);
    EXPECT_EQ(zombie_.shouldIgnoreForTargeting(), 1);
    standIn(0);
    EXPECT_EQ(zombie_.shouldIgnoreForTargeting(), 0);
}

// Out of its grave it is drawn as a character is: hidden, its box is tested and it is left out.
TEST_F(CZombieDrawTest, AZombieOutOfItsGraveIsDrawnAsACharacter) {
    standIn(0);
    EXPECT_EQ(zombie_.renderOpaque(render_owners_), 0);
    EXPECT_TRUE(boxTested());
}

// A zombie on the test model, its lamp's glow on disk. Its body is drawn as a character's, the
// test model having no motions for its own pass to ask about; the lamp's cone marks the first
// corner it draws.
class CZombieLampTest : public CDrawnCharacterFixture<CZombie> {
protected:
    static constexpr int kUnlit = -1;

    CZombieLampTest() {
        givenTexture("LITEFUZZ.RAW");
    }

    // Read as a version 11 miner of the test model.
    void readMiner() {
        CTestFieldsArchive archive(character_, CZombie::kType, 11,
                                   "100\n1.1\n0\n0.5\n\"test.dfm\"\n{\n0,0\n}\n{\n0\n}\n"
                                   "\"true\"\n\"(none)\"\n1 // isMinerZombie\n0\n");
        archive.getClasses().setSavedVersion(CEnemy::kType, 4);
        character_.archive(archive.get());
        character_.getModel().preCache();
    }

    void drawBody() {
        ASSERT_EQ(character_.CCharacter::renderOpaque(render_owners_), 1);
        vertex_buffer_[0].a = kUnlit;
    }

    [[nodiscard]] bool lampShone() const {
        return vertex_buffer_[0].a != kUnlit;
    }
};

TEST_F(CZombieLampTest, AMinerTheOpaquePassDrewShinesHisLamp) {
    readMiner();
    drawBody();
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_TRUE(lampShone());
}

TEST_F(CZombieLampTest, AZombieThatIsNoMinerHasNoLamp) {
    drawBody();
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_FALSE(lampShone());
}

TEST_F(CZombieLampTest, AMinerTheOpaquePassLeftOutIsNotDrawn) {
    readMiner();
    vertex_buffer_[0].a = kUnlit;
    EXPECT_EQ(character_.renderTransparent(render_owners_), 0);
    EXPECT_FALSE(lampShone());
}

} // namespace
} // namespace nocturne::core
