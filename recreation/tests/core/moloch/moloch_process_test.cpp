#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/charactr/character.h"
#include "core/game/letterbox.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herosteering.h"
#include "core/hero/herotask.h"
#include "core/moloch/moloch.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "core/playerinput.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/vecdir/vecdir.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/core/testheroarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <format>
#include <string>
#include <string_view>
#include <tuple>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Eq;
using ::testing::Return;

// Shorter than a motion's one frame at 30 a second, so the motion doesn't end.
constexpr float kStep = 0.01F;
// Twice over, longer than a hero stands in his way before he moves out of it.
constexpr float kStandFacing = 0.9F;
// His turn at full control over the step: two full turns a second.
constexpr float kFullTurn = kStep * 12.566371F;
// His states: the three his controls move him in, and one they don't.
constexpr int kStand = 0;
constexpr int kWalk = 1;
constexpr int kBackUp = 2;
constexpr int kFlinch = 3;
constexpr std::string_view kToDemon = "moloch-morph-todemon.wav";
constexpr std::string_view kToHuman = "moloch-morph-tohuman.wav";

constexpr std::array<std::string_view, 1> kHead = {"Bip01 head"};
constexpr auto kMotions = std::to_array<std::string_view>({"stand", "walk", "backup", "flinch"});

// His grabber is any actor, and his velocity is the test's.
class CHeldMoloch : public CMoloch {
public:
    using CMoloch::CMoloch;
    using CMoloch::setVelocity;

    CDemonActor *getGrabber() override {
        return grabber;
    }

    CDemonActor *grabber = nullptr;
};

// Moloch in human form at the origin, facing along z, on ground at 0, with the leading hero 3
// ahead, its weapon drawn.
class CMolochProcessTest : public CCharacterModelFixture {
protected:
    CMolochProcessTest() {
        first_motion_in_state_zero_ = true;
        game_parts_.getGame().slamDT(kStep);
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&hero_});
        hero_.setLocation({.position = {.z = 3.0F}});
        hero_.weapon_drawn = 1;
        givenCharacterModel("moloch_h.dfm", kHead, kOnePart, "", kMotions);
        givenCharacterModel("moloch_d.dfm", kHead, kOnePart, "", kMotions);
        moloch_.setup();
    }

    void play(int state) {
        moloch_.getModel().jumpToMotion(state, 0.0F);
    }

    // The state he was last sent to, or -1.
    [[nodiscard]] int wanted() {
        return moloch_.getModel().getStateIndex();
    }

    [[nodiscard]] SPlayerInput &input() {
        return moloch_.getPlayerInput();
    }

    // Over ground far below, where he isn't on it.
    void raise() {
        actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
        moloch_.setLocation({.position = {.y = 1.0F}});
    }

    // In the form, morphing for the time given or not morphing, with the conditions "toDemon" and
    // "toHuman", set up back at the origin.
    void given(bool human, bool morphing, float morph_timer) {
        CTestHeroArchive archive(moloch_, CMoloch::kType, 1,
                                 std::format("\"toDemon\"\n\"toHuman\"\n{}\n{}\n{}\n",
                                             human ? 1 : 0, morphing ? 1 : 0, morph_timer));
        moloch_.archive(archive.get());
        moloch_.setup();
        moloch_.setLocation({});
    }

    void expectSound(std::string_view sound, int times) {
        EXPECT_CALL(actor_sounds_, playActorSound(&moloch_, Eq(sound), _)).Times(times);
    }

    void expectNoSound() {
        EXPECT_CALL(actor_sounds_, playActorSound(_, _, _)).Times(0);
    }

    // The controls the game left him: none.
    void expectNoControls() {
        EXPECT_FALSE(input().action_state.walk);
        EXPECT_FALSE(input().action_state.run);
        EXPECT_EQ(input().turn_speed, 0.0F);
    }

    CMoloch moloch_{classes_};
    CTestHero hero_{classes_};
};

// On a walk he is given, he walks or stands as it goes, walking where it runs, and stands with no
// way, noting it on the console, in place of his AI and controls.
TEST_F(CMolochProcessTest, OnAWalkHeWalksOrStandsAsItGoes) {
    moloch_.setActorName("Moloch");
    CTestHero target{classes_};
    target.setActorName("Target");
    for (const auto &[height, least, most, move] :
         {std::tuple{0.0F, 1.0F, 20.0F, kWalk}, std::tuple{0.0F, 20.0F, 30.0F, kStand},
          std::tuple{0.0F, 1.0F, 2.0F, kWalk}, std::tuple{30.0F, 1.0F, 20.0F, kStand}}) {
        play(kBackUp);
        target.setLocation({.position = {.y = height, .z = 10.0F}});
        moloch_.setWalkTarget(&target, least, most);
        input().action_state.backup = true;
        moloch_.process(kStep);
        EXPECT_EQ(wanted(), move) << move;
    }
    const engine::CConsole &console = game_parts_.getConsole();
    EXPECT_EQ(console.getRow(0), "Moloch confused while following Target");
    EXPECT_EQ(console.getRow(1), "Moloch confused while walking to scriptDest!");
    EXPECT_EQ(console.getCurrentRow(), 2);
}

TEST_F(CMolochProcessTest, HeldByTheGameHeDoesNothing) {
    moloch_.setAiTask(EHeroTask::kSuspend);
    raise();
    moloch_.process(kStep);
    EXPECT_EQ(moloch_.getVelocity().y, 0.0F);
}

TEST_F(CMolochProcessTest, WithNoHeroNearHeWaits) {
    hero_.setLocation({.position = {.x = 2e6F}});
    moloch_.setLocation({.position = {.y = 5.0F}});
    moloch_.process(kStep);
    EXPECT_EQ(moloch_.getLocation().position.y, 5.0F);
}

TEST_F(CMolochProcessTest, AboveTheGroundHeFalls) {
    raise();
    moloch_.process(kStep);
    EXPECT_NEAR(moloch_.getVelocity().y, -0.32F, 1e-5F);
    EXPECT_EQ(actor_set_.getSweeps().size(), 1U);
}

TEST_F(CMolochProcessTest, HisVelocityCarriesHimOverTheStep) {
    CHeldMoloch moving(classes_);
    moving.setup();
    actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
    moving.setLocation({.position = {.y = 1.0F}});
    moving.updateOrientationMatrix();
    moving.setVelocity({.x = 2.0F, .z = 3.0F});
    moving.process(kStep);
    ASSERT_EQ(actor_set_.getSweeps().size(), 1U);
    EXPECT_FLOAT_EQ(actor_set_.getSweeps()[0].dir_x, 2.0F * kStep);
    EXPECT_FLOAT_EQ(actor_set_.getSweeps()[0].dir_z, 3.0F * kStep);
    EXPECT_TRUE(moving.getModel().getAccumulatedRootMotion().equals({}));
}

TEST_F(CMolochProcessTest, HeldHeIsDragged) {
    CHeldMoloch held(classes_);
    held.setup();
    held.grabber = &hero_;
    expectEachQuitsNotPorted("CMoloch", {{"being dragged", [&] { held.process(kStep); }}});
}

// A player steering him.
class CMolochControlTest : public CMolochProcessTest {
protected:
    CMolochControlTest() {
        moloch_.setControlType(EHeroControlType::kPlayer);
    }
};

TEST_F(CMolochControlTest, LeftAloneHeStandsWhereHeIs) {
    moloch_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

// Backing up wins over walking; he never runs.
TEST_F(CMolochControlTest, HeWalksAndBacksUp) {
    input().action_state.walk = true;
    input().action_state.run = true;
    moloch_.process(kStep);
    EXPECT_EQ(wanted(), kWalk);
    play(kWalk);
    input().action_state.backup = true;
    moloch_.process(kStep);
    EXPECT_EQ(wanted(), kBackUp);
    play(kBackUp);
    input() = {};
    moloch_.process(kStep);
    EXPECT_EQ(wanted(), kStand);
}

TEST_F(CMolochControlTest, HeTurnsTwoFullTurnsASecond) {
    input().turn_speed = 0.5F;
    moloch_.process(kStep);
    EXPECT_FLOAT_EQ(moloch_.getOrientation().y, 0.5F * kFullTurn);
}

TEST_F(CMolochControlTest, WithTheLetterboxUpHeTurnsAThirdAsFast) {
    for (const ELetterbox letterbox : {ELetterbox::On, ELetterbox::Bottom}) {
        game_parts_.getGame().letterbox_mode = letterbox;
        moloch_.setOrientation({});
        input().turn_speed = 0.5F;
        moloch_.process(kStep);
        EXPECT_FLOAT_EQ(moloch_.getOrientation().y, 0.5F * kFullTurn / 3.0F);
    }
}

TEST_F(CMolochControlTest, OffTheGroundHisControlsDoNothing) {
    raise();
    input().action_state.walk = true;
    moloch_.process(kStep);
    EXPECT_EQ(wanted(), -1);
}

TEST_F(CMolochControlTest, OutOfHisMovesHisControlsDoNothing) {
    play(kFlinch);
    input().action_state.walk = true;
    input().action_state.draw = true;
    moloch_.process(kStep);
    EXPECT_EQ(wanted(), -1);
    EXPECT_FALSE(moloch_.isMorphing());
}

// A morph draw starts runs on from that frame.
TEST_F(CMolochControlTest, AsAHumanDrawMorphsHimTowardTheDemon) {
    expectSound(kToDemon, 1);
    input().action_state.draw = true;
    moloch_.process(kStep);
    EXPECT_TRUE(moloch_.isMorphing());
    EXPECT_EQ(moloch_.getMorphTimer(), kStep);
    EXPECT_FALSE(input().action_state.draw);
    EXPECT_EQ(wanted(), -1);
}

TEST_F(CMolochControlTest, AsTheDemonDrawMorphsHimTowardTheMan) {
    given(false, false, 0.0F);
    expectSound(kToHuman, 1);
    input().action_state.draw = true;
    moloch_.process(kStep);
    EXPECT_TRUE(moloch_.isMorphing());
}

TEST_F(CMolochControlTest, MorphingDrawIsSpentWithoutStartingOver) {
    given(true, true, 0.5F);
    expectNoSound();
    input().action_state.draw = true;
    moloch_.process(kStep);
    EXPECT_FALSE(input().action_state.draw);
    EXPECT_FLOAT_EQ(moloch_.getMorphTimer(), 0.5F + kStep);
}

// With nothing there fire is left.
TEST_F(CMolochControlTest, FireUsesWhatIsInFrontOfHim) {
    input().action_state.fire = true;
    moloch_.process(kStep);
    EXPECT_TRUE(input().action_state.fire);
    CTestHero talker{classes_};
    CTestFieldsArchive archive(talker, CCharacter::kType, 3, "100\n0\n\"Talk\"\n");
    talker.CCharacter::archive(archive.get());
    talker.setLocation({.position = {.z = 2.0F}});
    actor_set_.setCharacters({&talker});
    EXPECT_CALL(actor_events_, executeCommands(Eq("Talk")));
    moloch_.process(kStep);
    EXPECT_FALSE(input().action_state.fire);
}

// His form's own condition starts a morph; the other form's is never asked.
TEST_F(CMolochProcessTest, AsAHumanHisConditionMorphsHim) {
    EXPECT_CALL(actor_events_, evaluateCondition(Eq("molochToDemon"))).WillOnce(Return(true));
    EXPECT_CALL(actor_events_, evaluateCondition(Eq("molochToHuman"))).Times(0);
    expectSound(kToDemon, 1);
    moloch_.process(kStep);
    EXPECT_TRUE(moloch_.isMorphing());
    EXPECT_EQ(moloch_.getMorphTimer(), 0.0F);
}

TEST_F(CMolochProcessTest, AsTheDemonHisConditionMorphsHim) {
    given(false, false, 0.0F);
    EXPECT_CALL(actor_events_, evaluateCondition(Eq("toHuman"))).WillOnce(Return(true));
    EXPECT_CALL(actor_events_, evaluateCondition(Eq("toDemon"))).Times(0);
    expectSound(kToHuman, 1);
    moloch_.process(kStep);
    EXPECT_TRUE(moloch_.isMorphing());
}

TEST_F(CMolochProcessTest, UnlessHisConditionHoldsHeStaysAsHeIs) {
    EXPECT_CALL(actor_events_, evaluateCondition(Eq("molochToDemon"))).WillOnce(Return(false));
    expectNoSound();
    moloch_.process(kStep);
    EXPECT_FALSE(moloch_.isMorphing());
}

// The other form plays his motion at his frame, and the morph runs on.
TEST_F(CMolochProcessTest, MorphingTheOtherFormFollowsHisMotion) {
    given(true, true, 0.5F);
    EXPECT_CALL(actor_events_, evaluateCondition(_)).Times(0);
    play(kFlinch);
    moloch_.process(kStep);
    const CDeformableModelInstance &other = moloch_.getOtherFormModel();
    EXPECT_EQ(other.getCurrentMotion().motion_name, "flinch");
    EXPECT_EQ(other.getCurrentFrameNumber(), moloch_.getModel().getCurrentFrameNumber());
    EXPECT_FLOAT_EQ(moloch_.getMorphTimer(), 0.5F + kStep);
    EXPECT_TRUE(moloch_.isMorphing());
}

// Two seconds in his forms swap, his own model taking up the motion; the morph then made
// between them is not ported yet.
TEST_F(CMolochProcessTest, AfterTwoSecondsHisFormsSwap) {
    for (const bool human : {true, false}) {
        given(human, true, 1.995F);
        play(kFlinch);
        expectEachQuitsNotPorted("CMorph",
                                 {{"setupModelFromDeformable", [&] { moloch_.process(kStep); }}});
        EXPECT_EQ(moloch_.isInHumanForm(), !human);
        EXPECT_FALSE(moloch_.isMorphing());
        EXPECT_EQ(moloch_.getMorphTimer(), 0.0F);
        const std::string_view own = human ? "moloch_d.dfm" : "moloch_h.dfm";
        const std::string_view other = human ? "moloch_h.dfm" : "moloch_d.dfm";
        EXPECT_EQ(moloch_.getModel().getModelPtr(), &models_.getDeformableModel(own));
        EXPECT_EQ(moloch_.getOtherFormModel().getModelPtr(), &models_.getDeformableModel(other));
        EXPECT_EQ(moloch_.getModel().getCurrentMotion().motion_name, "flinch");
    }
}

TEST_F(CMolochProcessTest, AtTwoSecondsTheMorphStillRuns) {
    given(true, true, 2.0F);
    moloch_.process(0.0F);
    EXPECT_TRUE(moloch_.isMorphing());
    EXPECT_EQ(moloch_.getMorphTimer(), 2.0F);
}

// Steered by the game: only following does anything.
TEST_F(CMolochProcessTest, OtherThanFollowingHeWaits) {
    hero_.setLocation({.position = {.z = 20.0F}});
    for (const EHeroTask task : {EHeroTask::kStand, EHeroTask::kKill, EHeroTask::kGuard}) {
        moloch_.setAiTask(task);
        input().action_state.walk = true;
        moloch_.process(kStep);
        expectNoControls();
        EXPECT_EQ(wanted(), -1) << static_cast<int>(task);
    }
}

// More than 6 off he walks along his leader's path map, steering toward its heading, in plain
// sight straight at him, and never runs.
TEST_F(CMolochProcessTest, FarFromHisLeaderHeWalksAlongHisPathMap) {
    moloch_.setAiTask(EHeroTask::kFollow);
    const common::CVector3f leader{.x = 2.0F, .z = 25.0F};
    hero_.setLocation({.position = leader});
    hero_.getPathMap()->updateIfNeeded(leader, true);
    const std::size_t maps_before = classes_.getPathMaps().getPathMapCount();
    moloch_.process(kStep);
    EXPECT_EQ(input().turn_speed,
              steeringToward(convertDirectionVectorToEulerAngles(leader).y, 0.0F));
    EXPECT_TRUE(input().action_state.walk);
    EXPECT_FALSE(input().action_state.run);
    EXPECT_EQ(wanted(), kWalk);
    EXPECT_EQ(classes_.getPathMaps().getPathMapCount(), maps_before);
}

// 6 off is near; with his leader's weapon drawn he stays where he is.
TEST_F(CMolochProcessTest, SixFromHisArmedLeaderHeWaits) {
    moloch_.setAiTask(EHeroTask::kFollow);
    hero_.setLocation({.position = {.z = 6.0F}});
    moloch_.process(kStep);
    expectNoControls();
    EXPECT_EQ(wanted(), -1);
}

// In front of him for 1.75 seconds; a stretch following him starts the count over.
TEST_F(CMolochProcessTest, NearHisUnarmedLeaderHeMovesOutOfHisWay) {
    moloch_.setAiTask(EHeroTask::kFollow);
    hero_.setLocation({.position = {.z = -3.0F}});
    hero_.updateOrientationMatrix();
    hero_.weapon_drawn = 0;
    moloch_.process(kStandFacing);
    expectNoControls();
    hero_.setLocation({.position = {.z = -25.0F}});
    hero_.getPathMap()->updateIfNeeded(hero_.getLocation().position, true);
    moloch_.process(kStep);
    moloch_.setLocation({});
    hero_.setLocation({.position = {.z = -3.0F}});
    moloch_.process(kStandFacing);
    expectNoControls();
    expectEachQuitsNotPorted(
        "CCharacter", {{"walking out of a hero's way", [&] { moloch_.process(kStandFacing); }}});
}

} // namespace
} // namespace nocturne::core
