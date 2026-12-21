#include "core/dcamera/coronaoutline.h"
#include "core/dcamera/dcamera.h"
#include "engine/2d/2d.h"
#include "engine/softwareedge.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <span>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::Each;
using ::testing::ElementsAre;

TEST(CoreDcameraFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&initializeCoronaBuffers), void (*)(SCoronaOutline &)>);
    static_assert(
        std::is_same_v<decltype(&renderCoronaDepthScanline),
                       void (*)(SCoronaOutline &, int, const engine::SClipRect &, int,
                                const engine::SSoftwareEdge &, const engine::SSoftwareEdge &)>);
    static_assert(std::is_same_v<decltype(&renderVolumetricLightScanline),
                                 void (*)(int, engine::SSoftwareEdge *, engine::SSoftwareEdge *)>);
    static_assert(std::is_same_v<decltype(&renderFlatColorScanline),
                                 void (*)(int, engine::SSoftwareEdge *, engine::SSoftwareEdge *)>);
    static_assert(
        std::is_same_v<decltype(&loadCameraFog), void (*)(SFog &, common::CTextScanner &, int)>);
}

TEST(CoreDcameraFunctions, TheWholeDisplayIsTheOutlineAtTheFarthestDepth) {
    SCoronaOutline outline;
    outline.depths.front() = 0;
    outline.left_extents.fill(5);
    initializeCoronaBuffers(outline);
    EXPECT_THAT(outline.depths, Each(SCoronaOutline::kFarthest));
    EXPECT_THAT(outline.left_extents, Each(0));
    EXPECT_THAT(outline.right_extents, Each(319));
}

// An outline with no row reached, and an edge at the pixel with the depth.
class CCoronaOutlineTest : public ::testing::Test {
protected:
    CCoronaOutlineTest() {
        outline_.left_extents.fill(static_cast<int>(SCoronaOutline::kWidth));
        outline_.right_extents.fill(0);
    }

    static engine::SSoftwareEdge edgeAt(int x, int depth) {
        engine::SSoftwareEdge edge;
        edge.x_current = x << 16;
        edge.depth_current = depth;
        return edge;
    }

    [[nodiscard]] std::span<const int> depthsOn(std::size_t row, std::size_t from,
                                                std::size_t count) const {
        return std::span(outline_.depths).subspan((row * SCoronaOutline::kWidth) + from, count);
    }

    SCoronaOutline outline_;
};

// From 2 to 6, the depths go from 0x1000 a fifth of the way to 0x1500 a pixel, shifted down by 8,
// and stop short of the right edge; the edges in either order.
TEST_F(CCoronaOutlineTest, ARowWidensItsExtentsAndRampsItsDepths) {
    renderCoronaDepthScanline(outline_, 0, {}, 3, edgeAt(2, 0x1000), edgeAt(6, 0x1500));
    EXPECT_EQ(outline_.left_extents[3], 2);
    EXPECT_EQ(outline_.right_extents[3], 6);
    EXPECT_THAT(depthsOn(3, 1, 6), ElementsAre(SCoronaOutline::kFarthest, 0x10, 0x11, 0x12, 0x13,
                                               SCoronaOutline::kFarthest));
    renderCoronaDepthScanline(outline_, 0, {}, 3, edgeAt(9, 0x1500), edgeAt(4, 0x1000));
    EXPECT_EQ(outline_.left_extents[3], 2);
    EXPECT_EQ(outline_.right_extents[3], 9);
    EXPECT_THAT(depthsOn(3, 4, 2), ElementsAre(0x10, 0x10));
}

// Halved once, only every other frame row from the clip's top draws, into half its row and
// columns from the clip's left.
TEST_F(CCoronaOutlineTest, AHalvedFrameDrawsEveryOtherRowFromTheClip) {
    const engine::SClipRect clip{.left = 2, .top = 1, .right = 0, .bottom = 0};
    renderCoronaDepthScanline(outline_, 1, clip, 6, edgeAt(4, 0x1000), edgeAt(10, 0x1000));
    EXPECT_THAT(outline_.right_extents, Each(0));
    renderCoronaDepthScanline(outline_, 1, clip, 5, edgeAt(4, 0x1000), edgeAt(10, 0x1000));
    EXPECT_EQ(outline_.left_extents[2], 1);
    EXPECT_EQ(outline_.right_extents[2], 4);
    EXPECT_THAT(depthsOn(2, 0, 5), ElementsAre(SCoronaOutline::kFarthest, 0x10, 0x10, 0x10,
                                               SCoronaOutline::kFarthest));
    EXPECT_EQ(std::ranges::count(outline_.right_extents, 0),
              static_cast<std::ptrdiff_t>(SCoronaOutline::kHeight) - 1);
}

} // namespace
} // namespace nocturne::core
