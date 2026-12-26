#include "common/error/fatalerror.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/demonactortype.h"
#include "core/actor/meleeattacktypes.h"
#include "core/ammobox/ammobox.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/cloth/cloth.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/game/game.h"
#include "core/hero/gasmaskstate.h"
#include "core/hero/hero.h"
#include "core/hero/herobones.h"
#include "core/inv/inventory.h"
#include "core/lever/lever.h"
#include "core/melee/melee.h"
#include "core/platfrm/platform.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/stranger/stranger.h"
#include "core/stranger/stranger_functions.h"
#include "core/stranger/strangerstates.h"
#include "core/vecdir/vecdir.h"
#include "core/weapon/weapon.h"
#include "core/weapon/weaponstate.h"
#include "core/weapon/weapontype.h"
#include "core/xform/xform.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/clothfixture.h"
#include "tests/mocks/core/kindweapon.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/oneframemodel.h"
#include "tests/mocks/core/reachableactors.h"
#include "tests/mocks/core/strangermotions.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testenemy.h"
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
#include <memory>
#include <numbers>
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
    using CStranger::EAimLock;
    using CStranger::EArmSide;
    using CStranger::handleFireButton;
    using CStranger::leaveGround;
    using CStranger::left_arm_aim_;
    using CStranger::noteWhatHoldsHim;
    using CStranger::right_arm_aim_;
    using CStranger::setGasMaskState;
    using CStranger::setVelocity;
    using CStranger::tryThrowDynamite;
    using CStranger::updateWeaponPosition;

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
        // His pull of a lever, long enough to let go of it.
        motion_lengths_ = {{"state31", 20}};
        ON_CALL(keyframed_models_, loadModel(::testing::StrEq("stranger-hat.kfm")))
            .WillByDefault(::testing::ReturnRef(hat_model_));
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&stranger_});
        ladder_.setActorName("Ladder");
        door_.setActorName("Door");
        box_.setActorName("Box");
        ammo_box_.setActorName("Ammo");
        spear_.setActorName("Spear");
        spear_.bounds = CBoundingBox3D{.min = {}, .max = {.x = 0.5F, .y = 0.5F, .z = 4.0F}};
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

    // A version 2 record's, carrying the actors named, or "(none)", in his left and right hands.
    void givenInHisHands(std::string_view left, std::string_view right) {
        read(std::format("\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n{}\n{}\n", left, right),
             2, 1);
    }

    void givenInHisRightHand(std::string_view actor) {
        givenInHisHands("\"(none)\"", actor);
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
    // Long and slender enough to swing.
    CTestActor spear_{kTestBaseType};
    // The weapons a record may also name.
    std::vector<CDemonActor *> weapons_;

private:
    void read(const std::string &fields, int version, int hero_version) {
        CTestFieldsArchive &archive =
            archives_.emplace_back(stranger_, CStranger::kType, version, fields);
        archive.getClasses().setSavedVersion(CHero::kType, hero_version);
        archive.getClasses().setSavedVersion(CCharacter::kType, 1);
        for (CDemonActor *actor :
             std::array<CDemonActor *, 5>{&ladder_, &door_, &box_, &ammo_box_, &spear_}) {
            archive.addActor(*actor);
        }
        for (CDemonActor *weapon : weapons_) {
            archive.addActor(*weapon);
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

// A class of weapon for each kind, so his inventory takes one of each.
constexpr auto kKindTypes =
    std::to_array<CDemonActorType>({makeActorType("CKindGun", &CWeapon::kType, nullptr, 1),
                                    makeActorType("CKindShotgun", &CWeapon::kType, nullptr, 1),
                                    makeActorType("CKindLightGun", &CWeapon::kType, nullptr, 1),
                                    makeActorType("CKindDynamite", &CWeapon::kType, nullptr, 1),
                                    makeActorType("CKindTommyGun", &CWeapon::kType, nullptr, 1),
                                    makeActorType("CKindFlashlight", &CWeapon::kType, nullptr, 1),
                                    makeActorType("CKindUnused", &CWeapon::kType, nullptr, 1),
                                    makeActorType("CKindMelee", &CWeapon::kType, nullptr, 1),
                                    makeActorType("CKindBaron", &CWeapon::kType, nullptr, 1)});
constexpr CDemonActorType kTestMeleeType = makeActorType("CTestMelee", &CMelee::kType, nullptr, 1);

class CStrangerArmsTest : public CStrangerFrameTest {
protected:
    [[nodiscard]] std::ptrdiff_t clicks() const {
        return std::ranges::count(stranger_.sounds, "flashlit.wav");
    }

    // A weapon of the kind, named for it, taken into his inventory and selected.
    CKindWeapon &giveWeapon(EWeaponType kind) {
        const CDemonActorType &type = kKindTypes.at(std::to_underlying(kind));
        auto made = std::make_unique<CKindWeapon>(classes_, kind, type);
        CKindWeapon &weapon = *made;
        weapon.setActorName(type.class_name);
        EXPECT_EQ(stranger_.getInventory().addItem(std::move(made), false), nullptr);
        stranger_.getInventory().selectWeapon(&weapon, CInventory::kAnyWeaponGroup, 1);
        weapons_.push_back(&weapon);
        return weapon;
    }

    // His guns drawn or not, holding the weapon named or "(none)", his arms as far through the
    // layer action as given.
    void givenArms(bool guns_drawn, std::string_view weapon, int layer_action,
                   float layer_action_t) {
        given(SFields{.guns_drawn = guns_drawn,
                      .weapon = weapon,
                      .layer_action = layer_action,
                      .layer_action_t = layer_action_t});
        standIn(kStand);
    }

    // His frame, which past his arms quits at what of his pose and aim isn't ported.
    void armsFrame(float delta_time = kStep) {
        EXPECT_THROW(frame(delta_time), common::CFatalError);
    }

    // The actor named, or "(none)", in his right hand, his ground found first.
    void carrying(std::string_view actor) {
        standIn(kStand);
        givenInHisRightHand(actor);
    }

    // The layer action his arms are in and how far through.
    [[nodiscard]] std::pair<int, float> arms() const {
        return {stranger_.getLayerActionIndex(), stranger_.getLayerActionT()};
    }
};

TEST_F(CStrangerArmsTest, HisDrawControlDrawsHisGunsThenPutsThemAway) {
    standIn(kStand);
    input().action_state.draw = true;
    frame();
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
    frame();
    EXPECT_TRUE(stranger_.isFlashlightOn());
    EXPECT_TRUE(stranger_.areGunsDrawn());
    EXPECT_EQ(clicks(), 1);
    frame();
    EXPECT_FALSE(stranger_.isFlashlightOn());
    EXPECT_TRUE(stranger_.areGunsDrawn());
    EXPECT_EQ(clicks(), 2);
    frame();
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

// Taking something up ends once his right hand has nothing in it.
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
    frame(0.0F);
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
    frame();
    EXPECT_FALSE(input().action_state.fire);
}

// With dynamite drawn, or an actor in his right hand he holds out, fire readies a throw.
TEST_F(CStrangerArmsTest, FireWithDynamiteDrawnReadiesAThrow) {
    giveWeapon(EWeaponType::kDynamite);
    givenArms(true, "\"CKindDynamite\"", stranger::kStandToHolstersLayerAction, 0.0F);
    input().action_state.fire = true;
    frameQuittingAt("processWeaponTick");
    EXPECT_EQ(stranger_.getActionPending(), stranger::kTossAction);
    CKindWeapon &stick = giveWeapon(EWeaponType::kMelee);
    for (const int attacks : {kHeldOutAttack, kStabAttack}) {
        stick.melee_attacks = attacks;
        givenArms(true, "\"(none)\"", stranger::kStandToHolstersLayerAction, 0.0F);
        givenInHisRightHand("\"CKindMelee\"");
        EXPECT_EQ(stranger_.tryThrowDynamite(), attacks == kHeldOutAttack) << attacks;
    }
    givenArms(true, "\"(none)\"", stranger::kStandToHolstersLayerAction, 0.0F);
    givenInHisRightHand("\"(none)\"");
    EXPECT_FALSE(stranger_.tryThrowDynamite());
    EXPECT_EQ(stranger_.getActionPending(), stranger::kNoAction);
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
}

// From his stand with his guns drawn, his arms head for where the weapon selected is kept: his
// pistol at his holsters, his other guns in his coat pocket.
TEST_F(CStrangerArmsTest, HisArmsReachWhereTheWeaponSelectedIsKept) {
    givenArms(true, "\"(none)\"", stranger::kStandToHolstersLayerAction, 0.0F);
    frame();
    EXPECT_EQ(arms().first, stranger::kStandToHolstersLayerAction);
    EXPECT_GT(arms().second, 0.0F);
    for (const EWeaponType kind :
         {EWeaponType::kShotgun, EWeaponType::kLightGun, EWeaponType::kDynamite,
          EWeaponType::kTommyGun, EWeaponType::kFlashlight, EWeaponType::kUnused}) {
        giveWeapon(kind);
        givenArms(true, "\"(none)\"", stranger::kStandToHolstersLayerAction, 0.0F);
        frame();
        EXPECT_EQ(arms().first, stranger::kStandToCoatPocketLayerAction)
            << std::to_underlying(kind);
    }
}

// Reaching his holsters he takes his pistol in hand, and his arms go on to aim it.
TEST_F(CStrangerArmsTest, ReachingWhereItIsKeptHeTakesTheWeaponInHand) {
    const CWeapon &pistol = giveWeapon(EWeaponType::kGun);
    givenArms(true, "\"(none)\"", stranger::kStandToHolstersLayerAction, 1.0F);
    armsFrame();
    EXPECT_EQ(stranger_.getWeapon(), &pistol);
    EXPECT_EQ(pistol.getWeaponState(), EWeaponState::kInHand);
    EXPECT_EQ(arms().first, stranger::kHolstersToAimPistolsLayerAction);
}

// A weapon hand to hand, or the Baron's, is kept in his hands, so taken up at his stand.
TEST_F(CStrangerArmsTest, AWeaponHandToHandIsTakenUpAtHisStand) {
    for (const EWeaponType kind : {EWeaponType::kMelee, EWeaponType::kBaron}) {
        const CWeapon &weapon = giveWeapon(kind);
        givenArms(true, "\"(none)\"", stranger::kStandToHolstersLayerAction, 0.0F);
        frameQuittingAt("processWeaponTick");
        EXPECT_EQ(stranger_.getWeapon(), &weapon) << std::to_underlying(kind);
        EXPECT_EQ(weapon.getWeaponState(), EWeaponState::kInHand);
    }
}

// Held, each weapon is held as its kind is: aimed, a weapon hand to hand at the spear's hold, and
// the rest at his stand.
TEST_F(CStrangerArmsTest, AWeaponHeldIsHeldAsItsKindIs) {
    struct SCase {
        EWeaponType kind = EWeaponType::kGun;
        // The layer action his arms are at an end of, and the one they then head along.
        int from = 0;
        int heading = 0;
        float through = 1.0F;
    };
    using enum EWeaponType;
    using namespace stranger;
    constexpr int kAtHolsters = kStandToHolstersLayerAction;
    constexpr int kAtCoatPocket = kStandToCoatPocketLayerAction;
    for (const SCase &test :
         {SCase{.kind = kGun, .from = kAtHolsters, .heading = kHolstersToAimPistolsLayerAction},
          SCase{.kind = kFlashlight,
                .from = kAtHolsters,
                .heading = kHolstersToAimPistolsLayerAction},
          SCase{.kind = kShotgun,
                .from = kAtCoatPocket,
                .heading = kCoatPocketToAimShotgunLayerAction},
          SCase{.kind = kLightGun,
                .from = kAtCoatPocket,
                .heading = kCoatPocketToAimFlameThrowerLayerAction},
          SCase{.kind = kTommyGun,
                .from = kAtCoatPocket,
                .heading = kCoatPocketToAimTommyLayerAction},
          SCase{.kind = kMelee,
                .from = kStandToHolstersLayerAction,
                .heading = kStandToSpearHoldLayerAction,
                .through = 0.0F},
          SCase{.kind = kDynamite, .from = kAtCoatPocket, .heading = kAtCoatPocket},
          SCase{.kind = kUnused, .from = kAtCoatPocket, .heading = kAtCoatPocket},
          SCase{.kind = kBaron, .from = kAtCoatPocket, .heading = kAtCoatPocket}}) {
        const CWeapon &weapon = giveWeapon(test.kind);
        givenArms(true, std::format("\"{}\"", weapon.getActorName()), test.from, test.through);
        armsFrame();
        EXPECT_EQ(arms().first, test.heading) << std::to_underlying(test.kind);
        EXPECT_NE(arms().second, test.through) << std::to_underlying(test.kind);
    }
}

// His guns away, reaching where it is kept he puts the weapon held away; elsewhere he keeps it.
TEST_F(CStrangerArmsTest, HisGunsAwayHePutsTheWeaponHeldAwayWhereItIsKept) {
    CWeapon &shotgun = giveWeapon(EWeaponType::kShotgun);
    shotgun.setWeaponState(std::to_underlying(EWeaponState::kInHand));
    givenArms(false, "\"CKindShotgun\"", stranger::kStandToHolstersLayerAction, 1.0F);
    armsFrame(0.001F);
    EXPECT_EQ(stranger_.getWeapon(), &shotgun);
    EXPECT_EQ(arms().first, stranger::kHolstersToCoatPocketLayerAction);
    givenArms(false, "\"CKindShotgun\"", stranger::kStandToCoatPocketLayerAction, 1.0F);
    frame(0.001F);
    EXPECT_EQ(stranger_.getWeapon(), nullptr);
    EXPECT_EQ(shotgun.getWeaponState(), EWeaponState::kInInventory);
}

// His right hand's weapon is the one he draws, unless he is stashing it; then the one selected.
TEST_F(CStrangerArmsTest, HeDrawsTheWeaponHisRightHandCarries) {
    const CWeapon &shotgun = giveWeapon(EWeaponType::kShotgun);
    carrying("\"CKindShotgun\"");
    giveWeapon(EWeaponType::kTommyGun);
    givenArms(true, "\"(none)\"", stranger::kStandToCoatPocketLayerAction, 1.0F);
    armsFrame();
    EXPECT_EQ(stranger_.getWeapon(), &shotgun);
    const CWeapon &pistol = giveWeapon(EWeaponType::kGun);
    carrying("\"CKindShotgun\"");
    given(SFields{.guns_drawn = true,
                  .action = stranger::kStashAction,
                  .layer_action = stranger::kStandToHolstersLayerAction,
                  .layer_action_t = 1.0F});
    standIn(kStand);
    armsFrame(0.001F);
    EXPECT_EQ(stranger_.getWeapon(), &pistol);
}

// Nothing to draw in his right hand, his guns go away; something there he can swing is held at
// the spear's hold, and the weapon he held let go of at his stand.
TEST_F(CStrangerArmsTest, AnActorHeCanSwingIsHeldAtTheSpearsHold) {
    carrying("\"Box\"");
    givenArms(true, "\"(none)\"", stranger::kStandToHolstersLayerAction, 0.0F);
    armsFrame();
    EXPECT_FALSE(stranger_.areGunsDrawn());
    const CWeapon &pistol = giveWeapon(EWeaponType::kGun);
    carrying("\"Spear\"");
    givenArms(true, "\"CKindGun\"", stranger::kStandToHolstersLayerAction, 0.0F);
    armsFrame();
    EXPECT_TRUE(stranger_.areGunsDrawn());
    EXPECT_EQ(stranger_.getWeapon(), nullptr);
    EXPECT_EQ(pistol.getWeaponState(), EWeaponState::kLyingAround);
    EXPECT_EQ(arms().first, stranger::kStandToSpearHoldLayerAction);
}

TEST_F(CStrangerArmsTest, WhetherAMeleeWeaponGoesInHisInventoryIsntPorted) {
    CKindWeapon spear(classes_, EWeaponType::kMelee, kTestMeleeType);
    spear.setActorName("Melee");
    weapons_.push_back(&spear);
    carrying("\"Melee\"");
    givenArms(true, "\"(none)\"", stranger::kStandToHolstersLayerAction, 0.0F);
    expectEachQuitsNotPorted(
        "CMelee", {{"whether it goes in the inventory", [&] { stranger_.runFrame(kStep); }}});
}

// A weapon's hold on his right hand, from its place and turn.
common::CMatrix3x4f holdAt(common::CVector3f place, common::CVector3f turn) {
    return buildMatrixFromEulerAndPositionDirect(place, turn);
}

// His weapon in his hand, his bones posed and his arms halfway from his stand to his coat
// pocket.
class CStrangerWeaponPlaceTest : public CStrangerArmsTest {
protected:
    // The weapon of the kind held through a frame, and where its hold on his hand puts it.
    void expectHeldAt(EWeaponType kind, const common::CMatrix3x4f &hold) {
        const CWeapon &weapon = giveWeapon(kind);
        givenArms(true, std::format("\"{}\"", weapon.getActorName()),
                  stranger::kStandToCoatPocketLayerAction, 0.5F);
        stranger_.getModel().computeBoneTransforms();
        frameQuittingAt("processWeaponTick", 0.0F);
        const common::CMatrix3x4f placed = multiplyMatrix3x4(
            multiplyMatrix3x4(hold,
                              stranger_.getModel().getPose().bone_model_matrices.at(
                                  static_cast<std::size_t>(stranger_.getBones().bones.right_hand))),
            buildMatrixFromEulerAndPositionDirect(stranger_.getLocation().position,
                                                  stranger_.getOrientation()));
        EXPECT_TRUE(weapon.getLocation().position.equals(getTranslation(placed)))
            << std::to_underlying(kind);
        EXPECT_TRUE(weapon.getOrientation().equals(matrixToEulerAngles(placed)))
            << std::to_underlying(kind);
        EXPECT_FALSE(weapon.getLocation().position.equals({})) << std::to_underlying(kind);
    }
};

// Halfway to his coat pocket, a shotgun, light gun or tommy gun is held halfway between its hold
// at his pocket and its hold away; so, halfway from his stand, is a weapon hand to hand.
TEST_F(CStrangerWeaponPlaceTest, AWeaponDrawnIsHeldBetweenItsHolds) {
    expectHeldAt(EWeaponType::kShotgun,
                 lerpMatrix3x4(holdAt({.x = 0.53949F, .y = -0.235855F, .z = -0.412366F},
                                      {.x = 0.191601F, .y = 2.2981F, .z = 0.969617F}),
                               holdAt({.x = 0.40292F, .y = 0.095011F, .z = 0.26139F},
                                      {.x = -0.414435F, .y = 0.934256F, .z = 1.83791F}),
                               0.5F));
    expectHeldAt(EWeaponType::kLightGun,
                 lerpMatrix3x4(holdAt({.x = 0.412537F, .y = -0.0957868F, .z = -0.233186F},
                                      {.x = 0.183005F, .y = 2.24986F, .z = 1.66375F}),
                               holdAt({.x = 0.483848F, .y = 0.0729828F, .z = 0.0731532F},
                                      {.x = -0.288645F, .y = 1.34731F, .z = 1.72744F}),
                               0.5F));
    expectHeldAt(EWeaponType::kTommyGun,
                 lerpMatrix3x4(holdAt({.x = 0.334258F, .y = -0.18522F, .z = -0.409418F},
                                      {.x = 0.192169F, .y = 2.30755F, .z = 1.6361F}),
                               holdAt({.x = 0.381162F, .y = 0.0692056F, .z = -0.225393F},
                                      {.x = -0.464445F, .y = 1.15525F, .z = 1.77515F}),
                               0.5F));
    expectHeldAt(EWeaponType::kMelee,
                 lerpMatrix3x4(holdAt({.x = 0.414782F, .y = -0.161673F, .z = -0.489897F},
                                      {.x = -0.0900813F, .y = -0.242916F, .z = 0.649052F}),
                               holdAt({.x = 0.303704F, .y = 0.0649791F, .z = -0.273446F},
                                      {.x = 0.30057F, .y = -0.133049F, .z = 0.64525F}),
                               0.5F));
}

TEST_F(CStrangerWeaponPlaceTest, DynamiteAndAFlashlightHaveOneHoldEach) {
    expectHeldAt(EWeaponType::kDynamite,
                 holdAt({.x = 0.238337F, .y = -0.0656786F, .z = 0.0335054F},
                        {.x = -0.743729F, .y = 0.693486F, .z = -0.808348F}));
    expectHeldAt(EWeaponType::kFlashlight, holdAt({.x = 0.62F, .y = 0.0F, .z = 0.217F},
                                                  {.x = 0.0F, .y = 1.57F, .z = -1.57F}));
}

// Every other kind is held as a pistol is, turned a quarter about his up and his side.
TEST_F(CStrangerWeaponPlaceTest, AnyOtherWeaponIsHeldAsAPistol) {
    const common::CMatrix3x4f pistol =
        multiplyMatrix3x4(multiplyMatrix3x4(buildRotationY(1.5707964F), buildRotationX(1.5707964F)),
                          holdAt({.x = 0.523F, .y = 0.056F, .z = 0.126F}, {}));
    for (const EWeaponType kind : {EWeaponType::kGun, EWeaponType::kUnused, EWeaponType::kBaron}) {
        expectHeldAt(kind, pistol);
    }
}

// In his left hand a pistol is turned the other way about his up and held across to his left, at
// his left hand's bone.
TEST_F(CStrangerWeaponPlaceTest, HisLeftHandHoldsAPistolTheOtherWay) {
    const CWeapon &pistol = giveWeapon(EWeaponType::kGun);
    givenArms(true, "\"CKindGun\"", stranger::kHolstersToAimPistolsLayerAction, 1.0F);
    stranger_.getModel().computeBoneTransforms();
    stranger_.updateWeaponPosition(CFramedStranger::EArmSide::kLeft);
    const common::CMatrix3x4f hold = multiplyMatrix3x4(
        multiplyMatrix3x4(buildRotationY(-1.5707964F), buildRotationX(1.5707964F)),
        holdAt({.x = -0.523F, .y = 0.056F, .z = 0.126F}, {}));
    const common::CMatrix3x4f placed = multiplyMatrix3x4(
        multiplyMatrix3x4(hold,
                          stranger_.getModel().getPose().bone_model_matrices.at(
                              static_cast<std::size_t>(stranger_.getBones().bones.left_hand))),
        buildMatrixFromEulerAndPositionDirect(stranger_.getLocation().position,
                                              stranger_.getOrientation()));
    EXPECT_TRUE(pistol.getLocation().position.equals(getTranslation(placed)));
    EXPECT_TRUE(pistol.getOrientation().equals(matrixToEulerAngles(placed)));
}

// A weapon either hand carries is left where it is; carrying, his frame quits before.
TEST_F(CStrangerWeaponPlaceTest, AWeaponAHandCarriesIsntMoved) {
    CWeapon &shotgun = giveWeapon(EWeaponType::kShotgun);
    givenArms(true, "\"CKindShotgun\"", stranger::kStandToCoatPocketLayerAction, 0.5F);
    stranger_.getModel().computeBoneTransforms();
    const common::CVector3f place{.x = 3.0F};
    for (const bool left : {true, false}) {
        common::CVector3f moved_to = place;
        common::CVector3f turn{};
        shotgun.setPositionAndOrientation(&moved_to, &turn);
        givenInHisHands(left ? "\"CKindShotgun\"" : "\"(none)\"",
                        left ? "\"(none)\"" : "\"CKindShotgun\"");
        stranger_.updateWeaponPosition(CFramedStranger::EArmSide::kRight);
        EXPECT_TRUE(shotgun.getLocation().position.equals(place)) << left;
    }
    givenInHisHands("\"(none)\"", "\"(none)\"");
    stranger_.updateWeaponPosition(CFramedStranger::EArmSide::kRight);
    EXPECT_FALSE(shotgun.getLocation().position.equals(place));
}

// A frame long enough for any arm to turn wholly to its aim.
constexpr float kLongStep = 0.5F;

// His weapon drawn and a threat in the set, at the origin, unturned, whose points the test gives.
class CStrangerAimTest : public CStrangerArmsTest {
protected:
    CStrangerAimTest() {
        actor_set_.setThreats({&enemy_});
        enemy_.setLocation({});
        enemy_.updateOrientationMatrix();
    }

    // A weapon of the kind given him and drawn.
    void draw(EWeaponType kind) {
        const CWeapon &weapon = giveWeapon(kind);
        givenArms(true, std::format("\"{}\"", weapon.getActorName()),
                  stranger::kStandToHolstersLayerAction, 0.0F);
    }

    void aimedFrame(float delta_time = kLongStep) {
        frameQuittingAt("processWeaponTick", delta_time);
    }

    // The pitch and yaw from the bone to the point, as he stands.
    [[nodiscard]] common::CVector3f anglesTo(int bone, common::CVector3f point) {
        common::CVector3f from;
        static_cast<void>(stranger_.getModel().getBoneModelPosition(&from, bone));
        common::CVector3f local;
        static_cast<void>(stranger_.worldToLocalPoint(&local, &point));
        return convertDirectionVectorToEulerAngles(
            {.x = local.x - from.x, .y = local.y - from.y, .z = local.z - from.z});
    }

    [[nodiscard]] const SHeroBones &bones() const {
        return stranger_.getBones().bones;
    }

    CTestEnemy enemy_{classes_};
};

// A pistol aims from each upper arm, any other weapon from each hand, at a threat's point ahead,
// all the way in a long frame, and keeps none of its draw's motion's kick.
TEST_F(CStrangerAimTest, EachArmAimsAtAThreatAhead) {
    const common::CVector3f point{.x = 1.0F, .y = 2.0F, .z = 20.0F};
    enemy_.points = {point};
    struct SCase {
        EWeaponType kind = EWeaponType::kGun;
        int left_bone = 0;
        int right_bone = 0;
    };
    for (const SCase &test : {SCase{.kind = EWeaponType::kGun,
                                    .left_bone = bones().left_upper_arm,
                                    .right_bone = bones().right_upper_arm},
                              SCase{.kind = EWeaponType::kShotgun,
                                    .left_bone = bones().left_hand,
                                    .right_bone = bones().right_hand}}) {
        draw(test.kind);
        aimedFrame();
        const common::CVector3f left = anglesTo(test.left_bone, point);
        const common::CVector3f right = anglesTo(test.right_bone, point);
        EXPECT_FLOAT_EQ(stranger_.left_arm_aim_.target_yaw, left.y);
        EXPECT_FLOAT_EQ(stranger_.left_arm_aim_.target_pitch, left.x);
        EXPECT_FLOAT_EQ(stranger_.right_arm_aim_.target_yaw, right.y);
        EXPECT_FLOAT_EQ(stranger_.right_arm_aim_.target_pitch, right.x);
        EXPECT_EQ(stranger_.right_arm_aim_.kickback_factor, 1.0F);
        EXPECT_NE(right.y, 0.0F);
    }
}

// A pistol's arm turns a half turn and a half a second, any other a half turn.
TEST_F(CStrangerAimTest, AnArmTurnsNoFasterThanItCan) {
    enemy_.points = {{.x = 8.0F, .z = 20.0F}};
    draw(EWeaponType::kGun);
    aimedFrame(kStep);
    EXPECT_FLOAT_EQ(stranger_.right_arm_aim_.target_yaw, kStep * 3.14159265F * 1.5F);
    draw(EWeaponType::kShotgun);
    stranger_.right_arm_aim_.target_yaw = 0.0F;
    aimedFrame(kStep);
    EXPECT_FLOAT_EQ(stranger_.right_arm_aim_.target_yaw, kStep * 3.14159265F * 0.5F);
}

// Of two points, the nearer and more squarely ahead is aimed at.
TEST_F(CStrangerAimTest, TheThreatsPointScoringLeastIsAimedAt) {
    const common::CVector3f near{.x = 1.0F, .z = 12.0F};
    enemy_.points = {{.x = -2.0F, .z = 25.0F}, near, {.x = 3.0F, .z = 25.0F}};
    draw(EWeaponType::kShotgun);
    aimedFrame();
    EXPECT_FLOAT_EQ(stranger_.right_arm_aim_.target_yaw, anglesTo(bones().right_hand, near).y);
}

// Behind, past 30 ahead, pitched past a twelfth of a turn 10 or more ahead, out past the arm's
// turn, or with the line to it blocked, a point isn't aimed at; nor is a dead or ignored
// threat's.
TEST_F(CStrangerAimTest, APointOutOfReachOrSightIsntAimedAt) {
    draw(EWeaponType::kShotgun);
    const common::CVector3f blocked{.x = 1.0F, .z = 20.0F};
    actor_set_.setBlockedEnds({blocked});
    for (const common::CVector3f &point :
         {common::CVector3f{.x = 1.0F, .z = -5.0F}, common::CVector3f{.x = 1.0F, .z = 31.0F},
          common::CVector3f{.x = 1.0F, .y = 20.0F, .z = 15.0F},
          common::CVector3f{.x = 20.0F, .z = 15.0F}, common::CVector3f{.x = -20.0F, .z = 15.0F},
          blocked}) {
        enemy_.points = {point};
        stranger_.right_arm_aim_.target_yaw = 0.0F;
        aimedFrame();
        EXPECT_EQ(stranger_.right_arm_aim_.target_yaw, 0.0F) << point.x << " " << point.z;
    }
    // Every line asked about was one of sight.
    EXPECT_FALSE(actor_set_.getTestedRayTypes().empty());
    EXPECT_THAT(actor_set_.getTestedRayTypes(), ::testing::Each(ERayType::kSight));
    enemy_.points = {{.x = 1.0F, .z = 15.0F}};
    for (const bool dead : {true, false}) {
        enemy_.death_state = dead ? EDeathState::DEATH_STATE_DEAD : EDeathState::DEATH_STATE_ALIVE;
        enemy_.ignored = dead ? 0 : 1;
        aimedFrame();
        EXPECT_EQ(stranger_.right_arm_aim_.target_yaw, 0.0F) << dead;
    }
}

// Nearer than 10 a point is aimed at pitched past a twelfth of a turn; a threat that isn't a
// character is aimed at.
TEST_F(CStrangerAimTest, ANearPointMayBePitchedFurther) {
    draw(EWeaponType::kShotgun);
    const common::CVector3f point{.x = 1.0F, .y = 3.5F, .z = 5.0F};
    CTestActor post(kTestLeafType);
    post.updateOrientationMatrix();
    actor_set_.setThreats({&post, &enemy_});
    enemy_.points = {point};
    aimedFrame();
    EXPECT_FLOAT_EQ(stranger_.right_arm_aim_.target_pitch, anglesTo(bones().right_hand, point).x);
    EXPECT_NE(stranger_.right_arm_aim_.target_pitch, 0.0F);
}

// With dynamite he aims ahead, his look pitching it, and tests no line.
TEST_F(CStrangerAimTest, WithDynamiteHeAimsAhead) {
    enemy_.points = {{.x = 1.0F, .z = 20.0F}};
    draw(EWeaponType::kDynamite);
    stranger_.right_arm_aim_.target_yaw = 0.3F;
    aimedFrame();
    EXPECT_EQ(stranger_.right_arm_aim_.target_yaw, 0.0F);
    EXPECT_TRUE(actor_set_.getTestedLines().empty());
}

// His look pitches his arms a whole turn a second at full, within their limits; without a weapon
// his aims are put straight.
TEST_F(CStrangerAimTest, HisLookPitchesHisArms) {
    draw(EWeaponType::kDynamite);
    input().look_up_down_speed = 0.1F;
    aimedFrame(kStep);
    const float pitched = 0.1F * 3.14159265F * 2.0F * kStep;
    EXPECT_FLOAT_EQ(stranger_.right_arm_aim_.aim_pitch, pitched);
    input().look_up_down_speed = 1.0F;
    aimedFrame(1.0F);
    EXPECT_EQ(stranger_.right_arm_aim_.aim_pitch, 1.22173F);
    input().look_up_down_speed = -1.0F;
    aimedFrame(1.0F);
    aimedFrame(1.0F);
    EXPECT_EQ(stranger_.left_arm_aim_.aim_pitch, -1.047198F);
    given(SFields{});
    standIn(kStand);
    frame();
    EXPECT_EQ(stranger_.left_arm_aim_.aim_pitch, 0.0F);
    EXPECT_EQ(stranger_.left_arm_aim_.target_pitch, 0.0F);
    EXPECT_EQ(stranger_.left_arm_aim_.target_yaw, 0.0F);
}

// An arm's yaw is held within how far it turns: his left further out to his left, his right
// with a pistol further out to his right.
TEST_F(CStrangerAimTest, AnArmsYawIsHeldWithinItsTurn) {
    struct SCase {
        EWeaponType kind = EWeaponType::kGun;
        float right_most = 0.0F;
    };
    for (const SCase &test : {SCase{.kind = EWeaponType::kGun, .right_most = 1.3089969F},
                              SCase{.kind = EWeaponType::kShotgun, .right_most = 0.5235988F}}) {
        draw(test.kind);
        for (const float yaw : {-3.0F, 3.0F}) {
            stranger_.left_arm_aim_.target_yaw = yaw;
            stranger_.right_arm_aim_.target_yaw = yaw;
            aimedFrame(0.0F);
            const bool out_left = yaw < 0.0F;
            EXPECT_EQ(stranger_.left_arm_aim_.target_yaw, out_left ? -1.3089969F : 0.5235988F);
            EXPECT_EQ(stranger_.right_arm_aim_.target_yaw,
                      out_left ? -0.5235988F : test.right_most);
        }
    }
}

// Turning, his arms' aims turn back by as much, to stay on what they aim at.
TEST_F(CStrangerAimTest, TurningHisAimsTurnBack) {
    draw(EWeaponType::kShotgun);
    input().turn_speed = 1.0F;
    aimedFrame(kStep);
    EXPECT_LT(stranger_.right_arm_aim_.target_yaw, 0.0F);
    EXPECT_LT(stranger_.left_arm_aim_.target_yaw, 0.0F);
}

// His fire button pressed, his weapon drawn as far into his arms' layer action as given.
class CStrangerFireTest : public CStrangerAimTest {
protected:
    CKindWeapon &drawnTo(EWeaponType kind, int layer_action, float layer_action_t) {
        CKindWeapon &weapon = giveWeapon(kind);
        givenArms(true, std::format("\"{}\"", weapon.getActorName()), layer_action, layer_action_t);
        input().action_state.fire = true;
        return weapon;
    }

    void fireFrame(float delta_time = 0.0F) {
        frameQuittingAt("processWeaponTick", delta_time);
    }
};

// Each weapon fires once held at least 0.99 of the way into its aim; dynamite never does.
TEST_F(CStrangerFireTest, AWeaponFiresHeldFullyAimed) {
    struct SCase {
        EWeaponType kind = EWeaponType::kGun;
        int layer_action = 0;
    };
    for (const SCase &test :
         {SCase{.kind = EWeaponType::kGun,
                .layer_action = stranger::kHolstersToAimPistolsLayerAction},
          SCase{.kind = EWeaponType::kShotgun,
                .layer_action = stranger::kCoatPocketToAimShotgunLayerAction},
          SCase{.kind = EWeaponType::kLightGun,
                .layer_action = stranger::kCoatPocketToAimFlameThrowerLayerAction},
          SCase{.kind = EWeaponType::kTommyGun,
                .layer_action = stranger::kCoatPocketToAimTommyLayerAction},
          SCase{.kind = EWeaponType::kMelee,
                .layer_action = stranger::kStandToSpearHoldLayerAction}}) {
        const CKindWeapon &weapon = drawnTo(test.kind, test.layer_action, 0.98F);
        fireFrame();
        EXPECT_EQ(weapon.shots, 0) << std::to_underlying(test.kind);
        givenArms(true, std::format("\"{}\"", weapon.getActorName()), test.layer_action, 0.99F);
        fireFrame();
        EXPECT_EQ(weapon.shots, 1) << std::to_underlying(test.kind);
    }
    const CKindWeapon &dynamite =
        drawnTo(EWeaponType::kDynamite, stranger::kStandToTossAimLayerAction, 1.0F);
    stranger_.handleFireButton();
    EXPECT_EQ(dynamite.shots, 0);
}

// Not pressed, his guns away, something under way, held by a grabber, his weapon not ready, or
// his aim still keeping its draw's motion, he doesn't fire.
TEST_F(CStrangerFireTest, HeFiresOnlyPressedArmedFreeAndReady) {
    CKindWeapon &weapon =
        drawnTo(EWeaponType::kShotgun, stranger::kCoatPocketToAimShotgunLayerAction, 1.0F);
    const auto shoot = [&] {
        stranger_.handleFireButton();
        return std::exchange(weapon.shots, 0);
    };
    stranger_.right_arm_aim_.kickback_factor = 1.0F;
    EXPECT_EQ(shoot(), 1);
    input().action_state.fire = false;
    EXPECT_EQ(shoot(), 0);
    input().action_state.fire = true;
    stranger_.grabber = &box_;
    EXPECT_EQ(shoot(), 0);
    stranger_.grabber = nullptr;
    weapon.ready = 0;
    EXPECT_EQ(shoot(), 0);
    weapon.ready = 1;
    stranger_.right_arm_aim_.kickback_factor = 0.5F;
    EXPECT_EQ(shoot(), 0);
    stranger_.right_arm_aim_.kickback_factor = 1.0F;
    given(SFields{.guns_drawn = true,
                  .weapon = "\"CKindShotgun\"",
                  .action = stranger::kPlaceAction,
                  .layer_action = stranger::kCoatPocketToAimShotgunLayerAction,
                  .layer_action_t = 1.0F});
    EXPECT_EQ(shoot(), 0);
    givenArms(false, "\"CKindShotgun\"", stranger::kCoatPocketToAimShotgunLayerAction, 1.0F);
    EXPECT_EQ(shoot(), 0);
}

// A pump gun's recoil plays from its start once it fires; a gun that fires otherwise holds its
// aim.
TEST_F(CStrangerFireTest, APumpGunsRecoilPlaysAsItFires) {
    CKindWeapon &weapon =
        drawnTo(EWeaponType::kShotgun, stranger::kCoatPocketToAimShotgunLayerAction, 1.0F);
    fireFrame();
    EXPECT_EQ(stranger_.getLayerActionIndex(), stranger::kCoatPocketToAimShotgunLayerAction);
    weapon.setFireMode(EFireMode::kPump);
    fireFrame();
    EXPECT_EQ(stranger_.getLayerActionIndex(), stranger::kShotgunRecoilLayerAction);
    EXPECT_EQ(stranger_.getLayerActionT(), 0.0F);
    EXPECT_EQ(weapon.shots, 2);
}

// His pistols take turns, his right first, each fired from its own hand and put back in his right
// after; while only one arm's aim has reached its threat, that one keeps the turn.
TEST_F(CStrangerFireTest, HisPistolsTakeTurns) {
    CKindWeapon &pistol =
        drawnTo(EWeaponType::kGun, stranger::kHolstersToAimPistolsLayerAction, 1.0F);
    common::CVector3f fired_from;
    pistol.on_fire = [&] { fired_from = pistol.getLocation().position; };
    // Whether the frame's shot was fired from where his right hand holds the pistol after.
    const auto firedFromHisRight = [&](float delta_time) {
        fireFrame(delta_time);
        return fired_from.equals(pistol.getLocation().position);
    };
    EXPECT_TRUE(firedFromHisRight(0.0F));
    EXPECT_FALSE(firedFromHisRight(0.0F));
    enemy_.points = {{.x = -20.0F, .z = 15.0F}};
    EXPECT_FALSE(firedFromHisRight(kLongStep));
    EXPECT_EQ(stranger_.left_arm_aim_.lock, CFramedStranger::EAimLock::kReached);
    EXPECT_EQ(stranger_.right_arm_aim_.lock, CFramedStranger::EAimLock::kNone);
    EXPECT_FALSE(firedFromHisRight(kLongStep));
    enemy_.points.clear();
    EXPECT_TRUE(firedFromHisRight(kLongStep));
    enemy_.points = {{.x = 0.5F, .z = 15.0F}};
    EXPECT_FALSE(firedFromHisRight(kLongStep));
    EXPECT_EQ(stranger_.left_arm_aim_.lock, CFramedStranger::EAimLock::kReached);
    EXPECT_EQ(stranger_.right_arm_aim_.lock, CFramedStranger::EAimLock::kReached);
    EXPECT_TRUE(firedFromHisRight(kLongStep));
    EXPECT_EQ(pistol.shots, 7);
}

// An arm locks on the threat it aims at, and has reached it once it is turned there.
TEST_F(CStrangerAimTest, AnArmLocksOnItsThreat) {
    draw(EWeaponType::kShotgun);
    aimedFrame();
    EXPECT_EQ(stranger_.right_arm_aim_.lock, CFramedStranger::EAimLock::kNone);
    enemy_.points = {{.x = 4.0F, .z = 20.0F}};
    aimedFrame(kStep);
    EXPECT_EQ(stranger_.right_arm_aim_.lock, CFramedStranger::EAimLock::kTurning);
    aimedFrame();
    EXPECT_EQ(stranger_.right_arm_aim_.lock, CFramedStranger::EAimLock::kReached);
    enemy_.points = {{.x = 4.0F, .y = 4.0F, .z = 20.0F}};
    aimedFrame(kStep);
    EXPECT_EQ(stranger_.right_arm_aim_.lock, CFramedStranger::EAimLock::kTurning);
}

// His weapon hand to hand, or without a weapon an actor his right hand carries, he swings by
// turns as it allows, stabbing or swinging; allowing neither, he doesn't fire; allowing none, a
// weapon fires.
TEST_F(CStrangerFireTest, HeSwingsAWeaponHandToHand) {
    CKindWeapon &weapon =
        drawnTo(EWeaponType::kMelee, stranger::kStandToSpearHoldLayerAction, 1.0F);
    stranger_.right_arm_aim_.kickback_factor = 1.0F;
    const auto swing = [&](int attacks) {
        weapon.melee_attacks = attacks;
        givenArms(true, "\"CKindMelee\"", stranger::kStandToSpearHoldLayerAction, 1.0F);
        stranger_.handleFireButton();
        return stranger_.getLayerActionIndex();
    };
    EXPECT_EQ(swing(kHandToHandAttacks), stranger::kSpearSwingLayerAction);
    EXPECT_EQ(stranger_.getActionPending(), stranger::kMeleeAction);
    EXPECT_EQ(stranger_.getLayerActionT(), 0.0F);
    EXPECT_EQ(swing(kHandToHandAttacks), stranger::kSpearStabLayerAction);
    EXPECT_EQ(swing(kStabAttack), stranger::kSpearStabLayerAction);
    EXPECT_EQ(swing(kSwingAttack), stranger::kSpearSwingLayerAction);
    EXPECT_EQ(swing(kHeldOutAttack), stranger::kStandToSpearHoldLayerAction);
    EXPECT_EQ(weapon.shots, 0);
    EXPECT_EQ(swing(0), stranger::kStandToSpearHoldLayerAction);
    EXPECT_EQ(weapon.shots, 1);
    weapon.melee_attacks = kStabAttack;
    givenArms(true, "\"(none)\"", stranger::kStandToSpearHoldLayerAction, 1.0F);
    givenInHisRightHand("\"CKindMelee\"");
    stranger_.handleFireButton();
    EXPECT_EQ(stranger_.getLayerActionIndex(), stranger::kSpearStabLayerAction);
    givenArms(true, "\"(none)\"", stranger::kStandToSpearHoldLayerAction, 1.0F);
    givenInHisRightHand("\"(none)\"");
    stranger_.handleFireButton();
    EXPECT_EQ(stranger_.getLayerActionIndex(), stranger::kStandToSpearHoldLayerAction);
    EXPECT_EQ(weapon.shots, 1);
}

// The frame after his tommy gun fires, wholly aimed, its recoil is played from a random place,
// drawn from the game's random stream.
TEST_F(CStrangerFireTest, HisTommyGunsRecoilPlaysTheFrameAfterItFires) {
    CKindWeapon &tommy =
        drawnTo(EWeaponType::kTommyGun, stranger::kCoatPocketToAimTommyLayerAction, 1.0F);
    const auto nextRandomAfter = [&](int fires, float through) {
        tommy.fires = fires;
        givenArms(true, "\"CKindTommyGun\"", stranger::kCoatPocketToAimTommyLayerAction, through);
        input().action_state.fire = true;
        classes_.getGame().is_processing = 1;
        classes_.setRandomSeed(1);
        fireFrame();
        input().action_state.fire = false;
        fireFrame();
        const float next = classes_.getRandomFloatFromRange(0.0F, 1.0F);
        classes_.getGame().is_processing = 0;
        return next;
    };
    const float unrecoiled = nextRandomAfter(0, 1.0F);
    EXPECT_NE(nextRandomAfter(1, 1.0F), unrecoiled);
    EXPECT_EQ(nextRandomAfter(1, 0.99F), unrecoiled);
    EXPECT_EQ(tommy.shots, 3);
}

constexpr float kRootHalf = 0.70710678F;
constexpr float kQuarterTurn = std::numbers::pi_v<float> / 2.0F;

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
                            kPutDownCrate, kPutDownCrateShelf}) {
        standIn(state);
        frameQuittingAt("turning toward what he reaches for");
    }
    givenLayerAction(14);
    standIn(kSitting);
    frameQuittingAt("holding a crate");
    CKindWeapon gun(classes_);
    gun.setActorName("Gun");
    weapons_.push_back(&gun);
    given(SFields{.weapon = "\"Gun\""});
    standIn(kSitting);
    frameQuittingAt("processWeaponTick");
}

class CStrangerLeverTest : public CStrangerPoseTest {
protected:
    CStrangerLeverTest() {
        givenFile("models\\one.kfm", oneFrameModel());
        lever_model_.load("one.kfm");
        ON_CALL(keyframed_models_, loadModel(::testing::StrEq("one.kfm")))
            .WillByDefault(::testing::ReturnRef(lever_model_));
        placeLever(lever_, {.position = {.z = 2.0F}});
        actor_set_.setActors({&lever_});
        standIn(kPullLever);
        EXPECT_TRUE(stranger_.tryPullLever());
    }

    // At the frame of his pull, the handle at the place from his shoulder, which is at his feet.
    void pullAt(float pull_frame, const common::CVector3f &handle) {
        // The handle is a unit along x from the lever.
        lever_.setLocation({.position = {.x = handle.x - 1.0F, .y = handle.y, .z = handle.z}});
        stranger_.setLocation({});
        stranger_.getModel().jumpToMotion(kPullLever, pull_frame);
        frame(0.0F);
    }

    void expectTurned(int bone, const common::CQuaternion4f &turned) {
        const common::CQuaternion4f is = rotation(bone);
        EXPECT_NEAR(is.w, turned.w, 1e-5F);
        EXPECT_NEAR(is.x, turned.x, 1e-5F);
        EXPECT_NEAR(is.y, turned.y, 1e-5F);
        EXPECT_NEAR(is.z, turned.z, 1e-5F);
    }

    const SHeroBones &bones_ = stranger_.getBones().bones;
    CKeyFramedModel lever_model_{dosio_};
    CLever lever_{classes_};
};

// Reached over ten frames, held for five and let go of over fifteen.
TEST_F(CStrangerLeverTest, PullingALeverHisArmTurnsToItsHandle) {
    for (const auto &[pull_frame, reach] :
         {std::pair{0.0F, 0.0F}, std::pair{5.0F, 0.5F}, std::pair{10.0F, 1.0F},
          std::pair{14.0F, 1.0F}, std::pair{18.0F, 0.8F}}) {
        SCOPED_TRACE(pull_frame);
        pullAt(pull_frame, {.x = 5.0F});
        expectTurned(bones_.right_upper_arm, quaternionFromAngleY(reach * kQuarterTurn));
        EXPECT_EQ(rotation(bones_.right_forearm), kUnturned);
        pullAt(pull_frame, {.y = 5.0F, .z = 5.0F});
        expectTurned(bones_.right_upper_arm, quaternionFromAngleX(-reach * kQuarterTurn / 2.0F));
    }
}

// Half his arm's length away, both halves of it make a third of a half turn.
TEST_F(CStrangerLeverTest, AHandleNearerThanHisArmIsLongBendsHisElbow) {
    pullAt(12.0F, {.z = 1.35F});
    expectTurned(bones_.right_upper_arm, quaternionFromAngleY(kQuarterTurn * 2.0F / 3.0F));
    expectTurned(bones_.right_forearm, quaternionFromAngleY(-kQuarterTurn * 2.0F / 3.0F));
}

// Once thrown it is no longer the one to pull; one gone from the set is let be.
TEST_F(CStrangerLeverTest, HisArmFollowsTheLeverHeThrewWhileItIsInTheSet) {
    pullAt(5.0F, {.x = 5.0F});
    EXPECT_TRUE(stranger_.executeLeverPull());
    pullAt(12.0F, {.x = 5.0F});
    expectTurned(bones_.right_upper_arm, quaternionFromAngleY(kQuarterTurn));
    actor_set_.setActors({});
    pullAt(12.0F, {.x = 5.0F});
    EXPECT_EQ(rotation(bones_.right_upper_arm), kUnturned);
}

// Blended by no more than a ten thousandth, or a NaN share, his layer action is left off, his
// hands left as they were. Reaching his holsters, his blend is how far through he is.
TEST_F(CStrangerPoseTest, ALayerActionBarelyBlendedIsLeftOff) {
    const int hand = stranger_.getBones().bones.right_hand;
    for (const float through : {0.0001F, std::numeric_limits<float>::quiet_NaN(), -0.5F}) {
        poseIn(kSitting, 0, through);
        EXPECT_EQ(rotation(hand), kUnturned) << through;
    }
    poseIn(kSitting, 0, 0.00011F);
    EXPECT_EQ(rotation(hand), slerpQuaternion(kUnturned, kForearm, 0.00011F));
    EXPECT_NE(rotation(hand), kUnturned);
}

// Drawing his pistols, each arm is aimed by (1 - t) * t, a quarter halfway: its motion blended
// over its upper arm, which the motion leaves unturned, then its upper arm turned nineteen
// twentieths of the way to its side and its forearm wholly to its side and ahead, by that much.
// His hands turn with his forearms.
TEST_F(CStrangerPoseTest, DrawingHisPistolsHisArmsTurnToTheirAims) {
    poseIn(kSitting, 1, 0.5F);
    const SHeroBones &bones = stranger_.getBones().bones;
    const common::CQuaternion4f no_aim =
        multiplyQuaternion(quaternionFromAngleX(0.0F), quaternionFromAngleY(0.0F));
    for (const float side : {1.5707964F, -1.5707964F}) {
        const bool left = side > 0.0F;
        const common::CQuaternion4f to_side = quaternionFromAngleY(side);
        const common::CQuaternion4f upper = slerpQuaternion(
            kUnturned, multiplyQuaternion(slerpQuaternion(kUnturned, to_side, 0.95F), no_aim),
            0.25F);
        const common::CQuaternion4f forearm = slerpQuaternion(
            kForearm,
            multiplyQuaternion(multiplyQuaternion(to_side, quaternionFromAngleZ(side)), no_aim),
            0.25F);
        EXPECT_EQ(rotation(left ? bones.left_upper_arm : bones.right_upper_arm), upper) << side;
        EXPECT_EQ(rotation(left ? bones.left_forearm : bones.right_forearm), forearm) << side;
        EXPECT_EQ(rotation(left ? bones.left_hand : bones.right_hand), forearm) << side;
    }
}

// Drawing his pistols his spine1 leans to their mean pitch past its dead zone, by up to six tenths
// of the way on to its limit, four tenths of that at his spine1 itself.
TEST_F(CStrangerPoseTest, DrawingHisPistolsHisSpineLeansToTheirPitch) {
    const auto leanedBy = [this](float left_pitch, float right_pitch) {
        givenLayerAction(1, 0.5F);
        standIn(kSitting);
        stranger_.left_arm_aim_.target_pitch = left_pitch;
        stranger_.right_arm_aim_.target_pitch = right_pitch;
        frame(0.0F);
        return spine1();
    };
    const common::CQuaternion4f upright = slerpQuaternion(kSpine, kSpine, 1.0F);
    EXPECT_EQ(leanedBy(-0.2F, -0.3F), upright);
    EXPECT_EQ(leanedBy(0.2F, 0.3F), upright);
    struct SCase {
        float pitch = 0.0F;
        float lean = 0.0F;
    };
    for (const SCase &test :
         {SCase{.pitch = -1.0F, .lean = (-1.0F + 0.3490658F) / (-1.047198F + 0.3490658F) * 0.6F},
          SCase{.pitch = 1.0F, .lean = (1.0F - 0.2617994F) / (1.22173F - 0.2617994F) * 0.6F}}) {
        const SAxisAngle turn = quaternionToAxisAngle(quaternionFromAngleX(test.pitch));
        const common::CQuaternion4f expected = multiplyQuaternion(
            upright, quaternionFromAxisAngle(0.4F * test.lean * turn.angle, turn.axis));
        const common::CQuaternion4f leaned = leanedBy(test.pitch, test.pitch);
        EXPECT_NEAR(leaned.w, expected.w, 1e-6F) << test.pitch;
        EXPECT_NEAR(leaned.x, expected.x, 1e-6F) << test.pitch;
        EXPECT_NEAR(leaned.y, expected.y, 1e-6F) << test.pitch;
        EXPECT_NEAR(leaned.z, expected.z, 1e-6F) << test.pitch;
        EXPECT_NE(leaned, upright) << test.pitch;
    }
}

// At the start of the draw from his holsters he isn't aimed at all; his hands still take his
// forearms' turn.
TEST_F(CStrangerPoseTest, AtTheStartOfHisDrawHisArmsArentAimed) {
    poseIn(kSitting, 1, 0.0F);
    const SHeroBones &bones = stranger_.getBones().bones;
    EXPECT_EQ(rotation(bones.right_upper_arm), kUnturned);
    EXPECT_EQ(rotation(bones.right_forearm), kForearm);
    EXPECT_EQ(rotation(bones.right_hand), kForearm);
    EXPECT_EQ(rotation(bones.left_hand), kForearm);
}

// Aiming another weapon his upper body turns to his right arm's aim, which nothing yet aims
// away from ahead, so his spine1 is as his layer action's motion has it, by half to or from his
// stand.
TEST_F(CStrangerPoseTest, AimingAnotherWeaponHisUpperBodyTurnsToHisAim) {
    for (const int layer_action : {3, 4, 6, 7, 8, 9}) {
        poseIn(kSitting, layer_action, 0.5F);
        const bool by_stand = layer_action == 6 || layer_action == 7;
        EXPECT_EQ(spine1(), slerpQuaternion(kSpine, kSpine, by_stand ? 0.5F : 1.0F))
            << layer_action;
    }
}

// Four tenths of a turn at the bone, seven tenths one below it, and all of it further down.
TEST_F(CStrangerPoseTest, HisUpperBodyTakesATurnLessNearItsBone) {
    CDeformableModelInstance &model = stranger_.getModel();
    EXPECT_EQ(stranger::blendWeightCallback(0, 0, 0.5F, 0, model),
              static_cast<float>(0.5 * static_cast<double>(0.4F)));
    EXPECT_EQ(stranger::blendWeightCallback(0, 0, 0.5F, -1, model),
              static_cast<float>(0.5 * static_cast<double>(0.4F)));
    EXPECT_EQ(stranger::blendWeightCallback(0, 0, 0.5F, 1, model),
              static_cast<float>(0.5 * static_cast<double>(0.7F)));
    EXPECT_EQ(stranger::blendWeightCallback(0, 0, 0.5F, 2, model), 0.5F);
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
