#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/charactr/character.h"
#include "core/enemy/bipedbones.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testprey.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;

constexpr std::array<std::string_view, 7> kBones = {
    "Spine", "Spine2", "Head", "L UpperArm", "R UpperArm", "L ForeArm", "R ForeArm"};
constexpr std::array<std::string_view, 7> kParts = {"head",      "torso", "waist",     "left",
                                                    "left fore", "right", "right fore"};
constexpr std::string_view kGrowl = "growl.wav";

class CFrameEnemy : public CTestEnemy {
public:
    using CTestEnemy::bleedFromStumps;
    using CTestEnemy::CTestEnemy;
    using CTestEnemy::findMiddle;
    using CTestEnemy::hasRoomToRise;
    using CTestEnemy::moveForFrame;
    using CTestEnemy::say;
    using CTestEnemy::sayOnce;
    using CTestEnemy::sendTo;
    using CTestEnemy::setCollisionCylinder;
    using CTestEnemy::SLimbs;
    using CTestEnemy::takeTargetPoints;
    using CTestEnemy::turnOn;
};

// An enemy at the origin, each of its bones apart, and a part for each limb.
class CEnemyFrameTest : public CDamageFixture {
protected:
    static constexpr float kFrame = 0.1F;

    CEnemyFrameTest() {
        first_motion_in_state_zero_ = true;
        bone_origins_ = {{"Spine", "0,1,0"},        {"Spine2", "0,2,0"},
                         {"Head", "0,3,0"},         {"L UpperArm", "-1,2,0.5"},
                         {"R UpperArm", "1,2,0.5"}, {"L ForeArm", "-1,2,1"},
                         {"R ForeArm", "1,2,1"}};
        givenCuttableModel("mob.dfm", kBones, kParts, "",
                           std::array<std::string_view, 2>{"a", "b"});
        enemy_.getModel().init("mob.dfm");
        enemy_.getModel().preCache();
        enemy_.getModel().updateAnimation();
        enemy_.computeBoundingBox();
        enemy_.updateOrientationMatrix();
        bones_.spine = 1;
        bones_.spine2 = 2;
        bones_.head = 3;
        bones_.left_upper_arm = 4;
        bones_.right_upper_arm = 5;
        bones_.left_forearm = 6;
        bones_.right_forearm = 7;
        game_parts_.getGame().slamDT(kFrame);
        actor_set_.setGround(-100.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&prey_});
    }

    void lose(int part) {
        enemy_.getModel().setPartVisibility(static_cast<std::size_t>(part),
                                            EPartVisibility::kHidden);
    }

    [[nodiscard]] std::vector<common::CVector3f> targets() {
        std::vector<common::CVector3f> points(5);
        points.resize(
            static_cast<std::size_t>(enemy_.takeTargetPoints(points.data(), limbs_, bones_)));
        return points;
    }

    CFrameEnemy enemy_{classes_};
    CTestPrey prey_{classes_};
    SBipedBones bones_;
    CFrameEnemy::SLimbs limbs_{.left_arm = 3,
                               .left_forearm = 4,
                               .right_arm = 5,
                               .right_forearm = 6,
                               .waist = 2,
                               .torso = 1,
                               .head = 0};
};

TEST_F(CEnemyFrameTest, ItsMotionIsSentToAStateAtOnce) {
    enemy_.sendTo(1);
    EXPECT_EQ(wanted(enemy_), 1);
}

TEST_F(CEnemyFrameTest, ASoundSaidOnceWaitsForTheLast) {
    std::uint32_t handle = 0;
    ON_CALL(actor_sounds_, isSoundPlaying(kCry)).WillByDefault(Return(true));
    expectSound(enemy_, kGrowl, 2);
    enemy_.sayOnce(handle, kGrowl);
    EXPECT_EQ(handle, kCry);
    enemy_.sayOnce(handle, kGrowl);
    enemy_.say(kGrowl);
}

TEST_F(CEnemyFrameTest, TheMiddleIsHalfwayBetween) {
    EXPECT_TRUE(common::isSameVector(
        CFrameEnemy::findMiddle({.x = 1.0F, .y = 2.0F, .z = -3.0F}, {.x = 3.0F, .z = 1.0F}),
        {.x = 2.0F, .y = 1.0F, .z = -1.0F}));
}

// Its arms drawn halfway across and three tenths of the way down to its spine; a part it lost
// isn't one, and the first after the spine is by its place in the set.
TEST_F(CEnemyFrameTest, ItIsAimedAtByTheLimbsItHas) {
    std::vector<common::CVector3f> points = targets();
    ASSERT_EQ(points.size(), 5U);
    EXPECT_TRUE(common::isSameVector(points[0], {.y = 1.0F}));
    EXPECT_FLOAT_EQ(points[1].x, -0.5F);
    EXPECT_FLOAT_EQ(points[1].y, 1.7F);
    EXPECT_FLOAT_EQ(points[1].z, 0.5F);
    EXPECT_FLOAT_EQ(points[2].x, 0.5F);
    EXPECT_TRUE(common::isSameVector(points[3], {.y = 3.0F}));
    EXPECT_TRUE(common::isSameVector(points[4], {.y = 2.0F}));
    enemy_.setListIndex(6);
    lose(limbs_.torso);
    lose(limbs_.left_arm);
    points = targets();
    ASSERT_EQ(points.size(), 3U);
    EXPECT_TRUE(common::isSameVector(points[1], {.y = 3.0F}));
    EXPECT_FLOAT_EQ(points[2].x, 0.5F);
}

// By its motion and what it was moved, falling ever faster, past what it holds.
TEST_F(CEnemyFrameTest, ItMovesAndFalls) {
    enemy_.setPositionDelta({.x = 1.0F});
    enemy_.getModel().setAccumulatedRootMotion({.z = 2.0F});
    enemy_.moveForFrame(kFrame);
    EXPECT_NEAR(enemy_.getVelocity().y, -3.2F, 1e-5F);
    EXPECT_NEAR(enemy_.getLocation().position.x, 1.0F, 1e-5F);
    EXPECT_NEAR(enemy_.getLocation().position.y, -0.32F, 1e-5F);
    EXPECT_NEAR(enemy_.getLocation().position.z, 2.0F, 1e-5F);
    enemy_.moveForFrame(kFrame);
    EXPECT_NEAR(enemy_.getLocation().position.x, 1.0F, 1e-5F);
    EXPECT_NEAR(enemy_.getLocation().position.y, -0.96F, 1e-5F);
}

TEST_F(CEnemyFrameTest, ItMovesThroughOnlyTheVictimItHolds) {
    const auto passes_by_prey = [this] {
        enemy_.moveForFrame(kFrame);
        return std::ranges::contains(actor_set_.getSweeps().back().ignored,
                                     static_cast<CDemonActor *>(&prey_));
    };
    enemy_.turnOn(prey_);
    ASSERT_EQ(enemy_.getVictim(), &prey_);
    EXPECT_FALSE(passes_by_prey());
    prey_.grabber = &enemy_;
    EXPECT_TRUE(passes_by_prey());
}

// A forearm's stump bleeds only while its upper arm is there, and everything else only while its
// torso is.
TEST_F(CEnemyFrameTest, ItBleedsFromEachStumpOnce) {
    constexpr int kFrames = 400;
    const auto count_drops = [this](const std::vector<int> &lost) {
        enemy_.getModel().showAllParts();
        for (const int part : lost) {
            lose(part);
        }
        int drops = 0;
        EXPECT_CALL(gore_effects_, spawnBloodParticles(_, _, _)).WillRepeatedly([&drops] {
            ++drops;
        });
        for (int i = 0; i < kFrames; ++i) {
            enemy_.bleedFromStumps(limbs_, bones_);
        }
        ::testing::Mock::VerifyAndClearExpectations(&gore_effects_);
        return drops;
    };
    EXPECT_EQ(count_drops({}), 0);
    EXPECT_NEAR(count_drops({limbs_.left_arm, limbs_.left_forearm}), kFrames * 0.2, 35);
    EXPECT_NEAR(count_drops({limbs_.right_arm, limbs_.right_forearm}), kFrames * 0.2, 35);
    EXPECT_NEAR(count_drops({limbs_.left_forearm, limbs_.right_forearm}), kFrames * 0.4, 45);
    EXPECT_NEAR(count_drops({limbs_.head}), kFrames * 0.7, 40);
    EXPECT_NEAR(count_drops({limbs_.torso, limbs_.head, limbs_.left_arm}), kFrames * 0.5, 45);
}

TEST_F(CEnemyFrameTest, ItHasRoomToRiseWithNothingAboutIt) {
    enemy_.setCollisionCylinder({.radius = 1.0F, .bottom = 1.0F, .top = 7.0F});
    EXPECT_TRUE(enemy_.hasRoomToRise());
    ASSERT_EQ(actor_set_.getSweeps().size(), 4U);
    EXPECT_EQ(actor_set_.getSweeps()[0].bottom_y, 1.0F);
    EXPECT_EQ(actor_set_.getSweeps()[0].top_y, 7.0F);
    actor_set_ = CFakeActorSet();
    actor_set_.setSweepResults({{.along = 1.0F, .normal = {}}, {.along = 0.9F, .normal = {}}});
    EXPECT_FALSE(enemy_.hasRoomToRise());
    EXPECT_EQ(actor_set_.getSweeps().size(), 2U);
}

// Its cylinder's top, or its model's below its bottom, or half a unit when that is too.
TEST_F(CEnemyFrameTest, TheRoomItNeedsIsAsTallAsItIs) {
    const auto top_from = [this](float bottom) {
        actor_set_ = CFakeActorSet();
        enemy_.setCollisionCylinder(
            {.radius = 1.0F, .bottom = bottom, .top = CCharacter::kNoCylinderTop});
        EXPECT_TRUE(enemy_.hasRoomToRise());
        return actor_set_.getSweeps().at(0).top_y;
    };
    const float model_top = enemy_.getModel().getBoundingBox().max.y;
    ASSERT_GT(model_top, 1.0F);
    EXPECT_EQ(top_from(1.0F), model_top);
    EXPECT_EQ(top_from(20.0F), 20.5F);
}

} // namespace
} // namespace nocturne::core
