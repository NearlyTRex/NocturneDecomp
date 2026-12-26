#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/actor/groundtype.h"
#include "core/box/boundingbox3d.h"
#include "core/box/box.h"
#include "core/boxactor/boxactor.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/dcamera/demoncamera.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/hero/hero.h"
#include "core/set/demonset.h"
#include "sound/sndmain/sampleinfo.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/moonfiles.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/engine/podfixture.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <format>
#include <memory>
#include <numbers>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;

TEST(CBoxActor, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CBoxActor>);
}

TEST(CBoxActor, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CBoxActor>);
}

TEST(CBoxActor, IsConcrete) {
    static_assert(!std::is_abstract_v<CBoxActor>);
}

TEST(CBoxActor, Constructors) {
    static_assert(std::is_constructible_v<CBoxActor, CActor &>);
}

TEST(CBoxActor, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CBoxActor::setup), void (CBoxActor::*)()>);
    static_assert(std::is_same_v<decltype(&CBoxActor::process), void (CBoxActor::*)(float)>);
    static_assert(std::is_same_v<decltype(&CBoxActor::renderOpaque),
                                 int (CBoxActor::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBoxActor::renderTransparent),
                                 int (CBoxActor::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBoxActor::getBoundingBox),
                                 CBoundingBox3D *(CBoxActor::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CBoxActor::getCollisionType),
                                 ECollisionType (CBoxActor::*)(SCollisionInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CBoxActor::getGroundType), EGroundType (CBoxActor::*)()>);
    static_assert(
        std::is_same_v<decltype(&CBoxActor::getBlockVirtualDirectorFlag), int (CBoxActor::*)()>);
    static_assert(std::is_same_v<decltype(&CBoxActor::setPositionAndOrientation),
                                 void (CBoxActor::*)(common::CVector3f *, common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CBoxActor::onPickup), void (CBoxActor::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CBoxActor::getAllowedMeleeAttackTypes), int (CBoxActor::*)()>);
    static_assert(
        std::is_same_v<decltype(&CBoxActor::canPickup), int (CBoxActor::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CBoxActor::pickup), void (CBoxActor::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CBoxActor::onDropped), void (CBoxActor::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CBoxActor::getCarrier), CDemonActor *(CBoxActor::*)()>);
    static_assert(std::is_same_v<decltype(&CBoxActor::getActorType),
                                 const CDemonActorType &(CBoxActor::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CBoxActor::archive), void (CBoxActor::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CBoxActor::resolveRayPush),
                                 void (CBoxActor::*)(common::CVector3f *, common::CVector3f *)>);
}

TEST(CBoxActor, ItsRecordIsVersion15UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CBoxActor::kType.class_name, "CBoxActor");
    EXPECT_EQ(CBoxActor::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CBoxActor::kType.latest_version, 15);
    ASSERT_NE(CBoxActor::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CBoxActor::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CBoxActor::kType);
}

TEST(CBoxActor, ABoxActorIsAWeightlessQuestionMarkNobodyCanPickUp) {
    CTestClasses classes;
    CBoxActor box{classes.get()};
    EXPECT_EQ(box.getModel().getModelName(), "question.kfm");
    EXPECT_EQ(box.getWeightInPounds(), 0.0F);
    EXPECT_EQ(box.getFps(), 20.0F);
    EXPECT_EQ(box.getRpm().y, 0.0F);
    EXPECT_EQ(box.getLoopWavName(), "");
    EXPECT_EQ(box.getPickupType(), EBoxPickupType::kCant);
    EXPECT_EQ(box.getCarrier(), nullptr);
    EXPECT_FALSE(box.canBePushed());
    EXPECT_EQ(box.getPushedBy(), nullptr);
    EXPECT_EQ(box.getGroundType(), EGroundType::kDefault);
    EXPECT_EQ(box.getPhysicsBox().getValidity(), -1);
    EXPECT_TRUE(box.isPlottedInShadow());
    EXPECT_TRUE(box.isCollisionEnabled());
    EXPECT_FALSE(box.isTransparent());
    EXPECT_FALSE(box.isDrawnWithoutNormals());
    EXPECT_EQ(box.getConstrainExtentsActor(), nullptr);
    EXPECT_EQ(box.getUseEvent(), "");
    EXPECT_EQ(box.getAllowedMeleeAttackTypes(), 0);
    EXPECT_EQ(box.getPushSound(), "");
    EXPECT_EQ(box.getBlockVirtualDirectorFlag(), 0);
}

TEST(CBoxActor, PickingItUpMakesTheCarrierItsOwn) {
    CTestClasses classes;
    CBoxActor box{classes.get()};
    CTestActor carrier(kTestBaseType);
    box.pickup(&carrier);
    EXPECT_EQ(box.getCarrier(), &carrier);
}

class CBoxActorArchiveTest : public ::testing::Test {
protected:
    CBoxActorArchiveTest() {
        hero_.setActorName("Stranger");
        dummy_.setActorName("CRE");
    }

    void read(int saved_version, std::string_view fields) {
        CTestFieldsArchive archive(box_, CBoxActor::kType, saved_version, fields);
        archive.addActor(hero_);
        archive.addActor(dummy_);
        box_.archive(archive.get());
        EXPECT_EQ(box_.getLocation().area_id, CTestFieldsArchive::kArea);
        EXPECT_TRUE(archive.isFinished());
    }

    CTestClasses classes_;
    CBoxActor box_{classes_.get()};
    CTestActor hero_{CHero::kType};
    CTestActor dummy_{kTestBaseType};
};

// CREDummy of HQ-ACT1.MSN, but heavy, carried, pushed, transparent and kept within another.
TEST_F(CBoxActorArchiveTest, ABoxActorIsReadWithItsBox) {
    read(15, "\t\"CRE.KFM\"    // modelName\n\t50    // weightInPounds\n\t10    // fps\n"
             "\t1,2,3    // rpm\n\t\"hum.wav\"    // loopWavName\n"
             "\t\"thud.wav\"    // collisionWavName\n\t4    // pickupType\n"
             "\t\"Stranger\"\t\t// carriedByActor\n\t1    // canBePushed\n"
             "\t\"Stranger\"\t\t// pushedByActor\n\t5    // groundType\n\t{ // simBox\n"
             "\t\tboxVersion\n\t\t1\n\t\tboxStateInfo\n\t\t1,2,3\n\t\t0,0,0\n\t\t4,5,6\n"
             "\t\t7\n\t\t0,0,0\n\t\t0,0,0\n\t\t1\n\t}\n\t0    // plotInShadowFlag\n"
             "\t0    // collisionFlag\n\t1    // isTransparent\n\t1    // dontUseNormals\n"
             "\t\"CRE\"\t\t// constrainExtentsActor\n\t\"Used\"    // useEvent\n"
             "\t6    // allowedMeleeAttackTypes\n\t\"scrape.wav\"    // pushSound\n"
             "\t1    // blockVirtualDirectorFlag\n");
    EXPECT_EQ(box_.getModel().getModelName(), "CRE.KFM");
    EXPECT_EQ(box_.getWeightInPounds(), 50.0F);
    EXPECT_EQ(box_.getFps(), 10.0F);
    EXPECT_EQ(box_.getRpm().z, 3.0F);
    EXPECT_EQ(box_.getLoopWavName(), "hum.wav");
    EXPECT_EQ(box_.getCollisionWavName(), "thud.wav");
    EXPECT_EQ(box_.getPickupType(), EBoxPickupType::kHeavy);
    EXPECT_EQ(box_.getCarrier(), &hero_);
    EXPECT_TRUE(box_.canBePushed());
    EXPECT_EQ(box_.getPushedBy(), &hero_);
    EXPECT_EQ(box_.getGroundType(), EGroundType::kMetal);
    EXPECT_EQ(box_.getPhysicsBox().getExtents().y, 5.0F);
    EXPECT_EQ(box_.getPhysicsBox().getValidity(), 1);
    EXPECT_FALSE(box_.isPlottedInShadow());
    EXPECT_FALSE(box_.isCollisionEnabled());
    EXPECT_TRUE(box_.isTransparent());
    EXPECT_TRUE(box_.isDrawnWithoutNormals());
    EXPECT_EQ(box_.getConstrainExtentsActor(), &dummy_);
    EXPECT_EQ(box_.getUseEvent(), "Used");
    EXPECT_EQ(box_.getAllowedMeleeAttackTypes(), 6);
    EXPECT_EQ(box_.getPushSound(), "scrape.wav");
    EXPECT_EQ(box_.getBlockVirtualDirectorFlag(), 1);
    EXPECT_TRUE(box_.getPanelOrientation().equals({}));
}

// BW1's and BW2's version 16 ends with the box's turn in the item panels, x, z and y.
TEST_F(CBoxActorArchiveTest, ABlairWitchBoxHasItsTurnInThePanels) {
    read(16, "\t\"CRE.KFM\"\n\t50\n\t10\n\t1,2,3\n\t\"\"\n\t\"\"\n\t4\n\t\"(none)\"\n\t0\n"
             "\t\"(none)\"\n\t5\n\t{\n\t\tboxVersion\n\t\t1\n\t\tboxStateInfo\n\t\t1,2,3\n"
             "\t\t0,0,0\n\t\t4,5,6\n\t\t7\n\t\t0,0,0\n\t\t0,0,0\n\t\t1\n\t}\n\t0\n\t0\n\t1\n"
             "\t1\n\t\"(none)\"\n\t\"\"\n\t6\n\t\"\"\n\t1\n\t0.5,1.5,2.5    // camOrient\n");
    EXPECT_TRUE(box_.getPanelOrientation().equals({.x = 0.5F, .y = 2.5F, .z = 1.5F}));
}

// The fields every version has, up to the colliding sound, then whether it can be carried.
constexpr std::string_view kFirstBox = "\"b.kfm\"\n0\n20\n0,0,0\n\"\"\n\"\"\n";

TEST_F(CBoxActorArchiveTest, AVersionOneBoxThatCanBeCarriedIsCarriedAndSetUpFromItsModel) {
    read(1, std::string(kFirstBox) + "1 // canBeCarried\n\"(none)\"\n");
    EXPECT_EQ(box_.getPickupType(), EBoxPickupType::kCarry);
    EXPECT_FALSE(box_.canBePushed());
    EXPECT_EQ(box_.getPhysicsBox().getValidity(), -1);
    EXPECT_TRUE(box_.isPlottedInShadow());
    EXPECT_TRUE(box_.isCollisionEnabled());
}

TEST_F(CBoxActorArchiveTest, AnOldBoxThatCantBeCarriedCant) {
    read(3, std::string(kFirstBox) + "0\n\"(none)\"\n0\n\"(none)\"\n2\n");
    EXPECT_EQ(box_.getPickupType(), EBoxPickupType::kCant);
    EXPECT_EQ(box_.getGroundType(), EGroundType::kConcrete);
}

// Version 9 alone named the box for the editor.
TEST_F(CBoxActorArchiveTest, AVersionNineBoxsNameIsPassedOver) {
    read(9, std::string(kFirstBox) +
                "2\n\"(none)\"\n0\n\"(none)\"\n0\n{\nv\n1\ns\n0,0,0\n0,0,0\n0,0,0\n0\n0,0,0\n"
                "0,0,0\n0\n}\n1\n1\n0\n0\n\"Crate\" // descriptiveName\n");
    EXPECT_EQ(box_.getPickupType(), EBoxPickupType::kInventory);
    EXPECT_EQ(box_.getPhysicsBox().getValidity(), 0);
    EXPECT_EQ(box_.getConstrainExtentsActor(), nullptr);
}

TEST_F(CBoxActorArchiveTest, ABoxIsPushedSoundingOfIt) {
    read(15, "\"CRE.KFM\"\n0\n0\n0,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n1\n\"(none)\"\n0\n{\nv\n1\ns\n"
             "0,0,0\n0,0,0\n0,0,0\n0\n0,0,0\n0,0,0\n0\n}\n1\n1\n0\n0\n\"(none)\"\n\"\"\n0\n"
             "\"scrape.wav\"\n1\n");
    EXPECT_EQ(box_.getPushedBy(), nullptr);
    EXPECT_CALL(classes_.getSounds(),
                playTrackedActorSound(&box_, std::string_view("scrape.wav"), _));
    box_.startPush(hero_);
    EXPECT_EQ(box_.getPushedBy(), &hero_);
}

// Only a hero picks up what can't be carried; anyone picks up what can.
TEST_F(CBoxActorArchiveTest, AHeroPicksUpWhatOthersCantUnlessItIsCarried) {
    read(7, std::string(kFirstBox) +
                "1\n\"(none)\"\n0\n\"(none)\"\n0\n{\nv\n1\ns\n0,0,0\n0,0,0\n0,0,0\n0\n0,0,0\n"
                "0,0,0\n0\n}\n1\n1\n");
    EXPECT_EQ(box_.canPickup(&hero_), 1);
    EXPECT_EQ(box_.canPickup(&dummy_), 0);
    EXPECT_EQ(box_.canPickup(nullptr), 0);
    read(7, std::string(kFirstBox) +
                "3\n\"(none)\"\n0\n\"(none)\"\n0\n{\nv\n1\ns\n0,0,0\n0,0,0\n0,0,0\n0\n0,0,0\n"
                "0,0,0\n0\n}\n1\n1\n");
    EXPECT_EQ(box_.canPickup(&dummy_), 3);
}

// A crate of one frame, one unit wide and high and flat, at a mission's place.
class CBoxActorSetupTest : public engine::CPodFixture {
protected:
    CBoxActorSetupTest() {
        givenFile("models\\crate.kfm", "/\n5\n;\n3,1,1,0,1\n;\n1\n;\n0,0,0\n256,0,0\n0,256,0\n"
                                       ";\n0,3, 0,0,0, 1,0,0, 2,0,0\n;\nSKIN.RAW\n");
        classes_.getKeyFramedModel().load("crate.kfm");
    }

    // A version 1 box of the weight, whose box is still to be set up, at (1,2,3) unturned.
    void read(std::string_view weight) {
        CTestFieldsArchive archive(
            box_, CBoxActor::kType, 1,
            std::format("\"crate.kfm\"\n{}\n20\n0,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n", weight));
        box_.archive(archive.get());
        box_.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
        box_.setOrientation({});
    }

    CTestClasses classes_{dosio_};
    CBoxActor box_{classes_.get()};
};

TEST_F(CBoxActorSetupTest, AHeavyBoxIsPutInThePhysicsWhereItsFrameSits) {
    read("50");
    box_.setup();
    const CBox &box = box_.getPhysicsBox();
    EXPECT_EQ(box.getValidity(), 1);
    EXPECT_EQ(box.getPosition().x, 1.5F);
    EXPECT_EQ(box.getPosition().y, 2.5F);
    EXPECT_EQ(box.getPosition().z, 3.0F);
    EXPECT_EQ(box.getExtents().x, 1.0F);
    EXPECT_EQ(box.getExtents().y, 1.0F);
    EXPECT_EQ(box.getExtents().z, 0.0F);
    CBoundingBox3D bounds;
    EXPECT_EQ(box_.getBoundingBox(&bounds), &bounds);
    EXPECT_EQ(bounds.max.x, 1.0F);
}

TEST_F(CBoxActorSetupTest, ABoxWithNoWeightIsLeftOutOfThePhysics) {
    for (const std::string_view weight : {"0", "nan"}) {
        read(weight);
        box_.setup();
        EXPECT_EQ(box_.getPhysicsBox().getValidity(), 0);
    }
}

TEST_F(CBoxActorSetupTest, ABoxAlreadyInThePhysicsStaysWhereItWas) {
    CTestFieldsArchive archive(box_, CBoxActor::kType, 4,
                               "\"crate.kfm\"\n50\n20\n0,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n0\n"
                               "\"(none)\"\n0\n{\nv\n1\ns\n7,8,9\n0,0,0\n1,1,1\n1\n0,0,0\n"
                               "0,0,0\n1\n}\n");
    box_.archive(archive.get());
    box_.setup();
    EXPECT_EQ(box_.getPhysicsBox().getPosition().x, 7.0F);
}

// The test classes' one model has no frames until it is loaded.
TEST(CBoxActor, AModelWithNoFramesHasNoBounds) {
    CTestClasses classes;
    CBoxActor box{classes.get()};
    CTestFieldsArchive archive(box, CBoxActor::kType, 1,
                               "\"none.kfm\"\n50\n20\n0,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n");
    box.archive(archive.get());
    box.setup();
    CBoundingBox3D bounds{.min = {.x = 1.0F}, .max = {.x = 2.0F}};
    static_cast<void>(box.getBoundingBox(&bounds));
    EXPECT_EQ(bounds.min.x, 0.0F);
    EXPECT_EQ(bounds.max.x, 0.0F);
    EXPECT_EQ(box.getPhysicsBox().getValidity(), 1);
}

TEST(CBoxActor, ABoxWhoseModelHasNoTrianglesIsMetAsItsBox) {
    CTestClasses classes;
    CBoxActor box{classes.get()};
    CTestFieldsArchive archive(box, CBoxActor::kType, 1,
                               "\"none.kfm\"\n50\n20\n0,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n");
    box.archive(archive.get());
    box.setup();
    SCollisionInfo collision_info;
    EXPECT_EQ(box.getCollisionType(&collision_info), ECollisionType::kMesh);
    EXPECT_EQ(collision_info.keyframed_model, nullptr);
}

TEST(CBoxActor, NothingMeetsACarriedBox) {
    CTestClasses classes;
    CBoxActor box{classes.get()};
    CTestActor carrier(kTestBaseType);
    box.pickup(&carrier);
    SCollisionInfo collision_info;
    EXPECT_EQ(box.getCollisionType(&collision_info), ECollisionType::kNone);
}

TEST_F(CBoxActorArchiveTest, NothingMeetsABoxWhoseCollisionIsOff) {
    read(15, "\"CRE.KFM\"\n50\n10\n1,2,3\n\"\"\n\"\"\n4\n\"(none)\"\n0\n\"(none)\"\n5\n"
             "{\nboxVersion\n1\nboxStateInfo\n1,2,3\n0,0,0\n4,5,6\n7\n0,0,0\n0,0,0\n1\n}\n"
             "0\n0 // collisionFlag\n0\n0\n\"(none)\"\n\"\"\n0\n\"\"\n0\n");
    ASSERT_FALSE(box_.isCollisionEnabled());
    ASSERT_EQ(box_.getCarrier(), nullptr);
    SCollisionInfo collision_info;
    EXPECT_EQ(box_.getCollisionType(&collision_info), ECollisionType::kNone);
}

TEST(CBoxActor, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CBoxActor box{classes.get()};
    const NotPortedCalls calls = {
        {"setPositionAndOrientation", [&] { box.setPositionAndOrientation(nullptr, nullptr); }},
        {"onPickup", [&] { box.onPickup(nullptr); }},
        {"onDropped", [&] { box.onDropped(nullptr); }},
    };
    expectEachQuitsNotPorted("CBoxActor", calls);
}

// A box of a four-frame model, read with its rate and turn and then set up.
class CBoxActorProcessTest : public engine::CPodFixture {
protected:
    // nocedit's float, 0x3dd67750.
    static constexpr float kRadiansPerSecondPerRpm = static_cast<float>(std::numbers::pi / 30.0);

    CBoxActorProcessTest() {
        givenMoonModel([this](const std::string &name,
                              const std::string &contents) { givenFile(name, contents); },
                       "spin.kfm", 4);
        givenFile("art\\a.raw", std::string(std::size_t{32} * 32, '\x01'));
        classes_.getKeyFramedModel().load("spin.kfm");
    }

    void read(std::string_view fps, std::string_view rpm = "0,0,0", std::string_view weight = "0",
              std::string_view loop = "") {
        CTestFieldsArchive archive(
            box_, CBoxActor::kType, 1,
            std::format("\"spin.kfm\"\n{}\n{}\n{}\n\"{}\"\n\"\"\n0\n\"(none)\"\n", weight, fps, rpm,
                        loop));
        box_.archive(archive.get());
        box_.setup();
    }

    CTestClasses classes_{dosio_};
    CBoxActor box_{classes_.get()};
};

// The rate is frames a game frame, however long the frame took.
TEST_F(CBoxActorProcessTest, TheFrameMovesOnByTheRateEachFrameAndWrapsWithinTheModels) {
    read("1.5");
    box_.process(0.5F);
    EXPECT_EQ(box_.getAnimFrame(), 1.5F);
    box_.process(0.01F);
    EXPECT_EQ(box_.getAnimFrame(), 3.0F);
    box_.process(0.25F);
    EXPECT_EQ(box_.getAnimFrame(), 0.5F);
}

TEST_F(CBoxActorProcessTest, ABackwardRateWrapsFromTheLastFrame) {
    read("-1.25");
    box_.process(0.1F);
    EXPECT_EQ(box_.getAnimFrame(), 2.75F);
    box_.process(0.1F);
    EXPECT_EQ(box_.getAnimFrame(), 1.5F);
}

// A whole backward wrap lands on the frame count itself, which goes back to the first.
TEST_F(CBoxActorProcessTest, ABackwardRateLandingOnTheFrameCountGoesToTheFirstFrame) {
    read("-4");
    box_.process(0.1F);
    EXPECT_EQ(box_.getAnimFrame(), 0.0F);
}

TEST_F(CBoxActorProcessTest, ARateOfNoNumberGoesToTheFirstFrame) {
    read("nan");
    box_.process(0.1F);
    EXPECT_EQ(box_.getAnimFrame(), 0.0F);
}

// The original faulted dividing by the frame count.
TEST(CBoxActor, AModelWithNoFramesKeepsItsFrameAndStillTurns) {
    CTestClasses classes;
    CBoxActor box{classes.get()};
    CTestFieldsArchive archive(box, CBoxActor::kType, 1,
                               "\"none.kfm\"\n0\n20\n60,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n");
    box.archive(archive.get());
    box.setup();
    box.setOrientation({});
    box.process(0.25F);
    EXPECT_EQ(box.getAnimFrame(), 19.0F);
    EXPECT_EQ(box.getOrientation().x, 15.0F * static_cast<float>(std::numbers::pi / 30.0));
}

TEST_F(CBoxActorProcessTest, TheBoxTurnsByItsRevolutionsAMinuteOverTheTime) {
    read("0", "10,20,-30");
    box_.setOrientation({.x = 0.0F, .y = 3.0F, .z = 0.0F});
    box_.process(0.5F);
    const common::CVector3f &orientation = box_.getOrientation();
    EXPECT_EQ(orientation.x, 5.0F * kRadiansPerSecondPerRpm);
    // Past a half turn it comes back round.
    EXPECT_NEAR(orientation.y, 3.0 + (10.0 * kRadiansPerSecondPerRpm) - (2.0 * std::numbers::pi),
                1e-6);
    EXPECT_EQ(orientation.z, -15.0F * kRadiansPerSecondPerRpm);
}

// z's turn is scaled before it is stored as a float, as the x87 holds it. The value is nocedit's
// own; storing the turn first, as x's and y's are, gives 0x3a77109d.
TEST_F(CBoxActorProcessTest, TheZTurnIsScaledAtTheX87sPrecision) {
    read("0", "0,0,3");
    box_.setOrientation({});
    box_.process(0.003F);
    EXPECT_EQ(std::bit_cast<std::uint32_t>(box_.getOrientation().z), 0x3a77109eU);
}

// Started at a random point in its sample, then left while it plays.
TEST_F(CBoxActorProcessTest, ALoopThatHasStoppedStartsAgainPartWayIn) {
    read("0", "0,0,0", "0", "hum");
    sound::MockSfxPlayer &sfx = classes_.getSfx();
    MockActorSounds &sounds = classes_.getSounds();
    double start = -1.0;
    {
        const ::testing::InSequence in_order;
        EXPECT_CALL(sfx, isSfxPlaying(0U)).WillOnce(Return(false));
        EXPECT_CALL(sfx, pushSfxOptions());
        EXPECT_CALL(sfx, setNextSfxTriggerTime(_, sound::EPlaybackPosType::Relative))
            .WillOnce(::testing::SaveArg<0>(&start));
        EXPECT_CALL(sounds, playActorSound(&box_, ::testing::StrEq("hum"), _)).WillOnce(Return(6U));
        EXPECT_CALL(sfx, popSfxOptions());
        EXPECT_CALL(sfx, isSfxPlaying(6U)).WillOnce(Return(true));
    }
    box_.process(0.1F);
    box_.process(0.1F);
    EXPECT_GE(start, 0.0);
    EXPECT_LE(start, 1.0);
}

TEST_F(CBoxActorProcessTest, ABoxWithoutALoopPlaysNone) {
    read("0");
    EXPECT_CALL(classes_.getSfx(), pushSfxOptions()).Times(0);
    box_.process(0.1F);
}

// Whether the loop still plays is up to each machine, so its start never draws on the sim stream.
TEST_F(CBoxActorProcessTest, TheLoopsStartIsDrawnOffTheCrtsStream) {
    read("0", "0,0,0", "0", "hum");
    CTestClasses expected;
    for (CTestClasses *each : {&classes_, &expected}) {
        each->getGame().is_processing = 1;
        each->get().setRandomSeed(1);
    }
    EXPECT_CALL(classes_.getSounds(), playActorSound).WillOnce(Return(6U));
    box_.process(0.1F);
    EXPECT_EQ(classes_.get().getRandomInt(0, 1000), expected.get().getRandomInt(0, 1000));
}

// With nothing below it, the box and the actor fall together, the actor kept where the box is.
TEST_F(CBoxActorProcessTest, ABoxWithWeightThatNobodyCarriesFallsWithItsPhysics) {
    read("0", "0,0,0", "50");
    const common::CVector3f actor_was = box_.getLocation().position;
    const common::CVector3f box_was = box_.getPhysicsBox().getPosition();
    box_.process(0.05F);
    const common::CVector3f &box_now = box_.getPhysicsBox().getPosition();
    EXPECT_LT(box_now.y, box_was.y);
    EXPECT_FLOAT_EQ(box_.getLocation().position.y - actor_was.y, box_now.y - box_was.y);
    EXPECT_FLOAT_EQ(box_.getLocation().position.x - actor_was.x, box_now.x - box_was.x);
    EXPECT_TRUE(classes_.getSet().getBlows().empty());
}

// Faster than three units a second, it harms whoever lies along its way.
TEST_F(CBoxActorProcessTest, AFastBoxHarmsWhoeverItFallsThrough) {
    read("0", "0,0,0", "50");
    const common::CVector3f was = box_.getLocation().position;
    box_.process(0.1F);
    ASSERT_EQ(classes_.getSet().getBlows().size(), 1U);
    const SFakeBlow &blow = classes_.getSet().getBlows().front();
    EXPECT_TRUE(blow.start.equals(was));
    EXPECT_TRUE(blow.end.equals(box_.getLocation().position));
    const float speed = box_.getPhysicsBox().getLinearVelocity().length();
    EXPECT_NEAR(blow.damage_info.damage_amount, speed * 50.0F * 0.2F, 1e-3);
    EXPECT_EQ(blow.damage_info.attacker, &box_);
    EXPECT_EQ(blow.damage_info.wielder, &box_);
}

// The physics box is the set's geometry's to meet.
TEST_F(CBoxActorProcessTest, ABoxComesToRestOnTheSetsGround) {
    read("0", "0,0,0", "50");
    const float ground = box_.getPhysicsBox().getPosition().y - 5.0F;
    classes_.getSet().getFloor().setHeight(ground);
    for (int frame = 0; frame < 1000 && box_.getPhysicsBox().getValidity() != 0; ++frame) {
        box_.process(0.01F);
    }
    EXPECT_EQ(box_.getPhysicsBox().getValidity(), 0);
    EXPECT_GT(box_.getPhysicsBox().getPosition().y, ground);
}

TEST_F(CBoxActorProcessTest, ACarriedBoxIsLeftOutOfThePhysics) {
    read("1", "0,0,0", "50");
    CTestActor carrier(kTestBaseType);
    box_.pickup(&carrier);
    box_.process(0.1F);
    EXPECT_EQ(box_.getAnimFrame(), 1.0F);
}

class CBoxActorDrawTest : public CKeyFramedActorFixture {
protected:
    CBoxActorDrawTest() {
        ready(box_);
    }

    // Drawing into a light's map, here the screen's rows, all far.
    void startTheShadowPass() {
        pixels_.fill(0xffffffffU);
        demon_renderer_.setShadowPass(1);
    }

    // Read as a version 5 box, kept out of the shadow pass, then set up and put in view.
    void keepOutOfTheShadowPass() {
        CTestFieldsArchive archive(
            box_, CBoxActor::kType, 5,
            "\"one.kfm\"\n0\n20\n0,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n0\n\"(none)\"\n0\n"
            "{\nboxVersion\n1\nboxStateInfo\n1,2,3\n0,0,0\n4,5,6\n7\n0,0,0\n0,0,0\n1\n}\n"
            "0 // plotInShadowFlag\n");
        box_.archive(archive.get());
        ready(box_);
    }

    CBoxActor box_{classes_.get()};
};

TEST_F(CBoxActorDrawTest, ABoxIsMetAsItsModelsTriangles) {
    SCollisionInfo collision_info;
    EXPECT_EQ(box_.getCollisionType(&collision_info), ECollisionType::kMesh);
    EXPECT_EQ(collision_info.keyframed_model, &box_.getModel());
}

TEST_F(CBoxActorDrawTest, AnOpaqueBoxIsDrawnAtItsFrameWithTheOpaqueActors) {
    EXPECT_EQ(box_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn());
}

TEST_F(CBoxActorDrawTest, AHiddenBoxIsNotDrawn) {
    hideEverything();
    EXPECT_EQ(box_.renderOpaque(render_owners_), 0);
    EXPECT_EQ(box_.renderTransparent(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

// A transparent box is left to the transparent actors, but still casts its shadow.
TEST_F(CBoxActorDrawTest, ATransparentBoxIsLeftOutOfTheOpaquePassButNotTheShadowPass) {
    box_.setTransparent(true);
    EXPECT_EQ(box_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
    startTheShadowPass();
    EXPECT_EQ(box_.renderOpaque(render_owners_), 1);
}

TEST_F(CBoxActorDrawTest, ABoxKeptOutOfTheShadowPassIsDrawnOnlyOutsideIt) {
    keepOutOfTheShadowPass();
    startTheShadowPass();
    EXPECT_EQ(box_.renderOpaque(render_owners_), 0);
    demon_renderer_.setShadowPass(0);
    EXPECT_EQ(box_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn());
}

TEST_F(CBoxActorDrawTest, ABoxWithNoPolygonsIsNotDrawn) {
    classes_.getKeyFramedModel().free();
    EXPECT_EQ(box_.renderOpaque(render_owners_), 0);
    EXPECT_EQ(box_.renderTransparent(render_owners_), 0);
}

// A box drawn without its normals is drawn, and leaves the set lighting by normals again.
TEST_F(CBoxActorDrawTest, ABoxWithoutNormalsLeavesTheSetLightingByNormals) {
    CTestFieldsArchive archive(
        box_, CBoxActor::kType, 15,
        "\"one.kfm\"\n0\n20\n0,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n0\n\"(none)\"\n0\n"
        "{\nboxVersion\n1\nboxStateInfo\n1,2,3\n0,0,0\n4,5,6\n7\n0,0,0\n0,0,0\n1\n}\n"
        "1\n1\n0\n1\n\"(none)\"\n\"\"\n0\n\"\"\n0\n");
    box_.archive(archive.get());
    ASSERT_TRUE(box_.isDrawnWithoutNormals());
    ready(box_);
    EXPECT_EQ(box_.renderTransparent(render_owners_), 1);
    EXPECT_TRUE(drawn());
    set_.setGamma(0x10000);
    set_parts_.camera->setEffectIntensity(0.5F);
    matrix_.setTransformMatrix(
        {.m = {common::CVector3i{.x = 0x10000}, common::CVector3i{.y = 0x10000},
               common::CVector3i{.z = 0x10000}}});
    matrix_.invertTransformMatrix();
    const auto litFacing = [this](int x) {
        const std::vector<common::CVector3i> normals{{.x = x}};
        set_.lightVerticies(1, {}, normals);
        return vertex_buffer_[0].r;
    };
    EXPECT_NE(litFacing(0x10000), litFacing(-0x10000));
}

// With the transparent actors it is drawn fully opaque.
TEST_F(CBoxActorDrawTest, WithTheTransparentActorsABoxIsDrawnFullyOpaque) {
    static_cast<void>(demon_renderer_.setRenderAlpha(0));
    EXPECT_EQ(box_.renderTransparent(render_owners_), 1);
    EXPECT_TRUE(drawn());
    EXPECT_EQ(three_d_.getCurrentAlphaValue(), engine::C3d::kOpaqueAlpha);
}

} // namespace
} // namespace nocturne::core
