#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/game/game.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "core/vecdir/vecdir.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/voxelfield.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

TEST(CPathMap, IsNotCopyableOrMovable) {
    static_assert(!std::is_copy_constructible_v<CPathMap>);
    static_assert(!std::is_move_constructible_v<CPathMap>);
    static_assert(std::is_constructible_v<CPathMap, CPathMaps &>);
}

TEST(CPathMap, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CPathMap::updateIfNeeded),
                                 void (CPathMap::*)(const common::CVector3f &, bool)>);
    static_assert(
        std::is_same_v<decltype(&CPathMap::findPathWithRetry),
                       int (CPathMap::*)(const common::CVector3f &, common::CVector3f *, int)>);
    static_assert(std::is_same_v<decltype(&CPathMap::isCentredOn),
                                 bool (CPathMap::*)(const common::CVector3i &) const>);
    static_assert(
        std::is_same_v<decltype(&CPathMap::renderPathMap), void (CPathMap::*)(int, int, int, int)>);
    static_assert(std::is_same_v<decltype(&CPathMap::reset), void (CPathMap::*)()>);
    static_assert(std::is_same_v<decltype(&CPathMap::setupPathSearch), void (CPathMap::*)()>);
}

// A column standing over the climbs tried, read from the ground as 5 up.
constexpr int kWall = 10;
// A column sunk below the climbs tried.
constexpr int kPit = -10;
// The share of the heading straight from the destination taken off a way's.
constexpr float kStraightShare = 0.01F;
// A unit a voxel, the map at voxel (50, 0, 50), so the grid's columns are the voxels' own.
constexpr common::CVector3f kMapPlace{.x = 50.5F, .y = 0.5F, .z = 50.5F};

// A map brought to kMapPlace, over the actor classes' voxels.
class CPathMapTest : public ::testing::Test {
protected:
    CPathMapTest() {
        map_.updateIfNeeded(kMapPlace, true);
    }

    [[nodiscard]] CVoxelField &field() {
        return classes_.getSet().getVoxelField();
    }

    // The middle of the column, a half voxel up from the height.
    [[nodiscard]] static common::CVector3f cell(int x, int z, int height = 0) {
        return {.x = static_cast<float>(x) + 0.5F,
                .y = static_cast<float>(height) + 0.5F,
                .z = static_cast<float>(z) + 0.5F};
    }

    // The result of asking the way from the destination, and the heading it gives.
    std::pair<int, common::CVector3f> ask(const common::CVector3f &destination) {
        common::CVector3f heading{.x = -1.0F, .y = -1.0F, .z = -1.0F};
        const int result = map_.findPathWithRetry(destination, &heading, 0);
        return {result, heading};
    }

    [[nodiscard]] static common::CVector3f
    straightFrom(const common::CVector3f &destination, const common::CVector3f &place = kMapPlace) {
        return convertDirectionVectorToEulerAngles({.x = place.x - destination.x,
                                                    .y = place.y - destination.y,
                                                    .z = place.z - destination.z});
    }

    // The heading of the steps summed, over how many there are, less a hundredth of the heading
    // straight from the destination.
    [[nodiscard]] static common::CVector3f wayHeading(float sum_x, float sum_z, int count,
                                                      const common::CVector3f &destination) {
        const float offset = -(straightFrom(destination).y * kStraightShare);
        const float share = 1.0F / static_cast<float>(count);
        return {.x = 0.0F,
                .y = convertDirectionVectorToEulerAngles(
                         {.x = sum_x * share, .y = 0.0F, .z = sum_z * share})
                         .y +
                     offset,
                .z = 0.0F};
    }

    static void expectHeading(const common::CVector3f &heading, const common::CVector3f &expected) {
        EXPECT_EQ(heading.x, expected.x);
        EXPECT_EQ(heading.y, expected.y);
        EXPECT_EQ(heading.z, expected.z);
    }

    // Every column at the height except those given, which stand at 0.
    void carve(int height, const std::vector<std::pair<int, int>> &floor) {
        field().setGround(height);
        for (const auto &[x, z] : floor) {
            field().setColumn(x, z, 0);
        }
    }

    CTestClasses classes_;
    CPathMap map_{classes_.get().getPathMaps()};
};

TEST_F(CPathMapTest, ItIsCentredOnTheVoxelItWasLastBroughtTo) {
    EXPECT_TRUE(map_.isCentredOn({.x = 50, .y = 0, .z = 50}));
    const CPathMap fresh(classes_.get().getPathMaps());
    EXPECT_FALSE(fresh.isCentredOn({.x = 50, .y = 0, .z = 50}));
}

// Over 49 voxels off along x or z, no way is looked for.
TEST_F(CPathMapTest, ADestinationOffTheMapHeadsStraightWithNoWay) {
    for (const common::CVector3f &destination : {cell(100, 50), cell(50, 0)}) {
        const auto [result, heading] = ask(destination);
        EXPECT_EQ(result, CPathMap::kPathStraight);
        expectHeading(heading, straightFrom(destination));
    }
}

// A map never brought anywhere has its grid's corner at voxel (0, 0, 0).
TEST_F(CPathMapTest, ADestinationOffTheGridHeadsStraightWithNoWay) {
    CPathMap never_moved(classes_.get().getPathMaps());
    for (const common::CVector3f &destination : {cell(-5, 10), cell(10, -5)}) {
        common::CVector3f heading;
        EXPECT_EQ(never_moved.findPathWithRetry(destination, &heading, 0), CPathMap::kPathStraight);
        expectHeading(heading, straightFrom(destination, {}));
    }
}

TEST_F(CPathMapTest, ADestinationInTheMiddleHeadsStraight) {
    const common::CVector3f destination{.x = 50.2F, .y = 0.5F, .z = 50.7F};
    const auto [result, heading] = ask(destination);
    EXPECT_EQ(result, CPathMap::kPathFound);
    expectHeading(heading, straightFrom(destination));
}

// From each side, the line along x or z, whichever it crosses more of.
TEST_F(CPathMapTest, ADestinationInPlainSightHeadsStraight) {
    for (const common::CVector3f &destination :
         {cell(40, 48), cell(60, 40), cell(40, 60), cell(60, 60), cell(58, 52)}) {
        const auto [result, heading] = ask(destination);
        EXPECT_EQ(result, CPathMap::kPathFound);
        expectHeading(heading, straightFrom(destination));
    }
}

// A wall on the line; the way along x then z is clear, and heads along x.
TEST_F(CPathMapTest, AWayAlongXThenZHeadsAlongX) {
    field().setColumn(45, 45, kWall);
    field().setColumn(55, 55, kWall);
    const auto [up_result, up_heading] = ask(cell(40, 40));
    EXPECT_EQ(up_result, CPathMap::kPathFound);
    expectHeading(up_heading, wayHeading(1.0F, 0.0F, 1, cell(40, 40)));
    const auto [down_result, down_heading] = ask(cell(60, 60));
    EXPECT_EQ(down_result, CPathMap::kPathFound);
    expectHeading(down_heading, wayHeading(-1.0F, 0.0F, 1, cell(60, 60)));
}

// The column beside the middle blocks the line, whose last steps check beside the middle, but
// not the way along z, whose last checks beside the column before it.
TEST_F(CPathMapTest, AWayLevelWithTheMiddleInXHeadsAlongZ) {
    field().setColumn(51, 50, kWall);
    const auto [up_result, up_heading] = ask(cell(50, 40));
    EXPECT_EQ(up_result, CPathMap::kPathFound);
    expectHeading(up_heading, wayHeading(0.0F, 1.0F, 1, cell(50, 40)));
    const auto [down_result, down_heading] = ask(cell(50, 60));
    EXPECT_EQ(down_result, CPathMap::kPathFound);
    expectHeading(down_heading, wayHeading(0.0F, -1.0F, 1, cell(50, 60)));
}

// Walls on the line and on the way along x then z; the way along z then x heads along z.
TEST_F(CPathMapTest, AWayAlongZThenXHeadsAlongZ) {
    for (const auto &[x, z] :
         std::vector<std::pair<int, int>>{{45, 45}, {45, 40}, {55, 55}, {55, 60}}) {
        field().setColumn(x, z, kWall);
    }
    const auto [up_result, up_heading] = ask(cell(40, 40));
    EXPECT_EQ(up_result, CPathMap::kPathFound);
    expectHeading(up_heading, wayHeading(0.0F, 1.0F, 1, cell(40, 40)));
    const auto [down_result, down_heading] = ask(cell(60, 60));
    EXPECT_EQ(down_result, CPathMap::kPathFound);
    expectHeading(down_heading, wayHeading(0.0F, -1.0F, 1, cell(60, 60)));
}

// The first step up x, then up z, then up x again, which repeats the first.
TEST_F(CPathMapTest, ASearchedWayAveragesAThirdStepRepeatingTheFirst) {
    carve(kWall, {{47, 49}, {48, 49}, {48, 50}, {49, 50}, {50, 50}});
    const auto [result, heading] = ask(cell(47, 49));
    EXPECT_EQ(result, CPathMap::kPathFound);
    expectHeading(heading, wayHeading(2.0F, 1.0F, 3, cell(47, 49)));
}

// Up z, then up x twice; the third repeats the second.
TEST_F(CPathMapTest, ASearchedWayAveragesAThirdStepRepeatingTheSecond) {
    carve(kWall, {{48, 49}, {48, 50}, {49, 50}, {50, 50}});
    const auto [result, heading] = ask(cell(48, 49));
    EXPECT_EQ(result, CPathMap::kPathFound);
    expectHeading(heading, wayHeading(2.0F, 1.0F, 3, cell(48, 49)));
}

TEST_F(CPathMapTest, ASearchedWayOfTwoStepsAveragesBoth) {
    carve(kWall, {{49, 49}, {50, 49}, {50, 50}});
    const auto [result, heading] = ask(cell(49, 49));
    EXPECT_EQ(result, CPathMap::kPathFound);
    expectHeading(heading, wayHeading(1.0F, 1.0F, 2, cell(49, 49)));
}

TEST_F(CPathMapTest, ASearchedWayOfOneStepHeadsAlongIt) {
    carve(kWall, {{49, 50}, {50, 50}});
    const auto [result, heading] = ask(cell(49, 50));
    EXPECT_EQ(result, CPathMap::kPathFound);
    expectHeading(heading, wayHeading(1.0F, 0.0F, 1, cell(49, 50)));
}

// Walls on the line, on the z leg of the way along x then z, and on the x leg of the way along
// z then x; the search goes round.
TEST_F(CPathMapTest, AWayRoundWallsOnBothAxisWaysIsSearched) {
    for (const auto &[x, z] : std::vector<std::pair<int, int>>{{45, 45}, {50, 45}, {45, 50}}) {
        field().setColumn(x, z, kWall);
    }
    const auto [result, heading] = ask(cell(40, 40));
    EXPECT_EQ(result, CPathMap::kPathFound);
    EXPECT_EQ(heading.x, 0.0F);
    EXPECT_NE(heading.y, straightFrom(cell(40, 40)).y);
}

// Pits on three sides; the column on the fourth has a pit beyond it, so it isn't searched from,
// though the destination's own column is.
TEST_F(CPathMapTest, ADestinationWithNoWayOutHeadsStraight) {
    for (const auto &[x, z] :
         std::vector<std::pair<int, int>>{{40, 41}, {40, 39}, {39, 40}, {42, 40}}) {
        field().setColumn(x, z, kPit);
    }
    const auto [result, heading] = ask(cell(40, 40));
    EXPECT_EQ(result, CPathMap::kPathStraight);
    expectHeading(heading, straightFrom(cell(40, 40)));
}

// A column on the grid's edge isn't searched from, for the drop off the grid beside it, unless
// it is the destination's.
TEST_F(CPathMapTest, TheGridsCornerHasNoWayOut) {
    const auto [result, heading] = ask(cell(99, 99));
    EXPECT_EQ(result, CPathMap::kPathStraight);
    expectHeading(heading, straightFrom(cell(99, 99)));
}

// A ramp of a voxel a column up to the middle, which stands 10 over the map's voxel, though read
// from it as 5: every climb ends the line and the axis ways off the middle's height, and the
// search's way ends too far above the map.
TEST_F(CPathMapTest, AWayEndingOverThreeVoxelsOffTheMapsHeightIsNotTaken) {
    for (int x = 41; x < CPathMap::kGridSize; ++x) {
        for (int z = 0; z < CPathMap::kGridSize; ++z) {
            field().setColumn(x, z, std::min(x - 40, kWall));
        }
    }
    const auto [result, heading] = ask(cell(40, 50));
    EXPECT_EQ(result, CPathMap::kPathStraight);
    expectHeading(heading, straightFrom(cell(40, 50)));
}

// A ledge 2 voxels up: a climb of 1 finds no way down, a climb of 2 sees the middle.
TEST_F(CPathMapTest, EachClimbIsTriedUntilOneFindsAWay) {
    for (int x = 0; x <= 45; ++x) {
        for (int z = 0; z < CPathMap::kGridSize; ++z) {
            field().setColumn(x, z, 2);
        }
    }
    const common::CVector3f destination = cell(40, 50, 2);
    const auto [result, heading] = ask(destination);
    EXPECT_EQ(result, CPathMap::kPathFound);
    expectHeading(heading, straightFrom(destination));
    EXPECT_EQ(classes_.get().getPathMaps().getSearch().max_climb, 2);
}

// Asked again from the same destination, the last answer stands even though the map moved
// within its voxel; a destination different on any axis is worked out again.
TEST_F(CPathMapTest, TheSameDestinationGetsTheLastAnswer) {
    const common::CVector3f destination{.x = 50.7F, .y = 0.5F, .z = 50.1F};
    const common::CVector3f first = ask(destination).second;
    expectHeading(first, straightFrom(destination));
    const common::CVector3f moved{.x = 50.2F, .y = 0.5F, .z = 50.9F};
    map_.updateIfNeeded(moved, true);
    EXPECT_TRUE(map_.isCentredOn({.x = 50, .y = 0, .z = 50}));
    expectHeading(ask(destination).second, first);
    EXPECT_NE(straightFrom(destination, moved).y, first.y);
    for (const common::CVector3f &other : {common::CVector3f{.x = 50.7F, .y = 0.9F, .z = 50.1F},
                                           common::CVector3f{.x = 50.7F, .y = 0.9F, .z = 50.3F},
                                           common::CVector3f{.x = 50.6F, .y = 0.9F, .z = 50.3F}}) {
        expectHeading(ask(other).second, straightFrom(other, moved));
    }
}

// Unforced, the map stays while its time lasts and the place is within 4 on each axis of the
// last destination asked; 4 off on any axis, it moves.
TEST_F(CPathMapTest, AnUnforcedUpdateWaitsWhileNearTheLastDestination) {
    const common::CVector3f destination{.x = 50.7F, .y = 0.5F, .z = 50.1F};
    static_cast<void>(ask(destination));
    map_.updateIfNeeded({.x = 52.5F, .y = 3.5F, .z = 52.5F}, false);
    EXPECT_TRUE(map_.isCentredOn({.x = 50, .y = 0, .z = 50}));
    for (const common::CVector3f &place : {common::CVector3f{.x = 50.7F, .y = 5.5F, .z = 50.1F},
                                           common::CVector3f{.x = 50.7F, .y = 0.5F, .z = 58.5F},
                                           common::CVector3f{.x = 60.5F, .y = 0.5F, .z = 50.1F}}) {
        static_cast<void>(ask(destination));
        map_.updateIfNeeded(place, false);
        EXPECT_TRUE(map_.isCentredOn(field().worldPositionToVoxelCoords(place)));
    }
}

// A second's frame runs out the time, which is at most a quarter second.
TEST_F(CPathMapTest, AnUnforcedUpdateMovesOnceItsTimeRunsOut) {
    const common::CVector3f destination{.x = 50.7F, .y = 0.5F, .z = 50.1F};
    static_cast<void>(ask(destination));
    classes_.getGame().slamDT(1.0F);
    map_.updateIfNeeded({.x = 52.5F, .y = 0.5F, .z = 52.5F}, false);
    EXPECT_TRUE(map_.isCentredOn({.x = 52, .y = 0, .z = 52}));
}

} // namespace
} // namespace nocturne::core
