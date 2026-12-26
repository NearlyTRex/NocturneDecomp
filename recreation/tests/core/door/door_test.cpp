#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/actor/groundtype.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/event/rulelist.h"
#include "core/oneshotstate.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::ElementsAre;
using ::testing::IsEmpty;

TEST(CDoor, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CDoor>);
}

TEST(CDoor, ItsRecordIsVersion11UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CDoor::kType.class_name, "CDoor");
    EXPECT_EQ(CDoor::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CDoor::kType.latest_version, 11);
    EXPECT_EQ(CDoor::kType.name_hash, hashClassName("CDoor"));
    ASSERT_NE(CDoor::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CDoor::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CDoor::kType);
}

TEST(CDoor, ADoorIsAClosedChurchDoorThatSwingsFromItsRightOnTheDefaultEvents) {
    CTestClasses classes;
    CDoor door{classes.get()};
    EXPECT_EQ(door.getModel().getModelName(), "churchd01.kfm");
    EXPECT_EQ(door.getDoorType(), EDoorType::kSwing);
    EXPECT_EQ(door.getDoorSide(), EDoorSide::kRight);
    EXPECT_EQ(door.getDoorState(), EDoorState::kClosed);
    EXPECT_EQ(door.getDoorSwing(), EDoorSwing::kClockwise);
    EXPECT_EQ(door.getOpenEvent(), "defaultDoorOpen");
    EXPECT_EQ(door.getCloseEvent(), "defaultDoorClose");
    EXPECT_EQ(door.getOpenSound(), "");
    EXPECT_EQ(door.getLockedSound(), "door-locked.wav");
    EXPECT_EQ(door.getKeyMask(), 0);
    EXPECT_EQ(door.getParam(), 0.0F);
    EXPECT_EQ(door.getMaxParam(), 1.0F);
    EXPECT_EQ(door.getOpenSpeed(), 1.0F);
    EXPECT_EQ(door.getCloseSpeed(), 1.0F);
    EXPECT_EQ(door.getGroundType(), EGroundType::kDefault);
    EXPECT_EQ(door.getOneShotState(), EOneShotState::kNo);
    EXPECT_THAT(door.getOpenRules().getRules(), IsEmpty());
    EXPECT_EQ(door.getBlockVirtualDirectorFlag(), 1);
    EXPECT_FALSE(door.isPlottedAsBoxInShadow());
    EXPECT_EQ(door.getAllowedSides(), EDoorOpenSides::kBoth);
    EXPECT_EQ(door.allowBulletHoles(), 1);
    EXPECT_EQ(door.getSwingRange(), 0.0F);
}

TEST(CDoor, TheSwingRangeIsSet) {
    CTestClasses classes;
    CDoor door{classes.get()};
    door.setSwingRange(1.5F);
    EXPECT_EQ(door.getSwingRange(), 1.5F);
}

// The office door of HQ-ACT1.MSN, but with a rule, the other sides and a key.
constexpr std::string_view kLatestDoor = "\t\"OFFICEDOOR.KFM\"    // modelName\n"
                                         "\t2    // doorType\n"
                                         "\t0    // doorSide\n"
                                         "\t2    // doorState\n"
                                         "\t1    // doorSwing\n"
                                         "\t\"HQDoor0Open\"    // openEvent\n"
                                         "\t\"HQDoor0Close\"    // closeEvent\n"
                                         "\t\"door-open2.wav\"    // openSound\n"
                                         "\t\"shut.wav\"    // closeSound\n"
                                         "\t4    // keyMask\n"
                                         "\t33.9524,1,35.6566    // origPos\n"
                                         "\t0,0.0230573,0    // origOrient\n"
                                         "\t0.5    // param\n"
                                         "\t2    // maxParam\n"
                                         "\t3    // openSpeed\n"
                                         "\t4    // closeSpeed\n"
                                         "\t7    // groundType\n"
                                         "\t\"Opened\"    // eventToTriggerWhenOpen\n"
                                         "\t\"Closed\"    // eventToTriggerWhenClosed\n"
                                         "\t1    // oneShot\n"
                                         "\t{ // openRules\n"
                                         "\t\t1 // ruleCount\n"
                                         "\t\t\"@unlocked\" => \"OpenIt\"\n"
                                         "\t}\n"
                                         "\t0    // blockVirtualDirectorFlag\n"
                                         "\t1    // plotAsBoxInShadow\n"
                                         "\t1    // allowedSides\n"
                                         "\t0    // allowBulletHoles\n"
                                         "\t\"rattle.wav\"    // lockedSound\n";

TEST(CDoor, SettingUpFindsTheModelAndNamesTheDefaultEventsAfterTheDoor) {
    CTestClasses classes;
    CDoor door{classes.get()};
    door.setActorName("HQDoor3");
    EXPECT_CALL(classes.getKeyFramedModels(), loadModel(::testing::StrEq("churchd01.kfm")))
        .WillOnce(::testing::ReturnRef(classes.getKeyFramedModel()));
    door.setup();
    EXPECT_EQ(door.getOpenEvent(), "HQDoor3Open");
    EXPECT_EQ(door.getCloseEvent(), "HQDoor3Close");
}

TEST(CDoor, EventsAFileNamedAreKept) {
    CTestClasses classes;
    CDoor door{classes.get()};
    CTestFieldsArchive archive(door, CDoor::kType, 11, kLatestDoor);
    door.archive(archive.get());
    door.setup();
    EXPECT_EQ(door.getOpenEvent(), "HQDoor0Open");
    EXPECT_EQ(door.getCloseEvent(), "HQDoor0Close");
}

TEST(CDoor, ADoorIsReadWithItsRulesAndLockedSound) {
    CTestClasses classes;
    CDoor door{classes.get()};
    CTestFieldsArchive archive(door, CDoor::kType, 11, kLatestDoor);
    door.archive(archive.get());
    EXPECT_EQ(door.getLocation().area_id, CTestFieldsArchive::kArea);
    EXPECT_EQ(door.getModel().getModelName(), "OFFICEDOOR.KFM");
    EXPECT_EQ(door.getDoorType(), EDoorType::kSlide);
    EXPECT_EQ(door.getDoorSide(), EDoorSide::kLeft);
    EXPECT_EQ(door.getDoorState(), EDoorState::kOpen);
    EXPECT_EQ(door.getDoorSwing(), EDoorSwing::kCounterClockwise);
    EXPECT_EQ(door.getOpenEvent(), "HQDoor0Open");
    EXPECT_EQ(door.getCloseEvent(), "HQDoor0Close");
    EXPECT_EQ(door.getOpenSound(), "door-open2.wav");
    EXPECT_EQ(door.getCloseSound(), "shut.wav");
    EXPECT_EQ(door.getKeyMask(), 4);
    EXPECT_EQ(door.getOriginalPosition().y, 1.0F);
    EXPECT_EQ(door.getOriginalOrientation().y, 0.0230573F);
    EXPECT_EQ(door.getParam(), 0.5F);
    EXPECT_EQ(door.getMaxParam(), 2.0F);
    EXPECT_EQ(door.getOpenSpeed(), 3.0F);
    EXPECT_EQ(door.getCloseSpeed(), 4.0F);
    EXPECT_EQ(door.getGroundType(), EGroundType::kWood);
    EXPECT_EQ(door.getEventWhenOpen(), "Opened");
    EXPECT_EQ(door.getEventWhenClosed(), "Closed");
    EXPECT_EQ(door.getOneShotState(), EOneShotState::kYes);
    EXPECT_THAT(door.getOpenRules().getRules(),
                ElementsAre(SRule{.condition = "@unlocked", .event = "OpenIt"}));
    EXPECT_EQ(door.getBlockVirtualDirectorFlag(), 0);
    EXPECT_TRUE(door.isPlottedAsBoxInShadow());
    EXPECT_EQ(door.getAllowedSides(), EDoorOpenSides::kPositiveZ);
    EXPECT_EQ(door.allowBulletHoles(), 0);
    EXPECT_EQ(door.getLockedSound(), "rattle.wav");
    EXPECT_TRUE(archive.isFinished());
}

// A saved door that has opened keeps how far it has got, not only that it opens once.
TEST(CDoor, ADoneOneShotIsReadBackDone) {
    CTestClasses classes;
    CDoor door{classes.get()};
    std::string saved{kLatestDoor};
    const std::string_view read_once = "\t1    // oneShot\n";
    saved.replace(saved.find(read_once), read_once.size(), "\t2    // oneShot\n");
    CTestFieldsArchive archive(door, CDoor::kType, 11, saved);
    door.archive(archive.get());
    EXPECT_EQ(door.getOneShotState(), EOneShotState::kDone);
}

// A door read as saved with its one-shot state, plotted as a box in the shadow pass or not.
class CDoorBackgroundTest : public CKeyFramedActorFixture {
protected:
    static constexpr std::uint32_t kFar = 0xffffffffU;

    void readDoor(EOneShotState one_shot, bool plot_as_box = true) {
        std::string saved{kLatestDoor};
        const std::string_view read_once = "\t1    // oneShot\n";
        saved.replace(saved.find(read_once), read_once.size(),
                      std::format("\t{}    // oneShot\n", static_cast<int>(one_shot)));
        const std::string_view as_box = "\t1    // plotAsBoxInShadow\n";
        saved.replace(saved.find(as_box), as_box.size(),
                      std::format("\t{}    // plotAsBoxInShadow\n", plot_as_box ? 1 : 0));
        CTestFieldsArchive archive(door_, CDoor::kType, 11, saved);
        door_.archive(archive.get());
        ready(door_);
    }

    // Drawing into a light's map, here the screen's rows, all far.
    void startTheShadowPass() {
        startRenderer();
        pixels_.fill(kFar);
        demon_renderer_.setShadowPass(1);
    }

    // How much of the light's map its shadow covers.
    [[nodiscard]] std::ptrdiff_t shadowCovered(bool plot_as_box) {
        readDoor(EOneShotState::kNo, plot_as_box);
        startTheShadowPass();
        EXPECT_EQ(door_.renderOpaque(render_owners_), 1);
        return std::ranges::count_if(pixels_, [](std::uint32_t depth) { return depth != kFar; });
    }

    CDoor door_{classes_.get()};
};

TEST_F(CDoorBackgroundTest, ADoorIsDrawnWithTheOpaqueActors) {
    for (const EOneShotState one_shot :
         {EOneShotState::kNo, EOneShotState::kYes, EOneShotState::kDone}) {
        readDoor(one_shot);
        EXPECT_EQ(door_.renderOpaque(render_owners_), 1);
        EXPECT_TRUE(drawn());
    }
}

TEST_F(CDoorBackgroundTest, ADoorDrawnIntoTheBackdropIsLeftOutOfTheOpaquePass) {
    readDoor(EOneShotState::kDoneInBackground);
    EXPECT_EQ(door_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

TEST_F(CDoorBackgroundTest, AHiddenDoorIsLeftOutOfTheOpaquePass) {
    readDoor(EOneShotState::kNo);
    hideEverything();
    EXPECT_EQ(door_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

// The model's one triangle faces away from the light and is culled by its winding; the box's faces
// are culled only by their planes, so its near face casts a shadow.
TEST_F(CDoorBackgroundTest, InTheShadowPassADoorPlottedAsABoxCastsItsBoxsShadow) {
    EXPECT_EQ(shadowCovered(false), 0);
    EXPECT_GT(shadowCovered(true), 0);
}

// Only a one-shot door that has moved is drawn into the backdrop, and only in its layer.
TEST_F(CDoorBackgroundTest, AOneShotDoorThatHasMovedIsDrawnIntoTheBackdrop) {
    readDoor(EOneShotState::kDone);
    door_.renderBackground(1, render_owners_);
    EXPECT_TRUE(drawn());
    EXPECT_EQ(door_.getOneShotState(), EOneShotState::kDoneInBackground);
}

TEST_F(CDoorBackgroundTest, ADoorDrawnIntoTheBackdropIsDrawnAgain) {
    readDoor(EOneShotState::kDoneInBackground);
    door_.renderBackground(1, render_owners_);
    EXPECT_TRUE(drawn());
}

TEST_F(CDoorBackgroundTest, ADoorThatHasNotMovedIsLeftOut) {
    for (const EOneShotState one_shot : {EOneShotState::kNo, EOneShotState::kYes}) {
        readDoor(one_shot);
        door_.renderBackground(1, render_owners_);
        EXPECT_FALSE(drawn());
        EXPECT_EQ(door_.getOneShotState(), one_shot);
    }
}

TEST_F(CDoorBackgroundTest, OutsideItsLayerADoorIsLeftOut) {
    readDoor(EOneShotState::kDone);
    door_.renderBackground(0, render_owners_);
    EXPECT_FALSE(drawn());
    EXPECT_EQ(door_.getOneShotState(), EOneShotState::kDone);
}

// Marked done in the backdrop even when its box is hidden.
TEST_F(CDoorBackgroundTest, AHiddenDoorIsNotDrawn) {
    readDoor(EOneShotState::kDone);
    hideEverything();
    door_.renderBackground(1, render_owners_);
    EXPECT_FALSE(drawn());
    EXPECT_EQ(door_.getOneShotState(), EOneShotState::kDoneInBackground);
}

// The saved sliding door, its fields changed as each test reads it: it travels 2 in 3 seconds
// opening and 4 closing.
class CDoorProcessTest : public CKeyFramedActorFixture {
protected:
    // The saved door with the named field's value changed.
    void given(std::string_view field, std::string_view value) {
        const std::string comment = std::format("    // {}\n", field);
        const std::size_t end = saved_.find(comment);
        const std::size_t start = saved_.rfind('\t', end) + 1;
        saved_.replace(start, end - start, value);
    }

    void readDoor() {
        CTestFieldsArchive archive(door_, CDoor::kType, 11, saved_);
        door_.archive(archive.get());
        ready(door_);
    }

    void readDoor(EDoorState state, std::string_view param) {
        given("doorState", std::format("{}", static_cast<int>(state)));
        given("param", param);
        readDoor();
    }

    [[nodiscard]] MockEventConditions &events() {
        return classes_.getEvents();
    }

    [[nodiscard]] const CFakeActorSet &set() {
        return classes_.getSet();
    }

    std::string saved_{kLatestDoor};
    CDoor door_{classes_.get()};
};

TEST_F(CDoorProcessTest, AClosedDoorStartsOpeningOnceItsOpenConditionHoldsAndClearsItsShadow) {
    readDoor(EDoorState::kClosed, "0.5");
    EXPECT_CALL(events(), evaluateCondition(::testing::StrEq("HQDoor0Open")))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(events(), executeCommands(::testing::_)).Times(0);
    door_.process(1.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpening);
    EXPECT_EQ(door_.getParam(), 0.0F);
    EXPECT_THAT(set().getTransferred(), ElementsAre(&door_));
}

TEST_F(CDoorProcessTest, ADoorStartingToOpenSoundsWhereItIs) {
    readDoor(EDoorState::kClosed, "0.5");
    EXPECT_CALL(events(), evaluateCondition(::testing::StrEq("HQDoor0Open")))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(classes_.getSounds(),
                playActorSound(&door_, ::testing::StrEq("door-open2.wav"), _));
    door_.process(1.0F);
}

TEST_F(CDoorProcessTest, ADoorStartingToCloseSoundsWhereItIs) {
    readDoor(EDoorState::kOpen, "0.5");
    EXPECT_CALL(events(), evaluateCondition(::testing::StrEq("HQDoor0Close")))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(classes_.getSounds(), playActorSound(&door_, ::testing::StrEq("shut.wav"), _));
    door_.process(1.0F);
}

TEST_F(CDoorProcessTest, ADoorWithoutSoundsMovesSilently) {
    given("openSound", "\"\"");
    given("closeSound", "\"\"");
    given("oneShot", "0");
    readDoor(EDoorState::kClosed, "0.5");
    ON_CALL(events(), evaluateCondition).WillByDefault(::testing::Return(true));
    EXPECT_CALL(classes_.getSounds(), playActorSound).Times(0);
    door_.process(1.0F);
    door_.process(10.0F);
    door_.process(1.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kClosing);
}

TEST_F(CDoorProcessTest, AClosedDoorStaysShutRunningItsClosedCommands) {
    readDoor(EDoorState::kClosed, "0.5");
    EXPECT_CALL(events(), executeCommands(::testing::StrEq("Closed")));
    door_.process(1.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kClosed);
    EXPECT_EQ(door_.getParam(), 0.0F);
    EXPECT_THAT(set().getTransferred(), IsEmpty());
}

TEST_F(CDoorProcessTest, AClosedDoorWithoutClosedCommandsRunsNone) {
    given("eventToTriggerWhenClosed", "\"\"");
    readDoor(EDoorState::kClosed, "0");
    EXPECT_CALL(events(), executeCommands(::testing::_)).Times(0);
    door_.process(1.0F);
}

TEST_F(CDoorProcessTest, AnOpeningDoorMovesItsTravelOverItsOpenSpeed) {
    readDoor(EDoorState::kOpening, "0.5");
    EXPECT_CALL(events(), executeCommands(::testing::_)).Times(0);
    door_.process(0.75F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpening);
    EXPECT_EQ(door_.getParam(), 1.0F);
}

// Only past its travel is it open.
TEST_F(CDoorProcessTest, AnOpeningDoorAtItsTravelIsStillOpening) {
    readDoor(EDoorState::kOpening, "1");
    door_.process(1.5F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpening);
    EXPECT_EQ(door_.getParam(), 2.0F);
}

// Done, the one-shot door moves no more.
TEST_F(CDoorProcessTest, AnOpeningDoorPastItsTravelIsOpenRunningItsOpenCommands) {
    readDoor(EDoorState::kOpening, "1.5");
    EXPECT_CALL(events(), executeCommands(::testing::StrEq("Opened")));
    door_.process(1.5F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpen);
    EXPECT_EQ(door_.getParam(), 2.0F);
    EXPECT_EQ(door_.getOneShotState(), EOneShotState::kDone);
}

TEST_F(CDoorProcessTest, ADoneOneShotDoorStaysWhereItIs) {
    given("oneShot", "2");
    readDoor(EDoorState::kOpening, "1.5");
    EXPECT_CALL(events(), evaluateCondition(::testing::_)).Times(0);
    EXPECT_CALL(events(), executeCommands(::testing::_)).Times(0);
    door_.process(1.5F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpening);
    EXPECT_EQ(door_.getParam(), 1.5F);
}

TEST_F(CDoorProcessTest, ADoorThatIsNotOneShotStaysSoOnceOpen) {
    given("oneShot", "0");
    readDoor(EDoorState::kOpening, "1.5");
    door_.process(1.5F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpen);
    EXPECT_EQ(door_.getOneShotState(), EOneShotState::kNo);
}

// A travel below 0 opens downward, to it.
TEST_F(CDoorProcessTest, ADoorWithANegativeTravelOpensDownToIt) {
    given("maxParam", "-2");
    readDoor(EDoorState::kOpening, "-0.5");
    door_.process(0.75F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpening);
    EXPECT_EQ(door_.getParam(), -1.0F);
    door_.process(1.8F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpen);
    EXPECT_EQ(door_.getParam(), -2.0F);
}

TEST_F(CDoorProcessTest, AnOpenDoorStartsClosingOnceItsCloseConditionHolds) {
    readDoor(EDoorState::kOpen, "0.5");
    EXPECT_CALL(events(), evaluateCondition(::testing::StrEq("HQDoor0Close")))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(events(), executeCommands(::testing::_)).Times(0);
    door_.process(1.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kClosing);
    EXPECT_EQ(door_.getParam(), 2.0F);
}

TEST_F(CDoorProcessTest, AnOpenDoorStaysOpenRunningItsOpenCommands) {
    readDoor(EDoorState::kOpen, "0.5");
    EXPECT_CALL(events(), executeCommands(::testing::StrEq("Opened")));
    door_.process(1.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kOpen);
    EXPECT_EQ(door_.getParam(), 2.0F);
}

TEST_F(CDoorProcessTest, AnOpenDoorWithoutOpenCommandsRunsNone) {
    given("eventToTriggerWhenOpen", "\"\"");
    readDoor(EDoorState::kOpen, "2");
    EXPECT_CALL(events(), executeCommands(::testing::_)).Times(0);
    door_.process(1.0F);
}

TEST_F(CDoorProcessTest, AClosingDoorMovesItsTravelOverItsCloseSpeed) {
    readDoor(EDoorState::kClosing, "1");
    door_.process(1.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kClosing);
    EXPECT_EQ(door_.getParam(), 0.5F);
    EXPECT_THAT(set().getCast(), IsEmpty());
}

TEST_F(CDoorProcessTest, AClosingDoorPastShutIsClosedCastingItsShadow) {
    readDoor(EDoorState::kClosing, "1");
    EXPECT_CALL(events(), executeCommands(::testing::StrEq("Closed")));
    door_.process(3.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kClosed);
    EXPECT_EQ(door_.getParam(), 0.0F);
    EXPECT_EQ(door_.getOneShotState(), EOneShotState::kDone);
    EXPECT_THAT(set().getCast(), ElementsAre(&door_));
}

TEST_F(CDoorProcessTest, ADoorWithANegativeTravelClosesUpToShut) {
    given("maxParam", "-2");
    readDoor(EDoorState::kClosing, "-1");
    door_.process(1.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kClosing);
    EXPECT_EQ(door_.getParam(), -0.5F);
    door_.process(2.0F);
    EXPECT_EQ(door_.getDoorState(), EDoorState::kClosed);
    EXPECT_EQ(door_.getParam(), 0.0F);
}

// A state the file gave that no door has moves it nowhere, as the original's switch passes it by.
TEST_F(CDoorProcessTest, ADoorInAnUnknownStateStaysWhereItIs) {
    given("doorState", "4");
    given("param", "0.5");
    readDoor();
    EXPECT_CALL(events(), evaluateCondition(::testing::_)).Times(0);
    EXPECT_CALL(events(), executeCommands(::testing::_)).Times(0);
    door_.process(1.0F);
    EXPECT_EQ(door_.getParam(), 0.5F);
}

// A door of the type that stays where it is, turned as it was saved, and its open place found.
class CDoorStandTest : public CDoorProcessTest {
protected:
    void placeDoor(EDoorType type) {
        given("doorType", std::format("{}", static_cast<int>(type)));
        given("doorState", "4");
        readDoor();
        door_.process(0.0F);
    }

    // Where to stand to open it from the place, the direction given.
    common::CVector3f standFrom(common::CVector3f place, common::CVector3f direction) {
        common::CVector3f out{.x = -1.0F, .y = -1.0F, .z = -1.0F};
        EXPECT_EQ(door_.getOpenStandPos(&out, &direction, &place), &out);
        return out;
    }

    // The place the distance in front of the door, or behind it.
    common::CVector3f ahead(float distance) {
        common::CVector3f local{.z = distance};
        common::CVector3f place;
        door_.localToWorldPoint(&place, &local);
        return place;
    }

    // Where it is reached for, the direction turned with the door added, at the door's height.
    common::CVector3f expected(common::CVector3f direction, float side) {
        common::CVector3f turned;
        door_.transformVector(&turned, &direction);
        const common::CVector3f &open = door_.getOpenPosition();
        return {.x = open.x + (side * turned.x),
                .y = door_.getLocation().position.y,
                .z = open.z + (side * turned.z)};
    }

    static void expectAt(const common::CVector3f &stand, const common::CVector3f &place) {
        EXPECT_FLOAT_EQ(stand.x, place.x);
        EXPECT_FLOAT_EQ(stand.y, place.y);
        EXPECT_FLOAT_EQ(stand.z, place.z);
    }

    static constexpr common::CVector3f kDirection{.x = 1.0F, .y = 3.0F, .z = 2.0F};
    static constexpr common::CVector3f kBackward{.x = -1.0F, .y = -3.0F, .z = -2.0F};
};

TEST_F(CDoorStandTest, InFrontOfAMovingDoorTheDirectionIsAdded) {
    for (const EDoorType type : {EDoorType::kSwing, EDoorType::kVertical, EDoorType::kSlide}) {
        placeDoor(type);
        expectAt(standFrom(ahead(5.0F), kDirection), expected(kDirection, 1.0F));
    }
}

TEST_F(CDoorStandTest, BehindOrLevelWithAMovingDoorTheDirectionIsTakenOff) {
    for (const EDoorType type : {EDoorType::kSwing, EDoorType::kVertical, EDoorType::kSlide}) {
        placeDoor(type);
        expectAt(standFrom(ahead(-5.0F), kDirection), expected(kDirection, -1.0F));
        expectAt(standFrom(ahead(0.0F), kDirection), expected(kDirection, -1.0F));
    }
}

// A direction along -z is turned round first.
TEST_F(CDoorStandTest, ADirectionBackwardIsTurnedRound) {
    placeDoor(EDoorType::kSlide);
    expectAt(standFrom(ahead(5.0F), kBackward), expected(kDirection, 1.0F));
}

TEST_F(CDoorStandTest, ATiltingDoorIsOpenedFromWhereItIsReachedFor) {
    placeDoor(EDoorType::kTilt);
    const common::CVector3f &open = door_.getOpenPosition();
    expectAt(standFrom(ahead(5.0F), kDirection),
             {.x = open.x, .y = door_.getLocation().position.y, .z = open.z});
}

TEST_F(CDoorStandTest, ADoorOfNoKnownTypeIsFatal) {
    given("doorType", "7");
    readDoor();
    EXPECT_THAT([&] { static_cast<void>(standFrom(ahead(5.0F), kDirection)); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CDoor::getOpenStandPos - invalid doorType")));
}

// Opened, the door runs what its open event says.
TEST_F(CDoorProcessTest, OpenedItRunsItsOpenEvent) {
    readDoor();
    EXPECT_CALL(events(), executeCommands(::testing::StrEq("HQDoor0Open")));
    door_.onOpened();
}

// The fields every version has, up to the speeds.
constexpr std::string_view kFirstDoor = "\"d.kfm\"\n1\n1\n0\n0\n\"o\"\n\"c\"\n\"\"\n\"\"\n0\n"
                                        "1,2,3\n0,0,0\n0\n1\n1\n1\n";

TEST(CDoor, AVersionOneDoorHasOnlyTheFieldsUpToItsSpeeds) {
    CTestClasses classes;
    CDoor door{classes.get()};
    CTestFieldsArchive archive(door, CDoor::kType, 1, kFirstDoor);
    door.archive(archive.get());
    EXPECT_EQ(door.getOriginalPosition().z, 3.0F);
    EXPECT_EQ(door.getGroundType(), EGroundType::kDefault);
    EXPECT_EQ(door.getLockedSound(), "door-locked.wav");
    EXPECT_TRUE(archive.isFinished());
}

// Versions 5 and 6 held one event the script ran, which becomes a rule that always holds.
TEST(CDoor, AnOldDoorsScriptEventIsARuleThatAlwaysHolds) {
    CTestClasses classes;
    CDoor door{classes.get()};
    CTestFieldsArchive archive(door, CDoor::kType, 6,
                               std::string(kFirstDoor) +
                                   "3\n\"\"\n\"\"\n0\n\"OpenVault\"\n0 // blockVirtualDirector\n");
    door.archive(archive.get());
    EXPECT_EQ(door.getGroundType(), EGroundType::kDirt);
    EXPECT_THAT(door.getOpenRules().getRules(),
                ElementsAre(SRule{.condition = "true", .event = "OpenVault"}));
    EXPECT_EQ(door.getBlockVirtualDirectorFlag(), 0);
    EXPECT_FALSE(door.isPlottedAsBoxInShadow());
    EXPECT_TRUE(archive.isFinished());
}

TEST(CDoor, AnOldDoorWithoutAScriptEventHasNoRules) {
    CTestClasses classes;
    CDoor door{classes.get()};
    CTestFieldsArchive archive(door, CDoor::kType, 5,
                               std::string(kFirstDoor) + "0\n\"\"\n\"\"\n0\n\"\"\n");
    door.archive(archive.get());
    EXPECT_THAT(door.getOpenRules().getRules(), IsEmpty());
    EXPECT_EQ(door.getBlockVirtualDirectorFlag(), 1);
    EXPECT_TRUE(archive.isFinished());
}

TEST(CDoor, ADoorWhoseModelHasNoTrianglesIsMetAsItsBox) {
    CTestClasses classes;
    CDoor door{classes.get()};
    door.setup();
    SCollisionInfo collision_info;
    EXPECT_EQ(door.getCollisionType(&collision_info), ECollisionType::kMesh);
    EXPECT_EQ(collision_info.keyframed_model, nullptr);
}

TEST_F(CDoorBackgroundTest, ADoorIsMetAsItsModelsTriangles) {
    readDoor(EOneShotState::kNo);
    SCollisionInfo collision_info;
    EXPECT_EQ(door_.getCollisionType(&collision_info), ECollisionType::kMesh);
    EXPECT_EQ(collision_info.keyframed_model, &door_.getModel());
}

TEST(CDoor, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CDoor>);
}

TEST(CDoor, IsConcrete) {
    static_assert(!std::is_abstract_v<CDoor>);
}

TEST(CDoor, Constructors) {
    static_assert(std::is_constructible_v<CDoor, CActor &>);
}

TEST(CDoor, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CDoor::setup), void (CDoor::*)()>);
    static_assert(std::is_same_v<decltype(&CDoor::process), void (CDoor::*)(float)>);
    static_assert(
        std::is_same_v<decltype(&CDoor::renderOpaque), int (CDoor::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CDoor::renderBackground),
                                 void (CDoor::*)(int, const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CDoor::getBoundingBox),
                                 CBoundingBox3D *(CDoor::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CDoor::getCollisionType),
                                 ECollisionType (CDoor::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CDoor::getGroundType), EGroundType (CDoor::*)()>);
    static_assert(std::is_same_v<decltype(&CDoor::getBlockVirtualDirectorFlag), int (CDoor::*)()>);
    static_assert(std::is_same_v<decltype(&CDoor::allowBulletHoles), int (CDoor::*)()>);
    static_assert(
        std::is_same_v<decltype(&CDoor::updateCollisionData), void (CDoor::*)(CDemonSet &)>);
    static_assert(
        std::is_same_v<decltype(&CDoor::getActorType), const CDemonActorType &(CDoor::*)() const>);
    static_assert(std::is_same_v<decltype(&CDoor::archive), void (CDoor::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CDoor::onOpened), void (CDoor::*)()>);
    static_assert(std::is_same_v<decltype(&CDoor::setSwingRange), void (CDoor::*)(float)>);
    static_assert(
        std::is_same_v<decltype(&CDoor::getOpenStandPos),
                       common::CVector3f *(CDoor::*)(common::CVector3f *, common::CVector3f *,
                                                     common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDoor::getMoveType), EDoorMove (CDoor::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CDoor::onLocked), void (CDoor::*)()>);
}

} // namespace
} // namespace nocturne::core
