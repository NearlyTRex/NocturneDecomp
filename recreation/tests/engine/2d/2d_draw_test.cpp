#include "common/error/fatalerror.h"
#include "engine/2d/2d.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/mockscreendevice.h"
#include "tests/mocks/engine/podfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <string>

namespace nocturne::engine {
namespace {

using ::testing::NiceMock;
using ::testing::Return;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

constexpr int kWidth = 8;
constexpr int kHeight = 6;

// A C2d drawing on an 8x6 screen in memory, clipped to columns 1 to 6 and rows 1 to 4.
class C2dDrawTest : public CPodFixture, public ::testing::WithParamInterface<int> {
protected:
    C2dDrawTest() {
        two_d_.setupViewportAndClipping(1, 1, 6, 4);
    }

    // What colour index i draws as at this depth.
    [[nodiscard]] static std::uint32_t drawn(int index) {
        const auto i = static_cast<std::size_t>(index);
        switch (GetParam()) {
        case 16:
            return CMemoryScreen::pack16(i, i, i);
        case 32:
            return static_cast<std::uint32_t>((i << 16U) | (i << 8U) | i);
        default:
            return static_cast<std::uint32_t>(index);
        }
    }

    // The screen as rows of '#' for the colour and '.' for anything else.
    [[nodiscard]] std::string picture(int index) const {
        std::string rows;
        for (int y = 0; y < kHeight; ++y) {
            for (int x = 0; x < kWidth; ++x) {
                rows += screen_.pixel(x, y) == drawn(index) ? '#' : '.';
            }
            rows += '\n';
        }
        return rows;
    }

    CMemoryScreen screen_{kWidth, kHeight, GetParam()};
    NiceMock<MockRawInput> raw_input_;
    C2d two_d_{dosio_, screen_, raw_input_};
};

INSTANTIATE_TEST_SUITE_P(Depths, C2dDrawTest, ::testing::Values(8, 16, 32));

TEST_P(C2dDrawTest, AHorizontalLineIsClippedAtBothEnds) {
    two_d_.setActiveRenderColor(9);
    two_d_.drawHLine(-3, 2, 20);
    EXPECT_EQ(picture(9), "........\n"
                          "........\n"
                          ".######.\n"
                          "........\n"
                          "........\n"
                          "........\n");
}

// The clip is rows 1 to 4; a pixel only has to be on the screen.
TEST_P(C2dDrawTest, APixelIsBoundedByTheScreenNotTheClip) {
    two_d_.setActiveRenderColor(9);
    two_d_.plotPixel(0, 0);
    two_d_.plotPixel(7, 5);
    two_d_.plotPixel(8, 0);
    two_d_.plotPixel(-1, 2);
    two_d_.plotPixel(3, 6);
    two_d_.plotPixel(3, -1);
    EXPECT_EQ(picture(9), "#.......\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          ".......#\n");
}

TEST_P(C2dDrawTest, AShallowLineStepsAcross) {
    two_d_.setActiveRenderColor(9);
    two_d_.drawLine(0, 0, 7, 2);
    EXPECT_EQ(picture(9), "##......\n"
                          "..####..\n"
                          "......##\n"
                          "........\n"
                          "........\n"
                          "........\n");
}

// The original left the step to the last pixel, a dot on its own at the line's end.
TEST_P(C2dDrawTest, ALineAlmostLevelStepsHalfway) {
    two_d_.setActiveRenderColor(9);
    two_d_.drawLine(0, 2, 7, 3);
    EXPECT_EQ(picture(9), "........\n"
                          "........\n"
                          "####....\n"
                          "....####\n"
                          "........\n"
                          "........\n");
}

TEST_P(C2dDrawTest, ASteepLineIsDrawnFromItsUpperEndDown) {
    two_d_.setActiveRenderColor(9);
    two_d_.drawLine(2, 5, 1, 0);
    EXPECT_EQ(picture(9), ".#......\n"
                          ".#......\n"
                          ".#......\n"
                          "..#.....\n"
                          "..#.....\n"
                          "..#.....\n");
}

TEST_P(C2dDrawTest, ALineRunningLeftStepsBackAcross) {
    two_d_.setActiveRenderColor(9);
    two_d_.drawLine(7, 0, 5, 1);
    EXPECT_EQ(picture(9), "......##\n"
                          ".....#..\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n");
}

TEST_P(C2dDrawTest, ALineThroughTheClipIsCutAtItsSides) {
    two_d_.setActiveRenderColor(9);
    two_d_.clipLineGlobal(-3, 2, 20, 2);
    two_d_.clipLineGlobal(3, -2, 3, 9);
    EXPECT_EQ(picture(9), "........\n"
                          "...#....\n"
                          ".######.\n"
                          "...#....\n"
                          "...#....\n"
                          "........\n");
}

// The step is where the whole line has it, and not half way along the part that shows.
TEST_P(C2dDrawTest, ALineCutShortKeepsItsSteps) {
    two_d_.setActiveRenderColor(9);
    two_d_.clipLineGlobal(-10, 2, 7, 3);
    two_d_.clipLineGlobal(2, 1, 19, 2);
    EXPECT_EQ(picture(9), "........\n"
                          "..#####.\n"
                          "........\n"
                          ".######.\n"
                          "........\n"
                          "........\n");
}

TEST_P(C2dDrawTest, ALineEndingInTheClipIsDrawnToItsEnd) {
    two_d_.setActiveRenderColor(9);
    two_d_.clipLineGlobal(4, -3, 4, 2);
    EXPECT_EQ(picture(9), "........\n"
                          "....#...\n"
                          "....#...\n"
                          "........\n"
                          "........\n"
                          "........\n");
}

TEST_P(C2dDrawTest, ALineAcrossACornerIsCutAtBothSides) {
    two_d_.setActiveRenderColor(9);
    two_d_.clipAndDrawLine(0, 3, 3, 0, two_d_.getClipRect());
    EXPECT_EQ(picture(9), "........\n"
                          "..#.....\n"
                          ".#......\n"
                          "........\n"
                          "........\n"
                          "........\n");
}

TEST_P(C2dDrawTest, ALineInsideTheBoundsIsDrawnWhole) {
    two_d_.setActiveRenderColor(9);
    two_d_.clipAndDrawLine(0, 0, 7, 0, SClipRect{.left = 0, .top = 0, .right = 7, .bottom = 5});
    EXPECT_EQ(picture(9), "########\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n");
}

// The first passes their corner, its ends past a side each.
TEST_P(C2dDrawTest, ALinePastTheBoundsDrawsNothing) {
    two_d_.setActiveRenderColor(9);
    two_d_.clipLineGlobal(0, 1, 1, 0);
    two_d_.clipLineGlobal(0, 0, 7, 0);
    two_d_.clipLineGlobal(0, 5, 7, 5);
    EXPECT_EQ(picture(9), "........\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n");
}

TEST_P(C2dDrawTest, AHorizontalLineOutsideTheClipDrawsNothing) {
    two_d_.setActiveRenderColor(9);
    two_d_.drawHLine(0, 0, 7);
    two_d_.drawHLine(0, 5, 7);
    two_d_.drawHLine(7, 2, 7);
    EXPECT_EQ(picture(9), "........\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n");
}

TEST_P(C2dDrawTest, AVerticalLineIsClippedAtBothEnds) {
    two_d_.setActiveRenderColor(9);
    two_d_.drawVLine(3, -1, 9);
    two_d_.drawVLine(0, 0, 5);
    two_d_.drawVLine(7, 0, 5);
    EXPECT_EQ(picture(9), "........\n"
                          "...#....\n"
                          "...#....\n"
                          "...#....\n"
                          "...#....\n"
                          "........\n");
}

TEST_P(C2dDrawTest, ARectangleIsItsFourEdges) {
    two_d_.setActiveRenderColor(9);
    two_d_.drawRect(1, 1, 5, 4);
    EXPECT_EQ(picture(9), "........\n"
                          ".#####..\n"
                          ".#...#..\n"
                          ".#...#..\n"
                          ".#####..\n"
                          "........\n");
}

TEST_P(C2dDrawTest, AFilledRectangleIsClippedAndKeepsTheActiveColour) {
    two_d_.setActiveRenderColor(3);
    two_d_.fillRectColor(4, 0, 9, 2, 9);
    EXPECT_EQ(picture(9), "........\n"
                          "....###.\n"
                          "....###.\n"
                          "........\n"
                          "........\n"
                          "........\n");
    EXPECT_EQ(two_d_.getActiveRenderColor(), 3);
}

TEST_P(C2dDrawTest, AFilledRectangleLeftOfTheClipDrawsNothing) {
    two_d_.setActiveRenderColor(3);
    two_d_.fillRectColor(-4, 1, 0, 4, 9);
    EXPECT_EQ(picture(9), "........\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n"
                          "........\n");
    EXPECT_EQ(two_d_.getActiveRenderColor(), 3);
}

TEST_P(C2dDrawTest, TheBorderGoesOnePixelOutsideTheFill) {
    two_d_.setActiveRenderColor(3);
    two_d_.fillRectWithBorder(3, 2, 4, 3, 9, 7);
    EXPECT_EQ(picture(9), "........\n"
                          "........\n"
                          "...##...\n"
                          "...##...\n"
                          "........\n"
                          "........\n");
    EXPECT_EQ(picture(7), "........\n"
                          "..####..\n"
                          "..#..#..\n"
                          "..#..#..\n"
                          "..####..\n"
                          "........\n");
    EXPECT_EQ(two_d_.getActiveRenderColor(), 3);
}

class C2dStateTest : public CPodFixture {
protected:
    NiceMock<MockScreenDevice> screen_;
    NiceMock<MockRawInput> raw_input_;
    C2d two_d_{dosio_, screen_, raw_input_};
};

TEST_F(C2dStateTest, LinesAtADepthWithNoColourTableAreFatal) {
    ON_CALL(screen_, getBitsPerPixel).WillByDefault(Return(24));
    two_d_.setupViewportAndClipping(0, 0, 9, 9);
    EXPECT_THAT([this] { two_d_.drawHLine(0, 0, 3); },
                ThrowsMessage<common::CFatalError>(StrEq("hLine - invalid bitsPerPixel")));
    EXPECT_THAT([this] { two_d_.drawVLine(0, 0, 3); },
                ThrowsMessage<common::CFatalError>(StrEq("vLine - invalid bitsPerPixel")));
    EXPECT_THAT([this] { two_d_.fillRectColor(0, 0, 3, 3, 1); },
                ThrowsMessage<common::CFatalError>(StrEq("hLine - invalid bitsPerPixel")));
}

TEST_F(C2dStateTest, APixelAtADepthWithNoColourTableIsLeftOut) {
    ON_CALL(screen_, getBitsPerPixel).WillByDefault(Return(24));
    ON_CALL(screen_, getWindowWidth).WillByDefault(Return(10));
    ON_CALL(screen_, getWindowHeight).WillByDefault(Return(10));
    EXPECT_CALL(screen_, getColorTable32).Times(0);
    two_d_.plotPixel(1, 1);
}

TEST_F(C2dStateTest, ClearingInputDropsItAll) {
    EXPECT_CALL(raw_input_, clearInput);
    two_d_.clearInputAndWait();
}

TEST_F(C2dStateTest, TheClipProjectionAndViewportCanBePutBack) {
    two_d_.setClipRect({.left = 1, .top = 2, .right = 3, .bottom = 4});
    two_d_.setProjection({.half_width_fixed = 5,
                          .neg_half_height_fixed = 6,
                          .center_x_fixed = 7,
                          .center_y_fixed = 8});
    two_d_.setViewportSize(9, 10);
    EXPECT_EQ(two_d_.getClipRect(), (SClipRect{.left = 1, .top = 2, .right = 3, .bottom = 4}));
    EXPECT_EQ(two_d_.getProjection(), (SProjectionParams{.half_width_fixed = 5,
                                                         .neg_half_height_fixed = 6,
                                                         .center_x_fixed = 7,
                                                         .center_y_fixed = 8}));
    EXPECT_EQ(two_d_.getViewportWidth(), 9);
    EXPECT_EQ(two_d_.getViewportHeight(), 10);
}

} // namespace
} // namespace nocturne::engine
