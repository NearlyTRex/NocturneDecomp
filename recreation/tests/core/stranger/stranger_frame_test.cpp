#include "common/error/fatalerror.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/ammobox/ammobox.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/cloth/cloth.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/game/game.h"
#include "core/hero/gasmaskstate.h"
#include "core/hero/hero.h"
#include "core/hero/herobones.h"
#include "core/platfrm/platform.h"
#include "core/playerinput.h"
#include "core/skeleton/pose.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/weapon/weapon.h"
#include "core/xform/xform.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/clothfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/strangermotions.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <format>
#include <limits>
#include <list>
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

constexpr auto kBones = std::to_array<std::string_view>(
    {"Bip01 Pelvis",     "Bip01 Spine",      "Bip01 Spine1",     "Bip01 Spine2",
     "Bip01 Neck",       "Bip01 head",       "Bip01 L Clavicle", "Bip01 R Clavicle",
     "Bip01 L UpperArm", "Bip01 R UpperArm", "Bip01 L ForeArm",  "Bip01 R ForeArm",
     "Bip01 L Hand",     "Bip01 R Hand",     "Bip01 L Thigh",    "Bip01 R Thigh",
     "Bip01 L Calf",     "Bip01 R Calf",     "Bip01 L Foot",     "Bip01 R Foot"});
constexpr auto kParts = std::to_array<std::string_view>({"body", "head01"});

// His states, as STRANGER.SKL numbers them.
constexpr int kStand = 0;
constexpr int kWalk = 1;
constexpr int kBackUp = 2;
constexpr int kRun = 3;
constexpr int kStrafeLeft = 4;
constexpr int kStrafeRight = 5;
constexpr int kPush = 6;
constexpr int kRunJumpStart = 7;
constexpr int kRunJumpMiddle = 8;
constexpr int kRunJumpLand = 9;
constexpr int kRunJumpEnd = 10;
constexpr int kStandJumpStart = 11;
constexpr int kStandJumpMiddle = 12;
constexpr int kStandJumpLand = 13;
constexpr int kStandJumpEnd = 14;
constexpr int kFalling = 15;
constexpr int kFallEnd = 16;
constexpr int kFallEndHurt = 17;
constexpr int kFallEndSplat = 18;
constexpr int kPickUp = 19;
constexpr int kPickUpWaist = 21;
constexpr int kPutDownWaist = 22;
constexpr int kPickUpCrate = 23;
constexpr int kPickUpCrateShelf = 24;
constexpr int kPutDownCrate = 25;
constexpr int kPutDownCrateShelf = 26;
constexpr int kRummage = 27;
constexpr int kOpenDoor = 28;
constexpr int kOpenDoorSlideLeft = 29;
constexpr int kOpenDoorSlideRight = 30;
constexpr int kPullLever = 31;
constexpr int kGetGrabbed = 34;
constexpr int kHurt = 36;
constexpr int kDie = 40;
constexpr int kDead = 41;
constexpr int kSitting = 46;
constexpr int kStateCount = 47;

constexpr float kStep = 0.01F;
constexpr float kTurnRate = 12.566370614F;
// A step gravity adds exactly 1 unit a second over.
constexpr float kFallStep = 0.03125F;
// What gravity adds to his fall over kStep.
constexpr float kGravityStep = kStep * 32.0F;

// The Stranger with his frame to run, held by whatever the test says, his damage, sounds and
// footsteps kept, his damage taken away by god mode, and his frame stood in for.
class CFramedStranger : public CStranger {
public:
    using CStranger::CStranger;
    using CStranger::leaveGround;
    using CStranger::noteWhatHoldsHim;
    using CStranger::setGasMaskState;
    using CStranger::setVelocity;

    void runFrame(float delta_time) {
        processFrame(delta_time);
    }

    CDemonActor *getGrabber() override {
        return grabber;
    }

    void processDamage(SDamageInfo *damage_info) override {
        damage.push_back(*damage_info);
        if (god_mode) {
            damage_info->damage_amount = 0.0F;
        }
    }

    std::uint32_t playSound(char *sound_name) override {
        sounds.emplace_back(sound_name);
        return 0;
    }

    std::uint32_t processFootstepAtOffset(const common::CVector3f &location,
                                          float volume) override {
        EXPECT_THAT(location, ::testing::FieldsAre(0.0F, 0.0F, 0.0F));
        footsteps.push_back(volume);
        return 0;
    }

    CDemonActor *grabber = nullptr;
    bool god_mode = false;
    bool stand_in_frames = false;
    CGame *game = nullptr;
    std::vector<float> steps;
    std::vector<SDamageInfo> damage;
    std::vector<std::string> sounds;
    std::vector<float> footsteps;

protected:
    // Stood in for, each step is kept and set as the game's, as his own frame does.
    void processFrame(float delta_time) override {
        if (!stand_in_frames) {
            CStranger::processFrame(delta_time);
            return;
        }
        steps.push_back(delta_time);
        game->slamDT(delta_time);
    }
};

// The turns of his spine1 and forearms his layer actions' motions and his sitting give them, a
// quarter turn each, about his up and his side.
constexpr std::string_view kTurnedSpine = "0.70710678,0,0.70710678,0";
constexpr std::string_view kTurnedForearm = "0.70710678,0.70710678,0,0";

// The Stranger at the origin on ground at 0, a motion in each of his states, and a ladder, door,
// box and ammo box for the records to name. His layer actions' motions turn his spine1 and
// forearms, as sitting does.
class CStrangerFrameTest : public CCharacterModelFixture {
protected:
    // His skeleton's states named as given.
    explicit CStrangerFrameTest(std::span<const std::string_view> state_names =
                                    std::span(stranger::kStateNames).first(kStateCount)) {
        // Without his coat, which the cloth tests give him.
        stranger_.getClothList().setFilenames({});
        first_motion_in_state_zero_ = true;
        for (std::size_t state = 0; state < state_names.size(); ++state) {
            motion_names_.push_back(std::format("state{}", state));
        }
        for (const std::string_view setup_motion : {"pickup", "turnlstart", "turnrstart"}) {
            motion_names_.emplace_back(setup_motion);
        }
        motion_names_.insert(motion_names_.end(), kStrangerLayerMotions.begin(),
                             kStrangerLayerMotions.end());
        motions_.assign(motion_names_.begin(), motion_names_.end());
        for (std::size_t state = 0; state < state_names.size(); ++state) {
            state_names_[motions_[state]] = state_names[state];
        }
        turned_bones_ = {{"Bip01 Spine1", kTurnedSpine},
                         {"Bip01 R ForeArm", kTurnedForearm},
                         {"Bip01 L ForeArm", kTurnedForearm}};
        turned_motions_.insert(kStrangerLayerMotions.begin(), kStrangerLayerMotions.end());
        turned_motions_.insert("state46");
        ON_CALL(keyframed_models_, loadModel(::testing::StrEq("stranger-hat.kfm")))
            .WillByDefault(::testing::ReturnRef(hat_model_));
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&stranger_});
        ladder_.setActorName("Ladder");
        door_.setActorName("Door");
        box_.setActorName("Box");
        ammo_box_.setActorName("Ammo");
        givenCharacterModel("stranger.dfm", kBones, kParts, "", motions_);
        stranger_.setup();
    }

    // His CHero fields as a version 4 record gives them: what he picks up, the door he opens, and
    // the ladders, each named or "(none)".
    void given(std::string_view object, std::string_view door, std::string_view climb,
               std::string_view descend) {
        read(std::format("{}\n{}\n\"(none)\"\n{}\n{}\n", object, door, climb, descend), 4, 1);
    }

    // His own fields as a version 9 record gives them.
    struct SFields {
        bool guns_drawn = false;
        std::string_view weapon = "\"(none)\"";
        int action = 0;
        int layer_action = 0;
        float layer_action_t = 0.0F;
    };
    void given(const SFields &fields) {
        read(std::format("\"(none)\"\n{}\n{}\n{}\n{}\n{}\n", fields.guns_drawn ? 1 : 0,
                         fields.weapon, fields.action, fields.layer_action, fields.layer_action_t),
             9, 1);
    }

    void givenActionPending(int action) {
        given(SFields{.action = action});
    }

    void givenLayerAction(int layer_action, float layer_action_t = 0.0F) {
        given(SFields{.layer_action = layer_action, .layer_action_t = layer_action_t});
    }

    // A version 2 record's, carrying the actor named, or "(none)", in his right hand.
    void givenInHisRightHand(std::string_view actor) {
        read(std::format("\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n{}\n", actor),
             2, 1);
    }

    // A version 12 hero's, his gas mask away and his inventory holding a weapon of the class,
    // selected.
    void givenWeapon(std::string_view class_name) {
        read(std::format(
                 "60\n{{\n0,0\n}}\n{{\n0\n}}\n0\n\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n"
                 "\"(none)\"\n3\n0\n{{ // Inventory\n// fileVersion\n2\n// itemCount\n1\n"
                 "// currentWeapon\n0\n// battery strength\n40\n// actor name list\n"
                 "{0} \"Held\"\n// actor data list\n{{ {0} \"Held\"\n3,0,0,0\n0,0,0\n0\n"
                 "\"gat.kfm\"\n}} {0} \"Held\"\n}}\n",
                 class_name),
             1, 12);
    }

    // A version 12 hero's, his gas mask away and his inventory empty, his own pistol gone.
    void givenEmptyHanded() {
        read("60\n{\n0,0\n}\n{\n0\n}\n0\n\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n"
             "\"(none)\"\n3\n0\n{ // Inventory\n// fileVersion\n2\n// itemCount\n0\n"
             "// currentWeapon\n-1\n// battery strength\n40\n// actor name list\n"
             "// actor data list\n}\n",
             1, 12);
    }

    // A version 3 hero's: his motion, parts, grabber and hit points.
    void givenHitPoints(float hit_points) {
        read(std::format("{{\n0,0\n}}\n{{\n0\n}}\n\"(none)\"\n{}\n", hit_points), 1, 3);
    }

    // A version 12 hero's, pushing the box, with an empty inventory.
    void givenPushing() {
        read("60\n{\n0,0\n}\n{\n0\n}\n0\n\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)"
             "\"\n\"Box\"\n3\n"
             "2\n{ // Inventory\n// fileVersion\n2\n// itemCount\n0\n// currentWeapon\n-1\n"
             "// battery strength\n40\n// actor name list\n// actor data list\n}\n",
             1, 12);
    }

    // On his ground at the origin, in the state.
    void standIn(int state) {
        stranger_.setLocation({});
        stranger_.updateOrientationMatrix();
        stranger_.setVelocity({});
        static_cast<void>(stranger_.processCharacter(kStep));
        stranger_.getModel().jumpToMotion(state, 0.0F);
    }

    // Off the ground at the height, rising or falling at the speed.
    void inTheAir(float height, float fall_speed) {
        stranger_.setLocation({.position = {.y = height}});
        stranger_.leaveGround();
        stranger_.setVelocity({.y = fall_speed});
    }

    // His frame, as far as it is ported.
    void frame(float delta_time = kStep) {
        stranger_.runFrame(delta_time);
    }

    // His frame, quitting at what of his isn't ported.
    void frameQuittingAt(std::string_view what, float delta_time = kStep) {
        expectEachQuitsNotPorted("CStranger", {{what, [&] { stranger_.runFrame(delta_time); }}});
    }

    [[nodiscard]] const common::CVector3f &position() {
        return stranger_.getLocation().position;
    }

    // The state he was last sent to, or -1.
    [[nodiscard]] int wanted() {
        return stranger_.getModel().getStateIndex();
    }

    [[nodiscard]] SPlayerInput &input() {
        return stranger_.getPlayerInput();
    }

    // The lines written to the console since it was last read, which it then forgets.
    [[nodiscard]] std::vector<std::string> consoleLines() {
        engine::CConsole &console = game_parts_.getConsole();
        std::vector<std::string> lines;
        lines.reserve(static_cast<std::size_t>(console.getCurrentRow()));
        for (int row = 0; row < console.getCurrentRow(); ++row) {
            lines.emplace_back(console.getRow(row));
        }
        console.reset();
        return lines;
    }

    std::vector<std::string> motion_names_;
    std::vector<std::string_view> motions_;
    CKeyFramedModel hat_model_{dosio_};
    // Each record read, whose classes made his inventory's ammunition counter, so kept past him.
    std::list<CTestFieldsArchive> archives_;
    CFramedStranger stranger_{classes_};
    CTestActor ladder_{kTestBaseType};
    CTestActor door_{kTestBaseType};
    CTestActor box_{kTestBaseType};
    // Of the class, though no CAmmoBox can be made yet.
    CTestActor ammo_box_{CAmmoBox::kType};

private:
    void read(const std::string &fields, int version, int hero_version) {
        CTestFieldsArchive &archive =
            archives_.emplace_back(stranger_, CStranger::kType, version, fields);
        archive.getClasses().setSavedVersion(CHero::kType, hero_version);
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        for (CDemonActor *actor :
             std::array<CDemonActor *, 4>{&ladder_, &door_, &box_, &ammo_box_}) {
            archive.addActor(*actor);
        }
        // The inventory's ammunition counter finds a model, any will do.
        ON_CALL(dynamic_cast<MockKeyFramedModels &>(archive.getClasses().getKeyFramedModels()),
                loadModel(::testing::_))
            .WillByDefault(::testing::ReturnRef(hat_model_));
        stranger_.archive(archive.get());
    }
};

TEST_F(CStrangerFrameTest, HisFrameSetsTheGamesStepAndPlaysHisMotion) {
    standIn(kStand);
    frame(0.02F);
    EXPECT_EQ(classes_.getGame().getDeltaTimeFloat(), 0.02F);
    EXPECT_NEAR(stranger_.getModel().getCurrentFrameNumber(), 0.02F * 30.0F, 1e-4F);
}

TEST_F(CStrangerFrameTest, HisControlsChooseHisMove) {
    struct SCase {
        bool walk = false;
        bool run = false;
        bool backup = false;
        float strafe = 0.0F;
        int move = kStand;
    };
    for (const SCase &test :
         {SCase{.walk = true, .move = kWalk},
          SCase{.walk = true, .run = true, .backup = true, .move = kRun},
          SCase{.run = true, .backup = true, .strafe = -1.0F, .move = kBackUp},
          SCase{.strafe = -0.02F, .move = kStrafeLeft},
          SCase{.strafe = 0.02F, .move = kStrafeRight},
          SCase{.strafe = std::numeric_limits<float>::quiet_NaN(), .move = kStrafeLeft}}) {
        standIn(kStand);
        input() = {};
        input().action_state.walk = test.walk;
        input().action_state.run = test.run;
        input().action_state.backup = test.backup;
        input().strafe_speed = test.strafe;
        frame();
        EXPECT_EQ(wanted(), test.move) << test.move;
    }
}

// On a walk he is given, he walks, runs or stands as it goes, and stands with no way, noting it on
// the console, whatever his controls say.
TEST_F(CStrangerFrameTest, OnAWalkHeMovesAsItGoes) {
    stranger_.setActorName("Stranger");
    CFramedStranger target{classes_};
    target.setActorName("Target");
    for (const auto &[height, least, most, move] :
         {std::tuple{0.0F, 1.0F, 20.0F, kWalk}, std::tuple{0.0F, 20.0F, 30.0F, kStand},
          std::tuple{0.0F, 1.0F, 2.0F, kRun}, std::tuple{30.0F, 1.0F, 20.0F, kStand}}) {
        standIn(kBackUp);
        target.setLocation({.position = {.y = height, .z = 10.0F}});
        stranger_.setWalkTarget(&target, least, most);
        input() = {};
        input().action_state.walk = true;
        input().action_state.backup = true;
        frame();
        EXPECT_EQ(wanted(), move) << move;
    }
    EXPECT_THAT(consoleLines(),
                ::testing::ElementsAre("Stranger confused while following Target",
                                       "Stranger confused while walking to scriptDest!"));
}

// While DebugActionPending holds, his frame has the console say what holds him back, before
// what isn't ported of his frame quits.
TEST_F(CStrangerFrameTest, WhileDebugActionPendingHoldsTheConsoleSaysWhatHoldsHim) {
    standIn(kStand);
    stranger_.grabber = &box_;
    frameQuittingAt("being dragged");
    EXPECT_THAT(consoleLines(), ::testing::IsEmpty());
    ON_CALL(actor_events_, evaluateCondition(::testing::Eq("DebugActionPending")))
        .WillByDefault(::testing::Return(true));
    frameQuittingAt("being dragged");
    EXPECT_THAT(consoleLines(), ::testing::ElementsAre("grabbedBy=Box"));
}

// Each thing that holds him back has its line, in the original's order.
TEST_F(CStrangerFrameTest, EachThingThatHoldsHimHasItsLine) {
    using ::testing::ElementsAre;
    const auto notes = [&] {
        stranger_.noteWhatHoldsHim();
        return consoleLines();
    };
    ON_CALL(actor_events_, evaluateCondition(::testing::Eq("DebugActionPending")))
        .WillByDefault(::testing::Return(true));
    standIn(kStand);
    EXPECT_THAT(notes(), ::testing::IsEmpty());
    stranger_.grabber = &box_;
    EXPECT_THAT(notes(), ElementsAre("grabbedBy=Box"));
    stranger_.grabber = nullptr;
    for (const auto &[object, door, climb, descend, line] :
         {std::tuple{"\"(none)\"", "\"(none)\"", "\"Ladder\"", "\"(none)\"", "ladder"},
          std::tuple{"\"(none)\"", "\"(none)\"", "\"(none)\"", "\"Ladder\"", "ladder"},
          std::tuple{"\"Box\"", "\"(none)\"", "\"(none)\"", "\"(none)\"", "pickup"},
          std::tuple{"\"(none)\"", "\"Door\"", "\"(none)\"", "\"(none)\"", "door"}}) {
        given(object, door, climb, descend);
        EXPECT_THAT(notes(), ElementsAre(line));
    }
    given("\"(none)\"", "\"(none)\"", "\"(none)\"", "\"(none)\"");
    for (const auto &[action, line] : {std::pair{stranger::kPickUpAction, "pickup"},
                                       std::pair{stranger::kOpenDoorAction, "door"},
                                       std::pair{stranger::kStashAction, "stashinventory"},
                                       std::pair{stranger::kPlaceAction, "placeobject"},
                                       std::pair{stranger::kPutDownAction, "putdownobject"},
                                       std::pair{stranger::kTossAction, "toss"},
                                       std::pair{stranger::kMeleeAction, "attackmelee"}}) {
        givenActionPending(action);
        EXPECT_THAT(notes(), ElementsAre(line)) << action;
    }
    givenActionPending(stranger::kNoAction);
    for (const auto &[state, line] :
         {std::pair{kOpenDoor, "door"}, std::pair{kOpenDoorSlideLeft, "door"},
          std::pair{kOpenDoorSlideRight, "door"}, std::pair{kSitting, "sitting"},
          std::pair{kHurt, "hurt"}}) {
        standIn(state);
        EXPECT_THAT(notes(), ElementsAre(line)) << state;
    }
    standIn(kStand);
    givenPushing();
    EXPECT_THAT(notes(), ElementsAre("pushedObject=Box"));
}

// Standing, nothing changes; strafe control of no more than 0.01 either way doesn't strafe.
TEST_F(CStrangerFrameTest, WithoutControlsHeStands) {
    standIn(kStand);
    frame();
    EXPECT_EQ(wanted(), -1);
    for (const float strafe : {0.01F, -0.01F, 0.0F}) {
        standIn(kWalk);
        input().strafe_speed = strafe;
        frame();
        EXPECT_EQ(wanted(), kStand);
    }
}

// Two full turns a second.
TEST_F(CStrangerFrameTest, HisTurnControlTurnsHim) {
    standIn(kStand);
    input().turn_speed = 0.5F;
    frame();
    EXPECT_EQ(stranger_.getOrientation().y, 0.5F * (kStep * kTurnRate));
}

// 2.5 of a walk's, 3.5 of a run's and 1.5 of a backing up's.
TEST_F(CStrangerFrameTest, HisStrafeIsTheMotionsShare) {
    for (const auto &[state, share] :
         {std::pair{kWalk, 2.5F}, std::pair{kRun, 3.5F}, std::pair{kBackUp, 1.5F}}) {
        standIn(state);
        stranger_.setPositionDelta({.x = 1.0F});
        input().strafe_speed = 2.0F;
        frame();
        EXPECT_FLOAT_EQ(position().x, 1.0F + (2.0F * kStep * share)) << state;
    }
}

// From a run, a running jump; from anything else, a standing one. Over a drop, he stays off the
// ground.
TEST_F(CStrangerFrameTest, AJumpLeavesTheGround) {
    for (const auto &[state, jump] :
         {std::pair{kRun, kRunJumpStart}, std::pair{kStand, kStandJumpStart},
          std::pair{kStrafeRight, kStandJumpStart}}) {
        standIn(state);
        stranger_.setLocation({.position = {.y = 1.0F}});
        input() = {};
        input().action_state.jump = true;
        frame();
        EXPECT_EQ(wanted(), jump);
        EXPECT_FALSE(stranger_.isOnGround());
    }
}

TEST_F(CStrangerFrameTest, TakingSomethingUpInHandHeCantJump) {
    givenLayerAction(14);
    standIn(kStand);
    input().action_state.jump = true;
    frame();
    EXPECT_TRUE(stranger_.isOnGround());
}

TEST_F(CStrangerFrameTest, UsingHisItemIsntPorted) {
    standIn(kStand);
    input().action_state.use_item = true;
    expectEachQuitsNotPorted("CHero", {{"tryUseSelectedItem", [&] { stranger_.runFrame(kStep); }}});
}

// Off the ground, or pushing, his controls don't move him; jumping or falling, he's in the air.
TEST_F(CStrangerFrameTest, OutOfHisStandingStatesHisControlsDontMoveHim) {
    standIn(kWalk);
    stranger_.leaveGround();
    input().action_state.run = true;
    input().action_state.walk = true;
    frame();
    EXPECT_EQ(wanted(), -1);
    standIn(kPush);
    frame();
    EXPECT_EQ(wanted(), -1);
    EXPECT_TRUE(stranger_.isOnGround());
    for (const int state : {kRunJumpStart, kStandJumpEnd}) {
        standIn(state);
        stranger_.setLocation({.position = {.y = 1.0F}});
        frame();
        EXPECT_FALSE(stranger_.isOnGround()) << state;
    }
    standIn(kFalling);
    frame();
    EXPECT_TRUE(stranger_.isOnGround());
}

// Picking something up, opening a door, sitting, hurt or dead, his controls don't move him.
TEST_F(CStrangerFrameTest, BusyHisControlsDontMoveHim) {
    const auto expectStill = [&](int state, std::string_view why) {
        standIn(state);
        input().action_state.walk = true;
        input().action_state.jump = true;
        frame();
        EXPECT_EQ(wanted(), -1) << why;
        EXPECT_TRUE(stranger_.isOnGround()) << why;
    };
    for (const int state :
         {kHurt, kDie, kDead, kOpenDoor, kOpenDoorSlideLeft, kOpenDoorSlideRight, kSitting}) {
        expectStill(state, std::format("state {}", state));
    }
    given("\"Box\"", "\"(none)\"", "\"(none)\"", "\"(none)\"");
    expectStill(kStand, "an object to pick up");
    given("\"(none)\"", "\"Door\"", "\"(none)\"", "\"(none)\"");
    expectStill(kStand, "a door to open");
    for (const int action : {4, 5}) {
        givenActionPending(action);
        expectStill(kStand, std::format("action {}", action));
    }
    givenHitPoints(0.0F);
    expectStill(kStand, "no hit points");
}

TEST_F(CStrangerFrameTest, WithHitPointsLeftHisControlsMoveHim) {
    givenHitPoints(0.5F);
    standIn(kStand);
    input().action_state.walk = true;
    frame();
    EXPECT_EQ(wanted(), kWalk);
}

// His strafing motion's sideways step counts double, so the stand's controls still steer.
TEST_F(CStrangerFrameTest, StrafingHisControlsStillSteer) {
    for (const int state : {kStrafeLeft, kStrafeRight}) {
        standIn(state);
        input() = {};
        frame();
        EXPECT_EQ(wanted(), kStand);
    }
}

TEST_F(CStrangerFrameTest, WhatIsntPortedOfHisFrameQuits) {
    given("\"(none)\"", "\"(none)\"", "\"Ladder\"", "\"(none)\"");
    standIn(kStand);
    const auto run = [&] { stranger_.runFrame(kStep); };
    expectEachQuitsNotPorted("CStranger", {{"climbing a ladder", run}});
    given("\"(none)\"", "\"(none)\"", "\"(none)\"", "\"Ladder\"");
    expectEachQuitsNotPorted("CStranger", {{"descending a ladder", run}});
    given("\"(none)\"", "\"(none)\"", "\"(none)\"", "\"(none)\"");
    stranger_.grabber = &box_;
    expectEachQuitsNotPorted("CStranger", {{"being dragged", run}});
    stranger_.grabber = nullptr;
    givenPushing();
    ASSERT_EQ(stranger_.getPushedObject(), &box_);
    standIn(kStand);
    expectEachQuitsNotPorted("CStranger", {{"pushing a box", run}});
}

// The box he reaches into opens as he rummages; anything else he rummages for doesn't.
TEST_F(CStrangerFrameTest, RummagingInAnAmmoBoxOpensIt) {
    given("\"Ammo\"", "\"(none)\"", "\"(none)\"", "\"(none)\"");
    standIn(kRummage);
    expectEachQuitsNotPorted("CAmmoBox", {{"openBox", [&] { stranger_.runFrame(kStep); }}});
    given("\"Box\"", "\"(none)\"", "\"(none)\"", "\"(none)\"");
    standIn(kRummage);
    frame();
    given("\"(none)\"", "\"(none)\"", "\"(none)\"", "\"(none)\"");
    standIn(kRummage);
    frame();
}

// His motion and the move his controls gave move him, and are taken.
TEST_F(CStrangerFrameTest, HisMoveMovesHim) {
    standIn(kStand);
    stranger_.setPositionDelta({.x = 1.0F, .z = 2.0F});
    frame();
    EXPECT_THAT(position(), ::testing::FieldsAre(1.0F, 0.0F, 2.0F));
    EXPECT_THAT(stranger_.getPositionDelta(), ::testing::FieldsAre(0.0F, 0.0F, 0.0F));
}

// Sitting on his ground, or at a NaN height, he doesn't move; above it he does.
TEST_F(CStrangerFrameTest, SittingOnHisGroundHeDoesntMove) {
    for (const auto &[height, moved] :
         {std::pair{0.0F, 0.0F}, std::pair{std::numeric_limits<float>::quiet_NaN(), 0.0F},
          std::pair{1.0F, 1.0F}}) {
        standIn(kSitting);
        stranger_.setLocation({.position = {.y = height}});
        stranger_.setPositionDelta({.x = 1.0F});
        frame();
        EXPECT_EQ(position().x, moved) << height;
    }
}

TEST_F(CStrangerFrameTest, SittingOnAPlatformHeMoves) {
    CPlatform platform{classes_};
    actor_set_.setGround(0.0F, &platform, {.y = 1.0F});
    standIn(kSitting);
    ASSERT_EQ(stranger_.getStandingPlatform(), &platform);
    stranger_.setPositionDelta({.x = 1.0F});
    frame();
    EXPECT_EQ(position().x, 1.0F);
}

// His jumps carry him forward, 18 units a second running and 10 standing, and gravity pulls him
// as they rise. As a standing jump starts his own move moves him, and as it ends he neither rises
// nor falls. Falling, and landing from a fall, only gravity moves him.
TEST_F(CStrangerFrameTest, HisJumpsCarryHimForward) {
    struct SCase {
        int state = kStand;
        common::CVector3f moved;
    };
    const float fallen = -(kGravityStep * kStep);
    for (const SCase &test :
         {SCase{.state = kRunJumpStart, .moved = {.z = 18.0F * kStep}},
          SCase{.state = kRunJumpMiddle, .moved = {.y = fallen, .z = 18.0F * kStep}},
          SCase{.state = kRunJumpEnd, .moved = {.z = 18.0F * kStep}},
          SCase{.state = kStandJumpStart, .moved = {.x = 1.0F, .y = 1.0F}},
          SCase{.state = kStandJumpMiddle, .moved = {.y = fallen, .z = 10.0F * kStep}},
          SCase{.state = kStandJumpEnd, .moved = {.x = 1.0F}},
          SCase{.state = kFalling, .moved = {.y = fallen}},
          SCase{.state = kFallEnd, .moved = {.y = fallen}}}) {
        standIn(test.state);
        inTheAir(10.0F, 0.0F);
        stranger_.setPositionDelta({.x = 1.0F, .y = 1.0F});
        frame();
        EXPECT_FLOAT_EQ(position().x, test.moved.x) << test.state;
        EXPECT_FLOAT_EQ(position().y, 10.0F + test.moved.y) << test.state;
        EXPECT_FLOAT_EQ(position().z, test.moved.z) << test.state;
    }
}

// Descending from a jump, his speed forward slows by half its start each second.
TEST_F(CStrangerFrameTest, DescendingHisJumpSlows) {
    for (const auto &[middle, land, speed] :
         {std::tuple{kRunJumpMiddle, kRunJumpLand, 18.0F},
          std::tuple{kStandJumpMiddle, kStandJumpLand, 10.0F}}) {
        standIn(middle);
        inTheAir(10.0F, 0.0F);
        frame();
        stranger_.getModel().jumpToMotion(land, 0.0F);
        float start = position().z;
        frame();
        EXPECT_FLOAT_EQ(position().z - start, speed * kStep) << land;
        start = position().z;
        frame();
        EXPECT_FLOAT_EQ(position().z - start, (speed - (speed * 0.5F * kStep)) * kStep) << land;
        EXPECT_EQ(wanted(), -1);
    }
}

// With no speed forward left as he descends, he falls.
TEST_F(CStrangerFrameTest, DescendingWithNoSpeedLeftHeFalls) {
    standIn(kStandJumpLand);
    inTheAir(10.0F, 0.0F);
    frame();
    EXPECT_EQ(wanted(), kFalling);
}

// Landing slower than 20 units a second, he finishes his fall or jump, his feet as loud as 1 and
// a 40th for each unit a second.
TEST_F(CStrangerFrameTest, HeLandsSoftly) {
    for (const auto &[state, landing] :
         {std::pair{kFalling, kFallEnd}, std::pair{kRunJumpLand, kRunJumpEnd},
          std::pair{kStandJumpLand, kStandJumpEnd}}) {
        standIn(state);
        inTheAir(0.05F, -5.0F);
        stranger_.footsteps.clear();
        frame(kFallStep);
        EXPECT_EQ(wanted(), landing);
        EXPECT_TRUE(stranger_.isOnGround());
        EXPECT_EQ(position().y, 0.0F);
        EXPECT_THAT(stranger_.footsteps, ::testing::ElementsAre(1.0F + (6.0F * 0.025F)));
        EXPECT_TRUE(stranger_.damage.empty());
        EXPECT_THAT(consoleLines(), ::testing::ElementsAre("Splat at -1.60 fps"));
    }
}

// 5 hit points for each unit a second over 20.
TEST_F(CStrangerFrameTest, AHardLandingHurtsHim) {
    standIn(kFalling);
    inTheAir(0.5F, -29.0F);
    frame(kFallStep);
    EXPECT_EQ(wanted(), kFallEndHurt);
    ASSERT_EQ(stranger_.damage.size(), 1U);
    EXPECT_EQ(stranger_.damage[0].damage_amount, 50.0F);
    EXPECT_EQ(stranger_.damage[0].damage_type, EDamageType::kAttackGeneric);
    EXPECT_THAT(stranger_.footsteps, ::testing::ElementsAre(1.75F));
    EXPECT_TRUE(stranger_.sounds.empty());
}

// Over 100 hit points' worth, the fall harms him as a fall, plenty, and he lies splattered.
TEST_F(CStrangerFrameTest, AFatalFallSplattersHim) {
    standIn(kFalling);
    inTheAir(0.5F, -49.0F);
    frame(kFallStep);
    EXPECT_EQ(wanted(), kFallEndSplat);
    ASSERT_EQ(stranger_.damage.size(), 1U);
    EXPECT_EQ(stranger_.damage[0].damage_amount, 9999.0F);
    EXPECT_EQ(stranger_.damage[0].damage_type, EDamageType::kFall);
    EXPECT_THAT(stranger_.sounds, ::testing::ElementsAre("fall-?.wav"));
    EXPECT_TRUE(stranger_.footsteps.empty());
}

TEST_F(CStrangerFrameTest, LandingHardWithNoHitPointsLeftSplattersHim) {
    givenHitPoints(0.0F);
    standIn(kFalling);
    inTheAir(0.5F, -29.0F);
    frame(kFallStep);
    EXPECT_EQ(wanted(), kFallEndSplat);
    EXPECT_THAT(stranger_.sounds, ::testing::ElementsAre("fall-?.wav"));
}

// God mode takes the harm from a fatal fall, and he only lands hurt.
TEST_F(CStrangerFrameTest, AFallWithNoHarmTakenIsntFatal) {
    stranger_.god_mode = true;
    standIn(kFalling);
    inTheAir(0.5F, -49.0F);
    frame(kFallStep);
    EXPECT_EQ(wanted(), kFallEndHurt);
    EXPECT_THAT(stranger_.footsteps, ::testing::ElementsAre(1.0F + (50.0F * 0.025F)));
}

// Rising, so as not to fall fast.
TEST_F(CStrangerFrameTest, OffTheGroundOverHalfASecondHeFalls) {
    standIn(kStand);
    inTheAir(1.0F, 100.0F);
    for (int step = 0; step < 2; ++step) {
        frame(0.25F);
        EXPECT_EQ(wanted(), -1);
    }
    frame(0.25F);
    EXPECT_EQ(wanted(), kFalling);
    EXPECT_FALSE(stranger_.isOnGround());
}

// In steps short enough for his run's motion, started again each step, not to end; 64 of them
// make exactly a second.
TEST_F(CStrangerFrameTest, RunningOffTheGroundOverASecondHeFalls) {
    constexpr float kRunStep = 1.0F / 64.0F;
    standIn(kRun);
    inTheAir(1.0F, 100.0F);
    for (int step = 0; step < 64; ++step) {
        stranger_.getModel().jumpToMotion(kRun, 0.0F);
        frame(kRunStep);
        ASSERT_EQ(wanted(), -1) << step;
    }
    stranger_.getModel().jumpToMotion(kRun, 0.0F);
    frame(kRunStep);
    EXPECT_EQ(wanted(), kFalling);
}

// Faster than 20 units a second, he falls at once.
TEST_F(CStrangerFrameTest, FallingFastHeFalls) {
    standIn(kStand);
    inTheAir(100.0F, -19.0F);
    frame();
    EXPECT_EQ(wanted(), -1);
    inTheAir(100.0F, -20.0F);
    frame();
    EXPECT_EQ(wanted(), kFalling);
}

// His frame, from his process, as far as it is ported.
// His frame ends with his inventory's, which charges a light gun he holds but not in hand.
TEST_F(CStrangerFrameTest, HisProcessRunsHisFrame) {
    givenWeapon("CLightGun");
    standIn(kStand);
    const auto &gun = dynamic_cast<const CWeapon &>(*stranger_.getInventory().getItems()[0]);
    const int rounds = gun.getAmmoCount();
    stranger_.process(1.0F);
    EXPECT_GT(gun.getAmmoCount(), rounds);
}

// One step, then the game's own put back.
TEST_F(CStrangerFrameTest, HisProcessTakesOneStep) {
    stranger_.stand_in_frames = true;
    stranger_.game = &classes_.getGame();
    for (const int state : {kStand, kPush, kPickUpCrateShelf, kPutDownCrateShelf, kOpenDoor}) {
        standIn(state);
        classes_.getGame().slamDT(0.05F);
        stranger_.steps.clear();
        stranger_.process(kStep);
        EXPECT_THAT(stranger_.steps, ::testing::ElementsAre(kStep)) << state;
        EXPECT_EQ(classes_.getGame().getDeltaTimeFloat(), 0.05F);
    }
}

// Jumping, falling, picking up and putting down but at a shelf, rummaging, or attacking hand to
// hand, he takes four quarter steps.
TEST_F(CStrangerFrameTest, InFinerMotionsHisProcessTakesQuarterSteps) {
    stranger_.stand_in_frames = true;
    stranger_.game = &classes_.getGame();
    const auto expectQuarters = [&](int state) {
        standIn(state);
        classes_.getGame().slamDT(0.05F);
        stranger_.steps.clear();
        stranger_.process(4.0F * kStep);
        EXPECT_THAT(stranger_.steps, ::testing::ElementsAre(kStep, kStep, kStep, kStep)) << state;
        EXPECT_EQ(classes_.getGame().getDeltaTimeFloat(), 0.05F);
    };
    for (const int state :
         {kRunJumpStart, kFallEndSplat, kPickUp, kPickUpCrate, kPutDownCrate, kRummage}) {
        expectQuarters(state);
    }
    givenActionPending(7);
    expectQuarters(kStand);
}

// Standing on nothing with no hero near, his frame isn't run.
TEST_F(CStrangerFrameTest, AwayFromTheHeroesHisProcessStops) {
    stranger_.stand_in_frames = true;
    standIn(kStand);
    actor_mission_.setHeroes({});
    stranger_.process(kStep);
    EXPECT_TRUE(stranger_.steps.empty());
}

TEST_F(CStrangerFrameTest, FallingHeIsntSentToFallAgain) {
    standIn(kFalling);
    inTheAir(100.0F, 0.0F);
    frame();
    EXPECT_EQ(wanted(), -1);
    EXPECT_FALSE(stranger_.isOnGround());
}

class CStrangerArmsTest : public CStrangerFrameTest {
protected:
    // His frame, as far as it is ported with his guns drawn.
    void drawnFrame() {
        expectEachQuitsNotPorted(
            "CStranger", {{"choosing the weapon he draws", [&] { stranger_.runFrame(kStep); }}});
    }

    [[nodiscard]] std::ptrdiff_t clicks() const {
        return std::ranges::count(stranger_.sounds, "flashlit.wav");
    }
};

TEST_F(CStrangerArmsTest, HisDrawControlDrawsHisGunsThenPutsThemAway) {
    standIn(kStand);
    input().action_state.draw = true;
    drawnFrame();
    EXPECT_TRUE(stranger_.areGunsDrawn());
    frame();
    EXPECT_FALSE(stranger_.areGunsDrawn());
    EXPECT_EQ(clicks(), 0);
}

// Lit, his guns are drawn; put away, his flashlight goes out.
TEST_F(CStrangerArmsTest, HisLightControlLightsHisFlashlightOnAWeaponThatTakesIt) {
    givenWeapon("CGun");
    standIn(kStand);
    input().action_state.light = true;
    drawnFrame();
    EXPECT_TRUE(stranger_.isFlashlightOn());
    EXPECT_TRUE(stranger_.areGunsDrawn());
    EXPECT_EQ(clicks(), 1);
    drawnFrame();
    EXPECT_FALSE(stranger_.isFlashlightOn());
    EXPECT_TRUE(stranger_.areGunsDrawn());
    EXPECT_EQ(clicks(), 2);
    drawnFrame();
    input().action_state.light = false;
    input().action_state.draw = true;
    frame();
    EXPECT_FALSE(stranger_.isFlashlightOn());
    EXPECT_FALSE(stranger_.areGunsDrawn());
    EXPECT_EQ(clicks(), 4);
}

TEST_F(CStrangerArmsTest, WithoutAWeaponThatTakesItHisFlashlightStaysOut) {
    givenEmptyHanded();
    standIn(kStand);
    input().action_state.light = true;
    frame();
    givenWeapon("CLightGun");
    standIn(kStand);
    frame();
    EXPECT_FALSE(stranger_.isFlashlightOn());
    EXPECT_FALSE(stranger_.areGunsDrawn());
    EXPECT_EQ(clicks(), 0);
}

// Sitting or hurt, his controls and arms rest.
TEST_F(CStrangerArmsTest, SittingOrHurtHisArmsRest) {
    for (const int state : {kSitting, kHurt}) {
        givenLayerAction(15);
        standIn(state);
        input().action_state.draw = true;
        frame();
        EXPECT_FALSE(stranger_.areGunsDrawn()) << state;
        EXPECT_EQ(stranger_.getLayerActionIndex(), 15) << state;
    }
}

// Taking something up ends once his right hand has nothing in it. He finds his ground first, which
// carrying anything he would need computePickup to.
TEST_F(CStrangerArmsTest, HisTakingUpEndsWithNothingInHisRightHand) {
    standIn(kStand);
    givenInHisRightHand("\"Box\"");
    givenLayerAction(14);
    standIn(kStand);
    frameQuittingAt("holding a crate");
    EXPECT_EQ(stranger_.getLayerActionIndex(), 14);
    givenInHisRightHand("\"(none)\"");
    givenLayerAction(14);
    standIn(kStand);
    frame();
    EXPECT_EQ(stranger_.getLayerActionIndex(), 0);
}

// From his holsters he heads back for his stand, the way he came.
TEST_F(CStrangerArmsTest, HisArmsPlayOnTowardTheirPose) {
    givenLayerAction(1);
    standIn(kStand);
    frame();
    EXPECT_EQ(stranger_.getLayerActionIndex(), 0);
    EXPECT_NEAR(stranger_.getLayerActionT(), 0.7F, 1e-5F);
    givenLayerAction(1);
    standIn(kStand);
    frameQuittingAt("applyArmAimRotation", 0.0F);
    EXPECT_EQ(stranger_.getLayerActionIndex(), 1);
}

// Reaching his coat pocket puts his gas mask away; then he heads for his stand.
TEST_F(CStrangerArmsTest, WithHisGasMaskInHandHisArmsPutItInHisCoatPocket) {
    givenLayerAction(15);
    stranger_.setGasMaskState(EGasMaskState::kInHand);
    standIn(kStand);
    frame();
    EXPECT_EQ(stranger_.getGasMaskState(), EGasMaskState::kAway);
    EXPECT_EQ(stranger_.getLayerActionIndex(), 2);
    EXPECT_EQ(stranger_.getLayerActionT(), 1.0F);
}

// Reaching its pose takes it in hand, and from there it goes back to his coat pocket; reaching his
// coat pocket on the way leaves it on his face.
TEST_F(CStrangerArmsTest, WithHisGasMaskOnHisFaceHisArmsGoToIt) {
    givenLayerAction(15);
    stranger_.setGasMaskState(EGasMaskState::kOnFace);
    standIn(kStand);
    frame(0.05F);
    EXPECT_EQ(stranger_.getGasMaskState(), EGasMaskState::kInHand);
    EXPECT_EQ(stranger_.getLayerActionIndex(), 15);
    EXPECT_NEAR(stranger_.getLayerActionT(), 0.5F, 1e-4F);
    givenLayerAction(2, 1.0F);
    stranger_.setGasMaskState(EGasMaskState::kOnFace);
    standIn(kStand);
    frame();
    EXPECT_EQ(stranger_.getGasMaskState(), EGasMaskState::kOnFace);
    EXPECT_EQ(stranger_.getLayerActionIndex(), 15);
    EXPECT_NEAR(stranger_.getLayerActionT(), 0.3F, 1e-4F);
}

// Back at his stand, an attack hand to hand is done, though not at his coat pocket; placing
// something, he stands, his action button resting.
TEST_F(CStrangerArmsTest, AtHisStandAnAttackHandToHandIsDone) {
    given(SFields{.action = 7, .layer_action = 15});
    stranger_.setGasMaskState(EGasMaskState::kInHand);
    standIn(kStand);
    frame();
    EXPECT_EQ(stranger_.getActionPending(), 7);
    givenActionPending(7);
    standIn(kStand);
    frame();
    EXPECT_EQ(stranger_.getActionPending(), 0);
    given(SFields{.action = 2, .layer_action = 1});
    standIn(kStand);
    input().action_state.fire = true;
    frame();
    EXPECT_EQ(stranger_.getActionPending(), 2);
    EXPECT_EQ(stranger_.getLayerActionIndex(), 0);
}

TEST_F(CStrangerArmsTest, FireWithNoActionUnderWayActs) {
    standIn(kStand);
    input().action_state.fire = true;
    expectEachQuitsNotPorted("CStranger",
                             {{"tryThrowDynamite", [&] { stranger_.runFrame(kStep); }}});
}

TEST_F(CStrangerArmsTest, WhatIsntPortedOfHisArmsQuits) {
    const auto run = [&] { stranger_.runFrame(kStep); };
    for (const int layer_action : {6, 7, 8, 12, 13}) {
        givenLayerAction(layer_action);
        standIn(kStand);
        expectEachQuitsNotPorted("CStranger", {{"a weapon's layer action", run}});
    }
    givenActionPending(1);
    standIn(kStand);
    frame();
    EXPECT_EQ(stranger_.getLayerActionIndex(), 2);
    expectEachQuitsNotPorted("CHero",
                             {{"addCarriedItemToInventory", [&] { stranger_.runFrame(0.05F); }}});
    givenActionPending(3);
    standIn(kStand);
    expectEachQuitsNotPorted("CStranger", {{"tossing", run}});
    given(SFields{.weapon = "\"Box\""});
    standIn(kStand);
    expectEachQuitsNotPorted("CStranger", {{"holding his weapon", run}});
    given(SFields{.weapon = "\"Box\"", .action = 2});
    standIn(kStand);
    expectEachQuitsNotPorted("CStranger", {{"putting his weapon away", run}});
}

constexpr float kRootHalf = 0.70710678F;

class CStrangerPoseTest : public CStrangerFrameTest {
protected:
    using CStrangerFrameTest::CStrangerFrameTest;

    static constexpr common::CQuaternion4f kUnturned{.w = 1.0F};
    static constexpr common::CQuaternion4f kSpine{.w = kRootHalf, .y = kRootHalf};
    static constexpr common::CQuaternion4f kForearm{.w = kRootHalf, .x = kRootHalf};

    // His frame, in the layer action that far through, standing in the state, with no time for
    // his arms to play on.
    void poseIn(int state, int layer_action, float layer_action_t) {
        givenLayerAction(layer_action, layer_action_t);
        standIn(state);
        frame(0.0F);
    }

    [[nodiscard]] common::CQuaternion4f rotation(int bone) {
        return stranger_.getModel().getPose().pose_data.bone_rotations.at(
            static_cast<std::size_t>(bone));
    }

    [[nodiscard]] common::CQuaternion4f spine1() {
        return rotation(stranger_.getBones().spine1);
    }
};

// Away from his stand, his layer action's motion poses his spine1 wholly, and nothing else of his.
TEST_F(CStrangerPoseTest, AwayFromHisStandHisLayerActionPosesHisUpperBody) {
    poseIn(kStand, 15, 0.4F);
    EXPECT_EQ(spine1(), slerpQuaternion(kUnturned, kSpine, 1.0F));
    EXPECT_EQ(rotation(stranger_.getBones().bones.right_forearm), kUnturned);
}

// From his stand by how far through he is, back to it by how far he has to go, and no more than
// wholly.
TEST_F(CStrangerPoseTest, FromOrToHisStandItIsBlendedByHowFarAwayItIs) {
    struct SCase {
        int layer_action = 0;
        float through = 0.0F;
        float blend = 0.0F;
    };
    for (const SCase &test : {SCase{.layer_action = 2, .through = 0.25F, .blend = 0.25F},
                              SCase{.layer_action = 16, .through = 0.25F, .blend = 0.75F},
                              SCase{.layer_action = 2, .through = 2.0F, .blend = 1.0F}}) {
        poseIn(kStand, test.layer_action, test.through);
        EXPECT_EQ(spine1(), slerpQuaternion(kUnturned, kSpine, test.blend))
            << test.layer_action << " at " << test.through;
    }
}

TEST_F(CStrangerPoseTest, AtHisStandHisLayerActionIsLeftOff) {
    poseIn(kStand, 0, 0.0F);
    EXPECT_EQ(spine1(), kUnturned);
}

TEST_F(CStrangerPoseTest, GrabbedHurtDyingOrDeadHisLayerActionIsLeftOff) {
    for (const int state : {kGetGrabbed, kHurt, kDie, kDead}) {
        poseIn(state, 15, 0.0F);
        EXPECT_EQ(spine1(), kUnturned) << state;
    }
}

// Reaching his holsters, his hands turn as far toward his forearms as he is through it.
TEST_F(CStrangerPoseTest, ReachingHisHolstersHisHandsTurnWithHisForearms) {
    const SHeroBones &bones = stranger_.getBones().bones;
    poseIn(kSitting, 0, 0.5F);
    const common::CQuaternion4f half = slerpQuaternion(kUnturned, kForearm, 0.5F);
    EXPECT_EQ(rotation(bones.right_hand), half);
    EXPECT_EQ(rotation(bones.left_hand), half);
    poseIn(kSitting, 2, 0.5F);
    EXPECT_EQ(rotation(bones.right_hand), kUnturned);
}

// Sitting, his arms don't play on, so each is reached as it was given.
TEST_F(CStrangerPoseTest, WhatIsntPortedOfHisPoseQuits) {
    for (const int state : {kPickUp, kPickUpWaist, kPutDownWaist, kPickUpCrate, kPickUpCrateShelf,
                            kPutDownCrate, kPutDownCrateShelf, kPullLever}) {
        standIn(state);
        frameQuittingAt("turning toward what he reaches for");
    }
    givenLayerAction(14);
    standIn(kSitting);
    frameQuittingAt("holding a crate");
    givenLayerAction(1);
    standIn(kSitting);
    frameQuittingAt("applyArmAimRotation");
    for (const int layer_action : {3, 4, 6, 7, 8, 9}) {
        givenLayerAction(layer_action, 0.5F);
        standIn(kSitting);
        frameQuittingAt("turning his upper body to his aim");
    }
    given(SFields{.weapon = "\"Box\""});
    standIn(kSitting);
    frameQuittingAt("aiming his gun by hand");
}

// Blended by no more than a ten thousandth, or a NaN share, his layer action is left off, and so
// is what of it isn't ported.
TEST_F(CStrangerPoseTest, ALayerActionBarelyBlendedIsLeftOff) {
    for (const float through : {0.0001F, std::numeric_limits<float>::quiet_NaN(), -0.5F}) {
        givenLayerAction(6, through);
        standIn(kSitting);
        frame();
    }
    givenLayerAction(6, 0.00011F);
    standIn(kSitting);
    frameQuittingAt("turning his upper body to his aim");
}

TEST_F(CStrangerPoseTest, ALayerActionPastHisLastIsFatal) {
    for (const int layer_action : {17, -1}) {
        givenLayerAction(layer_action);
        standIn(kSitting);
        EXPECT_THAT([&] { stranger_.runFrame(kStep); },
                    ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                        "CStranger::makeDrawDecision - draw motion out of range!")))
            << layer_action;
    }
}

constexpr int kLadderUp = 42;
constexpr int kLadderDown = 43;

// His coat of 56 points, colliding with his forearms, left then right. Unseen, it isn't stepped,
// so it keeps the wind his frame gives it. Hurt, his layer actions aren't blended, so none quits.
class CStrangerClothTest : public CStrangerPoseTest {
protected:
    static constexpr int kLeft = 0;
    static constexpr int kRight = 1;
    static constexpr int kFree = -1;

    explicit CStrangerClothTest(std::span<const std::string_view> state_names =
                                    std::span(stranger::kStateNames).first(kStateCount))
        : CStrangerPoseTest(state_names) {
        ON_CALL(keyframed_models_, loadOwnedModel)
            .WillByDefault([](CKeyFramedModel &model, std::string_view name) { model.load(name); });
        std::string points;
        for (int point = 0; point < 56; ++point) {
            points += "0,0,0\n";
        }
        givenFile("models\\coat.kfm", clothModelText(points, 56, "", 0));
        givenFile("models\\coat.cth",
                  clothText("coat.kfm", "0.1,32,0.9,0.1,0.5,0.5,0.1,0.1", "0\n// list\n",
                            "2\n\"Bip01 L Forearm\",0.1,0.1, 0,0,0, 0,0,0, 1\n"
                            "\"Bip01 R Forearm\",0.1,0.1, 0,0,0, 0,0,0, 1\n"));
        CClothList &cloths = stranger_.getClothList();
        cloths.setFilenames({"coat.cth"});
        cloths.load();
        cloths.setup({}, {}, nullptr);
    }

    [[nodiscard]] const CCloth &coat() {
        return *stranger_.getClothList().getCloths().front();
    }

    // The bone whose end holds the point, or kFree.
    [[nodiscard]] int heldBy(int point) {
        return coat().getVertices()[static_cast<std::size_t>(point)].collide_bone_index;
    }
};

// Late reaching his holsters, and early leaving them, his forearms hold his sleeves' ends; the
// pocket's point the left sleeve shares is let go again.
TEST_F(CStrangerClothTest, AtHisHolstersHisForearmsHoldHisSleeves) {
    for (const auto [layer_action, through] : {std::pair{0, 0.8F}, std::pair{1, 0.29F}}) {
        poseIn(kHurt, layer_action, through);
        for (const int point : {51, 52, 53, 54, 55}) {
            EXPECT_EQ(heldBy(point), kLeft) << layer_action << " point " << point;
        }
        for (const int point : {32, 33, 34, 35, 36, 37}) {
            EXPECT_EQ(heldBy(point), kRight) << layer_action << " point " << point;
        }
        EXPECT_EQ(heldBy(50), kFree);
        EXPECT_EQ(heldBy(47), kFree);
    }
    for (const auto [layer_action, through] :
         {std::pair{0, 0.7F}, std::pair{1, 0.3F}, std::pair{2, 0.8F}}) {
        poseIn(kHurt, layer_action, through);
        EXPECT_EQ(heldBy(51), kFree) << layer_action << " at " << through;
        EXPECT_EQ(heldBy(32), kFree) << layer_action << " at " << through;
    }
}

// Over the middle of reaching into his coat pocket, his left forearm holds it open.
TEST_F(CStrangerClothTest, AtHisCoatPocketHisLeftForearmHoldsItOpen) {
    for (const auto [layer_action, through] :
         {std::pair{2, 0.6F}, std::pair{3, 0.49F}, std::pair{4, 0.39F}, std::pair{5, 0.61F},
          std::pair{9, 0.39F}, std::pair{15, 0.79F}}) {
        poseIn(kHurt, layer_action, through);
        EXPECT_EQ(heldBy(47), kLeft) << layer_action << " at " << through;
        EXPECT_EQ(heldBy(50), kLeft) << layer_action << " at " << through;
        EXPECT_EQ(heldBy(51), kFree) << layer_action << " at " << through;
    }
    for (const auto [layer_action, through] :
         {std::pair{2, 0.5F}, std::pair{15, 0.3F}, std::pair{15, 0.8F}}) {
        poseIn(kHurt, layer_action, through);
        EXPECT_EQ(heldBy(47), kFree) << layer_action << " at " << through;
    }
}

TEST_F(CStrangerClothTest, DeadHisForearmsLetGo) {
    poseIn(kHurt, 0, 0.8F);
    EXPECT_EQ(heldBy(51), kLeft);
    stranger_.setLifecycleState(EActorLifecycleState::kDestroyed);
    poseIn(kHurt, 0, 0.8F);
    EXPECT_EQ(heldBy(51), kFree);
}

// Climbing up the air blows down his coat, climbing down up it.
TEST_F(CStrangerClothTest, ClimbingBlowsHisCoat) {
    poseIn(kLadderUp, 0, 0.0F);
    EXPECT_EQ(coat().getWindVelocity().z, -20.0F);
    poseIn(kLadderDown, 0, 0.0F);
    EXPECT_EQ(coat().getWindVelocity().z, 20.0F);
    poseIn(kStand, 0, 0.0F);
    EXPECT_EQ(coat().getWindVelocity().z, 20.0F);
}

// BW1's skeleton's states up to his ladders: running and walking strafes after his back-up, and
// door pushes and pulls after his door slides.
constexpr auto kBw1StateNames = std::to_array<std::string_view>({"STAND",
                                                                 "WALK",
                                                                 "BACKUP",
                                                                 "RUN_BACKUP",
                                                                 "RUN",
                                                                 "STRAFE_L",
                                                                 "STRAFE_R",
                                                                 "RUN_STRAFE_L",
                                                                 "RUN_STRAFE_R",
                                                                 "RUNNING_STRAFE_L",
                                                                 "RUNNING_STRAFE_R",
                                                                 "WALKING_STRAFE_L",
                                                                 "WALKING_STRAFE_R",
                                                                 "RUNNING_STRAFE_BACK_L",
                                                                 "RUNNING_STRAFE_BACK_R",
                                                                 "WALKING_STRAFE_BACK_L",
                                                                 "WALKING_STRAFE_BACK_R",
                                                                 "PUSH",
                                                                 "RUNJUMPSTART",
                                                                 "RUNJUMPMIDDLE",
                                                                 "RUNJUMPLAND",
                                                                 "RUNJUMPEND",
                                                                 "STANDJUMPSTART",
                                                                 "STANDJUMPMIDDLE",
                                                                 "STANDJUMPLAND",
                                                                 "STANDJUMPEND",
                                                                 "FALLING",
                                                                 "FALLEND",
                                                                 "FALLEND_HURT",
                                                                 "FALLEND_SPLAT",
                                                                 "PICKUP",
                                                                 "PUTDOWN",
                                                                 "PICKUP_WAIST",
                                                                 "PUTDOWN_WAIST",
                                                                 "PICKUP_CRATE",
                                                                 "PICKUP_CRATE_SHELF",
                                                                 "PUTDOWN_CRATE",
                                                                 "PUTDOWN_CRATE_SHELF",
                                                                 "RUMMAGE",
                                                                 "OPEN_DOOR",
                                                                 "OPEN_DOOR_SLIDE_LEFT",
                                                                 "OPEN_DOOR_SLIDE_RIGHT",
                                                                 "OPEN_DOOR_PUSH",
                                                                 "OPEN_DOOR_PULL",
                                                                 "PULL_LEVER",
                                                                 "GETGRABBED_FRONT",
                                                                 "GETGRABBED_BACK",
                                                                 "GETGRABBED",
                                                                 "ESCAPEGRAB",
                                                                 "HURT",
                                                                 "DIE_1",
                                                                 "DIE_2",
                                                                 "DIE_DROWN",
                                                                 "DIE",
                                                                 "DEAD",
                                                                 "LADDER_UP",
                                                                 "LADDER_DOWN"});
constexpr int kBw1LadderUp = 55;
constexpr int kBw1LadderDown = 56;
constexpr int kBw1Hurt = 49;

class CStrangerBw1ClothTest : public CStrangerClothTest {
protected:
    CStrangerBw1ClothTest() : CStrangerClothTest(kBw1StateNames) {}
};

// His states are found by name, so BW1's ladders blow his coat at its own numbers, and Nocturne's
// numbers, BW1's door push and pull, don't.
TEST_F(CStrangerBw1ClothTest, HisStatesAreFoundByName) {
    poseIn(kBw1LadderUp, 0, 0.0F);
    EXPECT_EQ(coat().getWindVelocity().z, -20.0F);
    poseIn(kBw1LadderDown, 0, 0.0F);
    EXPECT_EQ(coat().getWindVelocity().z, 20.0F);
    poseIn(kLadderUp, 0, 0.0F);
    EXPECT_EQ(coat().getWindVelocity().z, 20.0F);
    poseIn(kBw1Hurt, 0, 0.8F);
    EXPECT_EQ(heldBy(51), kLeft);
}

} // namespace
} // namespace nocturne::core
