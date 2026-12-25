#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/actor/groundtype.h"
#include "core/charactr/damageinfo.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/lever/lever.h"
#include "core/stranger/stranger.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/oneframemodel.h"
#include "tests/mocks/core/reachableactors.h"
#include "tests/mocks/core/strangermotions.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testheroarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <initializer_list>
#include <list>
#include <string>
#include <string_view>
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
// STRANGER.SKL's first states, each its own, then those his setup looks for.
constexpr auto kMotions = std::to_array<std::string_view>(
    {"stand", "walk", "backup", "run", "pickup", "turnlstart", "turnrstart"});
constexpr int kStand = 0;
constexpr int kWalk = 1;
constexpr int kBackUp = 2;
constexpr int kRun = 3;
constexpr int kPickup = 4;
constexpr int kTurnLeftStart = 5;

constexpr float kStep = 0.01F;
const common::CVector3f kLeftFoot{.x = 1.0F};
const common::CVector3f kRightFoot{.x = -1.0F};

struct SStep {
    common::CVector3f at;
    float volume = 0.0F;
    // For a step on a ladder; the default for one on the ground.
    EGroundType ground_type = EGroundType::kDefault;
};

// The Stranger, his steps and sounds kept rather than heard, held by whatever the test says.
class CListenedStranger : public CStranger {
public:
    using CStranger::CStranger;
    using CStranger::processMotionEvents;

    std::uint32_t processFootstepAtOffset(const common::CVector3f &location,
                                          float volume) override {
        steps.push_back({.at = location, .volume = volume});
        return 0;
    }

    std::uint32_t handleFootstep(const common::CVector3f &position, EGroundType ground_type,
                                 float volume) override {
        steps.push_back({.at = position, .volume = volume, .ground_type = ground_type});
        return 0;
    }

    std::uint32_t playSound(char *sound_name) override {
        sounds.emplace_back(sound_name);
        return 0;
    }

    CDemonActor *getGrabber() override {
        return grabber;
    }

    std::vector<SStep> steps;
    std::vector<std::string> sounds;
    CDemonActor *grabber = nullptr;
};

// Metal rungs.
class CRungs : public CTestActor {
public:
    using CTestActor::CTestActor;

    EGroundType getGroundType() override {
        return EGroundType::kMetal;
    }
};

// An object that answers canPickup as the test says.
class CObject : public CTestActor {
public:
    using CTestActor::CTestActor;

    int canPickup(CDemonActor * /*picker*/) override {
        return answer;
    }

    int answer = 0;
};

// An enemy that keeps each blow, doing it the harm the test says.
class CKickedEnemy : public CTestEnemy {
public:
    using CTestEnemy::CTestEnemy;
    using CTestEnemy::setBloodType;

    void processDamage(SDamageInfo *damage_info) override {
        blows.push_back(*damage_info);
        damage_info->damage_amount = harm;
    }

    std::vector<SDamageInfo> blows;
    float harm = 0.0F;
};

// The Stranger at x 5, facing along z, on ground at 0, his feet and right calf off his root.
class CStrangerMotionTest : public CCharacterModelFixture {
protected:
    CStrangerMotionTest() {
        // Without his coat.
        stranger_.getClothList().setFilenames({});
        first_motion_in_state_zero_ = true;
        bone_origins_ = {
            {"Bip01 L Foot", "1,0,0"}, {"Bip01 R Foot", "-1,0,0"}, {"Bip01 R Calf", "-1,2,0"}};
        actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&stranger_});
        rungs_.setActorName("Rungs");
        object_.setActorName("Object");
        ON_CALL(keyframed_models_, loadModel(::testing::StrEq("stranger-hat.kfm")))
            .WillByDefault(::testing::ReturnRef(hat_model_));
        givenFile("models\\one.kfm", oneFrameModel());
        one_model_.load("one.kfm");
        ON_CALL(keyframed_models_, loadModel(::testing::StrEq("one.kfm")))
            .WillByDefault(::testing::ReturnRef(one_model_));
    }

    // The ladders and object each named or "(none)", as a version 4 record gives them.
    void given(std::string_view object, std::string_view ladder_to_climb,
               std::string_view ladder_to_descend) {
        read(std::string(object) + "\n\"(none)\"\n\"(none)\"\n" + std::string(ladder_to_climb) +
                 "\n" + std::string(ladder_to_descend) + "\n",
             4);
    }

    // As a version 9 record gives it.
    void givenActionPending(int action) {
        read("\"(none)\"\n0\n\"(none)\"\n" + std::to_string(action) + "\n0\n0\n", 9);
    }

    // Each motion named gives its signal at its first frame.
    void begin(std::initializer_list<std::pair<std::string_view, int>> signals) {
        for (const auto &[motion, signal] : signals) {
            motion_signals_[motion] =
                signal_lines_.emplace_back("1\n0," + std::to_string(signal) + "\n");
        }
        givenCharacterModel("stranger.dfm", kBones, kParts, "", withStrangerLayerMotions(kMotions));
        stranger_.setup();
        place();
    }

    // At x 5 on his ground.
    void place() {
        stranger_.setLocation({.position = {.x = 5.0F}});
        stranger_.updateOrientationMatrix();
        static_cast<void>(stranger_.processCharacter(kStep));
    }

    void play(int state) {
        stranger_.getModel().jumpToMotion(state, 0.0F);
        stranger_.processMotionEvents(kStep);
    }

    CKeyFramedModel hat_model_{dosio_};
    CKeyFramedModel one_model_{dosio_};
    CListenedStranger stranger_{classes_};
    CRungs rungs_{kTestBaseType};
    CObject object_{kTestBaseType};

private:
    void read(const std::string &fields, int version) {
        CTestHeroArchive archive(stranger_, CStranger::kType, version, fields);
        archive.addActor(rungs_);
        archive.addActor(object_);
        stranger_.archive(archive.get());
    }

    std::list<std::string> signal_lines_;
};

TEST_F(CStrangerMotionTest, WalkingOrBackingUpEachFootSteps) {
    begin({{"walk", 1}, {"backup", 7}});
    play(kWalk);
    play(kBackUp);
    ASSERT_EQ(stranger_.steps.size(), 2U);
    EXPECT_TRUE(stranger_.steps[0].at.equals(kLeftFoot));
    EXPECT_TRUE(stranger_.steps[1].at.equals(kRightFoot));
    for (const SStep &step : stranger_.steps) {
        EXPECT_EQ(step.volume, 1.0F);
        EXPECT_EQ(step.ground_type, EGroundType::kDefault);
    }
}

TEST_F(CStrangerMotionTest, RunningHisStepsAreLouder) {
    begin({{"run", 1}});
    play(kRun);
    ASSERT_EQ(stranger_.steps.size(), 1U);
    EXPECT_EQ(stranger_.steps[0].volume, 1.7F);
}

TEST_F(CStrangerMotionTest, StandingOrOffTheGroundHeMakesNoStep) {
    begin({{"stand", 1}, {"walk", 1}});
    play(kStand);
    actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
    stranger_.setLocation({.position = {.x = 5.0F, .y = 1.0F}});
    static_cast<void>(stranger_.processCharacter(kStep));
    ASSERT_FALSE(stranger_.isOnGround());
    play(kWalk);
    EXPECT_TRUE(stranger_.steps.empty());
}

// Where the foot is in the world, on the rungs, standing or not.
TEST_F(CStrangerMotionTest, OnALadderHisStepsAreOnItsRungs) {
    given("\"(none)\"", "\"Rungs\"", "\"(none)\"");
    begin({{"stand", 7}});
    play(kStand);
    given("\"(none)\"", "\"(none)\"", "\"Rungs\"");
    place();
    play(kStand);
    ASSERT_EQ(stranger_.steps.size(), 2U);
    for (const SStep &step : stranger_.steps) {
        EXPECT_TRUE(step.at.equals({.x = 4.0F}));
        EXPECT_EQ(step.ground_type, EGroundType::kMetal);
        EXPECT_EQ(step.volume, 1.0F);
    }
}

// The character's own: a running step.
TEST_F(CStrangerMotionTest, AnyOtherSignalIsACharactersOwn) {
    begin({{"stand", 31}});
    play(kStand);
    ASSERT_EQ(stranger_.steps.size(), 1U);
    EXPECT_TRUE(stranger_.steps[0].at.equals(kLeftFoot));
}

TEST_F(CStrangerMotionTest, TheSignalsAfterTheFallsAndTheLeversDoNothing) {
    begin({{"stand", 18}, {"walk", 24}});
    play(kStand);
    play(kWalk);
    EXPECT_TRUE(stranger_.steps.empty());
    EXPECT_TRUE(stranger_.sounds.empty());
}

TEST_F(CStrangerMotionTest, FallingHeCriesOut) {
    begin({{"stand", 17}});
    play(kStand);
    EXPECT_THAT(stranger_.sounds, ::testing::ElementsAre("fall-1.wav"));
}

TEST_F(CStrangerMotionTest, EachJumpLeavesTheGroundAtItsSpeed) {
    begin({{"stand", 666}, {"walk", 667}});
    play(kStand);
    EXPECT_EQ(stranger_.getVelocity().y, 10.0F);
    play(kWalk);
    EXPECT_EQ(stranger_.getVelocity().y, 8.0F);
}

TEST_F(CStrangerMotionTest, HisMotionPlaysOnPastASignal) {
    begin({{"stand", 18}});
    play(kStand);
    EXPECT_NEAR(stranger_.getModel().getCurrentFrameNumber(), kStep * 30.0F, 1e-4F);
}

// Only a grabber ahead of him, and none for no grabber.
TEST_F(CStrangerMotionTest, ABlowFromAGrabberInFrontMakesHimGrunt) {
    CTestActor grabber(kTestBaseType);
    stranger_.grabber = &grabber;
    grabber.setLocation({.position = {.x = 5.0F, .z = 1.0F}});
    begin({{"stand", 15}});
    play(kStand);
    grabber.setLocation({.position = {.x = 5.0F}});
    play(kStand);
    stranger_.grabber = nullptr;
    play(kStand);
    EXPECT_THAT(stranger_.sounds, ::testing::ElementsAre("hit-gh[4,7].wav"));
}

// From his right calf, by him, for 10 to 15.
TEST_F(CStrangerMotionTest, HeKicksTheEnemyGrabbingHim) {
    CKickedEnemy enemy(classes_);
    enemy.setLocation({.position = {.x = 5.0F, .z = 1.0F}});
    enemy.updateOrientationMatrix();
    stranger_.grabber = &enemy;
    begin({{"stand", 6}});
    play(kStand);
    ASSERT_EQ(enemy.blows.size(), 1U);
    const SDamageInfo &blow = enemy.blows[0];
    EXPECT_GE(blow.damage_amount, 10.0F);
    EXPECT_LE(blow.damage_amount, 15.0F);
    EXPECT_TRUE(blow.impact_direction.equals({.x = -1.0F, .y = 2.0F, .z = -1.0F}));
    EXPECT_EQ(blow.attacker, &stranger_);
    EXPECT_EQ(blow.wielder, &stranger_);
}

// At his calf, thrown out at random: a drop for each five points of harm, and one more, of what
// the enemy bleeds.
TEST_F(CStrangerMotionTest, AKickThatHarmsDrawsBloodAndIsHeard) {
    CKickedEnemy enemy(classes_);
    enemy.harm = 14.0F;
    enemy.setBloodType(EBloodType::kIchor);
    stranger_.grabber = &enemy;
    begin({{"stand", 6}});
    EXPECT_CALL(gore_effects_, spawnBloodBurst(::testing::Truly([](const common::CVector3f &at) {
                                                   return at.equals({.x = 4.0F, .y = 2.0F});
                                               }),
                                               ::testing::Eq(std::nullopt), 3, EBloodType::kIchor));
    play(kStand);
    EXPECT_THAT(stranger_.sounds, ::testing::ElementsAre("kick1.wav"));
}

// Held by what isn't an enemy, the kick lands on nothing.
TEST_F(CStrangerMotionTest, HeKicksOnlyAnEnemy) {
    CTestActor grabber(kTestBaseType);
    stranger_.grabber = &grabber;
    begin({{"stand", 6}});
    play(kStand);
    EXPECT_TRUE(stranger_.sounds.empty());
}

// The pickup waiting on the signal is done with; any other action waits on.
TEST_F(CStrangerMotionTest, TakingInHandEndsThePickupWaiting) {
    givenActionPending(4);
    begin({{"stand", 2}});
    play(kStand);
    EXPECT_EQ(stranger_.getActionPending(), 0);
    givenActionPending(5);
    place();
    play(kStand);
    EXPECT_EQ(stranger_.getActionPending(), 5);
}

TEST_F(CStrangerMotionTest, AnObjectThatCantBePickedUpIsForgotten) {
    given("\"Object\"", "\"(none)\"", "\"(none)\"");
    begin({{"stand", 2}});
    play(kStand);
    EXPECT_EQ(stranger_.getObjectToPickUp(), nullptr);
}

// With no door to open he stands. The open waiting on the signal is done with; any other action
// waits on.
TEST_F(CStrangerMotionTest, ReachingADoorHeOpensIt) {
    CDoor door{classes_};
    placeDoor(door, {.position = {.x = 5.0F, .z = 2.0F}});
    actor_set_.setActors({&door});
    begin({{"walk", 22}});
    givenActionPending(5);
    place();
    EXPECT_EQ(stranger_.tryOpenNearbyDoor(), EDoorMove::kRaise);
    EXPECT_CALL(actor_events_, executeCommands(std::string_view("Open")));
    play(kWalk);
    EXPECT_EQ(stranger_.getActionPending(), 0);
    EXPECT_EQ(stranger_.getModel().getStateIndex(), -1);
    givenActionPending(4);
    place();
    play(kWalk);
    EXPECT_EQ(stranger_.getActionPending(), 4);
    EXPECT_EQ(stranger_.getModel().getStateIndex(), kStand);
}

TEST_F(CStrangerMotionTest, ReachingALeverHeThrowsIt) {
    CLever lever{classes_};
    placeLever(lever, {.position = {.x = 5.0F, .z = 2.0F}});
    actor_set_.setActors({&lever});
    begin({{"stand", 23}});
    EXPECT_TRUE(stranger_.tryPullLever());
    play(kStand);
    EXPECT_TRUE(lever.isMoving());
    EXPECT_EQ(stranger_.getLeverToPull(), nullptr);
}

TEST_F(CStrangerMotionTest, SignalsWhoseWorkIsntPortedQuit) {
    object_.answer = 1;
    given("\"Object\"", "\"(none)\"", "\"(none)\"");
    begin({{"stand", 2}, {"walk", 21}, {"pickup", 3}, {"turnlstart", 19}});
    expectEachQuitsNotPorted("CHero", {{"executeObjectPickup", [&] { play(kStand); }},
                                       {"addCarriedItemToInventory", [&] { play(kWalk); }}});
    expectEachQuitsNotPorted("CStranger",
                             {{"dropRightHandObject", [&] { play(kPickup); }},
                              {"processPickupComplete", [&] { play(kTurnLeftStart); }}});
}

} // namespace
} // namespace nocturne::core
