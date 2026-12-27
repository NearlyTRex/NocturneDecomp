#include "core/dcamera/coronaoutline.h"
#include "core/dcamera/dcamera.h"
#include "engine/2d/2d.h"
#include "engine/softwareedge.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::Each;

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

TEST(CoreDcameraFunctions, TheWholeDisplayIsTheOutline) {
    SCoronaOutline outline;
    outline.left_extents.fill(5);
    initializeCoronaBuffers(outline);
    EXPECT_THAT(outline.left_extents, Each(0));
    EXPECT_THAT(outline.right_extents, Each(319));
}

// An outline with no row reached, and an edge at the pixel.
class CCoronaOutlineTest : public ::testing::Test {
protected:
    CCoronaOutlineTest() {
        outline_.left_extents.fill(static_cast<int>(SCoronaOutline::kWidth));
        outline_.right_extents.fill(0);
    }

    static engine::SSoftwareEdge edgeAt(int x) {
        engine::SSoftwareEdge edge;
        edge.x_current = x << 16;
        return edge;
    }

    SCoronaOutline outline_;
};

// The edges come in either order.
TEST_F(CCoronaOutlineTest, ARowWidensItsExtents) {
    renderCoronaDepthScanline(outline_, 0, {}, 3, edgeAt(2), edgeAt(6));
    EXPECT_EQ(outline_.left_extents[3], 2);
    EXPECT_EQ(outline_.right_extents[3], 6);
    renderCoronaDepthScanline(outline_, 0, {}, 3, edgeAt(9), edgeAt(4));
    EXPECT_EQ(outline_.left_extents[3], 2);
    EXPECT_EQ(outline_.right_extents[3], 9);
}

// Halved once, only every other frame row from the clip's top draws, into half its row and
// columns from the clip's left.
TEST_F(CCoronaOutlineTest, AHalvedFrameDrawsEveryOtherRowFromTheClip) {
    const engine::SClipRect clip{.left = 2, .top = 1, .right = 0, .bottom = 0};
    renderCoronaDepthScanline(outline_, 1, clip, 6, edgeAt(4), edgeAt(10));
    EXPECT_THAT(outline_.right_extents, Each(0));
    renderCoronaDepthScanline(outline_, 1, clip, 5, edgeAt(4), edgeAt(10));
    EXPECT_EQ(outline_.left_extents[2], 1);
    EXPECT_EQ(outline_.right_extents[2], 4);
    EXPECT_EQ(std::ranges::count(outline_.right_extents, 0),
              static_cast<std::ptrdiff_t>(SCoronaOutline::kHeight) - 1);
}

} // namespace
} // namespace nocturne::core
