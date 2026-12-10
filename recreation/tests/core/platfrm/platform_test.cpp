#include "common/error/fatalerror.h"
#include "common/math/quaternion4f.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/actor/groundtype.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/oneshotstate.h"
#include "core/platfrm/platform.h"
#include "core/platfrm/platformstate.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/oneframemodel.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/core/testsavearchive.h"
#include "tests/mocks/engine/podfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <memory>
#include <regex>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::ElementsAre;
using ::testing::IsEmpty;
using ::testing::Return;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

TEST(CPlatform, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CPlatform>);
}

TEST(CPlatform, ItsRecordIsVersion11UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CPlatform::kType.class_name, "CPlatform");
    EXPECT_EQ(CPlatform::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CPlatform::kType.latest_version, 11);
    EXPECT_EQ(CPlatform::kType.name_hash, hashClassName("CPlatform"));
    ASSERT_NE(CPlatform::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CPlatform::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CPlatform::kType);
}

constexpr common::CQuaternion4f kNoTurn{.w = 1.0F};

TEST(CPlatform, APlatformIsASliderAtItsStartWithBothEndsAtTheOriginUnturned) {
    CTestClasses classes;
    CPlatform platform{classes.get()};
    EXPECT_EQ(platform.getModel().getModelName(), "slider1.kfm");
    EXPECT_EQ(platform.getToStartEvent(), "");
    EXPECT_EQ(platform.getActiveSound(), "");
    EXPECT_EQ(platform.getCourseFilename(), "");
    EXPECT_EQ(platform.getStartPosition().x, 0.0F);
    EXPECT_EQ(platform.getStartOrientation(), kNoTurn);
    EXPECT_EQ(platform.getEndPosition().z, 0.0F);
    EXPECT_EQ(platform.getEndOrientation(), kNoTurn);
    EXPECT_EQ(platform.getState(), EPlatformState::kAtStart);
    EXPECT_EQ(platform.getParam(), 0.0F);
    EXPECT_EQ(platform.getTravelTimeToStart(), 2.0F);
    EXPECT_EQ(platform.getTravelTimeToEnd(), 2.0F);
    EXPECT_EQ(platform.getGroundType(), EGroundType::kDefault);
    EXPECT_EQ(platform.getOneShotState(), EOneShotState::kNo);
    EXPECT_EQ(platform.getBlockVirtualDirectorFlag(), 0);
    EXPECT_FALSE(platform.isRenderedInBackgroundWhenNotMoving());
    EXPECT_EQ(platform.getCameraWhileMoving(), "");
    EXPECT_FALSE(platform.isPlottedAsBoxInShadow());
    EXPECT_EQ(platform.getGoalParam(), 0.0F);
    EXPECT_EQ(platform.getCurrentMovementRate(), 0.0F);
    EXPECT_TRUE(platform.getAttachedActors().empty());
    EXPECT_FALSE(platform.isPushed());
    EXPECT_FALSE(platform.isFogRecomputed());
    EXPECT_TRUE(platform.isPlottedInShadow());
    EXPECT_EQ(platform.allowBulletHoles(), 1);
}

class CPlatformArchiveTest : public ::testing::Test {
protected:
    CPlatformArchiveTest() {
        crate_.setActorName("Crate");
    }

    void read(int saved_version, std::string_view fields) {
        CTestFieldsArchive archive(platform_, CPlatform::kType, saved_version, fields);
        archive.addActor(crate_);
        platform_.archive(archive.get());
        EXPECT_EQ(platform_.getLocation().area_id, CTestFieldsArchive::kArea);
        EXPECT_TRUE(archive.isFinished());
    }

    CTestClasses classes_;
    CPlatform platform_{classes_.get()};
    CTestActor crate_{kTestBaseType};
};

// PlatformSecretPanel of HQ-ACT1.MSN, moving and carrying a crate, up to what it carries, then
// after it.
constexpr std::string_view kSecretPanelFields =
    "\t\"SECRETPANEL2.KFM\"    // modelName\n\t\"CloseSecretPanel\"    // toStartEvent\n"
    "\t\"OpenSecretPanel\"    // toEndEvent\n\t\"Stopped\"    // stopEvent\n"
    "\t\"go.wav\"    // startSound\n\t\"halt.wav\"    // stopSound\n"
    "\t\"door-slide1.wav\"    // activeSound\n\t\"\"    // courseFilename\n"
    "\t44.4472,0.0128601,24.6236    // startPos\n\t1,0,0,0    // origOrient\n"
    "\t44.6243,0.0128601,21.1569    // endPos\n\t0,1,0,0    // endOrient\n"
    "\t3    // state\n\t0.5    // param\n\t2    // travelTimeToStart\n"
    "\t3    // travelTimeToEnd\n\t7    // groundType\n\t1    // oneShot\n"
    "\t1    // blockVirtualDirectorFlag\n\t1    // renderInBackgroundWhenNotMovingFlag\n"
    "\t\"shhq0007\"    // cameraWhileMoving\n\t1    // plotAsBoxInShadow\n"
    "\t1    // goalParam\n\t0.25    // currentMovementRate\n";
constexpr std::string_view kSecretPanelAfterCarried =
    "\t1    // pushFlag\n\t1    // recomputeFog\n\t0    // plotInShadowFlag\n";

// The fields as a save writes them, each description left off.
std::string withoutDescriptions(std::string_view text) {
    return std::regex_replace(std::string(text), std::regex(" {4}// [^\n]*"), "");
}

TEST_F(CPlatformArchiveTest, APlatformIsReadWithItsEndsAndWhatItCarries) {
    read(11, std::format("{}\t2    // attachCount\n\t\"Crate\"\t\t// attach actor\n"
                         "\t\"(none)\"\t\t// attach actor\n{}",
                         kSecretPanelFields, kSecretPanelAfterCarried));
    EXPECT_EQ(platform_.getModel().getModelName(), "SECRETPANEL2.KFM");
    EXPECT_EQ(platform_.getToStartEvent(), "CloseSecretPanel");
    EXPECT_EQ(platform_.getToEndEvent(), "OpenSecretPanel");
    EXPECT_EQ(platform_.getStopEvent(), "Stopped");
    EXPECT_EQ(platform_.getStartSound(), "go.wav");
    EXPECT_EQ(platform_.getStopSound(), "halt.wav");
    EXPECT_EQ(platform_.getActiveSound(), "door-slide1.wav");
    EXPECT_EQ(platform_.getStartPosition().z, 24.6236F);
    EXPECT_EQ(platform_.getStartOrientation(), kNoTurn);
    EXPECT_EQ(platform_.getEndPosition().x, 44.6243F);
    EXPECT_EQ(platform_.getEndOrientation(), (common::CQuaternion4f{.x = 1.0F}));
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToEnd);
    EXPECT_EQ(platform_.getParam(), 0.5F);
    EXPECT_EQ(platform_.getTravelTimeToEnd(), 3.0F);
    EXPECT_EQ(platform_.getGroundType(), EGroundType::kWood);
    EXPECT_EQ(platform_.getOneShotState(), EOneShotState::kYes);
    EXPECT_EQ(platform_.getBlockVirtualDirectorFlag(), 1);
    EXPECT_TRUE(platform_.isRenderedInBackgroundWhenNotMoving());
    EXPECT_EQ(platform_.getCameraWhileMoving(), "shhq0007");
    EXPECT_TRUE(platform_.isPlottedAsBoxInShadow());
    EXPECT_EQ(platform_.getGoalParam(), 1.0F);
    EXPECT_EQ(platform_.getCurrentMovementRate(), 0.25F);
    EXPECT_THAT(platform_.getAttachedActors(), ElementsAre(&crate_, nullptr));
    EXPECT_TRUE(platform_.isPushed());
    EXPECT_TRUE(platform_.isFogRecomputed());
    EXPECT_FALSE(platform_.isPlottedInShadow());
}

// Saved, it is written as the mission held it, but for the attached actor it had lost.
TEST_F(CPlatformArchiveTest, ASavedPlatformWritesWhatItCarries) {
    read(11, std::format("{}\t2\n\t\"Crate\"\n\t\"(none)\"\n{}", kSecretPanelFields,
                         kSecretPanelAfterCarried));
    CTestSaveArchive save(platform_);
    save.getSave().indent(1);
    platform_.archive(save.get());
    EXPECT_THAT(save.getText(),
                ::testing::EndsWith(std::format("{}\t1\n"
                                                "\t\"Crate\"\t\t// attach actor\n{}",
                                                withoutDescriptions(kSecretPanelFields),
                                                withoutDescriptions(kSecretPanelAfterCarried))));
}

// One on a course has no ends of its own; before version 7 both trips took as long.
TEST_F(CPlatformArchiveTest, AnOldPlatformOnACourseHasNoEndsAndOneTravelTime) {
    read(1, "\"lift.kfm\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"lift.crs\" // courseFilename\n"
            "1\n0\n5 // travelTimeToStart\n2 // groundType\n");
    EXPECT_EQ(platform_.getCourseFilename(), "lift.crs");
    EXPECT_EQ(platform_.getEndOrientation(), kNoTurn);
    EXPECT_EQ(platform_.getState(), EPlatformState::kAtEnd);
    EXPECT_EQ(platform_.getTravelTimeToEnd(), 5.0F);
    EXPECT_EQ(platform_.getGroundType(), EGroundType::kConcrete);
    EXPECT_TRUE(platform_.getAttachedActors().empty());
}

TEST_F(CPlatformArchiveTest, MoreThanTenAttachedActorsIsFatal) {
    EXPECT_THAT(
        [this] {
            read(8, "\"p.kfm\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"c.crs\"\n0\n0\n2\n2\n0\n"
                    "0\n0\n0\n\"\"\n0\n0\n0\n11 // attachCount\n");
        },
        ThrowsMessage<common::CFatalError>(
            StrEq("CPlatform::archive - too many attached actors.")));
}

// The fields up to the attached actors for a version 8 platform between unturned ends.
constexpr std::string_view kBetweenEnds = "\"p.kfm\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n"
                                          "0,0,0\n1,0,0,0\n4,8,12\n1,0,0,0\n0\n0.25 // param\n"
                                          "2\n2\n0\n0\n0\n0\n\"\"\n0\n0\n0\n";

TEST_F(CPlatformArchiveTest, SettingUpCarriesEachActorReadOnce) {
    read(8, std::string(kBetweenEnds) + "3 // attachCount\n\"Crate\"\n\"(none)\"\n\"Crate\"\n");
    platform_.setup();
    EXPECT_THAT(platform_.getAttachedActors(), ElementsAre(&crate_));
}

TEST_F(CPlatformArchiveTest, SettingUpPutsItAsFarAlongAsItsParamBetweenItsEnds) {
    read(8, std::string(kBetweenEnds) + "0\n");
    platform_.setup();
    EXPECT_EQ(platform_.getLocation().position.x, 1.0F);
    EXPECT_EQ(platform_.getLocation().position.y, 2.0F);
    EXPECT_EQ(platform_.getLocation().position.z, 3.0F);
    EXPECT_EQ(platform_.getOrientation().x, 0.0F);
    EXPECT_EQ(platform_.getOrientation().z, 0.0F);
}

// A param that isn't a number goes to the end.
TEST_F(CPlatformArchiveTest, AParamPastEitherEndIsHeldThere) {
    for (const auto &[param, x] : {std::pair{"-1", 0.0F}, {"2", 4.0F}, {"nan", 4.0F}}) {
        std::string fields(kBetweenEnds);
        fields.replace(fields.find("0.25"), 4, param);
        read(8, fields + "0\n");
        platform_.setup();
        EXPECT_EQ(platform_.getLocation().position.x, x) << param;
        EXPECT_EQ(platform_.getParam(), x / 4.0F) << param;
    }
}

// A course of two frames ten apart along x, marked to loop.
class CPlatformCourseTest : public engine::CPodFixture {
protected:
    CPlatformCourseTest() {
        givenFile("data\\lift.crs",
                  "// course\n1\n// count, loop\n2,1\n// frames\n0,0,0,1,0,0,0\n10,0,0,1,0,0,0\n");
    }

    CTestClasses classes_{dosio_};
    CPlatform platform_{classes_.get()};
};

// Three quarters along a course that looped would be halfway back to its start.
TEST_F(CPlatformCourseTest, APlatformOnACourseFollowsItWithoutLooping) {
    CTestFieldsArchive archive(platform_, CPlatform::kType, 1,
                               "\"p.kfm\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"\"\n\"lift.crs\"\n"
                               "0\n0.75\n2\n0\n");
    platform_.archive(archive.get());
    platform_.setup();
    EXPECT_EQ(platform_.getLocation().position.x, 10.0F);
}

TEST(CPlatform, AnActorIsAttachedOnceAndNoneIsPassedOver) {
    CTestClasses classes;
    CPlatform platform{classes.get()};
    std::vector<std::unique_ptr<CTestActor>> actors;
    for (std::size_t i = 0; i <= CPlatform::kMaxAttachedActors; ++i) {
        actors.push_back(std::make_unique<CTestActor>(kTestBaseType));
    }
    platform.attachActor(nullptr);
    platform.attachActor(actors[0].get());
    platform.attachActor(actors[0].get());
    EXPECT_THAT(platform.getAttachedActors(), ElementsAre(actors[0].get()));
    for (std::size_t i = 1; i < CPlatform::kMaxAttachedActors; ++i) {
        platform.attachActor(actors[i].get());
    }
    EXPECT_THAT([&] { platform.attachActor(actors.back().get()); },
                ThrowsMessage<common::CFatalError>(StrEq("CPlatform::attachActor - too many!")));
}

// A hero that keeps what kills it, and is passed over or not a cylinder as the test says.
class CStandingHero : public CTestHero {
public:
    using CTestHero::CTestHero;

    void kill(int damage_type, common::CVector3f * /*damage_direction*/,
              float /*impact_force*/) override {
        kills.push_back(damage_type);
    }

    int shouldIgnoreForTargeting() override {
        return ignored ? 1 : 0;
    }

    ECollisionType getCollisionType(SCollisionInfo *collision_info) override {
        return solid ? CTestHero::getCollisionType(collision_info) : ECollisionType::kNone;
    }

    void placeAt(common::CVector3f position) {
        common::CVector3f orientation;
        setPositionAndOrientation(&position, &orientation);
    }

    std::vector<int> kills;
    bool ignored = false;
    bool solid = true;
};

// A field the file leaves empty.
constexpr std::string_view kEmpty;
// A slab four on a side from its corner at the platform's place, without collision triangles.
constexpr std::string_view kSlab = "/\n5\n;\n2,0,0,0,1\n;\n0\n;\n0,0,0\n1024,1024,1024\n";
// The slab with one collision triangle in its underside, facing up, where z is under x.
constexpr std::string_view kSlabWithUnderside =
    "/\n5\n;\n4,1,0,0,1\n;\n1\n;\n0,0,0\n1024,0,0\n1024,0,1024\n1024,1024,1024\n"
    ";\n0,3, 0,0,0, 1,0,0, 2,0,0\n";

// What a platform is read with: its events, sounds and ends, where it is between them and how it
// moves. Its trip to its start takes four seconds and to its end two.
struct SMovingPlatform {
    std::string_view model = kSlab;
    std::string_view to_start_event = "Close";
    std::string_view to_end_event = "Open";
    std::string_view stop_event = "Halt";
    std::string_view start_sound = kEmpty;
    std::string_view stop_sound = kEmpty;
    std::string_view active_sound = kEmpty;
    common::CVector3f start{};
    common::CQuaternion4f turn = kNoTurn;
    common::CVector3f end{};
    EPlatformState state = EPlatformState::kMovingToEnd;
    float param = 0.0F;
    EOneShotState one_shot = EOneShotState::kNo;
    bool rests_in_backdrop = false;
    std::string_view camera_while_moving = kEmpty;
    float goal = 1.0F;
    float rate = 0.5F;
    std::string_view attached = kEmpty;
    bool pushes = false;
};

std::string asText(const common::CVector3f &vector) {
    return std::format("{},{},{}", vector.x, vector.y, vector.z);
}

class CPlatformProcessTest : public engine::CPodFixture {
protected:
    CPlatformProcessTest() {
        crate_.setActorName("Crate");
        classes_.getSet().setCharacters({&hero_});
    }

    // Read, and set up unless the test says.
    void read(const SMovingPlatform &moving, bool set_up = true) {
        givenFile("models\\slab.kfm", std::string(moving.model));
        classes_.getKeyFramedModel().load("slab.kfm");
        const common::CQuaternion4f &turn = moving.turn;
        CTestFieldsArchive archive(
            platform_, CPlatform::kType, 11,
            std::format("\"slab.kfm\"\n\"{}\"\n\"{}\"\n\"{}\"\n\"{}\"\n\"{}\"\n\"{}\"\n\"\"\n"
                        "{}\n{},{},{},{}\n{}\n{},{},{},{}\n{}\n{}\n4\n2\n0\n{}\n0\n{}\n\"{}\"\n0\n"
                        "{}\n{}\n{}\n{}\n0\n1\n",
                        moving.to_start_event, moving.to_end_event, moving.stop_event,
                        moving.start_sound, moving.stop_sound, moving.active_sound,
                        asText(moving.start), turn.w, turn.x, turn.y, turn.z, asText(moving.end),
                        turn.w, turn.x, turn.y, turn.z, static_cast<int>(moving.state),
                        moving.param, static_cast<int>(moving.one_shot),
                        moving.rests_in_backdrop ? 1 : 0, moving.camera_while_moving, moving.goal,
                        moving.rate,
                        moving.attached.empty() ? "0" : std::format("1\n\"{}\"", moving.attached),
                        moving.pushes ? 1 : 0));
        archive.addActor(crate_);
        platform_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        if (set_up) {
            platform_.setup();
        }
    }

    void raise(std::string_view event) {
        ON_CALL(classes_.getEvents(), evaluateCondition(StrEq(event))).WillByDefault(Return(true));
    }

    [[nodiscard]] common::CVector3f where() const {
        return platform_.getLocation().position;
    }

    CTestClasses classes_{dosio_};
    CPlatform platform_{classes_.get()};
    CStandingHero hero_{classes_.get()};
    CTestActor crate_{kTestBaseType};
};

TEST_F(CPlatformProcessTest, AtAnEndItHoldsThereUntilTheOtherEndsEventSetsItOff) {
    read({.end = {.x = 4.0F}, .state = EPlatformState::kAtStart, .param = 0.0F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kAtStart);
    raise("Open");
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToEnd);
    EXPECT_EQ(platform_.getParam(), 0.0F);
    EXPECT_EQ(platform_.getGoalParam(), 1.0F);
    EXPECT_EQ(platform_.getCurrentMovementRate(), 0.5F);
    EXPECT_EQ(where().x, 0.0F);
    read({.end = {.x = 4.0F}, .state = EPlatformState::kAtEnd, .param = 1.0F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kAtEnd);
    raise("Close");
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToStart);
    EXPECT_EQ(platform_.getParam(), 1.0F);
    EXPECT_EQ(platform_.getGoalParam(), 0.0F);
    EXPECT_EQ(platform_.getCurrentMovementRate(), 0.25F);
}

// An end's param is put back on it, and the platform with it.
TEST_F(CPlatformProcessTest, AtAnEndItsParamIsHeldThere) {
    read({.end = {.x = 4.0F}, .state = EPlatformState::kAtEnd, .param = 0.5F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getParam(), 1.0F);
    EXPECT_EQ(where().x, 4.0F);
}

TEST_F(CPlatformProcessTest, StoppedItSetsOffForWhicheverEndsEventIsRaisedTheFarEndFirst) {
    read({.state = EPlatformState::kStopped, .param = 0.5F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kStopped);
    raise("Close");
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToStart);
    read({.state = EPlatformState::kStopped, .param = 0.5F});
    raise("Open");
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToEnd);
}

TEST_F(CPlatformProcessTest, APlatformInAStateOfNoOtherStaysAsItIs) {
    raise("Open");
    raise("Close");
    read({.end = {.x = 4.0F}, .state = static_cast<EPlatformState>(5), .param = 0.5F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), static_cast<EPlatformState>(5));
    EXPECT_EQ(platform_.getParam(), 0.5F);
}

TEST_F(CPlatformProcessTest, MovingItGoesAlongByItsRateAndCarriesWhatIsAttached) {
    common::CVector3f crate_place{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    common::CVector3f crate_turn{.y = 0.5F};
    crate_.setPositionAndOrientation(&crate_place, &crate_turn);
    read({.end = {.x = 4.0F}, .attached = "Crate"});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getParam(), 0.25F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToEnd);
    EXPECT_EQ(where().x, 1.0F);
    EXPECT_FLOAT_EQ(crate_.getLocation().position.x, 2.0F);
    EXPECT_FLOAT_EQ(crate_.getLocation().position.y, 2.0F);
    EXPECT_FLOAT_EQ(crate_.getLocation().position.z, 3.0F);
    EXPECT_FLOAT_EQ(crate_.getOrientation().y, 0.5F);
}

// The rider is left where it is, to move by the platform's move itself.
TEST_F(CPlatformProcessTest, WhatStandsOnItIsGivenItsMoveAndTurn) {
    CTestActor rider{kTestBaseType, classes_.get()};
    common::CVector3f rider_place{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    common::CVector3f rider_turn{.y = 0.5F};
    rider.setPositionAndOrientation(&rider_place, &rider_turn);
    classes_.getSet().setGround(0.0F, &platform_, {.y = 1.0F});
    static_cast<void>(rider.cylinderGroundCheck(1.0F, nullptr));
    CTestActor bystander{kTestBaseType, classes_.get()};
    classes_.getSet().setActors({&bystander, &rider});
    read({.end = {.x = 4.0F}});
    platform_.process(0.5F);
    EXPECT_NEAR(rider.getPlatformPositionDelta().x, 1.0F, 1e-5F);
    EXPECT_NEAR(rider.getPlatformPositionDelta().y, 0.0F, 1e-5F);
    EXPECT_NEAR(rider.getPlatformPositionDelta().z, 0.0F, 1e-5F);
    EXPECT_NEAR(rider.getPlatformOrientationDelta().y, 0.0F, 1e-5F);
    EXPECT_EQ(rider.getLocation().position.x, 1.0F);
    EXPECT_THAT(bystander.getPlatformPositionDelta(), ::testing::FieldsAre(0.0F, 0.0F, 0.0F));
}

TEST_F(CPlatformProcessTest, AStopEventStopsItWhereItIsWithItsStopSound) {
    raise("Halt");
    read({.stop_sound = "halt.wav", .end = {.x = 4.0F}, .param = 0.5F});
    EXPECT_CALL(classes_.getSounds(), playActorSound(&platform_, StrEq("halt.wav"), _));
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kStopped);
    EXPECT_EQ(platform_.getParam(), 0.5F);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getSounds());
    read({.end = {.x = 4.0F}, .state = EPlatformState::kMovingToStart, .param = 0.5F});
    EXPECT_CALL(classes_.getSounds(), playActorSound).Times(0);
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kStopped);
}

// A one-shot that has made its move does nothing more.
TEST_F(CPlatformProcessTest, AOneShotThatHasMovedStaysWhereItIs) {
    raise("Open");
    for (const EOneShotState one_shot : {EOneShotState::kDone, EOneShotState::kDoneInBackground}) {
        read({.state = EPlatformState::kAtStart, .one_shot = one_shot});
        platform_.process(0.5F);
        EXPECT_EQ(platform_.getState(), EPlatformState::kAtStart);
    }
}

// While it moves its active sound is started once, and kept on while it plays; arriving, or with
// none, the handle it holds is killed.
TEST_F(CPlatformProcessTest, ItsActiveSoundPlaysWhileItMoves) {
    constexpr std::uint32_t kHum = 7;
    read({.active_sound = "hum.wav", .end = {.x = 4.0F}, .param = 0.25F});
    EXPECT_CALL(classes_.getSounds(), isSoundPlaying(0)).WillOnce(Return(false));
    EXPECT_CALL(classes_.getSounds(), playTrackedActorSound(&platform_, StrEq("hum.wav"), _))
        .WillOnce(Return(kHum));
    platform_.process(0.5F);
    EXPECT_CALL(classes_.getSounds(), isSoundPlaying(kHum)).WillOnce(Return(true));
    platform_.process(0.5F);
    EXPECT_CALL(classes_.getSounds(), killSound(kHum));
    platform_.process(0.6F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kAtEnd);
    ::testing::Mock::VerifyAndClearExpectations(&classes_.getSounds());
    read({.end = {.x = 4.0F}, .param = 0.25F});
    EXPECT_CALL(classes_.getSounds(), killSound(kHum));
    platform_.process(0.5F);
}

// One that lands on its end still moving holds its param there the next frame, which leaves the
// sound to play on, as the original did.
TEST_F(CPlatformProcessTest, ArrivingRightOnItsEndLeavesItsActiveSoundPlaying) {
    read({.active_sound = "hum.wav", .end = {.x = 4.0F}, .param = 0.75F});
    platform_.process(0.5F);
    EXPECT_CALL(classes_.getSounds(), killSound).Times(0);
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kAtEnd);
}

TEST_F(CPlatformProcessTest, SettingOffForAGoalItPlaysItsStartSound) {
    read({.start_sound = "go.wav", .state = EPlatformState::kStopped, .param = 0.5F});
    EXPECT_CALL(classes_.getSounds(), playTrackedActorSound(&platform_, StrEq("go.wav"), _));
    platform_.startMovement(2.0F, 0.75F);
    EXPECT_EQ(platform_.getGoalParam(), 1.0F);
    EXPECT_EQ(platform_.getCurrentMovementRate(), 0.75F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToEnd);
}

// The goal is compared as given: one below the start, held at it, still sends it that way.
TEST_F(CPlatformProcessTest, AGoalIsHeldFromZeroToOneAndOneAtTheParamLeavesTheState) {
    read({.state = EPlatformState::kStopped, .param = 0.0F});
    platform_.startMovement(-1.0F, 0.5F);
    EXPECT_EQ(platform_.getGoalParam(), 0.0F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToStart);
    read({.state = EPlatformState::kStopped, .param = 0.5F});
    platform_.startMovement(0.5F, 0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kStopped);
}

// The first named that the set has and isn't showing is shown, as it sets off, for 999 seconds.
TEST_F(CPlatformProcessTest, ARestingPlatformShowsItsCameraAsItSetsOff) {
    classes_.getSet().setCameras({"shown", "wanted", "other"}, 0);
    raise("Open");
    read({.state = EPlatformState::kAtStart,
          .rests_in_backdrop = true,
          .camera_while_moving = "missing;shown;wanted;other"});
    platform_.process(0.5F);
    ASSERT_EQ(classes_.getSet().getCameraSwitches().size(), 1U);
    EXPECT_EQ(classes_.getSet().getCameraSwitches()[0].camera_index, 1);
    EXPECT_EQ(classes_.getSet().getCameraSwitches()[0].hold_time, 999.0F);
    read({.state = EPlatformState::kAtStart,
          .rests_in_backdrop = true,
          .camera_while_moving = "missing;other"});
    platform_.process(0.5F);
    ASSERT_EQ(classes_.getSet().getCameraSwitches().size(), 2U);
    EXPECT_EQ(classes_.getSet().getCameraSwitches()[1].camera_index, 2);
}

TEST_F(CPlatformProcessTest, NoCameraIsShownWithoutOneToShowOrUnlessItRests) {
    classes_.getSet().setCameras({"shown"}, 0);
    raise("Open");
    read({.state = EPlatformState::kAtStart,
          .rests_in_backdrop = true,
          .camera_while_moving = "missing;shown"});
    platform_.process(0.5F);
    read({.state = EPlatformState::kAtStart, .camera_while_moving = "shown"});
    classes_.getSet().setCameras({"shown"}, 1);
    platform_.process(0.5F);
    EXPECT_TRUE(classes_.getSet().getCameraSwitches().empty());
}

// Arriving lets the director switch again; stopping short doesn't.
TEST_F(CPlatformProcessTest, ARestingPlatformArrivingClearsTheCameraSwitchCooldown) {
    read({.param = 0.9F, .rests_in_backdrop = true});
    platform_.process(0.5F);
    EXPECT_EQ(classes_.getSet().getCooldownsCleared(), 1);
    read({.param = 0.9F});
    platform_.process(0.5F);
    read({.param = 0.4F, .rests_in_backdrop = true, .goal = 0.5F});
    platform_.process(0.5F);
    EXPECT_EQ(classes_.getSet().getCooldownsCleared(), 1);
}

// Coming down a unit from four above, onto a hero standing under its middle.
SMovingPlatform comingDown() {
    return {.start = {.y = 4.0F}};
}

TEST_F(CPlatformProcessTest, ComingDownOnAHeroItCrushesThem) {
    hero_.placeAt({.x = 2.0F, .z = 2.0F});
    read(comingDown());
    platform_.process(0.5F);
    EXPECT_EQ(where().y, 3.0F);
    EXPECT_THAT(hero_.kills, ElementsAre(static_cast<int>(EDamageType::kCrushed)));
}

TEST_F(CPlatformProcessTest, GoingUpOrPushingItCrushesNoOne) {
    hero_.placeAt({.x = 2.0F, .z = 2.0F});
    read({.start = {.y = 4.0F},
          .state = EPlatformState::kMovingToStart,
          .param = 0.5F,
          .goal = 0.0F});
    platform_.process(0.5F);
    SMovingPlatform pushing = comingDown();
    pushing.pushes = true;
    read(pushing);
    platform_.process(0.5F);
    EXPECT_THAT(hero_.kills, IsEmpty());
}

TEST_F(CPlatformProcessTest, AHeroDeadOrPassedOverOrNotACylinderIsNotCrushed) {
    hero_.placeAt({.x = 2.0F, .z = 2.0F});
    hero_.death_state = EDeathState::DEATH_STATE_DYING;
    read(comingDown());
    platform_.process(0.5F);
    hero_.death_state = EDeathState::DEATH_STATE_ALIVE;
    hero_.ignored = true;
    read(comingDown());
    platform_.process(0.5F);
    hero_.ignored = false;
    hero_.solid = false;
    read(comingDown());
    platform_.process(0.5F);
    EXPECT_THAT(hero_.kills, IsEmpty());
}

// Its cylinder, 0.9 across and from 1.6 to 6 up, must reach into the slab, now from 3 to 7 up.
TEST_F(CPlatformProcessTest, AHeroBesideOrAboveOrWellBelowIsNotCrushed) {
    for (const common::CVector3f place :
         {common::CVector3f{.x = -1.0F, .z = 2.0F}, common::CVector3f{.x = 5.0F, .z = 2.0F},
          common::CVector3f{.x = 2.0F, .z = -1.0F}, common::CVector3f{.x = 2.0F, .z = 5.0F},
          common::CVector3f{.x = 2.0F, .y = -10.0F, .z = 2.0F},
          common::CVector3f{.x = 2.0F, .y = 6.0F, .z = 2.0F}}) {
        hero_.placeAt(place);
        read(comingDown());
        platform_.process(0.5F);
    }
    EXPECT_THAT(hero_.kills, IsEmpty());
}

// Turned off level about x or z, it carries no one; the turn is kept within -pi to pi.
TEST_F(CPlatformProcessTest, APlatformOffLevelCrushesNoOne) {
    hero_.placeAt({.x = 2.0F, .z = 2.0F});
    for (const common::CQuaternion4f turn :
         {common::CQuaternion4f{.w = 0.70710677F, .x = 0.70710677F},
          common::CQuaternion4f{.w = 0.70710677F, .z = 0.70710677F}}) {
        SMovingPlatform tilted = comingDown();
        tilted.turn = turn;
        read(tilted);
        platform_.process(0.5F);
    }
    EXPECT_THAT(hero_.kills, IsEmpty());
}

// On a model with collision triangles, the hero's head must be within a unit under one.
TEST_F(CPlatformProcessTest, OnAModelWithTrianglesOnlyAHeroRightUnderOneIsCrushed) {
    SMovingPlatform underside = comingDown();
    underside.model = kSlabWithUnderside;
    hero_.placeAt({.x = 3.0F, .z = 1.0F});
    read(underside);
    platform_.process(0.5F);
    EXPECT_THAT(hero_.kills, IsEmpty());
    hero_.placeAt({.x = 3.0F, .y = -2.5F, .z = 1.0F});
    read(underside);
    platform_.process(0.5F);
    EXPECT_THAT(hero_.kills, ElementsAre(static_cast<int>(EDamageType::kCrushed)));
}

// Moving a unit along x, so the slab spans 1 to 5 across, it pushes.
SMovingPlatform pushingAlong() {
    return {.end = {.x = 4.0F}, .pushes = true};
}

TEST_F(CPlatformProcessTest, APushingPlatformPutsAHeroAtItsSideClearOfIt) {
    hero_.placeAt({.x = 5.5F, .z = 2.0F});
    read(pushingAlong());
    platform_.process(0.5F);
    EXPECT_FLOAT_EQ(hero_.getLocation().position.x, 5.95F);
    EXPECT_EQ(hero_.getLocation().position.y, 0.0F);
    EXPECT_EQ(hero_.getLocation().position.z, 2.0F);
}

TEST_F(CPlatformProcessTest, APushingPlatformLeavesAHeroOutOfItsReach) {
    for (const common::CVector3f place :
         {common::CVector3f{.x = 5.5F, .y = 4.5F, .z = 2.0F},
          common::CVector3f{.x = 5.5F, .y = -21.0F, .z = 2.0F},
          common::CVector3f{.x = 16.0F, .z = 2.0F}, common::CVector3f{.x = 2.0F, .z = 15.0F},
          common::CVector3f{.x = 5.5F, .y = 3.0F, .z = 2.0F},
          common::CVector3f{.x = 5.5F, .y = -7.0F, .z = 2.0F},
          common::CVector3f{.x = 5.7F, .z = 4.7F}, common::CVector3f{.x = 3.0F, .z = 2.0F}}) {
        hero_.placeAt(place);
        read(pushingAlong());
        platform_.process(0.5F);
        EXPECT_TRUE(hero_.getLocation().position.equals(place));
    }
    hero_.solid = false;
    hero_.placeAt({.x = 5.5F, .z = 2.0F});
    read(pushingAlong());
    platform_.process(0.5F);
    EXPECT_EQ(hero_.getLocation().position.x, 5.5F);
}

TEST_F(CPlatformProcessTest, ItIsMetAsItsModelsMeshByItsTrianglesIfItHasThem) {
    read({});
    SCollisionInfo collision;
    EXPECT_EQ(platform_.getCollisionType(&collision), ECollisionType::kMesh);
    EXPECT_EQ(collision.keyframed_model, nullptr);
    read({.model = kSlabWithUnderside});
    EXPECT_EQ(platform_.getCollisionType(&collision), ECollisionType::kMesh);
    EXPECT_NE(collision.keyframed_model, nullptr);
}

TEST_F(CPlatformProcessTest, AtItsGoalItArrivesAtAnEndOrStopsShortOfOne) {
    read({.end = {.x = 4.0F}, .param = 0.9F, .one_shot = EOneShotState::kYes});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getParam(), 1.0F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kAtEnd);
    EXPECT_EQ(platform_.getOneShotState(), EOneShotState::kDone);
    EXPECT_EQ(where().x, 4.0F);
    read({.end = {.x = 4.0F}, .param = 0.4F, .goal = 0.5F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getParam(), 0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kStopped);
    read(
        {.end = {.x = 4.0F}, .state = EPlatformState::kMovingToStart, .param = 0.5F, .goal = 0.0F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getParam(), 0.25F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kMovingToStart);
    EXPECT_EQ(where().x, 1.0F);
    read(
        {.end = {.x = 4.0F}, .state = EPlatformState::kMovingToStart, .param = 0.1F, .goal = 0.0F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kAtStart);
    EXPECT_EQ(platform_.getOneShotState(), EOneShotState::kNo);
    read(
        {.end = {.x = 4.0F}, .state = EPlatformState::kMovingToStart, .param = 0.6F, .goal = 0.5F});
    platform_.process(0.5F);
    EXPECT_EQ(platform_.getParam(), 0.5F);
    EXPECT_EQ(platform_.getState(), EPlatformState::kStopped);
}

class CPlatformBoundsTest : public engine::CPodFixture {};

TEST_F(CPlatformBoundsTest, ItsBoxIsItsModelsFirstFrames) {
    givenFile("models\\slider1.kfm", oneFrameModel());
    CTestClasses classes{dosio_};
    classes.getKeyFramedModel().load("slider1.kfm");
    CPlatform platform{classes.get()};
    platform.setup();
    CBoundingBox3D box;
    EXPECT_EQ(platform.getBoundingBox(&box), &box);
    expectOneFrameBounds(box);
}

TEST(CPlatform, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CPlatform>);
}

TEST(CPlatform, IsConcrete) {
    static_assert(!std::is_abstract_v<CPlatform>);
}

TEST(CPlatform, Constructors) {
    static_assert(std::is_constructible_v<CPlatform, CActor &>);
}

TEST(CPlatform, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CPlatform::setup), void (CPlatform::*)()>);
    static_assert(std::is_same_v<decltype(&CPlatform::process), void (CPlatform::*)(float)>);
    static_assert(std::is_same_v<decltype(&CPlatform::renderOpaque),
                                 int (CPlatform::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CPlatform::renderBackground),
                                 void (CPlatform::*)(int, const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CPlatform::getBoundingBox),
                                 CBoundingBox3D *(CPlatform::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CPlatform::getCollisionType),
                                 ECollisionType (CPlatform::*)(SCollisionInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CPlatform::getGroundType), EGroundType (CPlatform::*)()>);
    static_assert(
        std::is_same_v<decltype(&CPlatform::getBlockVirtualDirectorFlag), int (CPlatform::*)()>);
    static_assert(std::is_same_v<decltype(&CPlatform::allowBulletHoles), int (CPlatform::*)()>);
    static_assert(std::is_same_v<decltype(&CPlatform::getActorType),
                                 const CDemonActorType &(CPlatform::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CPlatform::archive), void (CPlatform::*)(CActorArchive &)>);
    static_assert(
        std::is_same_v<decltype(&CPlatform::startMovement), void (CPlatform::*)(float, float)>);
    static_assert(
        std::is_same_v<decltype(&CPlatform::attachActor), void (CPlatform::*)(CDemonActor *)>);
}

// How a platform is saved: where it is between its ends, its one-shot state, whether it rests in
// the backdrop between moves, and whether its fog is sampled at its place.
struct SSavedPlatform {
    EPlatformState state = EPlatformState::kAtStart;
    EOneShotState one_shot = EOneShotState::kNo;
    bool rests_in_backdrop = false;
    bool recomputes_fog = false;
    std::string_view to_start_event = "CloseSecretPanel";
    std::string_view to_end_event = "OpenSecretPanel";
    int travel_time_to_start = 2;
    int travel_time_to_end = 2;
    bool plot_as_box = false;
    bool plot_in_shadow = false;
};

class CPlatformBackgroundTest : public CKeyFramedActorFixture {
protected:
    void readPlatform(const SSavedPlatform &saved) {
        CTestFieldsArchive archive(
            platform_, CPlatform::kType, 11,
            std::format(
                "\t\"PANEL.KFM\"    // modelName\n\t\"{}\"    // toStartEvent\n"
                "\t\"{}\"    // toEndEvent\n\t\"\"    // stopEvent\n"
                "\t\"\"    // startSound\n\t\"\"    // stopSound\n"
                "\t\"\"    // activeSound\n\t\"\"    // courseFilename\n"
                "\t0,0,0    // startPos\n\t1,0,0,0    // origOrient\n"
                "\t0,0,0    // endPos\n\t1,0,0,0    // endOrient\n"
                "\t{}    // state\n\t0    // param\n\t{}    // travelTimeToStart\n"
                "\t{}    // travelTimeToEnd\n\t0    // groundType\n\t{}    // oneShot\n"
                "\t0    // blockVirtualDirectorFlag\n"
                "\t{}    // renderInBackgroundWhenNotMovingFlag\n"
                "\t\"\"    // cameraWhileMoving\n\t{}    // plotAsBoxInShadow\n"
                "\t0    // goalParam\n\t0    // currentMovementRate\n\t0    // attachCount\n"
                "\t0    // pushFlag\n\t{}    // recomputeFog\n\t{}    // plotInShadowFlag\n",
                saved.to_start_event, saved.to_end_event, static_cast<int>(saved.state),
                saved.travel_time_to_start, saved.travel_time_to_end,
                static_cast<int>(saved.one_shot), saved.rests_in_backdrop ? 1 : 0,
                saved.plot_as_box ? 1 : 0, saved.recomputes_fog ? 1 : 0,
                saved.plot_in_shadow ? 1 : 0));
        platform_.archive(archive.get());
        ready(platform_);
    }

    void raise(std::string_view event) {
        ON_CALL(set_parts_.events, evaluateCondition(StrEq(event))).WillByDefault(Return(true));
    }

    CPlatform platform_{classes_.get()};
};

// One that rests in the backdrop is drawn there while it stands at an end and no move is raised,
// whatever its one-shot state.
TEST_F(CPlatformBackgroundTest, ARestingPlatformIsDrawnIntoTheBackdrop) {
    readPlatform({.rests_in_backdrop = true});
    platform_.renderBackground(1, render_owners_);
    EXPECT_TRUE(drawn());
    EXPECT_EQ(platform_.getOneShotState(), EOneShotState::kNo);
}

// Nothing goes into a light's map, and a finished one-shot is not marked drawn there.
TEST_F(CPlatformBackgroundTest, TheShadowPassDrawsNoPlatform) {
    demon_renderer_.setShadowPass(1);
    readPlatform({.rests_in_backdrop = true});
    platform_.renderBackground(1, render_owners_);
    EXPECT_FALSE(drawn());
    readPlatform({.one_shot = EOneShotState::kDone});
    platform_.renderBackground(1, render_owners_);
    EXPECT_EQ(platform_.getOneShotState(), EOneShotState::kDone);
    demon_renderer_.setShadowPass(0);
}

TEST_F(CPlatformBackgroundTest, APlatformMovingEitherWayIsLeftOut) {
    for (const EPlatformState state :
         {EPlatformState::kMovingToEnd, EPlatformState::kMovingToStart}) {
        readPlatform({.state = state, .rests_in_backdrop = true});
        platform_.renderBackground(1, render_owners_);
        EXPECT_FALSE(drawn());
    }
}

TEST_F(CPlatformBackgroundTest, APlatformAskedToMoveEitherWayIsLeftOut) {
    for (const std::string_view event : {"OpenSecretPanel", "CloseSecretPanel"}) {
        ::testing::Mock::VerifyAndClear(&set_parts_.events);
        raise(event);
        readPlatform({.state = EPlatformState::kAtEnd, .rests_in_backdrop = true});
        platform_.renderBackground(1, render_owners_);
        EXPECT_FALSE(drawn());
    }
}

// Any other is drawn there only once its one move is done, and from then on.
TEST_F(CPlatformBackgroundTest, AOneShotPlatformThatHasMovedIsDrawnIntoTheBackdrop) {
    for (const EOneShotState one_shot : {EOneShotState::kDone, EOneShotState::kDoneInBackground}) {
        readPlatform({.one_shot = one_shot});
        platform_.renderBackground(1, render_owners_);
        EXPECT_TRUE(drawn());
        EXPECT_EQ(platform_.getOneShotState(), EOneShotState::kDoneInBackground);
    }
}

TEST_F(CPlatformBackgroundTest, APlatformThatHasNotMovedIsLeftOut) {
    for (const EOneShotState one_shot : {EOneShotState::kNo, EOneShotState::kYes}) {
        readPlatform({.one_shot = one_shot});
        platform_.renderBackground(1, render_owners_);
        EXPECT_FALSE(drawn());
        EXPECT_EQ(platform_.getOneShotState(), one_shot);
    }
}

TEST_F(CPlatformBackgroundTest, OutsideItsLayerAPlatformIsLeftOut) {
    readPlatform({.rests_in_backdrop = true});
    platform_.renderBackground(0, render_owners_);
    EXPECT_FALSE(drawn());
}

// Drawing into a light's map, here the screen's rows, all far; what it covers there.
class CPlatformDrawTest : public CPlatformBackgroundTest {
protected:
    static constexpr std::uint32_t kFar = 0xffffffffU;

    void startTheShadowPass() {
        startRenderer();
        pixels_.fill(kFar);
        demon_renderer_.setShadowPass(1);
    }

    [[nodiscard]] std::ptrdiff_t shadowCovered() const {
        return std::ranges::count_if(pixels_, [](std::uint32_t depth) { return depth != kFar; });
    }
};

TEST_F(CPlatformDrawTest, APlatformIsDrawnWithTheOpaqueActors) {
    readPlatform({});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn());
}

TEST_F(CPlatformDrawTest, OutsideTheShadowPassAPlatformPlottedAsABoxIsDrawnAsItsModel) {
    readPlatform({.plot_as_box = true});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn());
}

TEST_F(CPlatformDrawTest, AHiddenPlatformIsNotDrawn) {
    readPlatform({});
    hideEverything();
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

TEST_F(CPlatformDrawTest, OnlyAPlatformThatPlotsInShadowIsDrawnInTheShadowPass) {
    startTheShadowPass();
    readPlatform({});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 0);
    readPlatform({.plot_in_shadow = true});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
}

// Its model's one triangle faces away from the light; the box's near face casts a shadow.
TEST_F(CPlatformDrawTest, InTheShadowPassAPlatformPlottedAsABoxCastsItsBoxsShadow) {
    startTheShadowPass();
    readPlatform({.plot_in_shadow = true});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
    EXPECT_EQ(shadowCovered(), 0);
    readPlatform({.plot_as_box = true, .plot_in_shadow = true});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
    EXPECT_GT(shadowCovered(), 0);
}

// A one-shot done in the backdrop still casts its shadow.
TEST_F(CPlatformDrawTest, AOneShotDrawnIntoTheBackdropIsLeftOutOfTheOpaquePass) {
    readPlatform({.one_shot = EOneShotState::kDoneInBackground, .plot_in_shadow = true});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
    startTheShadowPass();
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
}

// Until it moves again; it still casts its shadow.
TEST_F(CPlatformDrawTest, ARestingPlatformDrawnIntoTheBackdropIsLeftOutOfTheOpaquePass) {
    readPlatform({.rests_in_backdrop = true, .plot_in_shadow = true});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
    platform_.renderBackground(1, render_owners_);
    vertex_buffer_[0].r = kUnlit;
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
    startTheShadowPass();
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
}

// Only one resting there; a moving one is drawn.
TEST_F(CPlatformDrawTest, APlatformNotRestingInTheBackdropIsDrawn) {
    readPlatform({});
    platform_.renderBackground(1, render_owners_);
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
    readPlatform({.state = EPlatformState::kMovingToEnd, .rests_in_backdrop = true});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
}

// Looping for ever, the shorter leg is the way back, left undrawn whichever way it is.
TEST_F(CPlatformDrawTest, ALoopingPlatformIsNotDrawnOnItsShorterLeg) {
    readPlatform({.state = EPlatformState::kMovingToStart,
                  .to_start_event = "TRUE",
                  .to_end_event = "true",
                  .travel_time_to_start = 1});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 0);
    readPlatform({.state = EPlatformState::kMovingToEnd,
                  .to_start_event = "true",
                  .to_end_event = "True",
                  .travel_time_to_end = 1});
    EXPECT_EQ(platform_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

TEST_F(CPlatformDrawTest, ALoopingPlatformIsDrawnOnItsLongerLegAndAtRest) {
    for (const EPlatformState state :
         {EPlatformState::kMovingToStart, EPlatformState::kMovingToEnd, EPlatformState::kAtStart}) {
        readPlatform({.state = state, .to_start_event = "true", .to_end_event = "true"});
        EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
    }
}

TEST_F(CPlatformDrawTest, APlatformNotLoopingForEverIsDrawnOnEitherLeg) {
    for (const std::pair<std::string_view, std::string_view> events :
         {std::pair<std::string_view, std::string_view>{"Go", "true"},
          std::pair<std::string_view, std::string_view>{"true", "Go"}}) {
        readPlatform({.state = EPlatformState::kMovingToStart,
                      .to_start_event = events.first,
                      .to_end_event = events.second,
                      .travel_time_to_start = 1});
        EXPECT_EQ(platform_.renderOpaque(render_owners_), 1);
    }
}

// Its draw lit per pixel through the fog at its place is not ported; hidden, it isn't reached.
TEST_F(CPlatformBackgroundTest, APlatformWhoseFogIsSampledQuitsWhenSeen) {
    readPlatform({.rests_in_backdrop = true, .recomputes_fog = true});
    hideEverything();
    platform_.renderBackground(1, render_owners_);
    EXPECT_FALSE(drawn());
    depths_.fill(kFarthest);
    EXPECT_THAT([this] { platform_.renderBackground(1, render_owners_); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CPlatform::renderBackground's per-pixel lit draw is not ported yet")));
}

} // namespace
} // namespace nocturne::core
