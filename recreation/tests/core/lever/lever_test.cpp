#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/event/rulelist.h"
#include "core/lever/lever.h"
#include "core/lever/levertype.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/oneframemodel.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/engine/podfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::IsEmpty;

TEST(CLever, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CLever>);
}

TEST(CLever, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CLever>);
}

TEST(CLever, IsConcrete) {
    static_assert(!std::is_abstract_v<CLever>);
}

TEST(CLever, Constructors) {
    static_assert(std::is_constructible_v<CLever, CActor &>);
}

TEST(CLever, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CLever::setup), void (CLever::*)()>);
    static_assert(std::is_same_v<decltype(&CLever::process), void (CLever::*)(float)>);
    static_assert(std::is_same_v<decltype(&CLever::renderOpaque),
                                 int (CLever::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CLever::getBoundingBox),
                                 CBoundingBox3D *(CLever::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CLever::getCollisionType),
                                 ECollisionType (CLever::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CLever::getActorType),
                                 const CDemonActorType &(CLever::*)() const>);
    static_assert(std::is_same_v<decltype(&CLever::archive), void (CLever::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CLever::setState), void (CLever::*)(float)>);
    static_assert(std::is_same_v<decltype(&CLever::activate), void (CLever::*)()>);
    static_assert(std::is_same_v<decltype(&CLever::getHandlePosition),
                                 common::CVector3f *(CLever::*)(common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CLever::isAccessibleFrom), int (CLever::*)(common::CVector3f *)>);
}

TEST(CLever, ItsRecordIsVersion8UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CLever::kType.class_name, "CLever");
    EXPECT_EQ(CLever::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CLever::kType.latest_version, 8);
    ASSERT_NE(CLever::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CLever::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CLever::kType);
}

TEST(CLever, ALeverIsAMomentaryGroundLeverPulledFromEitherSide) {
    CTestClasses classes;
    CLever lever{classes.get()};
    EXPECT_EQ(lever.getModel().getModelName(), "glever.kfm");
    EXPECT_EQ(lever.getLeverType(), ELeverType::kGround);
    EXPECT_EQ(lever.getOnEvent(), "");
    EXPECT_EQ(lever.getOffEvent(), "");
    EXPECT_EQ(lever.getSound(), "");
    EXPECT_EQ(lever.getParam(), 0.0F);
    EXPECT_TRUE(lever.isMomentary());
    EXPECT_EQ(lever.getLinkedLever(), nullptr);
    EXPECT_EQ(lever.getEndVertexIndex(), 23);
    EXPECT_FALSE(lever.isMoving());
    EXPECT_EQ(lever.getMoveToPct(), 0.0F);
    EXPECT_THAT(lever.getRules().getRules(), IsEmpty());
    EXPECT_EQ(lever.getAllowedSides(), ELeverOpenSides::kBoth);
    EXPECT_EQ(lever.getCollisionType(nullptr), ECollisionType::kMesh);
}

class CLeverArchiveTest : public ::testing::Test {
protected:
    CLeverArchiveTest() {
        other_.setActorName("Lever2");
    }

    void read(int saved_version, std::string_view fields) {
        CTestFieldsArchive archive(lever_, CLever::kType, saved_version, fields);
        archive.addActor(other_);
        lever_.archive(archive.get());
        EXPECT_EQ(lever_.getLocation().area_id, CTestFieldsArchive::kArea);
        EXPECT_TRUE(archive.isFinished());
    }

    CTestClasses classes_;
    CLever lever_{classes_.get()};
    CTestActor other_{kTestBaseType};
};

TEST_F(CLeverArchiveTest, ALeverIsReadWithTheLeverItMovesAndItsRules) {
    read(8, "\t\"WLEVER.KFM\"    // modelName\n\t1    // leverType\n\t\"On\"    // onEvent\n"
            "\t\"Off\"    // offEvent\n\t\"clunk.wav\"    // sound\n\t1    // param\n"
            "\t0    // momentaryFlag\n\t\"Lever2\"\t\t// linkedLever\n\t7    // endVertexIndex\n"
            "\t1    // moving\n\t0.5    // moveToPct\n\t{ // rules\n\t\t1 // ruleCount\n"
            "\t\t\"true\" => \"Pulled\"\n\t}\n\t0    // allowedSides\n\t0    // enableCollision\n");
    EXPECT_EQ(lever_.getModel().getModelName(), "WLEVER.KFM");
    EXPECT_EQ(lever_.getLeverType(), ELeverType::kWall);
    EXPECT_EQ(lever_.getOnEvent(), "On");
    EXPECT_EQ(lever_.getOffEvent(), "Off");
    EXPECT_EQ(lever_.getSound(), "clunk.wav");
    EXPECT_EQ(lever_.getParam(), 1.0F);
    EXPECT_FALSE(lever_.isMomentary());
    EXPECT_EQ(lever_.getLinkedLever(), &other_);
    EXPECT_EQ(lever_.getEndVertexIndex(), 7);
    EXPECT_TRUE(lever_.isMoving());
    EXPECT_EQ(lever_.getMoveToPct(), 0.5F);
    EXPECT_THAT(lever_.getRules().getRules(),
                ElementsAre(SRule{.condition = "true", .event = "Pulled"}));
    EXPECT_EQ(lever_.getAllowedSides(), ELeverOpenSides::kPositiveZ);
    EXPECT_EQ(lever_.getCollisionType(nullptr), ECollisionType::kNone);
}

TEST_F(CLeverArchiveTest, ALeverWithNoSoundSoundsOfMetal) {
    read(1, "\"g.kfm\"\n0\n\"On\"\n\"Off\"\n\"\"\n0.25\n");
    lever_.setup();
    EXPECT_EQ(lever_.getSound(), "lever-metal.wav");
}

TEST_F(CLeverArchiveTest, AnElevatorButtonOrALeverWithASoundKeepsIt) {
    read(1, "\"ElevButton.kfm\"\n0\n\"On\"\n\"Off\"\n\"\"\n0.25\n");
    lever_.setup();
    EXPECT_EQ(lever_.getSound(), "");
    read(1, "\"g.kfm\"\n0\n\"On\"\n\"Off\"\n\"clunk.wav\"\n0.25\n");
    lever_.setup();
    EXPECT_EQ(lever_.getSound(), "clunk.wav");
}

TEST_F(CLeverArchiveTest, AVersionOneLeverHasOnlyItsModelEventsSoundAndPosition) {
    read(1, "\"g.kfm\"\n0\n\"On\"\n\"Off\"\n\"\"\n0.25\n");
    EXPECT_EQ(lever_.getParam(), 0.25F);
    EXPECT_TRUE(lever_.isMomentary());
    EXPECT_EQ(lever_.getEndVertexIndex(), 23);
    EXPECT_EQ(lever_.getAllowedSides(), ELeverOpenSides::kBoth);
}

TEST(CLever, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CLever lever{classes.get()};
    const NotPortedCalls calls = {
        {"process", [&] { lever.process(0.0F); }},
    };
    expectEachQuitsNotPorted("CLever", calls);
}

class CLeverBoundsTest : public engine::CPodFixture {};

TEST_F(CLeverBoundsTest, ItsBoxIsItsModelsFirstFrames) {
    givenFile("models\\glever.kfm", oneFrameModel());
    CTestClasses classes{dosio_};
    classes.getKeyFramedModel().load("glever.kfm");
    CLever lever{classes.get()};
    lever.setup();
    CBoundingBox3D box;
    EXPECT_EQ(lever.getBoundingBox(&box), &box);
    expectOneFrameBounds(box);
}

// The one-frame model's triangle, then a second frame a quarter unit along x from it.
constexpr std::string_view kTwoFrameModel =
    "/\n5\n;\n3,1,1,0,2\n;\n1\n;\n0,0,0\n256,0,0\n0,256,0\n"
    "64,0,0\n320,0,0\n64,256,0\n;\n0,3, 0,0,0, 1,0,0, 2,0,0\n;\nSKIN.RAW\n";

class CLeverDrawTest : public CKeyFramedActorFixture {
protected:
    CLeverDrawTest() {
        givenFile("models\\two.kfm", std::string(kTwoFrameModel));
        classes_.getKeyFramedModel().load("two.kfm");
    }

    // Read as thrown as far as given, then set up and put in view.
    void throwTo(std::string_view param) {
        CTestFieldsArchive archive(lever_, CLever::kType, 1,
                                   std::format("\"two.kfm\"\n0\n\"\"\n\"\"\n\"\"\n{}\n", param));
        lever_.archive(archive.get());
        ready(lever_);
    }

    [[nodiscard]] int firstCornersColumn() const {
        return vertex_buffer_[0].projected_vertex.screen_x;
    }

    CLever lever_{classes_.get()};
};

// Thrown all the way, a lever is drawn at its model's last frame, further along x.
TEST_F(CLeverDrawTest, ALeverIsDrawnAtTheFrameAsFarThroughAsItIsThrown) {
    throwTo("0");
    EXPECT_EQ(lever_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn());
    const int unthrown = firstCornersColumn();
    throwTo("1");
    EXPECT_EQ(lever_.renderOpaque(render_owners_), 1);
    EXPECT_GT(firstCornersColumn(), unthrown);
}

TEST_F(CLeverDrawTest, AHiddenLeverIsNotDrawn) {
    throwTo("0");
    hideEverything();
    EXPECT_EQ(lever_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

} // namespace
} // namespace nocturne::core
