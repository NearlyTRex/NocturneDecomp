#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/location.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::StrEq;
using ::testing::ThrowsMessage;

TEST(CPathMaps, IsNotCopyableOrMovable) {
    static_assert(!std::is_copy_constructible_v<CPathMaps>);
    static_assert(!std::is_move_constructible_v<CPathMaps>);
}

TEST(CPathMaps, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CPathMaps::getPathMap),
                                 CPathMap *(CPathMaps::*)(const CLocation &)>);
    static_assert(std::is_same_v<decltype(&CPathMaps::resetAllPathMaps), void (CPathMaps::*)()>);
}

// The actor classes' path maps, and where on the voxels' grid each place is: a unit a voxel.
class CPathMapsTest : public ::testing::Test {
protected:
    [[nodiscard]] static CLocation at(float x, float z) {
        return {.position = {.x = x, .y = 0.5F, .z = z}};
    }

    [[nodiscard]] static common::CVector3i voxelAt(int x, int z) {
        return {.x = x, .y = 0, .z = z};
    }

    CTestClasses classes_;
    CPathMaps &maps_ = classes_.get().getPathMaps();
};

TEST_F(CPathMapsTest, EachMapRegistersUntilItGoes) {
    EXPECT_EQ(maps_.getPathMapCount(), 0U);
    {
        const CPathMap first(maps_);
        const CPathMap second(maps_);
        EXPECT_EQ(maps_.getPathMapCount(), 2U);
    }
    EXPECT_EQ(maps_.getPathMapCount(), 0U);
}

TEST_F(CPathMapsTest, MoreThanTwoHundredMapsIsFatal) {
    std::vector<std::unique_ptr<CPathMap>> made;
    made.reserve(CPathMaps::kMaxPathMaps);
    for (std::size_t i = 0; i < CPathMaps::kMaxPathMaps; ++i) {
        made.push_back(std::make_unique<CPathMap>(maps_));
    }
    EXPECT_THAT([this] { const CPathMap more(maps_); },
                ThrowsMessage<common::CFatalError>(StrEq("Too many pathmaps!")));
    EXPECT_EQ(maps_.getPathMapCount(), CPathMaps::kMaxPathMaps);
}

// The twelve are made on the first ask, and the one asked for is brought to the place.
TEST_F(CPathMapsTest, TheFirstAskMakesTheTwelveAndCentresOne) {
    const CPathMap *path_map = maps_.getPathMap(at(3.5F, 4.5F));
    EXPECT_EQ(maps_.getPathMapCount(), CPathMaps::kCachedPathMaps);
    ASSERT_NE(path_map, nullptr);
    EXPECT_TRUE(path_map->isCentredOn(voxelAt(3, 4)));
}

TEST_F(CPathMapsTest, AskingAboutTheSameVoxelGivesTheSameMap) {
    const CPathMap *first = maps_.getPathMap(at(3.5F, 4.5F));
    EXPECT_EQ(maps_.getPathMap(at(3.9F, 4.1F)), first);
    EXPECT_EQ(maps_.getPathMapCount(), CPathMaps::kCachedPathMaps);
}

// Twelve places take the twelve; a thirteenth takes the one asked about least lately.
TEST_F(CPathMapsTest, ANewPlaceTakesTheMapAskedAboutLeastLately) {
    std::vector<const CPathMap *> asked;
    asked.reserve(CPathMaps::kCachedPathMaps);
    for (std::size_t i = 0; i < CPathMaps::kCachedPathMaps; ++i) {
        asked.push_back(maps_.getPathMap(at(static_cast<float>(i) + 0.5F, 0.5F)));
    }
    for (std::size_t i = 1; i < asked.size(); ++i) {
        EXPECT_NE(asked[i], asked[i - 1]);
    }
    EXPECT_EQ(maps_.getPathMap(at(0.5F, 0.5F)), asked[0]);
    const CPathMap *taken = maps_.getPathMap(at(50.5F, 50.5F));
    EXPECT_EQ(taken, asked[1]);
    EXPECT_TRUE(taken->isCentredOn(voxelAt(50, 50)));
    EXPECT_FALSE(taken->isCentredOn(voxelAt(1, 0)));
    EXPECT_EQ(maps_.getPathMap(at(60.5F, 60.5F)), asked[2]);
}

// Each map forgets its last way, so the next ask is worked out again from where it is now.
TEST_F(CPathMapsTest, ResettingAllMakesEachMapWorkItsWayOutAgain) {
    CPathMap path_map(maps_);
    path_map.updateIfNeeded({.x = 50.5F, .y = 0.5F, .z = 50.5F}, true);
    const common::CVector3f destination{.x = 50.1F, .y = 0.5F, .z = 50.1F};
    common::CVector3f before;
    static_cast<void>(path_map.findPathWithRetry(destination, &before, 0));
    path_map.updateIfNeeded({.x = 50.2F, .y = 0.5F, .z = 50.9F}, true);
    common::CVector3f cached;
    static_cast<void>(path_map.findPathWithRetry(destination, &cached, 0));
    EXPECT_EQ(cached.y, before.y);
    maps_.resetAllPathMaps();
    common::CVector3f after;
    static_cast<void>(path_map.findPathWithRetry(destination, &after, 0));
    EXPECT_NE(after.y, before.y);
}

} // namespace
} // namespace nocturne::core
