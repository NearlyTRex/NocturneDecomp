#include "common/math/vector3f.h"
#include "core/cloth/cloth.h"
#include "tests/mocks/core/clothfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <numbers>
#include <span>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;

// Four points pinned along the top as two triangles: the top right nearer the middle than the top
// left, and the bottom right a little higher than the bottom left.
class CClothStepTest : public CClothFixture {
protected:
    CClothStepTest() {
        givenFile("models\\square.kfm",
                  clothModelText("-256,0,0\n128,0,0\n-256,-256,0\n128,-192,0\n", 4,
                                 "0,3, 0,0,0, 1,0,0, 3,0,0\n0,3, 0,0,0, 3,0,0, 2,0,0\n", 2));
        givenFile("models\\square.cth",
                  clothText("square.kfm", kPhysics, "2\n// list\n0\n1\n", "0\n"));
    }

    static void setUp(CCloth &cloth) {
        cloth.load("square.cth");
        cloth.setup(kOrigin, kOrigin, nullptr);
    }

    static void step(CCloth &cloth, float delta_time, float floor_y = kNoFloor,
                     const common::CVector3f &position = kOrigin,
                     const common::CVector3f &euler = kOrigin,
                     const common::CVector3f &wind = kOrigin) {
        cloth.process(position, euler, delta_time, floor_y, nullptr, wind);
    }

    static bool samePoints(const CCloth &a, const CCloth &b) {
        for (std::size_t i = 0; i < a.getVertices().size(); ++i) {
            const SClothVertex &p = a.getVertices()[i];
            const SClothVertex &q = b.getVertices()[i];
            if (p.position.x != q.position.x || p.position.y != q.position.y ||
                p.position.z != q.position.z || p.secondary_velocity.y != q.secondary_velocity.y) {
                return false;
            }
        }
        return true;
    }

    // Within rounding: the character's way shared out over steps comes out a bit or so off the
    // places given one at a time.
    static bool closePoints(const CCloth &a, const CCloth &b) {
        constexpr float kRounding = 1e-4F;
        for (std::size_t i = 0; i < a.getVertices().size(); ++i) {
            const common::CVector3f &p = a.getVertices()[i].position;
            const common::CVector3f &q = b.getVertices()[i].position;
            if (std::hypot(p.x - q.x, p.y - q.y, p.z - q.z) > kRounding) {
                return false;
            }
        }
        return true;
    }

    static constexpr common::CVector3f kOrigin{};
    static constexpr float kNoFloor = 9999.0F;
    static constexpr float kHalfStep = CCloth::kStepTime / 2.0F;
    static constexpr float kThreeAndAHalfSteps = CCloth::kStepTime * 3.5F;
    static constexpr float kLongFrame = 10.0F;
    CCloth first_{dosio_, models_};
    CCloth second_{dosio_, models_};
};

// The higher point first, and of the same height the nearer the middle.
TEST_F(CClothStepTest, SetUpThePointsRestAndAreTakenFromTheTopDown) {
    setUp(first_);
    EXPECT_THAT(first_.getVertexOrder(), ElementsAre(1, 0, 3, 2));
    const std::span<const SClothVertex> points = first_.getVertices();
    EXPECT_TRUE(points[0].locked);
    EXPECT_TRUE(points[1].locked);
    EXPECT_FALSE(points[3].locked);
    EXPECT_EQ(points[3].position.y, -0.75F);
    EXPECT_EQ(points[3].secondary_velocity.y, 0.0F);
    // Each point is tied to those as high or higher it shares an edge with, as the edges come.
    EXPECT_THAT(points[0].connected_indices, ElementsAre(1));
    EXPECT_THAT(points[1].connected_indices, ElementsAre(0));
    EXPECT_THAT(points[2].connected_indices, ElementsAre(3, 0));
    EXPECT_THAT(points[3].connected_indices, ElementsAre(1, 0));
    EXPECT_EQ(points[0].rest_lengths[0], 1.5F);
    EXPECT_EQ(points[3].rest_lengths[0], 0.75F);
    EXPECT_FLOAT_EQ(points[3].rest_lengths[1], std::hypot(1.5F, 0.75F));
}

TEST_F(CClothStepTest, PinnedPointsStayAndTheRestFall) {
    setUp(first_);
    step(first_, 0.05F);
    const std::span<const SClothVertex> points = first_.getVertices();
    EXPECT_EQ(points[0].position.y, 0.0F);
    EXPECT_EQ(points[1].position.y, 0.0F);
    EXPECT_NE(points[2].position.y, -1.0F);
    EXPECT_FALSE(points[2].floor_collision);
}

// A floor above the points lifts them onto it before the ties pull them; one of 9999 or more is
// none.
TEST_F(CClothStepTest, AFloorHoldsThePointsUp) {
    setUp(first_);
    step(first_, 0.05F, -0.5F);
    const SClothVertex &point = first_.getVertices()[2];
    EXPECT_GT(point.position.y, -0.75F);
    EXPECT_TRUE(point.floor_collision);
    setUp(second_);
    step(second_, 0.05F, 10000.0F);
    setUp(first_);
    step(first_, 0.05F, -9999.0F);
    EXPECT_TRUE(samePoints(first_, second_));
}

// Two frames of half a step take the one step a frame of a whole step does; the first takes none.
TEST_F(CClothStepTest, ClothStepsThirtyTimesASecondWhateverTheFrameRate) {
    setUp(first_);
    setUp(second_);
    step(first_, kHalfStep);
    EXPECT_TRUE(samePoints(first_, second_));
    step(first_, kHalfStep);
    step(second_, CCloth::kStepTime);
    EXPECT_NE(first_.getVertices()[3].position.y, -0.75F);
    EXPECT_TRUE(samePoints(first_, second_));
}

// A long frame, a load or a pause, takes four steps and drops the rest of its time.
TEST_F(CClothStepTest, ALongFrameCatchesUpFourStepsAtMost) {
    setUp(first_);
    step(first_, kLongFrame);
    setUp(second_);
    for (int i = 0; i < CCloth::kMostStepsAFrame; ++i) {
        step(second_, CCloth::kStepTime);
    }
    EXPECT_TRUE(samePoints(first_, second_));
    step(first_, kHalfStep);
    EXPECT_TRUE(samePoints(first_, second_));
}

// Steps taken in one frame share out the way the character went and turned over it, the last
// step where it now is.
TEST_F(CClothStepTest, StepsTakenTogetherShareOutTheWayTheCharacterWent) {
    setUp(first_);
    step(first_, kThreeAndAHalfSteps, kNoFloor, {.x = 3.0F}, {.y = 0.75F});
    setUp(second_);
    step(second_, CCloth::kStepTime, kNoFloor, {.x = 1.0F}, {.y = 0.25F});
    step(second_, CCloth::kStepTime, kNoFloor, {.x = 2.0F}, {.y = 0.5F});
    step(second_, CCloth::kStepTime, kNoFloor, {.x = 3.0F}, {.y = 0.75F});
    EXPECT_TRUE(closePoints(first_, second_));
}

// Turning from just short of a half turn one way to just short of it the other is a short turn
// across the back, not most of a turn the long way round.
TEST_F(CClothStepTest, StepsTakenTogetherTurnTheShortWayRound) {
    constexpr float kFrom = 3.0F;
    constexpr float kTo = -3.0F;
    const float across = (kTo - kFrom) + (2.0F * std::numbers::pi_v<float>);
    const auto turnedTo = [this](float from, float middle, float to) {
        setUp(second_);
        step(second_, CCloth::kStepTime, kNoFloor, kOrigin, {.y = from});
        step(second_, CCloth::kStepTime, kNoFloor, kOrigin, {.y = middle});
        step(second_, CCloth::kStepTime, kNoFloor, kOrigin, {.y = to});
    };
    setUp(first_);
    step(first_, CCloth::kStepTime, kNoFloor, kOrigin, {.y = kFrom});
    step(first_, 2.0F * CCloth::kStepTime, kNoFloor, kOrigin, {.y = kTo});
    turnedTo(kFrom, kFrom + (across / 2.0F), kTo);
    EXPECT_TRUE(closePoints(first_, second_));
    turnedTo(kFrom, 0.0F, kTo);
    EXPECT_FALSE(closePoints(first_, second_));
}

// Followed while it isn't stepped, the cloth takes the character's new place and turn as where it
// is, not as a swing.
TEST_F(CClothStepTest, AClothFollowedUnsteppedDoesntSwing) {
    const common::CVector3f far = {.x = 50.0F, .z = -20.0F};
    const common::CVector3f turned = {.y = 2.0F};
    setUp(first_);
    first_.follow(far, turned);
    EXPECT_EQ(first_.getLastPosition().x, 50.0F);
    setUp(second_);
    step(first_, 0.05F, kNoFloor, far, turned);
    step(second_, 0.05F);
    EXPECT_TRUE(samePoints(first_, second_));
}

// Facing along z, a wind from behind blows the cloth and a wind ahead doesn't.
TEST_F(CClothStepTest, OnlyAWindAgainstTheFacingBlowsTheCloth) {
    setUp(first_);
    step(first_, 0.05F);
    setUp(second_);
    step(second_, 0.05F, kNoFloor, kOrigin, kOrigin, {.z = 2.0F});
    EXPECT_TRUE(samePoints(first_, second_));
    setUp(second_);
    step(second_, 0.05F, kNoFloor, kOrigin, kOrigin, {.z = -2.0F});
    EXPECT_FALSE(samePoints(first_, second_));
}

TEST_F(CClothStepTest, MovingAndTurningSwingTheCloth) {
    setUp(first_);
    step(first_, 0.05F);
    setUp(second_);
    step(second_, 0.05F, kNoFloor, {.x = 0.5F});
    EXPECT_FALSE(samePoints(first_, second_));
    setUp(second_);
    step(second_, 0.05F, kNoFloor, kOrigin, {.y = std::numbers::pi_v<float> / 4.0F});
    EXPECT_FALSE(samePoints(first_, second_));
}

// Falling, the ties hold the bottom points near their rest; lifted near the top by a floor, the
// slack ties spring them back down below it.
TEST_F(CClothStepTest, StretchedTiesPullAndSlackOnesPush) {
    setUp(first_);
    for (int i = 0; i < 10; ++i) {
        step(first_, 0.05F);
    }
    const SClothVertex &hanging = first_.getVertices()[3];
    EXPECT_NEAR(hanging.position.y, -0.75F, 0.25F);
    setUp(second_);
    step(second_, 0.05F, -0.25F);
    EXPECT_LT(second_.getVertices()[3].position.y, -0.25F);
    EXPECT_TRUE(second_.getVertices()[3].floor_collision);
}

} // namespace
} // namespace nocturne::core
