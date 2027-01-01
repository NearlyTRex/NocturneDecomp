#include "common/math/matrix3x3i.h"
#include "common/math/vector3i.h"
#include "core/color3i.h"
#include "core/moon/moon.h"
#include "tests/mocks/core/moonfixture.h"
#include "tests/mocks/platform/memorysprites.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <span>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::Each;
using ::testing::Return;

// In world units, 24.8 on the matrix, so 256 to a unit.
constexpr int kOneUnit = 256;

class CMoonRenderTest : public CMoonFixture {
protected:
    CMoonRenderTest() {
        moon_.init();
    }

    // Turns the moon to 0.579875, just short of where it stops, then on past it by the given
    // seconds, at least a hundredth, which the bats then fly.
    void settle(float bat_seconds) {
        moon_.update(26.39F);
        moon_.update(bat_seconds);
    }

    // The point the last thing drawn was placed at, relative to the camera.
    const common::CVector3i &lastPlaced() const {
        return matrix_.getRelativeOrigin();
    }

    // The clouds alone at a pixel the moon and title don't reach: each layer's texel picks
    // the grey a quarter of its value, here the row the layer's scale and scroll give.
    static std::uint32_t cloudGrey(int y, int scroll) {
        const auto level = static_cast<std::uint32_t>(((((y >> 1) + scroll) & 0xff) >> 2) +
                                                      ((((y >> 2) + scroll) & 0xff) >> 2));
        return (level << 16U) | (level << 8U) | level;
    }
};

TEST_F(CMoonRenderTest, TheMoonStartsAQuarterTurnInLowAndLeft) {
    moon_.render();
    EXPECT_EQ(lastPlaced(),
              (common::CVector3i{.x = 12 * kOneUnit, .y = 12 * kOneUnit, .z = -72 * kOneUnit}));
}

TEST_F(CMoonRenderTest, TheMoonTurnsAtAnEightiethOfItsSwingASecond) {
    moon_.update(10.0F);
    moon_.render();
    EXPECT_EQ(lastPlaced().x, 6 * kOneUnit);
}

// The phase stops at 0.58, 3.84 units right and up, which the float holds just under.
TEST_F(CMoonRenderTest, TheMoonStopsWhereItSettles) {
    moon_.update(26.0F);
    moon_.update(26.0F);
    moon_.render();
    EXPECT_EQ(lastPlaced().x, -983);
}

TEST_F(CMoonRenderTest, BatsStayHiddenUntilTheMoonSettles) {
    startRenderer();
    moon_.update(26.0F);
    moon_.render();
    EXPECT_EQ(lists_, 1);
}

TEST_F(CMoonRenderTest, OnceTheMoonSettlesTheBatsFlyOnToTheirCourses) {
    startRenderer();
    settle(0.5F);
    moon_.render();
    EXPECT_GT(lists_, 1);
}

// The original drew a bat between its course's last frame and the wrap at the course's start.
TEST_F(CMoonRenderTest, ABatPastItsCoursesLastFrameIsNotDrawn) {
    givenCourses(1);
    moon_.free();
    moon_.init();
    startRenderer();
    settle(0.025F);
    moon_.render();
    EXPECT_EQ(lists_, 1);
}

TEST_F(CMoonRenderTest, TheLightingFoundIsPutBack) {
    set_.setLightDirection({.x = 1, .y = 2, .z = 3});
    set_.setAmbientBaseQuick(7);
    set_.setFlatColor(4, 5, 6);
    settle(0.5F);
    moon_.render();
    EXPECT_EQ(set_.getLightDirection(), (common::CVector3i{.x = 1, .y = 2, .z = 3}));
    EXPECT_EQ(set_.getAmbientBaseQuick(), 7);
    EXPECT_EQ(set_.getFlatColor(), (CColor3i{.r = 4, .g = 5, .b = 6}));
    EXPECT_FALSE(set_.isQuickLighting());
}

// The software rasteriser draws through the depth; the hardware renderer's pass has its own.
TEST_F(CMoonRenderTest, InSoftwareTheDepthBufferIsClearedFirst) {
    std::ranges::fill(depths_, 0xffffffffU);
    startRenderer();
    moon_.render();
    EXPECT_THAT(depths_, Each(0xffffffffU));
    special_.restoreVideoMode();
    moon_.render();
    // A corner the moon doesn't reach.
    EXPECT_EQ(depths_[0], 0U);
    EXPECT_EQ(z_rows_[kHeight - 1][0], 0U);
}

// Texels are two and four layout pixels across, so at 640x480 the 256-texel tile covers the
// screen twice across in the first layer and once in the second.
TEST_F(CMoonRenderTest, WhereTheRendererDrawsTheCloudsAreAddedTiles) {
    platform::CMemorySprites sprites;
    ON_CALL(screen_, getSprites()).WillByDefault(Return(&sprites));
    moon_.render();
    ASSERT_GE(sprites.drawn.size(), 3U);
    ASSERT_FALSE(sprites.kept.empty());
    const platform::CMemorySprites::SKept &tile = sprites.kept[0];
    EXPECT_EQ(tile.size, (common::SExtent{.width = 256, .height = 256}));
    // Down the screen the ramp climbs a grey every four texels.
    EXPECT_EQ(tile.pixels[0], 0xff000000U);
    EXPECT_EQ(tile.pixels[std::size_t{4} * 256], 0xff010101U);
    for (std::size_t i = 0; i < 3; ++i) {
        EXPECT_EQ(sprites.drawn[i].sprite.blend, platform::ESpriteBlend::Add);
        EXPECT_EQ(sprites.drawn[i].image, tile.image);
    }
    EXPECT_EQ(sprites.drawn[0].sprite.width, 512.0F);
    EXPECT_EQ(sprites.drawn[1].sprite.x, 512.0F);
    EXPECT_EQ(sprites.drawn[2].sprite.width, 1024.0F);
    const std::size_t kept = sprites.kept.size();
    moon_.render();
    EXPECT_EQ(sprites.kept.size(), kept);
    EXPECT_EQ(pixel(0, 300), 0U);
}

// A quarter second at 16 texels a second, so four texels of each layer have gone by.
TEST_F(CMoonRenderTest, TheCloudTilesMoveByTheScrollAndStillReachTheEdges) {
    platform::CMemorySprites sprites;
    ON_CALL(screen_, getSprites()).WillByDefault(Return(&sprites));
    EXPECT_CALL(clock_, getTime()).WillOnce(Return(0)).WillOnce(Return(18 * 0x4000));
    game_.saveClockTime();
    game_.updateDT();
    moon_.update(0.0F);
    moon_.render();
    ASSERT_GE(sprites.drawn.size(), 3U);
    EXPECT_EQ(sprites.drawn[0].sprite.y, -8.0F);
    EXPECT_EQ(sprites.drawn[2].sprite.y, -16.0F);
}

TEST_F(CMoonRenderTest, TwoLayersOfCloudAreAddedOverTheClearedFrame) {
    std::ranges::fill(pixels_, 0xffffffffU);
    moon_.render();
    EXPECT_EQ(pixel(0, 300), cloudGrey(300, 0));
    EXPECT_EQ(pixel(639, 479), cloudGrey(479, 0));
}

// A quarter second at 16 texels a second moves the clouds four rows.
TEST_F(CMoonRenderTest, TheCloudsScrollByTheGamesOwnFrameTime) {
    EXPECT_CALL(clock_, getTime()).WillOnce(Return(0)).WillOnce(Return(18 * 0x4000));
    game_.saveClockTime();
    game_.updateDT();
    moon_.update(0.0F);
    moon_.render();
    EXPECT_EQ(pixel(0, 300), cloudGrey(300, 4));
}

TEST_F(CMoonRenderTest, BrightLayersSaturateAtWhite) {
    givenFile("art\\menucld2.act", std::string(768, '\xc8'));
    moon_.free();
    moon_.init();
    moon_.render();
    EXPECT_EQ(pixel(0, 300), 0x00ffffffU);
}

TEST_F(CMoonRenderTest, BelowThirtyTwoBitsTheCloudsAreLeftOut) {
    bits_per_pixel_ = 16;
    std::ranges::fill(pixels_, 0x12345678U);
    moon_.render();
    EXPECT_EQ(pixel(639, 479), 0x12345678U);
}

// Title frame i is grey i wherever it isn't black, and frame 0 is black throughout.
TEST_F(CMoonRenderTest, TheFirstHalfShowsTheTitleFrameTheTimerIsAt) {
    moon_.update(1.5F);
    moon_.render();
    EXPECT_NE(pixel(10, 10), cloudGrey(10, 0));
}

TEST_F(CMoonRenderTest, TheSecondHalfHoldsTheFirstFrame) {
    moon_.update(3.75F);
    moon_.render();
    EXPECT_EQ(pixel(10, 10), cloudGrey(10, 0));
}

TEST_F(CMoonRenderTest, OnAWideFrontEndTheCloudsCoverTheWholeWidth) {
    givenWideScreen();
    std::ranges::fill(pixels_, 0xffffffffU);
    moon_.render();
    EXPECT_EQ(pixel(847, 300), cloudGrey(300, 0));
}

// The 640-wide title, centred: 104 columns of cloud either side at 848.
TEST_F(CMoonRenderTest, OnAWideFrontEndTheTitleIsCentred) {
    givenWideScreen();
    moon_.update(1.5F);
    moon_.render();
    EXPECT_EQ(pixel(10, 10), cloudGrey(10, 0));
    EXPECT_NE(pixel(114, 10), cloudGrey(10, 0));
}

// As many pixels to a unit both ways, so it is round, and as many as at 4:3, so it is no larger;
// through the renderer and in software alike.
TEST_F(CMoonRenderTest, OnAWideFrontEndTheMoonKeepsItsShapeAndSize) {
    const auto measure = [this](int width) {
        moon_.render();
        const common::CMatrix3x3i &view = matrix_.getTransformMatrix();
        return std::pair(static_cast<double>(view.m[0].x) * width / 2,
                         static_cast<double>(view.m[1].y) * kHeight / 2);
    };
    const auto [narrow_x, narrow_y] = measure(kWidth);
    const double tolerance = narrow_x / 500;
    EXPECT_NEAR(narrow_x, narrow_y, tolerance);
    givenWideScreen();
    const auto [wide_x, wide_y] = measure(kWideWidth);
    EXPECT_NEAR(wide_x, narrow_x, tolerance);
    EXPECT_NEAR(wide_y, narrow_y, tolerance);
    startRenderer();
    const auto [accelerated_x, accelerated_y] = measure(kWideWidth);
    EXPECT_EQ(accelerated_x, wide_x);
    EXPECT_EQ(accelerated_y, wide_y);
}

// The renderer draws in a scene, which its pass opens, at the screen's own pixels.
TEST_F(CMoonRenderTest, TheSkyIsDrawnInTheRenderersPass) {
    startRenderer();
    givenWideScreen();
    const ::testing::InSequence in_order;
    EXPECT_CALL(renderer_, beginOverlay(platform::SOverlayPlacement{})).WillOnce(Return(true));
    EXPECT_CALL(renderer_, endOverlay());
    moon_.render();
}

TEST_F(CMoonRenderTest, APassTheRendererCannotBeginIsNotEnded) {
    startRenderer();
    EXPECT_CALL(renderer_, beginOverlay(::testing::_)).WillOnce(Return(false));
    EXPECT_CALL(renderer_, endOverlay()).Times(0);
    moon_.render();
}

TEST_F(CMoonRenderTest, InSoftwareThereIsNoPass) {
    EXPECT_CALL(renderer_, beginOverlay(::testing::_)).Times(0);
    moon_.render();
}

// The timer can only run negative on a negative step; it shows the first frame too.
TEST_F(CMoonRenderTest, ANegativeTimerShowsTheFirstFrame) {
    moon_.update(-1.0F);
    moon_.render();
    EXPECT_EQ(pixel(10, 10), cloudGrey(10, 0));
}

} // namespace
} // namespace nocturne::core
