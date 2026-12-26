#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/game/letterbox.h"
#include "core/haystack/haystack.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herosteering.h"
#include "core/hero/herotask.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/vecdir/vecdir.h"
#include "core/xform/xform.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Eq;
using ::testing::Return;

// Shorter than a motion's one frame at 30 a second, so the motion doesn't end.
constexpr float kStep = 0.01F;
// His turn at full control over the step: two full turns a second.
constexpr float kFullTurn = kStep * 12.566371F;
constexpr float kHeadStep = kStep * 3.1415927F;
// His states, as HAYSTACK.SKL numbers them.
constexpr int kStand = 0;
constexpr int kWalk = 1;
constexpr int kRun = 2;
constexpr int kBackUp = 3;
constexpr int kDamage1 = 4;
constexpr int kDamage2 = 5;
constexpr int kDamage3 = 6;
constexpr int kDie = 8;
constexpr int kDead = 9;
constexpr int kFightingStance = 10;
constexpr int kFightDamage1 = 11;
constexpr int kFightDamage2 = 12;
constexpr int kFightDamage3 = 13;
constexpr int kFirstAttack = 14;
constexpr int kSecondAttack = 15;
constexpr int kThirdAttack = 16;
constexpr int kPushOff = 17;
constexpr int kSpar = 19;
constexpr int kHeadBone = 3;
constexpr std::size_t kLeftHandBone = 10;
constexpr std::string_view kSwing = "box-swing?.wav";
constexpr std::string_view kPunch = "box-punch?.wav";

// His bones after the root, in skeleton order: so bone n is the nth here, from 1.
constexpr auto kBones = std::to_array<std::string_view>(
    {"Bip01 Spine", "Bip01 Spine2", "Bip01 head", "Bip01 L Clavicle", "Bip01 R Clavicle",
     "Bip01 L UpperArm", "Bip01 R UpperArm", "Bip01 L ForeArm", "Bip01 R ForeArm", "Bip01 L Hand",
     "Bip01 R Hand", "Bip01 L Thigh", "Bip01 R Thigh", "Bip01 L Calf", "Bip01 R Calf",
     "Bip01 L Foot", "Bip01 R Foot"});
// His motions, each in the state HAYSTACK.SKL gives it; his DRAW has none, so one stands in.
constexpr auto kMotions = std::to_array<std::string_view>(
    {"stand",   "walk",    "run",     "backup",  "damage1",    "damage2",  "damage3",
     "draw",    "die",     "dead",    "fstance", "fdamage1",   "fdamage2", "fdamage3",
     "attack1", "attack2", "attack3", "pushoff", "getgrabbed", "spar",     "meditate"});

// A character a blow may reach, which counts the blows and lands them as the test says.
class CStruckEnemy : public CTestEnemy {
public:
    using CTestEnemy::CTestEnemy;

    int checkCylinderCollisionWorld(common::CVector3f *world_point, float tolerance,
                                    SDamageInfo *damage_info) override {
        points.push_back(*world_point);
        tolerances.push_back(tolerance);
        damages.push_back(*damage_info);
        return lands;
    }

    std::vector<common::CVector3f> points;
    std::vector<float> tolerances;
    std::vector<SDamageInfo> damages;
    int lands = 0;
};

// His grabber is any actor.
class CHeldHaystack : public CHaystack {
public:
    using CHaystack::CHaystack;

    CDemonActor *getGrabber() override {
        return grabber;
    }

    CDemonActor *grabber = nullptr;
};

// Haystack at the origin, facing along z, on ground at 0, the leading hero 3 ahead, and an
// enemy, unlisted until the test says. The motions he never plays here give a signal each at
// their first frame: his blows' and his sparring's, and his spar a blow.
class CHaystackProcessTest : public CCharacterModelFixture {
protected:
    CHaystackProcessTest() {
        first_motion_in_state_zero_ = true;
        motion_signals_ = {
            {"damage1", "1\n0,101\n"},  {"damage2", "1\n0,102\n"},  {"damage3", "1\n0,103\n"},
            {"fdamage1", "1\n0,104\n"}, {"fdamage2", "1\n0,105\n"}, {"fdamage3", "1\n0,106\n"},
            {"attack3", "1\n0,107\n"},  {"pushoff", "1\n0,108\n"},  {"spar", "1\n0,101\n"}};
        bone_origins_ = {{"Bip01 L Hand", "0,1.5,0"}};
        game_parts_.getGame().slamDT(kStep);
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&hero_});
        hero_.setLocation({.position = {.z = 3.0F}});
        ON_CALL(actor_sfx_, isWithinListenerRadius(_, _, _, _)).WillByDefault(Return(true));
        givenCharacterModel("haystack.dfm", kBones, kOnePart, "", kMotions);
        haystack_.setup();
    }

    void play(int state) {
        haystack_.getModel().jumpToMotion(state, 0.0F);
    }

    // The state he was last sent to, or -1.
    [[nodiscard]] int wanted() {
        return haystack_.getModel().getStateIndex();
    }

    [[nodiscard]] SPlayerInput &input() {
        return haystack_.getPlayerInput();
    }

    [[nodiscard]] const common::CVector3f &position() const {
        return haystack_.getLocation().position;
    }

    void enemyAt(const common::CVector3f &position) {
        enemy_.setLocation({.position = position});
        actor_set_.setEnemies({&enemy_});
    }

    // Over ground far below, where he isn't on it.
    void raise() {
        actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
        haystack_.setLocation({.position = {.y = 1.0F}});
    }

    // Whether the listener is near enough to hear him: 40 away.
    void hear(bool heard) {
        ON_CALL(actor_sfx_, isWithinListenerRadius(_, _, _, _)).WillByDefault(Return(false));
        ON_CALL(actor_sfx_, isWithinListenerRadius(0.0, 0.0, 0.0, 40.0))
            .WillByDefault(Return(heard));
    }

    void expectSound(std::string_view sound, int times) {
        EXPECT_CALL(actor_sounds_, playActorSound(&haystack_, Eq(sound), _)).Times(times);
    }

    CHaystack haystack_{classes_};
    CTestHero hero_{classes_};
    CStruckEnemy enemy_{classes_};
};

TEST_F(CHaystackProcessTest, WithNoHeroNearHeWaits) {
    hero_.setLocation({.position = {.x = 2e6F}});
    haystack_.setLocation({.position = {.y = 5.0F}});
    haystack_.process(kStep);
    EXPECT_EQ(position().y, 5.0F);
}

TEST_F(CHaystackProcessTest, AboveTheGroundHeFalls) {
    raise();
    haystack_.process(kStep);
    EXPECT_NEAR(haystack_.getVelocity().y, -0.32F, 1e-5F);
    EXPECT_EQ(actor_set_.getSweeps().size(), 1U);
}

TEST_F(CHaystackProcessTest, DeadHeLiesStill) {
    raise();
    play(kDead);
    haystack_.process(kStep);
    EXPECT_EQ(position().y, 1.0F);
    EXPECT_EQ(haystack_.getVelocity().y, 0.0F);
}

// Punching, his motion doesn't move him, but his fall still does.
TEST_F(CHaystackProcessTest, PunchingHeStillFalls) {
    raise();
    for (const int punch : {kFirstAttack, kSecondAttack}) {
        play(punch);
        haystack_.process(kStep);
    }
    EXPECT_NEAR(haystack_.getVelocity().y, -0.64F, 1e-5F);
    EXPECT_EQ(actor_set_.getSweeps().size(), 2U);
}

TEST_F(CHaystackProcessTest, HeldHeIsDragged) {
    CHeldHaystack held(classes_);
    held.setup();
    held.grabber = &hero_;
    expectEachQuitsNotPorted("CHaystack", {{"being dragged", [&] { held.process(kStep); }}});
}

// The fixture's motions hold his head straight ahead.
TEST_F(CHaystackProcessTest, AliveHisHeadIsPosedAsTurned) {
    hero_.setLocation({.position = {.x = 3.0F}});
    haystack_.process(kStep);
    const common::CQuaternion4f turned = slerpQuaternion(
        {.w = 1.0F, .x = 0.0F, .y = 0.0F, .z = 0.0F},
        eulerToQuaternion({.x = 0.0F, .y = haystack_.getHeadTurn(), .z = 0.0F}), 1.0F);
    EXPECT_EQ(haystack_.getModel().getPose().pose_data.bone_rotations.at(kHeadBone), turned);
}

TEST_F(CHaystackProcessTest, DyingOrSparringHisHeadIsntPosed) {
    hero_.setLocation({.position = {.x = 3.0F}});
    for (const int state : {kDie, kSpar}) {
        play(state);
        haystack_.process(kStep);
        EXPECT_NE(haystack_.getHeadTurn(), 0.0F) << state;
        EXPECT_EQ(haystack_.getModel().getPose().pose_data.bone_rotations.at(kHeadBone),
                  (common::CQuaternion4f{.w = 1.0F, .x = 0.0F, .y = 0.0F, .z = 0.0F}))
            << state;
    }
}

// A player steering him.
class CHaystackControlTest : public CHaystackProcessTest {
protected:
    CHaystackControlTest() {
        haystack_.setControlType(EHeroControlType::kPlayer);
    }
};

TEST_F(CHaystackControlTest, LeftAloneHeStandsWhereHeIs) {
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

TEST_F(CHaystackControlTest, HeWalksRunsAndBacksUp) {
    input().action_state.walk = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kWalk);
    play(kStand);
    input().action_state.run = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kRun);
    play(kStand);
    input().action_state.backup = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kBackUp);
}

TEST_F(CHaystackControlTest, BackingUpHeStillFollowsHisControls) {
    play(kBackUp);
    input().action_state.walk = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kWalk);
}

TEST_F(CHaystackControlTest, HeTurnsTwoFullTurnsASecond) {
    input().turn_speed = 0.5F;
    haystack_.process(kStep);
    EXPECT_FLOAT_EQ(haystack_.getOrientation().y, 0.5F * kFullTurn);
}

TEST_F(CHaystackControlTest, WithTheLetterboxUpHeTurnsAThirdAsFast) {
    for (const ELetterbox letterbox : {ELetterbox::On, ELetterbox::Bottom}) {
        game_parts_.getGame().letterbox_mode = letterbox;
        haystack_.setOrientation({});
        input().turn_speed = 0.5F;
        haystack_.process(kStep);
        EXPECT_FLOAT_EQ(haystack_.getOrientation().y, 0.5F * kFullTurn / 3.0F);
    }
}

TEST_F(CHaystackControlTest, OffTheGroundHisControlsDoNothing) {
    raise();
    input().action_state.walk = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

TEST_F(CHaystackControlTest, DrawRaisesHisFistsAndDropsThem) {
    input().action_state.draw = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kFightingStance);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 1);
    EXPECT_FALSE(input().action_state.draw);
    play(kFightingStance);
    input().action_state.draw = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kStand);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 0);
}

TEST_F(CHaystackControlTest, WithHisFistsUpHeTakesHisStance) {
    haystack_.drawWeapon(1);
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kFightingStance);
}

TEST_F(CHaystackControlTest, SetUpHisFistsAreDown) {
    haystack_.drawWeapon(1);
    haystack_.setup();
    EXPECT_EQ(haystack_.isWeaponDrawn(), 0);
}

TEST_F(CHaystackControlTest, FireWithHisFistsUpThrowsHisSecondAttack) {
    haystack_.drawWeapon(1);
    input().action_state.fire = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kSecondAttack);
    EXPECT_FALSE(input().action_state.fire);
}

TEST_F(CHaystackControlTest, FireWithHisFistsDownUsesWhatIsInFrontOfHim) {
    CTestHero talker{classes_};
    CTestFieldsArchive archive(talker, CCharacter::kType, 3, "100\n0\n\"Talk\"\n");
    talker.CCharacter::archive(archive.get());
    talker.setLocation({.position = {.z = 2.0F}});
    actor_set_.setCharacters({&talker});
    input().action_state.fire = true;
    EXPECT_CALL(actor_events_, executeCommands(Eq("Talk")));
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

// Steered by the game.
TEST_F(CHaystackProcessTest, ToldToStandHeIgnoresHisControls) {
    haystack_.setAiTask(EHeroTask::kStand);
    input().action_state.walk = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

TEST_F(CHaystackProcessTest, BesideHisLeaderHeWaitsWithHisHeadAhead) {
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), -1);
    EXPECT_EQ(haystack_.getHeadTurn(), 0.0F);
}

// 6 or more off he walks along his leader's path map, steering toward its heading, in plain sight
// straight at him; 10 or more off he runs.
TEST_F(CHaystackProcessTest, FarFromHisLeaderHeFollowsAlongHisPathMap) {
    const std::size_t maps_before = classes_.getPathMaps().getPathMapCount();
    for (const auto &[leader, runs] : {std::pair{common::CVector3f{.x = 1.0F, .z = 8.0F}, false},
                                       std::pair{common::CVector3f{.x = 2.0F, .z = 25.0F}, true}}) {
        hero_.setLocation({.position = leader});
        hero_.getPathMap()->updateIfNeeded(leader, true);
        haystack_.process(kStep);
        EXPECT_EQ(input().turn_speed,
                  steeringToward(convertDirectionVectorToEulerAngles(leader).y, 0.0F));
        EXPECT_TRUE(input().action_state.walk);
        EXPECT_EQ(input().action_state.run, runs);
        haystack_.setOrientation({});
        haystack_.setLocation({});
    }
    EXPECT_EQ(classes_.getPathMaps().getPathMapCount(), maps_before);
}

// Fighting, he runs along the path map kept at the enemy's place, however near.
TEST_F(CHaystackProcessTest, FarFromAnEnemyHeRunsAlongThePathMapKeptThere) {
    const std::size_t maps_before = classes_.getPathMaps().getPathMapCount();
    const common::CVector3f enemy{.x = 1.0F, .z = 8.0F};
    enemyAt(enemy);
    haystack_.process(kStep);
    EXPECT_EQ(input().turn_speed,
              steeringToward(convertDirectionVectorToEulerAngles(enemy).y, 0.0F));
    EXPECT_TRUE(input().action_state.run);
    EXPECT_EQ(classes_.getPathMaps().getPathMapCount(), maps_before + CPathMaps::kCachedPathMaps);
}

TEST_F(CHaystackProcessTest, InHisStanceBesideHisLeaderHeDropsHisFists) {
    haystack_.setAiTask(EHeroTask::kFollow);
    play(kFightingStance);
    haystack_.drawWeapon(1);
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kStand);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 0);
    play(kFightingStance);
    haystack_.process(kStep);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 0);
}

// Standing with his fists up, he keeps them up.
TEST_F(CHaystackProcessTest, FollowingOutOfHisStanceHeKeepsHisFists) {
    haystack_.setAiTask(EHeroTask::kFollow);
    haystack_.drawWeapon(1);
    haystack_.process(kStep);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 1);
}

TEST_F(CHaystackProcessTest, FollowingHeLeavesEnemiesBe) {
    haystack_.setAiTask(EHeroTask::kFollow);
    enemyAt({.z = 2.0F});
    haystack_.process(kStep);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 0);
}

TEST_F(CHaystackProcessTest, AnEnemyNearHeRaisesHisFists) {
    enemyAt({.z = 2.0F});
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kFightingStance);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 1);
}

// Ahead, he strikes without turning.
TEST_F(CHaystackProcessTest, HisFistsUpHePunchesTheEnemy) {
    haystack_.drawWeapon(1);
    enemyAt({.z = 2.0F});
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kSecondAttack);
    EXPECT_EQ(haystack_.getOrientation().y, 0.0F);
}

TEST_F(CHaystackProcessTest, HeTurnsTowardAnEnemyBesideHim) {
    haystack_.drawWeapon(1);
    enemyAt({.x = 2.0F});
    haystack_.process(kStep);
    EXPECT_FLOAT_EQ(haystack_.getOrientation().y, 0.25F * kFullTurn);
    haystack_.setOrientation({});
    play(kStand);
    enemyAt({.x = -2.0F});
    haystack_.process(kStep);
    EXPECT_FLOAT_EQ(haystack_.getOrientation().y, -0.25F * kFullTurn);
}

TEST_F(CHaystackProcessTest, OnTheMoveHeDoesntStrike) {
    haystack_.drawWeapon(1);
    enemyAt({.z = 2.0F});
    for (const int moving : {kWalk, kRun}) {
        play(moving);
        haystack_.process(kStep);
        EXPECT_EQ(wanted(), kFightingStance) << moving;
    }
}

// 20 from his leader whether or not the leader's weapon is drawn.
TEST_F(CHaystackProcessTest, HeFightsOnlyNearHisLeader) {
    hero_.weapon_drawn = 1;
    haystack_.drawWeapon(1);
    enemyAt({.z = 25.0F});
    haystack_.process(kStep);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 0);
}

TEST_F(CHaystackProcessTest, GuardingHeFightsAnEnemyFarFromHisLeader) {
    haystack_.setAiTask(EHeroTask::kGuard);
    hero_.setLocation({.position = {.z = 25.0F}});
    enemyAt({.z = 2.0F});
    haystack_.process(kStep);
    EXPECT_EQ(haystack_.isWeaponDrawn(), 1);
}

TEST_F(CHaystackProcessTest, HisHeadTurnsTowardHisLeader) {
    hero_.setLocation({.position = {.x = 3.0F}});
    haystack_.process(kStep);
    EXPECT_FLOAT_EQ(haystack_.getHeadTurn(), kHeadStep);
}

// A blow strikes every other character from its hand, and swaps his next punch.
TEST_F(CHaystackProcessTest, HisLeftHandStrikesAtItsSignalAndSwapsHisPunch) {
    haystack_.setLocation({.position = {.x = 5.0F}});
    haystack_.getModel().updateAnimation();
    const common::CVector3f hand =
        getTranslation(haystack_.getModel().getPose().bone_model_matrices.at(kLeftHandBone));
    EXPECT_FLOAT_EQ(hand.y, 1.5F);
    actor_set_.setCharacters({&haystack_, &enemy_});
    play(kDamage1);
    haystack_.process(kStep);
    ASSERT_EQ(enemy_.points.size(), 1U);
    EXPECT_EQ(enemy_.points[0].x, hand.x + 5.0F);
    EXPECT_EQ(enemy_.points[0].y, hand.y);
    EXPECT_EQ(enemy_.points[0].z, hand.z);
    EXPECT_EQ(enemy_.tolerances[0], 0.5F);
    EXPECT_EQ(enemy_.damages[0].damage_amount, 10.0F);
    EXPECT_EQ(enemy_.damages[0].attacker, &haystack_);
    EXPECT_EQ(enemy_.damages[0].wielder, &haystack_);
    haystack_.setControlType(EHeroControlType::kPlayer);
    haystack_.drawWeapon(1);
    play(kFightingStance);
    input().action_state.fire = true;
    haystack_.process(kStep);
    EXPECT_EQ(wanted(), kFirstAttack);
}

TEST_F(CHaystackProcessTest, HisRightHandStrikesAtItsSignal) {
    actor_set_.setCharacters({&enemy_});
    play(kDamage2);
    haystack_.process(kStep);
    EXPECT_EQ(enemy_.points.size(), 1U);
}

// Outside his sparring a blow that lands sounds; a miss, or a blow in his sparring, doesn't.
// It strikes the character after one it lands on, and sounds though that one is missed.
TEST_F(CHaystackProcessTest, ABlowThatLandsSounds) {
    CStruckEnemy missed(classes_);
    actor_set_.setCharacters({&enemy_, &missed});
    enemy_.lands = 1;
    expectSound(kPunch, 1);
    play(kDamage1);
    haystack_.process(kStep);
    EXPECT_EQ(missed.points.size(), 1U);
}

TEST_F(CHaystackProcessTest, AMissIsSilent) {
    actor_set_.setCharacters({&enemy_});
    expectSound(kPunch, 0);
    play(kDamage1);
    haystack_.process(kStep);
}

TEST_F(CHaystackProcessTest, ABlowInHisSparringIsSilent) {
    actor_set_.setCharacters({&enemy_});
    enemy_.lands = 1;
    expectSound(kPunch, 0);
    play(kSpar);
    haystack_.process(kStep);
}

// His sparring's sounds, heard 40 away.
TEST_F(CHaystackProcessTest, HisSwingsSoundWhereHeard) {
    for (const int swing : {kDamage3, kFightDamage2, kThirdAttack}) {
        hear(true);
        expectSound(kSwing, 1);
        play(swing);
        haystack_.process(kStep);
        hear(false);
        expectSound(kSwing, 0);
        play(swing);
        haystack_.process(kStep);
    }
}

// The cosmetic stream's next draw, below 0.4 or not, from the first seed that gives it.
void seedPunch(common::CWatcomRandom &crt, bool sounds) {
    for (std::uint32_t seed = 1;; ++seed) {
        common::CWatcomRandom probe;
        probe.srand(seed);
        if ((drawCosmeticFloatFromRange(probe, 0.0F, 1.0F) < 0.4F) == sounds) {
            crt.srand(seed);
            return;
        }
    }
}

TEST_F(CHaystackProcessTest, HisPunchesSoundTwoInFiveTimesWhereHeard) {
    for (const int punch : {kFightDamage1, kFightDamage3, kPushOff}) {
        hear(true);
        for (const bool sounds : {true, false}) {
            play(punch);
            seedPunch(crt_, sounds);
            expectSound(kPunch, sounds ? 1 : 0);
            haystack_.process(kStep);
        }
        play(punch);
        seedPunch(crt_, true);
        hear(false);
        expectSound(kPunch, 0);
        haystack_.process(kStep);
    }
}

} // namespace
} // namespace nocturne::core
