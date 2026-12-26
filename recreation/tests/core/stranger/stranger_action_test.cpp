#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/actor/meleeattacktypes.h"
#include "core/boxactor/boxactor.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/charactr/character.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/hero/hero.h"
#include "core/lever/lever.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/oneframemodel.h"
#include "tests/mocks/core/reachableactors.h"
#include "tests/mocks/core/strangermotions.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <format>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using stranger::EStrangerState;
using ::testing::_;

constexpr auto kBones = std::to_array<std::string_view>(
    {"Bip01 Pelvis",     "Bip01 Spine",      "Bip01 Spine1",     "Bip01 Spine2",
     "Bip01 Neck",       "Bip01 head",       "Bip01 L Clavicle", "Bip01 R Clavicle",
     "Bip01 L UpperArm", "Bip01 R UpperArm", "Bip01 L ForeArm",  "Bip01 R ForeArm",
     "Bip01 L Hand",     "Bip01 R Hand",     "Bip01 L Thigh",    "Bip01 R Thigh",
     "Bip01 L Calf",     "Bip01 R Calf",     "Bip01 L Foot",     "Bip01 R Foot"});
constexpr auto kParts = std::to_array<std::string_view>({"body", "head01"});
constexpr std::string_view kNone = "\"(none)\"";
constexpr CDemonActorType kBodyPartType = makeActorType("CBodyPart", &kTestBaseType, nullptr, 1);
// Where he reaches for an object, his feet at the origin.
constexpr common::CVector3f kReach{.y = 3.0F, .z = 2.0F};

class CActingStranger : public CStranger {
public:
    using CStranger::CStranger;
    using CStranger::handleActionButton;
};

// An actor he can pick up as the test says, held out or not, carried or not, and answering the
// action button or not.
class CObject : public CTestActor {
public:
    using CTestActor::CTestActor;

    int canPickup(CDemonActor * /*picker*/) override {
        return pickup;
    }

    CDemonActor *getCarrier() override {
        return carrier;
    }

    [[nodiscard]] int getAllowedMeleeAttackTypes() override {
        return melee_attacks;
    }

    float evaluateTriggerCondition(CDemonActor * /*querying_actor*/,
                                   common::CVector3f * /*query_position*/) override {
        return answer;
    }

    int processActionButton() override {
        ++uses;
        return 0;
    }

    int pickup = 0;
    CDemonActor *carrier = nullptr;
    int melee_attacks = 0;
    float answer = -1.0F;
    int uses = 0;
};

// The Stranger standing at the origin, facing along z, his arms at his sides and fire pressed,
// with a motion in each of his states.
class CStrangerActionTest : public CCharacterModelFixture {
protected:
    CStrangerActionTest() {
        // Without his coat.
        stranger_.getClothList().setFilenames({});
        first_motion_in_state_zero_ = true;
        std::vector<std::string_view> motions;
        for (std::size_t state = 0; state < stranger::kStateNames.size(); ++state) {
            motion_names_.at(state) = std::format("state{}", state);
            motions.emplace_back(motion_names_.at(state));
            state_names_[motions.back()] = stranger::kStateNames.at(state);
        }
        for (const std::string_view setup_motion : {"pickup", "turnlstart", "turnrstart"}) {
            motions.emplace_back(setup_motion);
        }
        givenFile("models\\one.kfm", oneFrameModel());
        one_model_.load("one.kfm");
        ON_CALL(keyframed_models_, loadModel(_)).WillByDefault(::testing::ReturnRef(one_model_));
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&stranger_});
        object_.setActorName("Object");
        givenCharacterModel("stranger.dfm", kBones, kParts, "", withStrangerLayerMotions(motions));
        stranger_.setup();
        standIn(EStrangerState::kStand);
    }

    // On his ground, playing the state's motion and sent to no other.
    void standIn(EStrangerState state) {
        stranger_.setLocation({});
        stranger_.updateOrientationMatrix();
        stranger_.getModel().jumpToMotion(static_cast<int>(state), 0.0F);
        stranger_.getModel().setDesiredState(-1, false);
        fire() = true;
    }

    [[nodiscard]] bool &fire() {
        return stranger_.getPlayerInput().action_state.fire;
    }

    // What he is on the way to pick up and what each hand carries, each named or "(none)", as a
    // version 2 record gives them.
    void givenCarrying(std::string_view reached_for, std::string_view left,
                       std::string_view right) {
        read(std::format("{}\n{}\n{}\n{}\n{}\n{}\n", reached_for, kNone, kNone, kNone, left, right),
             2);
    }

    // A version 9 record's, as far through the layer action as given.
    void givenArms(bool guns_drawn, int layer_action, float layer_action_t) {
        read(std::format("{}\n{}\n{}\n0\n{}\n{}\n", kNone, guns_drawn ? 1 : 0, kNone, layer_action,
                         layer_action_t),
             9);
    }

    // Presses the button, and gives the state he is sent to, or none.
    [[nodiscard]] EStrangerState act() {
        stranger_.getModel().setDesiredState(-1, false);
        fire() = true;
        stranger_.handleActionButton();
        const int wanted = stranger_.getModel().getStateIndex();
        return wanted < 0 ? EStrangerState::kOther : static_cast<EStrangerState>(wanted);
    }

    // The button pressed is spent, he being sent to no state.
    void expectDoesNothing() {
        EXPECT_EQ(act(), EStrangerState::kOther);
        EXPECT_FALSE(fire());
    }

    void expectPicksUp() {
        expectEachQuitsNotPorted("CStranger",
                                 {{"picking an object up", [&] { static_cast<void>(act()); }}});
    }

    // The object of the kind, facing along z, in the set at the place.
    void givenObject(EBoxPickupType kind, const common::CVector3f &position = kReach) {
        object_.pickup = std::to_underlying(kind);
        object_.bounds = CBoundingBox3D{.min = {.x = -1.0F, .y = -1.0F, .z = -1.0F},
                                        .max = {.x = 1.0F, .y = 1.0F, .z = 1.0F}};
        object_.setLocation({.position = position});
        object_.updateOrientationMatrix();
        actor_set_.setActors({&object_});
    }

    void expectRuns(std::string_view commands) {
        EXPECT_CALL(actor_events_, executeCommands(commands));
    }

    std::array<std::string, stranger::kStateNames.size()> motion_names_;
    CKeyFramedModel one_model_{dosio_};
    CActingStranger stranger_{classes_};
    CObject object_{kTestBaseType};
    CDoor door_{classes_};
    CLever lever_{classes_};

private:
    void read(const std::string &fields, int version) {
        CTestFieldsArchive archive(stranger_, CStranger::kType, version, fields);
        archive.getClasses().setSavedVersion(CHero::kType, 1);
        archive.addActor(object_);
        stranger_.archive(archive.get());
    }
};

TEST_F(CStrangerActionTest, WithoutFireHeDoesNothing) {
    placeDoor(door_, {.position = {.z = 2.0F}});
    actor_set_.setActors({&door_});
    EXPECT_CALL(actor_events_, executeCommands(_)).Times(0);
    fire() = false;
    stranger_.handleActionButton();
}

TEST_F(CStrangerActionTest, WithNothingInFrontTheButtonIsSpent) {
    expectDoesNothing();
}

// Left for his guns.
TEST_F(CStrangerActionTest, WithHisGunsDrawnTheButtonIsLeft) {
    placeDoor(door_, {.position = {.z = 2.0F}});
    actor_set_.setActors({&door_});
    givenArms(true, stranger::kStandToHolstersLayerAction, 0.0F);
    EXPECT_EQ(act(), EStrangerState::kOther);
    EXPECT_TRUE(fire());
}

TEST_F(CStrangerActionTest, AnActorHeHoldsOutIsMadeReadyToThrow) {
    object_.melee_attacks = kHeldOutAttack;
    givenCarrying(kNone, kNone, "\"Object\"");
    EXPECT_EQ(act(), EStrangerState::kOther);
    EXPECT_EQ(stranger_.getActionPending(), stranger::kTossAction);
    EXPECT_TRUE(fire());
}

// The door waits on his motion.
TEST_F(CStrangerActionTest, HeReachesForADoorThatSwingsOrSlides) {
    actor_set_.setActors({&door_});
    EXPECT_CALL(actor_events_, executeCommands(_)).Times(0);
    for (const auto &[fields, state] :
         {std::pair{SDoorFields{.type = EDoorType::kSwing}, EStrangerState::kOpenDoor},
          std::pair{SDoorFields{.type = EDoorType::kSwing, .swing = EDoorSwing::kCounterClockwise},
                    EStrangerState::kOpenDoor},
          std::pair{SDoorFields{.type = EDoorType::kSlide, .side = EDoorSide::kLeft},
                    EStrangerState::kOpenDoorSlideLeft},
          std::pair{SDoorFields{.type = EDoorType::kSlide}, EStrangerState::kOpenDoorSlideRight}}) {
        SDoorFields ahead = fields;
        ahead.position = {.z = 2.0F};
        placeDoor(door_, ahead);
        givenArms(false, stranger::kStandToHolstersLayerAction, 0.0F);
        EXPECT_EQ(act(), state);
        EXPECT_EQ(stranger_.getActionPending(), stranger::kOpenDoorAction);
        EXPECT_EQ(stranger_.getDoorToOpen(), &door_);
        EXPECT_FALSE(fire());
    }
}

TEST_F(CStrangerActionTest, AnyOtherDoorOpensAtOnce) {
    actor_set_.setActors({&door_});
    for (const EDoorType type : {EDoorType::kVertical, EDoorType::kTilt}) {
        placeDoor(door_, {.type = type, .position = {.z = 2.0F}});
        expectRuns("Open");
        expectDoesNothing();
        EXPECT_EQ(stranger_.getActionPending(), stranger::kNoAction);
        EXPECT_EQ(stranger_.getDoorToOpen(), nullptr);
        ::testing::Mock::VerifyAndClearExpectations(&actor_events_);
    }
}

TEST_F(CStrangerActionTest, HeOpensDoorsOnlyStandingOrWalking) {
    placeDoor(door_, {.position = {.z = 2.0F}});
    actor_set_.setActors({&door_});
    standIn(EStrangerState::kRun);
    EXPECT_CALL(actor_events_, executeCommands(_)).Times(0);
    expectDoesNothing();
    ::testing::Mock::VerifyAndClearExpectations(&actor_events_);
    standIn(EStrangerState::kWalk);
    expectRuns("Open");
    expectDoesNothing();
}

TEST_F(CStrangerActionTest, PlacingWhatHisRightHandCarriesIsntPorted) {
    givenCarrying(kNone, kNone, "\"Object\"");
    expectEachQuitsNotPorted("CStranger",
                             {{"placing what he carries", [&] { static_cast<void>(act()); }}});
}

// Nor is a lever pulled, his right hand full.
TEST_F(CStrangerActionTest, OnTheWayToPickSomethingUpHeTakesNothingElse) {
    givenObject(EBoxPickupType::kCarry);
    placeLever(lever_, {.position = {.z = 2.0F}});
    actor_set_.setActors({&object_, &lever_});
    givenCarrying("\"Object\"", kNone, "\"Object\"");
    expectDoesNothing();
    EXPECT_EQ(stranger_.getLeverToPull(), nullptr);
}

// Its middle within 5 up or down and 2 across of his reach.
TEST_F(CStrangerActionTest, AnObjectInHisReachIsPickedUp) {
    for (const EBoxPickupType kind : {EBoxPickupType::kInventory, EBoxPickupType::kCarry}) {
        givenObject(kind);
        expectPicksUp();
        givenObject(kind, {.x = 2.0F, .y = 8.0F, .z = 2.0F});
        expectPicksUp();
    }
    givenObject(EBoxPickupType::kInventory, {.y = 8.5F, .z = 2.0F});
    expectDoesNothing();
    givenObject(EBoxPickupType::kInventory, {.x = 2.5F, .y = 3.0F, .z = 2.0F});
    expectDoesNothing();
}

TEST_F(CStrangerActionTest, WhatIsCarriedOrCantBePickedUpIsLeft) {
    givenObject(EBoxPickupType::kCant);
    expectDoesNothing();
    givenObject(static_cast<EBoxPickupType>(9));
    expectDoesNothing();
    givenObject(EBoxPickupType::kCarry);
    object_.carrier = &door_;
    expectDoesNothing();
}

TEST_F(CStrangerActionTest, HeSearchesAnObjectOnlyFromBehindIt) {
    givenObject(EBoxPickupType::kRummage);
    expectPicksUp();
    givenObject(EBoxPickupType::kRummage, {.y = 3.0F, .z = -1.0F});
    object_.bounds = CBoundingBox3D{.min = {.z = 2.0F}, .max = {.z = 4.0F}};
    expectDoesNothing();
}

TEST_F(CStrangerActionTest, HeLiftsAHeavyBoxOnlyFromItsMiddle) {
    givenObject(EBoxPickupType::kHeavy, {.x = 1.0F, .y = 3.0F, .z = 2.0F});
    expectPicksUp();
    givenObject(EBoxPickupType::kHeavy, {.x = -1.5F, .y = 3.0F, .z = 2.0F});
    expectDoesNothing();
}

TEST_F(CStrangerActionTest, HePicksUpOnlyStandingWithEmptyHandsAndHisArmsAtRest) {
    givenObject(EBoxPickupType::kCarry);
    givenCarrying(kNone, "\"Object\"", kNone);
    expectDoesNothing();
    givenCarrying(kNone, kNone, kNone);
    standIn(EStrangerState::kWalk);
    expectDoesNothing();
    standIn(EStrangerState::kStand);
    givenArms(false, stranger::kStandToHolstersLayerAction, 0.5F);
    expectDoesNothing();
    givenArms(false, stranger::kStandToHolstersLayerAction, 0.0F);
    expectPicksUp();
}

// A body part is only picked up when there is no lever to pull.
TEST_F(CStrangerActionTest, ABodyPartIsPickedUpLast) {
    CObject part(kBodyPartType);
    part.pickup = std::to_underlying(EBoxPickupType::kInventory);
    part.setLocation({.position = kReach});
    placeLever(lever_, {.position = {.z = 2.0F}});
    actor_set_.setActors({&part, &lever_});
    EXPECT_EQ(act(), EStrangerState::kPullLever);
    actor_set_.setActors({&part});
    expectPicksUp();
}

// The actor used says whether the button is spent.
TEST_F(CStrangerActionTest, AnActorAnsweringTheButtonIsUsed) {
    object_.answer = 0.0F;
    placeLever(lever_, {.position = {.z = 2.0F}});
    actor_set_.setActors({&object_, &lever_});
    EXPECT_EQ(act(), EStrangerState::kOther);
    EXPECT_EQ(object_.uses, 1);
    EXPECT_TRUE(fire());
}

TEST_F(CStrangerActionTest, HeTalksToACharacterInFront) {
    CTestHero talker{classes_};
    CTestFieldsArchive archive(talker, CCharacter::kType, 3, "100\n0\n\"Talk\"\n");
    talker.CCharacter::archive(archive.get());
    talker.setLocation({.position = {.z = 2.0F}});
    actor_set_.setCharacters({&talker});
    expectRuns("Talk");
    expectDoesNothing();
}

// While the button is held.
TEST_F(CStrangerActionTest, HePushesABoxInFront) {
    CBoxActor box{classes_};
    placeBox(box, true, {.x = -0.5F, .y = 0.5F, .z = 1.0F});
    actor_set_.setActors({&box});
    EXPECT_EQ(act(), EStrangerState::kPush);
    EXPECT_EQ(stranger_.getPushedObject(), &box);
    EXPECT_TRUE(fire());
}

// His motion throws it.
TEST_F(CStrangerActionTest, HeReachesForALeverWithHisArmsAtRest) {
    placeLever(lever_, {.position = {.z = 2.0F}});
    actor_set_.setActors({&lever_});
    givenArms(false, stranger::kStandToHolstersLayerAction, 0.5F);
    expectDoesNothing();
    givenArms(false, stranger::kStandToHolstersLayerAction, 0.0F);
    EXPECT_EQ(act(), EStrangerState::kPullLever);
    EXPECT_EQ(stranger_.getLeverToPull(), &lever_);
    EXPECT_FALSE(lever_.isMoving());
    EXPECT_FALSE(fire());
}

} // namespace
} // namespace nocturne::core
