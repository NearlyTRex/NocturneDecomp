#include "engine/2d/2d.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/podfixture.h"
#include "tests/mocks/platform/memorysprites.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <string>

namespace nocturne::engine {
namespace {

constexpr int kWidth = 8;
constexpr int kHeight = 6;
constexpr int kColor = 5;
// Colour table entry 5 of the screen in memory, opaque.
constexpr std::uint32_t kDrawn = 0xff050505;

// An 8x6 screen the hardware renderer draws, clipped to columns 1 to 6 and rows 1 to 4.
class C2dSpritesTest : public CPodFixture {
protected:
    C2dSpritesTest() {
        screen_.sprites = &sprites_;
        two_d_.setupViewportAndClipping(1, 1, 6, 4);
        two_d_.setActiveRenderColor(kColor);
    }

    // The one sprite drawn is this rectangle in plain colour, and the rows are untouched.
    void expectDrawn(float x, float y, float width, float height) {
        ASSERT_EQ(sprites_.drawn.size(), 1U);
        EXPECT_EQ(sprites_.drawn[0].image, std::nullopt);
        EXPECT_EQ(
            sprites_.drawn[0].sprite,
            (platform::SSprite{.x = x, .y = y, .width = width, .height = height, .color = kDrawn}));
        for (int row = 0; row < kHeight; ++row) {
            for (int column = 0; column < kWidth; ++column) {
                EXPECT_EQ(screen_.pixel(column, row), 0U);
            }
        }
    }

    platform::CMemorySprites sprites_;
    CMemoryScreen screen_{kWidth, kHeight, 32};
    ::testing::NiceMock<MockRawInput> raw_input_;
    C2d two_d_{dosio_, screen_, raw_input_};
};

TEST_F(C2dSpritesTest, AFilledRectangleIsOneSpriteCutToTheClip) {
    two_d_.fillRectColor(0, 2, 7, 9, kColor);
    expectDrawn(1.0F, 2.0F, 6.0F, 3.0F);
}

TEST_F(C2dSpritesTest, LinesAndPointsAreSpritesToo) {
    two_d_.drawHLine(0, 2, 3);
    expectDrawn(1.0F, 2.0F, 3.0F, 1.0F);
    sprites_.drawn.clear();
    two_d_.drawVLine(4, 3, 9);
    expectDrawn(4.0F, 3.0F, 1.0F, 2.0F);
    sprites_.drawn.clear();
    two_d_.plotPixel(7, 5);
    expectDrawn(7.0F, 5.0F, 1.0F, 1.0F);
}

TEST_F(C2dSpritesTest, ALineIsDrawnWhole) {
    two_d_.drawLine(6, 4, 1, 2);
    EXPECT_TRUE(sprites_.drawn.empty());
    ASSERT_EQ(sprites_.lines.size(), 1U);
    EXPECT_EQ(sprites_.lines[0],
              (platform::SSpriteLine{.x1 = 6, .y1 = 4, .x2 = 1, .y2 = 2, .color = kDrawn}));
    EXPECT_EQ(screen_.pixel(6, 4), 0U);
}

// From its upper end down, as the steps are numbered.
TEST_F(C2dSpritesTest, ALineTheClipCutsIsTheWholeLineWithItsEndsLeftOut) {
    two_d_.clipLineGlobal(9, 4, -1, 2);
    ASSERT_EQ(sprites_.lines.size(), 1U);
    EXPECT_EQ(sprites_.lines[0], (platform::SSpriteLine{.x1 = -1,
                                                        .y1 = 2,
                                                        .x2 = 9,
                                                        .y2 = 4,
                                                        .left_out_first = 2,
                                                        .left_out_last = 3,
                                                        .color = kDrawn}));
}

TEST_F(C2dSpritesTest, WhatTheClipHidesIsNoSprite) {
    two_d_.fillRectColor(2, 5, 3, 5, kColor);
    two_d_.drawVLine(2, 5, 5);
    two_d_.drawHLine(7, 2, 7);
    EXPECT_TRUE(sprites_.drawn.empty());
}

// The built-in font on a 32x32 screen the hardware renderer draws, whose colour table entries are
// their index in each channel: the font's own ink 0xf8, and 0 behind it.
class C2dFontSpritesTest : public CPodFixture {
protected:
    C2dFontSpritesTest() {
        screen_.sprites = &sprites_;
        two_d_.setupViewportAndClipping(0, 0, kSide - 1, kSide - 1);
    }

    // The image of the sprite's, a row to a line: # its ink, . black, ~ see-through.
    [[nodiscard]] std::string picture(std::size_t drawn, std::uint32_t ink) const {
        const std::uint32_t texture = common::required(sprites_.drawn.at(drawn).image).texture;
        const platform::CMemorySprites::SKept &kept = sprites_.kept.at(texture - 1);
        std::string text;
        for (std::size_t i = 0; i < kept.pixels.size(); ++i) {
            if (i > 0 && i % static_cast<std::size_t>(kept.size.width) == 0) {
                text += '\n';
            }
            const char blank = kept.pixels[i] == 0xff000000 ? '.' : '~';
            text += kept.pixels[i] == ink ? '#' : blank;
        }
        return text;
    }

    static constexpr int kSide = 32;
    platform::CMemorySprites sprites_;
    CMemoryScreen screen_{kSide, kSide, 32};
    ::testing::NiceMock<MockRawInput> raw_input_;
    C2d two_d_{dosio_, screen_, raw_input_};
};

// Its cell whole, and the black column after it.
TEST_F(C2dFontSpritesTest, ACharacterIsASmallImageOfItsCell) {
    two_d_.drawText("A", 2, 1);
    ASSERT_EQ(sprites_.drawn.size(), 1U);
    EXPECT_EQ(sprites_.drawn[0].sprite,
              (platform::SSprite{.x = 2.0F, .y = 1.0F, .width = 7.0F, .height = 11.0F}));
    ASSERT_EQ(sprites_.kept.size(), 1U);
    EXPECT_TRUE(sprites_.kept[0].small);
    EXPECT_EQ(picture(0, 0xfff8f8f8), ".......\n"
                                      ".####..\n"
                                      "#....#.\n"
                                      "#....#.\n"
                                      "######.\n"
                                      "#....#.\n"
                                      "#....#.\n"
                                      "#....#.\n"
                                      ".......\n"
                                      ".......\n"
                                      ".......");
    EXPECT_EQ(screen_.pixel(3, 2), 0U);
}

// The column after it is past the clip's right edge.
TEST_F(C2dFontSpritesTest, ACharacterAtTheEdgeHasNoColumnAfterIt) {
    two_d_.drawText("A", kSide - 6, 0);
    ASSERT_EQ(sprites_.drawn.size(), 1U);
    EXPECT_EQ(sprites_.drawn[0].sprite.width, 6.0F);
}

TEST_F(C2dFontSpritesTest, TheSameCharacterIsKeptOnce) {
    two_d_.drawText("AA", 0, 0);
    EXPECT_EQ(sprites_.drawn.size(), 2U);
    EXPECT_EQ(sprites_.kept.size(), 1U);
}

// Only its ink, in the colour asked, the image stretched to the scale.
TEST_F(C2dFontSpritesTest, AMaskedCharacterIsSeeThroughAndStretched) {
    EXPECT_EQ(two_d_.drawCharacterMaskedColor('A', 2, 1, kColor, 2), 14);
    ASSERT_EQ(sprites_.drawn.size(), 1U);
    EXPECT_EQ(sprites_.drawn[0].sprite,
              (platform::SSprite{.x = 2.0F, .y = 1.0F, .width = 12.0F, .height = 22.0F}));
    EXPECT_EQ(picture(0, kDrawn).substr(0, 13), "~~~~~~\n~####~");
    EXPECT_EQ(screen_.pixel(4, 3), 0U);
}

} // namespace
} // namespace nocturne::engine
