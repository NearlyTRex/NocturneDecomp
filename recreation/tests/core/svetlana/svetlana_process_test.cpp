#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/charactr/character.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herosteering.h"
#include "core/hero/herotask.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/svetlana/svetlana.h"
#include "core/vecdir/vecdir.h"
#include "core/xform/xform.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/svetlanafixture.h"
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <cstddef>
#include <span>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// Shorter than a motion's one frame at 30 a second, so the motion doesn't end.
constexpr float kStep = 0.01F;
// More than enough steps for a hero standing in her way to have stood there 1.75 seconds.
constexpr int kFramesToStepAside = 200;
// Her turn at full control over the step: two full turns a second.
constexpr float kFullTurn = kStep * 12.566371F;
// Her head's most turn over the step, half a turn a second.
constexpr float kHeadStep = kStep * 3.1415927F;
// Her states, as SVETLANA.SKL numbers them.
constexpr int kStand = 0;
constexpr int kWalk = 1;
constexpr int kRun = 2;
constexpr int kBackUp = 3;
constexpr int kDie = 8;
constexpr int kDead = 9;
constexpr int kFightingStance = 10;
constexpr int kRightAttack = 15;
constexpr int kStandToSit = 23;
constexpr int kLongJump = 26;
constexpr int kConvo3 = 30;
constexpr int kSitConvo1 = 37;
constexpr int kHeadBone = 3;

// Svetlana at the origin, facing along z, on ground at 0, the leading hero 3 ahead with his
// weapon drawn, and an enemy, unlisted until the test says.
class CSvetlanaModelTest : public CSvetlanaFixture {
protected:
    CSvetlanaModelTest() {
        game_parts_.getGame().slamDT(kStep);
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&hero_});
        hero_.setLocation({.position = {.z = 3.0F}});
        hero_.weapon_drawn = 1;
    }

    void begin(std::span<const std::string_view> motions) {
        givenCharacterModel("svetlana.dfm", kBones, kParts, "", motions);
        svetlana_.setup();
    }

    void play(int state) {
        svetlana_.getModel().jumpToMotion(state, 0.0F);
    }

    // The state she was last sent to, or -1.
    [[nodiscard]] int wanted() {
        return svetlana_.getModel().getStateIndex();
    }

    [[nodiscard]] SPlayerInput &input() {
        return svetlana_.getPlayerInput();
    }

    [[nodiscard]] const common::CVector3f &position() const {
        return svetlana_.getLocation().position;
    }

    void enemyAt(const common::CVector3f &position) {
        enemy_.setLocation({.position = position});
        actor_set_.setEnemies({&enemy_});
    }

    // Over ground far below, where she isn't on it.
    void raise() {
        actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
        svetlana_.setLocation({.position = {.y = 1.0F}});
    }

    CSvetlana svetlana_{classes_};
    CTestHero hero_{classes_};
    CTestEnemy enemy_{classes_};
};

class CSvetlanaProcessTest : public CSvetlanaModelTest {
protected:
    CSvetlanaProcessTest() {
        begin(kMotions);
    }
};

// A hero sees others up to a million away.
TEST_F(CSvetlanaProcessTest, WithNoHeroNearSheWaitsHavingFoundHerGround) {
    hero_.setLocation({.position = {.x = 2e6F}});
    svetlana_.setLocation({.position = {.y = 5.0F}});
    svetlana_.process(kStep);
    EXPECT_EQ(actor_set_.getGroundProbes().size(), 1U);
    EXPECT_EQ(svetlana_.getGroundHeight(), 0.0F);
    EXPECT_EQ(position().y, 5.0F);
}

// On a walk she is given, she walks, runs or stands as it goes, and stands with no way, noting it
// on the console, in place of her AI and controls, in a long or castle jump too.
TEST_F(CSvetlanaProcessTest, OnAWalkSheMovesAsItGoes) {
    svetlana_.setActorName("Svetlana");
    CTestHero target{classes_};
    target.setActorName("Target");
    constexpr int kCastleJump = kLongJump + 1;
    for (const auto &[playing, height, least, most, move] :
         {std::tuple{kBackUp, 0.0F, 1.0F, 20.0F, kWalk},
          std::tuple{kLongJump, 0.0F, 20.0F, 30.0F, kStand},
          std::tuple{kCastleJump, 0.0F, 1.0F, 2.0F, kRun},
          std::tuple{kBackUp, 30.0F, 1.0F, 20.0F, kStand}}) {
        play(playing);
        target.setLocation({.position = {.y = height, .z = 10.0F}});
        svetlana_.setWalkTarget(&target, least, most);
        input().action_state.backup = true;
        svetlana_.process(kStep);
        EXPECT_EQ(wanted(), move) << move;
    }
    const engine::CConsole &console = game_parts_.getConsole();
    EXPECT_EQ(console.getRow(0), "Svetlana confused while following Target");
    EXPECT_EQ(console.getRow(1), "Svetlana confused while walking to scriptDest!");
    EXPECT_EQ(console.getCurrentRow(), 2);
}

TEST_F(CSvetlanaProcessTest, SuspendedSheWaitsWithAHeroNear) {
    svetlana_.setAiTask(EHeroTask::kSuspend);
    svetlana_.setLocation({.position = {.y = 5.0F}});
    svetlana_.process(kStep);
    EXPECT_EQ(position().y, 5.0F);
}

// Her fall gathers, and moves her.
TEST_F(CSvetlanaProcessTest, AboveTheGroundSheFalls) {
    raise();
    svetlana_.process(kStep);
    EXPECT_NEAR(svetlana_.getVelocity().y, -0.32F, 1e-5F);
    EXPECT_EQ(actor_set_.getSweeps().size(), 1U);
}

TEST_F(CSvetlanaProcessTest, DeadSheLiesStill) {
    raise();
    play(kDead);
    svetlana_.process(kStep);
    EXPECT_EQ(position().y, 1.0F);
    EXPECT_EQ(svetlana_.getVelocity().y, 0.0F);
}

// Sitting, her fall gathers but doesn't move her; talking stood, she moves.
TEST_F(CSvetlanaProcessTest, SittingSheStaysWhereSheIs) {
    raise();
    for (const int sitting : {kStandToSit, kSitConvo1}) {
        play(sitting);
        svetlana_.process(kStep);
        EXPECT_EQ(position().y, 1.0F) << sitting;
        EXPECT_TRUE(actor_set_.getSweeps().empty()) << sitting;
    }
    EXPECT_FLOAT_EQ(svetlana_.getVelocity().y, -0.64F);
    play(kConvo3);
    svetlana_.process(kStep);
    EXPECT_EQ(actor_set_.getSweeps().size(), 1U);
}

TEST_F(CSvetlanaProcessTest, ALongJumpLiftsHerThreeUnitsASecondWithoutFalling) {
    raise();
    play(kLongJump);
    svetlana_.process(kStep);
    EXPECT_FLOAT_EQ(position().y, 1.03F);
    EXPECT_EQ(svetlana_.getVelocity().y, 0.0F);
}

// Her grabber is any actor.
class CHeldSvetlana : public CSvetlana {
public:
    using CSvetlana::CSvetlana;

    CDemonActor *getGrabber() override {
        return grabber;
    }

    CDemonActor *grabber = nullptr;
};

TEST_F(CSvetlanaProcessTest, HeldSheIsDragged) {
    CHeldSvetlana held(classes_);
    held.setup();
    held.grabber = &hero_;
    expectEachQuitsNotPorted("CSvetlana", {{"being dragged", [&] { held.process(kStep); }}});
}

// The fixture's motions hold her head straight ahead.
TEST_F(CSvetlanaProcessTest, AliveHerHeadIsPosedAsTurned) {
    hero_.setLocation({.position = {.x = 3.0F}});
    svetlana_.process(kStep);
    const common::CQuaternion4f turned = slerpQuaternion(
        {.w = 1.0F, .x = 0.0F, .y = 0.0F, .z = 0.0F},
        eulerToQuaternion({.x = 0.0F, .y = svetlana_.getHeadTurn(), .z = 0.0F}), 1.0F);
    EXPECT_EQ(svetlana_.getModel().getPose().pose_data.bone_rotations.at(kHeadBone), turned);
}

TEST_F(CSvetlanaProcessTest, DyingHerHeadIsntPosed) {
    hero_.setLocation({.position = {.x = 3.0F}});
    play(kDie);
    svetlana_.process(kStep);
    EXPECT_NE(svetlana_.getHeadTurn(), 0.0F);
    EXPECT_EQ(svetlana_.getModel().getPose().pose_data.bone_rotations.at(kHeadBone),
              (common::CQuaternion4f{.w = 1.0F, .x = 0.0F, .y = 0.0F, .z = 0.0F}));
}

// A player steering her.
class CSvetlanaControlTest : public CSvetlanaProcessTest {
protected:
    CSvetlanaControlTest() {
        svetlana_.setControlType(EHeroControlType::kPlayer);
    }
};

TEST_F(CSvetlanaControlTest, LeftAloneSheStandsWhereSheIs) {
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

TEST_F(CSvetlanaControlTest, SheWalksRunsAndBacksUp) {
    input().action_state.walk = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kWalk);
    play(kStand);
    input().action_state.run = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kRun);
    play(kStand);
    input().action_state.backup = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kBackUp);
}

TEST_F(CSvetlanaControlTest, BackingUpSheStillFollowsHerControls) {
    play(kBackUp);
    input().action_state.walk = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kWalk);
}

TEST_F(CSvetlanaControlTest, SheTurnsTwoFullTurnsASecond) {
    input().turn_speed = 0.5F;
    svetlana_.process(kStep);
    EXPECT_FLOAT_EQ(svetlana_.getOrientation().y, 0.5F * kFullTurn);
}

TEST_F(CSvetlanaControlTest, OffTheGroundHerControlsDoNothing) {
    raise();
    input().action_state.walk = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

TEST_F(CSvetlanaControlTest, DrawDrawsHerBladesAndPutsThemAway) {
    input().action_state.draw = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kFightingStance);
    EXPECT_EQ(svetlana_.isWeaponDrawn(), 1);
    EXPECT_FALSE(input().action_state.draw);
    play(kFightingStance);
    input().action_state.draw = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kStand);
    EXPECT_EQ(svetlana_.isWeaponDrawn(), 0);
}

TEST_F(CSvetlanaControlTest, WithHerBladesDrawnSheTakesHerStance) {
    svetlana_.drawWeapon(1);
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kFightingStance);
}

TEST_F(CSvetlanaControlTest, FireWithHerBladesDrawnAttacksWithHerRightHand) {
    svetlana_.drawWeapon(1);
    input().action_state.fire = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kRightAttack);
    EXPECT_FALSE(input().action_state.fire);
}

TEST_F(CSvetlanaControlTest, FireWithHerBladesAwayUsesWhatIsInFrontOfHer) {
    CTestHero talker{classes_};
    CTestFieldsArchive archive(talker, CCharacter::kType, 3, "100\n0\n\"Talk\"\n");
    talker.CCharacter::archive(archive.get());
    talker.setLocation({.position = {.z = 2.0F}});
    actor_set_.setCharacters({&talker});
    input().action_state.fire = true;
    EXPECT_CALL(actor_events_, executeCommands(std::string_view("Talk")));
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

// Steered by the game.
TEST_F(CSvetlanaProcessTest, ToldToStandSheIgnoresHerControls) {
    svetlana_.setAiTask(EHeroTask::kStand);
    input().action_state.walk = true;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

TEST_F(CSvetlanaProcessTest, BesideHerLeaderSheWaitsWithHerHeadAhead) {
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), -1);
    EXPECT_EQ(svetlana_.getHeadTurn(), 0.0F);
}

// In front of him for 1.75 seconds.
TEST_F(CSvetlanaProcessTest, BesideHerLeaderWithHisWeaponAwaySheMovesOutOfHisWay) {
    hero_.setLocation({.position = {.z = -3.0F}});
    hero_.updateOrientationMatrix();
    hero_.weapon_drawn = 0;
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), -1);
    expectEachQuitsNotPorted("CCharacter", {{"walking out of a hero's way", [&] {
                                                 for (int frame = 0; frame < kFramesToStepAside;
                                                      ++frame) {
                                                     svetlana_.process(kStep);
                                                 }
                                             }}});
}

// 6 or more off, with his weapon drawn, she walks along her leader's path map, steering toward
// its heading, in plain sight straight at him; 10 or more off she runs.
TEST_F(CSvetlanaProcessTest, FarFromHerLeaderSheFollowsAlongHisPathMap) {
    const std::size_t maps_before = classes_.getPathMaps().getPathMapCount();
    for (const auto &[leader, runs] : {std::pair{common::CVector3f{.x = 1.0F, .z = 8.0F}, false},
                                       std::pair{common::CVector3f{.x = 2.0F, .z = 25.0F}, true}}) {
        hero_.setLocation({.position = leader});
        hero_.getPathMap()->updateIfNeeded(leader, true);
        svetlana_.process(kStep);
        EXPECT_EQ(input().turn_speed,
                  steeringToward(convertDirectionVectorToEulerAngles(leader).y, 0.0F));
        EXPECT_TRUE(input().action_state.walk);
        EXPECT_EQ(input().action_state.run, runs);
        svetlana_.setOrientation({});
        svetlana_.setLocation({});
    }
    EXPECT_EQ(classes_.getPathMaps().getPathMapCount(), maps_before);
}

// Behind him, she is out of his way.
TEST_F(CSvetlanaProcessTest, FarFromHerLeaderWithHisWeaponAwaySheStillFollows) {
    hero_.setLocation({.position = {.z = 25.0F}});
    hero_.updateOrientationMatrix();
    hero_.getPathMap()->updateIfNeeded(hero_.getLocation().position, true);
    hero_.weapon_drawn = 0;
    svetlana_.process(kStep);
    EXPECT_TRUE(input().action_state.walk);
}

TEST_F(CSvetlanaProcessTest, InHerStanceBesideHerLeaderSheTakesUpHerBlades) {
    svetlana_.setAiTask(EHeroTask::kFollow);
    play(kFightingStance);
    svetlana_.drawWeapon(1);
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kStand);
    EXPECT_EQ(svetlana_.isWeaponDrawn(), 0);
    play(kFightingStance);
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kStand);
}

TEST_F(CSvetlanaProcessTest, FollowingSheLeavesEnemiesBe) {
    svetlana_.setAiTask(EHeroTask::kFollow);
    enemyAt({.z = 2.0F});
    svetlana_.process(kStep);
    EXPECT_EQ(svetlana_.isWeaponDrawn(), 0);
}

TEST_F(CSvetlanaProcessTest, AnEnemyNearSheDrawsHerBlades) {
    enemyAt({.z = 2.0F});
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kFightingStance);
    EXPECT_EQ(svetlana_.isWeaponDrawn(), 1);
}

// Ahead, she strikes without turning.
TEST_F(CSvetlanaProcessTest, HerBladesDrawnSheAttacksTheEnemy) {
    svetlana_.drawWeapon(1);
    enemyAt({.z = 2.0F});
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kRightAttack);
    EXPECT_EQ(svetlana_.getOrientation().y, 0.0F);
}

// Beside her, she turns a quarter of her full turn toward it as she strikes.
TEST_F(CSvetlanaProcessTest, SheTurnsTowardAnEnemyBesideHer) {
    svetlana_.drawWeapon(1);
    enemyAt({.x = 2.0F});
    svetlana_.process(kStep);
    EXPECT_EQ(wanted(), kRightAttack);
    EXPECT_FLOAT_EQ(svetlana_.getOrientation().y, 0.25F * kFullTurn);
    svetlana_.setOrientation({});
    play(kStand);
    enemyAt({.x = -2.0F});
    svetlana_.process(kStep);
    EXPECT_FLOAT_EQ(svetlana_.getOrientation().y, -0.25F * kFullTurn);
}

// Drawing her blades, she turns toward it even ahead.
TEST_F(CSvetlanaProcessTest, DrawingHerBladesSheTurnsTowardTheEnemy) {
    enemyAt({.x = 2.0F});
    svetlana_.process(kStep);
    EXPECT_FLOAT_EQ(svetlana_.getOrientation().y, 0.25F * kFullTurn);
}

TEST_F(CSvetlanaProcessTest, OnTheMoveSheDoesntStrike) {
    svetlana_.drawWeapon(1);
    enemyAt({.z = 2.0F});
    for (const int moving : {kWalk, kRun}) {
        play(moving);
        svetlana_.process(kStep);
        EXPECT_EQ(wanted(), kFightingStance) << moving;
    }
}

// 30 with his weapon drawn, so she runs for the enemy 25 off along the path map kept there, and
// for one 8 off too, fighting; 20 with it away, so she stays by him.
TEST_F(CSvetlanaProcessTest, SheFightsFurtherFromHerLeaderWhileHisWeaponIsDrawn) {
    const std::size_t maps_before = classes_.getPathMaps().getPathMapCount();
    enemyAt({.z = 25.0F});
    svetlana_.process(kStep);
    EXPECT_TRUE(input().action_state.run);
    EXPECT_EQ(classes_.getPathMaps().getPathMapCount(), maps_before + CPathMaps::kCachedPathMaps);
    svetlana_.setLocation({});
    enemyAt({.z = 8.0F});
    svetlana_.process(kStep);
    EXPECT_TRUE(input().action_state.run);
    svetlana_.setLocation({});
    enemyAt({.z = 25.0F});
    hero_.weapon_drawn = 0;
    svetlana_.process(kStep);
    EXPECT_FALSE(input().action_state.walk);
    EXPECT_FALSE(input().action_state.run);
}

TEST_F(CSvetlanaProcessTest, WithNoEnemyNearSheTakesUpHerBlades) {
    svetlana_.drawWeapon(1);
    enemyAt({.z = 35.0F});
    svetlana_.process(kStep);
    EXPECT_EQ(svetlana_.isWeaponDrawn(), 0);
}

// Guarding, she counts as beside her leader however far he is.
TEST_F(CSvetlanaProcessTest, GuardingSheFightsAnEnemyFarFromHerLeader) {
    svetlana_.setAiTask(EHeroTask::kGuard);
    hero_.setLocation({.position = {.z = 25.0F}});
    enemyAt({.z = 2.0F});
    svetlana_.process(kStep);
    EXPECT_EQ(svetlana_.isWeaponDrawn(), 1);
}

// At most an eighth of a turn, half a turn a second.
TEST_F(CSvetlanaProcessTest, HerHeadTurnsTowardHerLeader) {
    hero_.setLocation({.position = {.x = 3.0F}});
    svetlana_.process(kStep);
    EXPECT_FLOAT_EQ(svetlana_.getHeadTurn(), kHeadStep);
    CSvetlana other(classes_);
    other.setup();
    hero_.setLocation({.position = {.x = -3.0F}});
    other.process(kStep);
    EXPECT_FLOAT_EQ(other.getHeadTurn(), -kHeadStep);
}

TEST_F(CSvetlanaProcessTest, NearlyAheadHerHeadTurnsAllTheWay) {
    hero_.setLocation({.position = {.x = 0.01F, .z = 3.0F}});
    svetlana_.process(kStep);
    EXPECT_FLOAT_EQ(svetlana_.getHeadTurn(), std::atan2(0.01F, 3.0F));
}

// Her blows, at frame 0 of her stand.
TEST_F(CSvetlanaModelTest, HerLeftBladeStrikesAtItsSignal) {
    motion_signals_ = {{"stand", "1\n0,100\n"}};
    begin(kMotions);
    expectEachQuitsNotPorted("CSvetlana",
                             {{"performBladeAttack", [&] { svetlana_.process(kStep); }}});
}

// The signal cuts her step short, and the rest of it plays after.
TEST_F(CSvetlanaModelTest, HerMotionPlaysOnPastASignal) {
    motion_signals_ = {{"stand", "1\n0,50\n"}};
    begin(kMotions);
    svetlana_.process(kStep);
    EXPECT_NEAR(svetlana_.getModel().getCurrentFrameNumber(), kStep * 30.0F, 1e-4F);
}

TEST_F(CSvetlanaModelTest, HerRightBladeStrikesAtItsSignal) {
    motion_signals_ = {{"stand", "1\n0,101\n"}};
    begin(kMotions);
    expectEachQuitsNotPorted("CSvetlana",
                             {{"performBladeAttack", [&] { svetlana_.process(kStep); }}});
}

// A state past those SVETLANA.SKL gives isn't one she sits in.
TEST_F(CSvetlanaModelTest, AStateBeyondHersIsntSitting) {
    std::vector<std::string_view> motions(kMotions.begin(), kMotions.end());
    motions.emplace_back("extra");
    begin(motions);
    raise();
    play(static_cast<int>(kMotions.size()));
    svetlana_.process(kStep);
    EXPECT_EQ(actor_set_.getSweeps().size(), 1U);
}

} // namespace
} // namespace nocturne::core
