#include "core/game/automapshapes.h"
#include "engine/2d/2d.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/podfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string>

namespace nocturne::core {
namespace {

using engine::EAutomapShape;
using ::testing::NiceMock;

constexpr int kSize = 9;
constexpr int kCentre = 4;
constexpr int kInk = 1;
constexpr int kHalo = 2;

// Black, red, and a dark grey for halos, on a screen whose clip is all of it.
class CAutomapShapesTest : public engine::CPodFixture {
protected:
    CAutomapShapesTest() {
        givenFile("art\\map.act",
                  engine::makePalette({0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x10, 0x10, 0x10}));
        two_d_.loadPaletteFile("map.act");
        two_d_.setupViewportAndClipping(0, 0, kSize - 1, kSize - 1);
    }

    void draw(EAutomapShape shape, int radius, int ring_halo = 0) {
        drawMarker(two_d_, shape, {.colour = kInk, .halo = kHalo}, kCentre, kCentre, radius,
                   ring_halo, all_);
    }

    // The rows around the centre: '#' for ink, 'o' for the halo, '.' for nothing.
    [[nodiscard]] std::string picture() const {
        std::string rows;
        for (int y = 1; y < kSize - 1; ++y) {
            for (int x = 1; x < kSize - 1; ++x) {
                const auto pixel = static_cast<int>(screen_.pixel(x, y));
                char mark = '.';
                if (pixel == kInk) {
                    mark = '#';
                } else if (pixel == kHalo) {
                    mark = 'o';
                }
                rows += mark;
            }
            rows += '\n';
        }
        return rows;
    }

    const engine::SClipRect all_{.left = 0, .top = 0, .right = kSize - 1, .bottom = kSize - 1};
    engine::CMemoryScreen screen_{kSize, kSize, 8};
    NiceMock<engine::MockRawInput> raw_input_;
    engine::C2d two_d_{dosio_, screen_, raw_input_};
};

TEST_F(CAutomapShapesTest, AColourIsThePalettesNearestAtItsBrightness) {
    EXPECT_EQ(matchColour(two_d_, 0xff0000, 1.0F), kInk);
    EXPECT_EQ(matchColour(two_d_, 0xff0000, 0.0F), 0);
    EXPECT_EQ(matchColour(two_d_, 0x202020, 0.5F), kHalo);
}

TEST_F(CAutomapShapesTest, ADiscIsRoundedRowByRow) {
    draw(EAutomapShape::kDisc, 2);
    EXPECT_EQ(picture(), ".......\n"
                         ".......\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".......\n"
                         ".......\n");
}

TEST_F(CAutomapShapesTest, ARingIsADiscOnAHaloReachingPastIt) {
    draw(EAutomapShape::kRing, 1, 1);
    EXPECT_EQ(picture(), ".......\n"
                         ".......\n"
                         ".ooooo.\n"
                         ".o###o.\n"
                         ".ooooo.\n"
                         ".......\n"
                         ".......\n");
}

TEST_F(CAutomapShapesTest, ADiamondStandsOnItsCorner) {
    draw(EAutomapShape::kDiamond, 2);
    EXPECT_EQ(picture(), ".......\n"
                         "...#...\n"
                         "..###..\n"
                         ".#####.\n"
                         "..###..\n"
                         "...#...\n"
                         ".......\n");
}

TEST_F(CAutomapShapesTest, ABoxFillsItsSquare) {
    draw(EAutomapShape::kBox, 2);
    EXPECT_EQ(picture(), ".......\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".......\n");
}

TEST_F(CAutomapShapesTest, AChestIsABoxWithADarkLidLine) {
    draw(EAutomapShape::kChest, 2);
    EXPECT_EQ(picture(), ".......\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".ooooo.\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".......\n");
}

TEST_F(CAutomapShapesTest, ACrossIsItsBoxsDiagonals) {
    draw(EAutomapShape::kCross, 2);
    EXPECT_EQ(picture(), ".......\n"
                         ".#...#.\n"
                         "..#.#..\n"
                         "...#...\n"
                         "..#.#..\n"
                         ".#...#.\n"
                         ".......\n");
}

TEST_F(CAutomapShapesTest, AShapeIsClippedToTheBounds) {
    drawMarker(two_d_, EAutomapShape::kBox, {.colour = kInk, .halo = kHalo}, kCentre, kCentre, 2, 0,
               {.left = 0, .top = 0, .right = kSize - 1, .bottom = kCentre});
    EXPECT_EQ(picture(), ".......\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".#####.\n"
                         ".......\n"
                         ".......\n"
                         ".......\n");
}

TEST_F(CAutomapShapesTest, OnlyARingReachesPastItsRadius) {
    EXPECT_EQ(getMarkerReach(EAutomapShape::kRing, 7, 3), 10);
    for (const EAutomapShape shape :
         {EAutomapShape::kDisc, EAutomapShape::kDiamond, EAutomapShape::kBox, EAutomapShape::kChest,
          EAutomapShape::kCross}) {
        EXPECT_EQ(getMarkerReach(shape, 7, 3), 7);
    }
}

} // namespace
} // namespace nocturne::core
