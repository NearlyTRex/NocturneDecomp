#include "engine/alphabit/smoothrows.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace nocturne::engine {
namespace {

constexpr std::uint32_t kUntouched = 0xdeadbeef;
constexpr std::uint8_t kUntouchedOpacity = 77;

// A one-pixel-wide image, index i + 1 at row i, enlarged to two columns.
class CSmoothRowsTest : public ::testing::Test {
protected:
    CSmoothRowsTest() {
        palette_[1] = 0x000000c8; // 200
        palette_[2] = 0x00000064; // 100
        palette_[3] = 0x00ffffff;
    }

    CSmoothRows makeRows(std::vector<std::uint8_t> opacity) {
        opacity_ = std::move(opacity);
        return {{.indices = indices_, .opacity = opacity_, .palette = palette_, .width = 1},
                columns_};
    }

    std::array<std::uint32_t, 256> palette_{};
    std::vector<std::uint8_t> indices_{1, 2, 3, 3};
    std::vector<std::uint8_t> opacity_;
    std::vector<SScaleSpan> columns_{getScaleSpan(0, 2, 1), getScaleSpan(1, 2, 1)};
    std::array<std::uint32_t, 2> colors_{kUntouched, kUntouched};
    std::array<std::uint8_t, 2> levels_{kUntouchedOpacity, kUntouchedOpacity};
};

TEST(SScaleSpan, ReadsTheTwoPixelsAroundItsCentre) {
    const SScaleSpan span = getScaleSpan(1, 4, 2);
    EXPECT_EQ(span.nearest, 0);
    EXPECT_EQ(span.first, 0);
    EXPECT_EQ(span.second, 1);
    EXPECT_FLOAT_EQ(span.share, 0.25F);
}

TEST(SScaleSpan, HoldsTheEdgesPastTheOuterCentres) {
    const SScaleSpan before = getScaleSpan(0, 4, 2);
    EXPECT_EQ(before.first, 0);
    EXPECT_FLOAT_EQ(before.share, 0.0F);
    const SScaleSpan after = getScaleSpan(3, 4, 2);
    EXPECT_EQ(after.nearest, 1);
    EXPECT_EQ(after.first, 1);
    EXPECT_EQ(after.second, 1);
}

TEST_F(CSmoothRowsTest, RowsBetweenTwoImageRowsMixBoth) {
    CSmoothRows rows = makeRows({255, 255, 255, 255});
    ASSERT_TRUE(
        rows.mixRow({.nearest = 0, .first = 0, .second = 1, .share = 0.25F}, colors_, levels_));
    EXPECT_EQ(colors_[0], 175U);
    EXPECT_EQ(colors_[1], 175U);
    EXPECT_EQ(levels_[0], 255);
}

// Stepping down, the lower row is the next one's upper.
TEST_F(CSmoothRowsTest, SteppingDownTheImageMixesTheNextPair) {
    CSmoothRows rows = makeRows({255, 255, 255, 255});
    ASSERT_TRUE(
        rows.mixRow({.nearest = 0, .first = 0, .second = 1, .share = 0.5F}, colors_, levels_));
    EXPECT_EQ(colors_[0], 150U);
    ASSERT_TRUE(
        rows.mixRow({.nearest = 1, .first = 1, .second = 2, .share = 0.0F}, colors_, levels_));
    EXPECT_EQ(colors_[0], 100U);
}

// A clear row thins its neighbour without darkening it.
TEST_F(CSmoothRowsTest, AClearRowLendsNoColour) {
    CSmoothRows rows = makeRows({255, 0, 0, 0});
    ASSERT_TRUE(
        rows.mixRow({.nearest = 0, .first = 0, .second = 1, .share = 0.5F}, colors_, levels_));
    EXPECT_EQ(colors_[0], 200U);
    EXPECT_EQ(levels_[0], 128);
}

// Read wholly from its clear row, a pixel has no colour and no opacity.
TEST_F(CSmoothRowsTest, ARowWithNoShareLeavesNothing) {
    CSmoothRows rows = makeRows({0, 255, 0, 0});
    ASSERT_TRUE(
        rows.mixRow({.nearest = 0, .first = 0, .second = 1, .share = 0.0F}, colors_, levels_));
    EXPECT_EQ(colors_[0], 0U);
    EXPECT_EQ(levels_[0], 0);
}

TEST_F(CSmoothRowsTest, BetweenTwoClearRowsNothingIsMixed) {
    CSmoothRows rows = makeRows({255, 255, 0, 0});
    EXPECT_FALSE(
        rows.mixRow({.nearest = 2, .first = 2, .second = 3, .share = 0.5F}, colors_, levels_));
    EXPECT_EQ(colors_[0], kUntouched);
    EXPECT_EQ(levels_[0], kUntouchedOpacity);
}

} // namespace
} // namespace nocturne::engine
