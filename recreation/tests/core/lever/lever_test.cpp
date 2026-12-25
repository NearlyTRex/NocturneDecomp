#include "common/math/vector3f.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/event/rulelist.h"
#include "core/lever/lever.h"
#include "core/lever/levertype.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/mockactorsounds.h"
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
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::_;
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

// How a lever stands: how far on, whether it springs back, the actor it is linked to by name or
// "(none)", and where it is being pulled to, if it is.
struct SLeverState {
    float param = 0.0F;
    bool momentary = true;
    std::string_view linked = "(none)";
    bool moving = false;
    float move_to = 0.0F;
    bool has_commands = true;
};

// Levers A, B and C, each running "OnX" as it goes on and "OffX" as it goes off, in a set that
// holds all three and the crate, which isn't a lever.
class CLeverStateTest : public ::testing::Test {
protected:
    CLeverStateTest() {
        a_.setActorName("A");
        b_.setActorName("B");
        c_.setActorName("C");
        crate_.setActorName("Crate");
        classes_.getSet().setActors({&a_, &crate_, &b_, &c_});
    }

    void given(CLever &lever, const SLeverState &state) {
        const std::string &name = lever.getActorName();
        const std::string on = state.has_commands ? "On" + name : "";
        const std::string off = state.has_commands ? "Off" + name : "";
        const std::string fields = std::format(
            "\"g.kfm\"\n0\n\"{}\"\n\"{}\"\n\"\"\n{}\n{}\n\"{}\"\n23\n{}\n{}\n{{\n0\n}}\n0\n1\n", on,
            off, state.param, state.momentary ? 1 : 0, state.linked, state.moving ? 1 : 0,
            state.move_to);
        CTestFieldsArchive archive(lever, CLever::kType, 8, fields);
        archive.addActor(a_);
        archive.addActor(b_);
        archive.addActor(c_);
        archive.addActor(crate_);
        lever.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
    }

    void expectRuns(std::string_view commands) {
        EXPECT_CALL(classes_.getEvents(), executeCommands(commands));
    }

    void expectRunsNothing() {
        EXPECT_CALL(classes_.getEvents(), executeCommands(_)).Times(0);
    }

    CTestClasses classes_;
    CLever a_{classes_.get()};
    CLever b_{classes_.get()};
    CLever c_{classes_.get()};
    CTestActor crate_{kTestBaseType};
};

// It moves six times as far as the frame is long.
TEST_F(CLeverStateTest, AMomentaryLeverPulledOnRunsItsOnCommandsAsItGetsThere) {
    given(a_, {.moving = true, .move_to = 1.0F});
    expectRunsNothing();
    a_.process(0.1F);
    EXPECT_FLOAT_EQ(a_.getParam(), 0.6F);
    EXPECT_TRUE(a_.isMoving());
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
    expectRuns("OnA");
    a_.process(0.1F);
    EXPECT_EQ(a_.getParam(), 1.0F);
    EXPECT_FALSE(a_.isMoving());
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
    expectRunsNothing();
    a_.process(0.1F);
}

TEST_F(CLeverStateTest, AMomentaryLeverPulledOffRunsItsOffCommandsAsItGetsThere) {
    given(a_, {.param = 1.0F, .moving = true, .move_to = 0.0F});
    expectRunsNothing();
    a_.process(0.1F);
    EXPECT_FLOAT_EQ(a_.getParam(), 0.4F);
    EXPECT_TRUE(a_.isMoving());
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
    expectRuns("OffA");
    a_.process(0.25F);
    EXPECT_EQ(a_.getParam(), 0.0F);
    EXPECT_FALSE(a_.isMoving());
}

TEST_F(CLeverStateTest, AMomentaryLeverStoppingBetweenRunsNothing) {
    expectRunsNothing();
    given(a_, {.moving = true, .move_to = 0.5F});
    a_.process(1.0F);
    EXPECT_EQ(a_.getParam(), 0.5F);
    given(a_, {.param = 1.0F, .moving = true, .move_to = 0.5F});
    a_.process(1.0F);
    EXPECT_EQ(a_.getParam(), 0.5F);
}

// A lever that stays thrown runs its commands every frame it is on or off.
TEST_F(CLeverStateTest, AThrownLeverRunsItsCommandsEveryFrame) {
    given(a_, {.param = 0.05F, .momentary = false});
    EXPECT_CALL(classes_.getEvents(), executeCommands(std::string_view("OffA"))).Times(2);
    a_.process(0.0F);
    a_.process(0.0F);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
    given(a_, {.param = 0.95F, .momentary = false});
    expectRuns("OnA");
    a_.process(0.0F);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
    given(a_, {.param = 0.5F, .momentary = false});
    expectRunsNothing();
    a_.process(0.0F);
}

TEST_F(CLeverStateTest, AThrownLeverWithoutCommandsRunsNone) {
    expectRunsNothing();
    given(a_, {.momentary = false, .has_commands = false});
    a_.process(0.0F);
    given(a_, {.param = 1.0F, .momentary = false, .has_commands = false});
    a_.process(0.0F);
}

// Pulled to either end, it runs the commands once that frame, as a thrown lever does.
TEST_F(CLeverStateTest, AThrownLeverPulledRunsItsCommandsOnceAsItGetsThere) {
    given(a_, {.param = 1.0F, .momentary = false, .moving = true, .move_to = 0.0F});
    expectRuns("OffA");
    a_.process(1.0F);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
    given(a_, {.momentary = false, .moving = true, .move_to = 1.0F});
    expectRuns("OnA");
    a_.process(1.0F);
}

TEST_F(CLeverStateTest, SettingALeverOnOrOffRunsItsCommands) {
    given(a_, {.param = 0.5F});
    expectRuns("OnA");
    a_.setState(1.0F);
    EXPECT_EQ(a_.getParam(), 1.0F);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
    expectRuns("OffA");
    a_.setState(0.0F);
    EXPECT_EQ(a_.getParam(), 0.0F);
}

// Reaching an end or moving between them is silent.
TEST_F(CLeverStateTest, ALeverSoundsAsItLeavesEitherEnd) {
    given(a_, {.param = 0.0F});
    EXPECT_CALL(classes_.getSounds(), playActorSound).Times(2);
    a_.setState(0.5F);
    a_.setState(1.0F);
    a_.setState(0.75F);
    a_.setState(0.25F);
}

TEST_F(CLeverStateTest, SettingALeverWhereItIsOrBetweenRunsNothing) {
    given(a_, {.param = 1.0F});
    expectRunsNothing();
    a_.setState(1.0F);
    a_.setState(0.5F);
    a_.setState(0.25F);
    EXPECT_EQ(a_.getParam(), 0.25F);
}

// One already on or off isn't reached again by going further.
TEST_F(CLeverStateTest, SettingALeverFurtherPastAnEndRunsNothing) {
    expectRunsNothing();
    given(a_, {.param = 1.0F});
    a_.setState(1.5F);
    given(a_, {.param = 0.0F});
    a_.setState(-0.5F);
    EXPECT_EQ(a_.getParam(), -0.5F);
}

// A's linked lever B and the lever C linked to A are thrown with it, and run their commands.
TEST_F(CLeverStateTest, LinkedLeversAreThrownTogether) {
    given(a_, {.linked = "B"});
    given(b_, {});
    given(c_, {.linked = "A"});
    expectRuns("OnA");
    expectRuns("OnB");
    expectRuns("OnC");
    a_.setState(1.0F);
    EXPECT_EQ(b_.getParam(), 1.0F);
    EXPECT_EQ(c_.getParam(), 1.0F);
}

TEST_F(CLeverStateTest, APulledLeverThrowsItsLinkedLeversAsItMoves) {
    given(a_, {.linked = "B", .moving = true, .move_to = 1.0F});
    given(c_, {.linked = "A"});
    a_.process(0.1F);
    EXPECT_FLOAT_EQ(b_.getParam(), 0.6F);
    EXPECT_FLOAT_EQ(c_.getParam(), 0.6F);
}

// The original took any actor linked for a lever.
TEST_F(CLeverStateTest, AnActorLinkedThatIsntALeverIsPassedOver) {
    given(a_, {.linked = "Crate"});
    a_.setState(0.5F);
    EXPECT_EQ(a_.getParam(), 0.5F);
}

// Thrown less than halfway it goes on, and from there off.
TEST_F(CLeverStateTest, AnActivatedLeverMovesToItsOtherEnd) {
    for (const auto &[param, other_end] : {std::pair{0.0F, 1.0F}, std::pair{0.4F, 1.0F},
                                           std::pair{0.5F, 0.0F}, std::pair{1.0F, 0.0F}}) {
        given(a_, {.param = param});
        a_.activate();
        EXPECT_TRUE(a_.isMoving()) << param;
        EXPECT_EQ(a_.getMoveToPct(), other_end) << param;
    }
}

// Level with a lever pulled from one side is on neither.
TEST(CLever, ALeverIsReachedFromTheSidesItIsPulledFrom) {
    CTestClasses classes;
    CLever lever{classes.get()};
    lever.updateOrientationMatrix();
    const auto reached = [&](float z) {
        common::CVector3f at{.z = z};
        return lever.isAccessibleFrom(&at);
    };
    EXPECT_EQ(reached(10.0F), 1);
    const auto pulledFrom = [&](ELeverOpenSides sides) {
        CTestFieldsArchive archive(
            lever, CLever::kType, 8,
            std::format(
                "\"g.kfm\"\n0\n\"\"\n\"\"\n\"\"\n0\n1\n\"(none)\"\n1\n0\n0\n{{\n0\n}}\n{}\n1\n",
                std::to_underlying(sides)));
        lever.archive(archive.get());
        lever.setLocation({.position = {.z = 10.0F}});
    };
    pulledFrom(ELeverOpenSides::kPositiveZ);
    EXPECT_EQ(reached(11.0F), 1);
    EXPECT_EQ(reached(10.0F), 0);
    EXPECT_EQ(reached(9.0F), 0);
    pulledFrom(ELeverOpenSides::kNegativeZ);
    EXPECT_EQ(reached(11.0F), 0);
    EXPECT_EQ(reached(10.0F), 0);
    EXPECT_EQ(reached(9.0F), 1);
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

// Its model's vertex in the frame nearest to how far it is thrown, halfway being the first.
TEST_F(CLeverDrawTest, ItsHandleIsWhereItsEndVertexIsAsFarAsItIsThrown) {
    for (const auto &[param, x] :
         {std::pair{0.0F, 1.0F}, std::pair{0.5F, 1.0F}, std::pair{0.6F, 1.25F}}) {
        CTestFieldsArchive archive(
            lever_, CLever::kType, 4,
            std::format("\"two.kfm\"\n0\n\"\"\n\"\"\n\"\"\n{}\n1\n\"(none)\"\n1\n", param));
        lever_.archive(archive.get());
        lever_.setup();
        lever_.setLocation({.position = {.x = 10.0F, .y = 20.0F, .z = 30.0F}});
        common::CVector3f handle;
        EXPECT_EQ(lever_.getHandlePosition(&handle), &handle);
        EXPECT_THAT(handle, ::testing::FieldsAre(10.0F + x, 20.0F, 30.0F)) << param;
    }
}

TEST_F(CLeverDrawTest, AHiddenLeverIsNotDrawn) {
    throwTo("0");
    hideEverything();
    EXPECT_EQ(lever_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

} // namespace
} // namespace nocturne::core
