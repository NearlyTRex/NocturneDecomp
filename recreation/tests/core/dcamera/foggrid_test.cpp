#include "common/math/vector3i.h"
#include "core/dcamera/foggrid.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace nocturne::core {
namespace {

using common::CVector3i;

constexpr int kUnit = 256;

TEST(CoreFogGridFunctions, Signatures) {
    static_assert(std::is_same_v<decltype(&resetFogSamplingOffset), void (*)(SFogGrid &)>);
    static_assert(std::is_same_v<decltype(&sampleFogAlongRay),
                                 std::uint32_t (*)(const SFogGrid &, const CVector3i &,
                                                   const CVector3i &, int)>);
    static_assert(std::is_same_v<decltype(&updateFogScrollOffset), void (*)(SFogGrid &, int, int)>);
}

// Along x each cell is one more than its index, at full strength, with no thinning.
class CFogGridTest : public ::testing::Test {
protected:
    CFogGridTest() {
        for (std::size_t x = 0; x < SFogGrid::kSize; ++x) {
            fog_.planes[0][0][x] = static_cast<std::uint8_t>(x + 1);
        }
        fog_.density_multiplier = 0x10000;
    }

    [[nodiscard]] std::uint32_t alongX(int from, int to, int length) const {
        return sampleFogAlongRay(fog_, {.x = from}, {.x = to}, length);
    }

    SFogGrid fog_;
};

TEST_F(CFogGridTest, ARayUnderAUnitGathersNone) {
    EXPECT_EQ(alongX(0, 4 * kUnit, kUnit - 1), 0U);
    EXPECT_EQ(alongX(0, 4 * kUnit, 0), 0U);
    EXPECT_EQ(alongX(0, 4 * kUnit, -kUnit), 0U);
}

// Four units take the cells at 0, 1, 2 and 3.
TEST_F(CFogGridTest, EachUnitOfTheRayTakesTheCellItStartsIn) {
    EXPECT_EQ(alongX(0, 4 * kUnit, 4 * kUnit), 1U + 2U + 3U + 4U);
}

// 1000 over 4 is 250 a step, so 0, 250, 500 and 750 are in cells 0, 0, 1 and 2.
TEST_F(CFogGridTest, EachStepIsTheRayOverItsUnitsChopped) {
    EXPECT_EQ(alongX(0, 1000, 4 * kUnit), 1U + 1U + 2U + 3U);
}

// Places are chopped toward zero to their cells, and the grid wraps: -257 is cell 15, -1 cell 0.
TEST_F(CFogGridTest, PlacesAreChoppedTowardZeroAndTheGridWraps) {
    EXPECT_EQ(alongX(-257, 255, 2 * kUnit), 16U + 1U);
    EXPECT_EQ(alongX(16 * kUnit, 17 * kUnit, kUnit), 1U);
}

TEST_F(CFogGridTest, TheSamplingOffsetMovesTheRayThroughTheGrid) {
    fog_.sampling_offset = {.x = 2 * kUnit};
    EXPECT_EQ(alongX(0, kUnit, kUnit), 3U);
}

// At half strength each density is halved and chopped.
TEST_F(CFogGridTest, TheDensityIsScaledByTheMultiplier) {
    fog_.density_multiplier = 0x8000;
    EXPECT_EQ(alongX(0, 4 * kUnit, 4 * kUnit), 0U + 1U + 1U + 2U);
}

// 4096, 8192 and 12288 pass the most at the third sample; the most itself is gathered whole.
TEST_F(CFogGridTest, PastTheMostARayGathersItStops) {
    fog_.density_multiplier = 0x10000 * 0x1000;
    EXPECT_EQ(alongX(0, 4 * kUnit, 4 * kUnit), kMaxFogAlongRay);
    fog_.density_multiplier = 0x10000 * static_cast<int>(kMaxFogAlongRay);
    EXPECT_EQ(alongX(0, kUnit, kUnit), kMaxFogAlongRay);
}

// With a threshold of 2 units, the fog is whole below 0, thins to half at 1, and is gone over 2.
TEST_F(CFogGridTest, TheFogThinsUpToItsHeightThreshold) {
    for (SFogGrid::Row &row : fog_.planes[0]) {
        row[0] = 16;
    }
    fog_.height_threshold = 2 * kUnit;
    const auto at = [&](int y) { return sampleFogAlongRay(fog_, {.y = y}, {.y = y}, kUnit); };
    EXPECT_EQ(at(-1), 16U);
    EXPECT_EQ(at(0), 16U);
    EXPECT_EQ(at(kUnit), 8U);
    EXPECT_EQ(at(2 * kUnit), 0U);
    EXPECT_EQ(at((2 * kUnit) + 1), 0U);
}

TEST_F(CFogGridTest, ResettingTheOffsetPutsTheGridBack) {
    fog_.sampling_offset = {.x = 1, .y = 2, .z = 3};
    resetFogSamplingOffset(fog_);
    EXPECT_EQ(fog_.sampling_offset, (CVector3i{}));
}

// Plane 2 and a half is 640 in 24.8, the grid moving back along a drift of a unit along x and
// two down y.
TEST_F(CFogGridTest, TheOffsetIsTheDriftsTimeTimesItsScrollBackward) {
    fog_.scroll_vector = {.x = 0x10000, .y = -0x20000, .z = 0};
    updateFogScrollOffset(fog_, 2, 0x8000);
    EXPECT_EQ(fog_.sampling_offset, (CVector3i{.x = -640, .y = 1280, .z = 0}));
}

} // namespace
} // namespace nocturne::core
