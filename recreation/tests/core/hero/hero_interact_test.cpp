#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/boxactor/boxactor.h"
#include "core/charactr/character.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/game/game.h"
#include "core/lever/lever.h"
#include "core/lever/levertype.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/reachableactors.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;

constexpr std::string_view kUnlockedRule = R"("unlocked" => "RuleRan")";

// An actor as near the action button as the test says, which takes it or not, counting its uses.
class CUsedActor : public CTestActor {
public:
    explicit CUsedActor(float distance) : CTestActor(kTestBaseType), distance_(distance) {}

    float evaluateTriggerCondition(CDemonActor *querying_actor,
                                   common::CVector3f *query_position) override {
        asked_by = querying_actor;
        asked_at = *query_position;
        return distance_;
    }

    int processActionButton() override {
        ++uses;
        return takes_button;
    }

    CDemonActor *asked_by = nullptr;
    common::CVector3f asked_at;
    int uses = 0;
    int takes_button = 1;

private:
    float distance_;
};

// A hero at the origin, facing along z, fire pressed, with a door, two levers and a box to put in
// front of it.
class CHeroInteractTest : public CKeyFramedActorFixture {
protected:
    CHeroInteractTest() {
        hero_.updateOrientationMatrix();
        fire() = true;
    }

    [[nodiscard]] bool &fire() {
        return hero_.getPlayerInput().action_state.fire;
    }

    [[nodiscard]] CFakeActorSet &set() {
        return classes_.getSet();
    }

    void expectRuns(std::string_view commands, int times = 1) {
        EXPECT_CALL(classes_.getEvents(), executeCommands(commands)).Times(times);
    }

    void expectRunsNothing() {
        EXPECT_CALL(classes_.getEvents(), executeCommands(_)).Times(0);
    }

    // The character's event when talked to, and the actor named "Crate" in its right hand or not.
    void readCharacter(CCharacter &character, std::string_view talk_event, bool carrying = false) {
        CTestFieldsArchive archive(
            character, CCharacter::kType, 3,
            std::format("100\n{}\"{}\"\n", carrying ? "1\n1\n\"Crate\"\n" : "0\n", talk_event));
        archive.addActor(crate_);
        character.CCharacter::archive(archive.get());
    }

    [[nodiscard]] EDoorMove opens(const SDoorFields &fields) {
        placeDoor(door_, fields);
        set().setActors({&crate_, &door_});
        return hero_.tryOpenNearbyDoor();
    }

    [[nodiscard]] bool pullsAt(const common::CVector3f &position) {
        placeLever(lever_, {.position = position});
        set().setActors({&crate_, &lever_});
        fire() = true;
        const bool pulls = hero_.tryPullLever();
        EXPECT_EQ(hero_.getLeverToPull(), pulls ? &lever_ : nullptr);
        EXPECT_EQ(fire(), !pulls);
        return pulls;
    }

    // The middle of its box at the place in front of the hero.
    [[nodiscard]] bool pushesAt(const common::CVector3f &middle) {
        CTestHero pusher{classes_.get()};
        pusher.updateOrientationMatrix();
        CBoxActor box{classes_.get()};
        placeBox(box, true, {.x = middle.x - 0.5F, .y = middle.y - 0.5F, .z = middle.z});
        set().setActors({&crate_, &box});
        const bool pushes = pusher.tryPushNearbyBox();
        EXPECT_EQ(pusher.getPushedObject(), pushes ? &box : nullptr);
        EXPECT_EQ(box.getPushedBy(), pushes ? &pusher : nullptr);
        return pushes;
    }

    CTestHero hero_{classes_.get()};
    CTestActor crate_ = CTestActor(kTestBaseType);
    CDoor door_{classes_.get()};
    CLever lever_{classes_.get()};
};

// Asked from a unit and a half ahead, at the middle of the hero's height: none, without a model.
TEST_F(CHeroInteractTest, TheNearestActorAnsweringTheButtonIsUsed) {
    CUsedActor deaf(-1.0F);
    CUsedActor far(2.0F);
    CUsedActor near(0.5F);
    CUsedActor as_near(0.5F);
    CUsedActor nowhere(1e30F);
    hero_.setLocation({.position = {.x = 5.0F}});
    set().setActors({&deaf, &far, &near, &as_near, &nowhere});
    EXPECT_TRUE(hero_.tryInteract());
    EXPECT_EQ(deaf.uses + far.uses + as_near.uses + nowhere.uses, 0);
    EXPECT_EQ(near.uses, 1);
    EXPECT_EQ(near.asked_by, &hero_);
    EXPECT_THAT(near.asked_at, ::testing::FieldsAre(5.0F, 0.0F, 1.5F));
    EXPECT_FALSE(fire());
}

TEST_F(CHeroInteractTest, AnActorMayLeaveTheButton) {
    CUsedActor used(0.0F);
    used.takes_button = 0;
    set().setActors({&used});
    EXPECT_TRUE(hero_.tryInteract());
    EXPECT_EQ(used.uses, 1);
    EXPECT_TRUE(fire());
}

TEST_F(CHeroInteractTest, WithNoActorAnsweringTheButtonIsLeft) {
    CUsedActor nowhere(1e30F);
    set().setActors({&nowhere});
    EXPECT_FALSE(hero_.tryInteract());
    EXPECT_EQ(nowhere.uses, 0);
    EXPECT_TRUE(fire());
}

// Within 4 up or down, 5 across and 20 degrees of where the hero faces.
TEST_F(CHeroInteractTest, ACharacterInFrontIsTalkedTo) {
    CTestHero silent{classes_.get()};
    CTestHero talker{classes_.get()};
    readCharacter(talker, "Talk");
    readCharacter(hero_, "Myself");
    hero_.setLocation({});
    set().setCharacters({&silent, &hero_, &talker});
    const auto talksAt = [&](const common::CVector3f &position) {
        talker.setLocation({.position = position});
        return hero_.tryTalkToNearbyCharacter();
    };
    expectRunsNothing();
    EXPECT_FALSE(talksAt({.y = 4.5F, .z = 2.0F}));
    EXPECT_FALSE(talksAt({.z = 5.5F}));
    EXPECT_FALSE(talksAt({.x = 1.0F, .z = 2.0F}));
    EXPECT_FALSE(talksAt({.z = -2.0F}));
    expectRuns("Talk", 2);
    EXPECT_TRUE(talksAt({.y = 4.0F, .z = 5.0F}));
    EXPECT_TRUE(talksAt({.x = -0.5F, .z = 2.0F}));
}

TEST_F(CHeroInteractTest, AClosedDoorInReachIsFoundToOpen) {
    EXPECT_EQ(opens({.position = {.z = 2.0F}}), EDoorMove::kRaise);
    EXPECT_EQ(hero_.getDoorToOpen(), &door_);
    set().setActors({});
    EXPECT_EQ(hero_.tryOpenNearbyDoor(), EDoorMove::kNone);
    EXPECT_EQ(hero_.getDoorToOpen(), nullptr);
}

// Where it is reached for is three and a half above it.
TEST_F(CHeroInteractTest, ADoorOpenBehindOrOutOfReachIsnt) {
    EXPECT_EQ(opens({.state = EDoorState::kOpen, .position = {.z = 2.0F}}), EDoorMove::kNone);
    EXPECT_EQ(opens({.position = {.z = -1.0F}}), EDoorMove::kNone);
    EXPECT_EQ(opens({.position = {.y = 2.0F, .z = 2.0F}}), EDoorMove::kNone);
    EXPECT_EQ(opens({.position = {.z = 4.0F}}), EDoorMove::kNone);
    EXPECT_EQ(opens({.position = {.x = 3.5F, .z = 2.0F}}), EDoorMove::kNone);
    EXPECT_EQ(hero_.getDoorToOpen(), nullptr);
}

TEST_F(CHeroInteractTest, ADoorsRulesRunInsteadOfOpeningIt) {
    EXPECT_CALL(classes_.getEvents(), evaluateCondition(_)).WillRepeatedly(Return(false));
    EXPECT_EQ(opens({.rule = kUnlockedRule, .position = {.z = 2.0F}}), EDoorMove::kRaise);
    EXPECT_CALL(classes_.getEvents(), evaluateCondition(std::string_view("unlocked")))
        .WillOnce(Return(true));
    expectRuns("RuleRan");
    EXPECT_EQ(hero_.tryOpenNearbyDoor(), EDoorMove::kByItself);
    EXPECT_EQ(hero_.getDoorToOpen(), nullptr);
}

TEST_F(CHeroInteractTest, ADoorThatOpensByItselfIsOpenedAtOnce) {
    expectRuns("Open");
    EXPECT_EQ(opens({.type = EDoorType::kTilt, .position = {.z = 2.0F}}), EDoorMove::kByItself);
    EXPECT_EQ(hero_.getDoorToOpen(), nullptr);
}

TEST_F(CHeroInteractTest, ADoorThatWontOpenIsPassedOverForTheNext) {
    CDoor locked{classes_.get()};
    placeDoor(locked, {.sides = EDoorOpenSides::kPositiveZ, .position = {.z = 2.0F}});
    placeDoor(door_, {.position = {.x = 1.0F, .z = 2.0F}});
    set().setActors({&locked, &door_});
    EXPECT_EQ(hero_.tryOpenNearbyDoor(), EDoorMove::kRaise);
    EXPECT_EQ(hero_.getDoorToOpen(), &door_);
}

TEST_F(CHeroInteractTest, TheDoorFoundIsOpenedOnce) {
    EXPECT_EQ(opens({.position = {.z = 2.0F}}), EDoorMove::kRaise);
    expectRuns("Open");
    EXPECT_TRUE(hero_.tryOpenDoor());
    EXPECT_EQ(hero_.getDoorToOpen(), nullptr);
    EXPECT_FALSE(hero_.tryOpenDoor());
}

TEST_F(CHeroInteractTest, WithoutTheKeyALockedDoorRattles) {
    EXPECT_EQ(opens({.key_mask = 4, .position = {.z = 2.0F}}), EDoorMove::kRaise);
    expectRunsNothing();
    EXPECT_CALL(classes_.getSounds(), playActorSound(&door_, std::string_view("rattle.wav"), _));
    EXPECT_FALSE(hero_.tryOpenDoor());
    EXPECT_EQ(classes_.getGame().getMessage(), "You need the right key");
    EXPECT_EQ(hero_.getDoorToOpen(), nullptr);
}

// Up to 5 up or down, 3 ahead and to either side, and 60 degrees round.
TEST_F(CHeroInteractTest, ALeverInReachIsPulled) {
    EXPECT_TRUE(pullsAt({.y = 5.0F, .z = 3.0F}));
    EXPECT_TRUE(pullsAt({.x = -3.0F, .y = -5.0F, .z = 2.0F}));
    EXPECT_FALSE(pullsAt({.y = 5.5F, .z = 2.0F}));
    EXPECT_FALSE(pullsAt({.z = -0.5F}));
    EXPECT_FALSE(pullsAt({.z = 3.5F}));
    EXPECT_FALSE(pullsAt({.x = 3.5F, .z = 3.0F}));
    EXPECT_FALSE(pullsAt({.x = 2.0F, .z = 0.5F}));
}

TEST_F(CHeroInteractTest, ALeverPulledFromItsOtherSideIsnt) {
    placeLever(lever_, {.sides = ELeverOpenSides::kPositiveZ, .position = {.z = 2.0F}});
    set().setActors({&lever_});
    EXPECT_FALSE(hero_.tryPullLever());
}

// Best from 2 behind it and a half to its left; of two as near, the last.
TEST_F(CHeroInteractTest, TheLeverNearestToWhereOneIsPulledFromIsPulled) {
    CLever other{classes_.get()};
    placeLever(lever_, {.position = {.x = 0.5F, .z = 1.5F}});
    placeLever(other, {.position = {.z = 1.0F}});
    set().setActors({&lever_, &other});
    EXPECT_TRUE(hero_.tryPullLever());
    EXPECT_EQ(hero_.getLeverToPull(), &lever_);
    placeLever(other, {.position = {.x = 0.5F, .z = 2.5F}});
    EXPECT_TRUE(hero_.tryPullLever());
    EXPECT_EQ(hero_.getLeverToPull(), &other);
}

TEST_F(CHeroInteractTest, ALeversRulesRunInsteadOfPullingIt) {
    placeLever(lever_, {.rule = kUnlockedRule, .position = {.z = 2.0F}});
    set().setActors({&lever_});
    EXPECT_CALL(classes_.getEvents(), evaluateCondition(std::string_view("unlocked")))
        .WillOnce(Return(true));
    expectRuns("RuleRan");
    EXPECT_FALSE(hero_.tryPullLever());
    EXPECT_TRUE(fire());
}

TEST_F(CHeroInteractTest, TheLeverFoundIsThrownOnce) {
    EXPECT_FALSE(hero_.executeLeverPull());
    EXPECT_TRUE(pullsAt({.z = 2.0F}));
    EXPECT_TRUE(hero_.executeLeverPull());
    EXPECT_TRUE(lever_.isMoving());
    EXPECT_EQ(hero_.getLeverToPull(), nullptr);
    EXPECT_FALSE(hero_.executeLeverPull());
}

// Its near side, half its width before its middle, up to 1.2 ahead; its middle from 1 to 5 up and
// up to 35 degrees round.
TEST_F(CHeroInteractTest, ABoxInFrontIsPushed) {
    EXPECT_TRUE(pushesAt({.y = 1.0F, .z = 1.625F}));
    EXPECT_TRUE(pushesAt({.x = -1.0F, .y = 5.0F, .z = 1.625F}));
    EXPECT_FALSE(pushesAt({.y = 1.0F, .z = 1.75F}));
    EXPECT_FALSE(pushesAt({.y = 0.75F, .z = 1.5F}));
    EXPECT_FALSE(pushesAt({.y = 5.25F, .z = 1.5F}));
    EXPECT_FALSE(pushesAt({.x = 1.25F, .y = 1.0F, .z = 1.5F}));
    EXPECT_FALSE(pushesAt({.y = 1.0F, .z = -1.0F}));
}

TEST_F(CHeroInteractTest, ABoxThatCantBePushedOrAlreadyIsIsnt) {
    const common::CVector3f in_front{.x = -0.5F, .y = 0.5F, .z = 1.0F};
    CBoxActor box{classes_.get()};
    set().setActors({&box});
    placeBox(box, false, in_front);
    EXPECT_FALSE(hero_.tryPushNearbyBox());
    placeBox(box, true, in_front);
    box.startPush(crate_);
    EXPECT_FALSE(hero_.tryPushNearbyBox());
    EXPECT_EQ(box.getPushedBy(), &crate_);
}

TEST_F(CHeroInteractTest, PushingABoxItIsPushedOn) {
    CBoxActor box{classes_.get()};
    placeBox(box, true, {.x = -0.5F, .y = 0.5F, .z = 1.0F});
    set().setActors({&box});
    EXPECT_CALL(classes_.getSounds(),
                playTrackedActorSound(&box, std::string_view("scrape.wav"), _));
    EXPECT_TRUE(hero_.tryPushNearbyBox());
    set().setActors({});
    EXPECT_TRUE(hero_.tryPushNearbyBox());
    EXPECT_EQ(hero_.getPushedObject(), &box);
}

TEST_F(CHeroInteractTest, CarryingAnythingAHeroPushesNothing) {
    CBoxActor box{classes_.get()};
    placeBox(box, true, {.x = -0.5F, .y = 0.5F, .z = 1.0F});
    set().setActors({&box});
    crate_.setActorName("Crate");
    readCharacter(hero_, "", true);
    hero_.setLocation({});
    EXPECT_FALSE(hero_.tryPushNearbyBox());
}

// An actor to use comes before a door, a door before a talk, and a talk before a lever.
TEST_F(CHeroInteractTest, TheFirstThingInFrontIsUsed) {
    CUsedActor used(0.0F);
    CTestHero talker{classes_.get()};
    readCharacter(talker, "Talk");
    talker.setLocation({.position = {.z = 2.0F}});
    placeDoor(door_, {.position = {.z = 2.0F}});
    placeLever(lever_, {.position = {.z = 2.0F}});
    set().setCharacters({&talker});
    set().setActors({&lever_, &door_, &used});
    expectRunsNothing();
    EXPECT_TRUE(hero_.interactWithWorld());
    EXPECT_EQ(used.uses, 1);
    set().setActors({&lever_, &door_});
    expectRuns("Open");
    EXPECT_TRUE(hero_.interactWithWorld());
    set().setActors({&lever_});
    expectRuns("Talk");
    EXPECT_TRUE(hero_.interactWithWorld());
    EXPECT_FALSE(lever_.isMoving());
    set().setCharacters({});
    EXPECT_TRUE(hero_.interactWithWorld());
    EXPECT_TRUE(lever_.isMoving());
    set().setActors({});
    EXPECT_FALSE(hero_.interactWithWorld());
}

// Its rules ran, or its lock held, but there was a door.
TEST_F(CHeroInteractTest, ADoorThatDoesntOpenIsStillTheThingUsed) {
    placeDoor(door_, {.type = EDoorType::kTilt, .position = {.z = 2.0F}});
    set().setActors({&door_});
    expectRuns("Open");
    EXPECT_TRUE(hero_.interactWithWorld());
    placeDoor(door_, {.key_mask = 4, .position = {.z = 2.0F}});
    expectRunsNothing();
    EXPECT_TRUE(hero_.interactWithWorld());
}

} // namespace
} // namespace nocturne::core
