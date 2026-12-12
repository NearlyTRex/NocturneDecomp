#include "core/game/automaptext.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/font/font.h"
#include "engine/light/light.h"
#include "engine/matrix/matrix.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/podfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

using engine::EAutomapShape;
using engine::EAutomapSwatch;
using ::testing::NiceMock;

constexpr int kWidth = 200;
constexpr int kHeight = 150;
// Glyphs '!' to 'Z', each a solid block 2 across and 5 tall.
constexpr int kSheetWidth = 0x100;
constexpr int kGlyphWidth = 2;
constexpr int kGlyphHeight = 5;
constexpr int kSheetHeight = kGlyphHeight + 2;
constexpr int kMargin = 2;
constexpr int kPadding = 3;

// The palette's entries the text and the swatches are drawn in.
constexpr int kText = 1;
constexpr int kFaded = 2;
constexpr int kHalo = 3;
constexpr std::array<int, 8> kSwatches{4, 5, 6, 7, 8, 9, 10, 11};

std::string palette() {
    return engine::makePalette({0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0xff, 0x00,
                                0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff,
                                0xff, 0x00, 0xff, 0x80, 0x80, 0x80, 0x80, 0x00, 0x00,
                                0x00, 0x80, 0x00, 0x00, 0x00, 0x80, 0xff, 0xff, 0xff});
}

// Every kind of swatch, each in a colour of its own: the player's, an item's, a chest's, the four
// doors' and a class's marker.
engine::SAutomapLook look() {
    engine::SAutomapLook look{.margin = kMargin,
                              .halo_colour = 0x0000ff,
                              .halo_radius = 3,
                              .player_colour = 0xffff00,
                              .player_radius = 1,
                              .core_colour = 0,
                              .core_radius = 1};
    look.ring_halo = 1;
    look.pickups = {
        .item_colour = 0x00ffff, .item_radius = 1, .chest_colour = 0xff00ff, .chest_radius = 1};
    look.doors = {.radius = 1,
                  .open_colour = 0x808080,
                  .free_colour = 0x800000,
                  .one_way_colour = 0x008000,
                  .locked_colour = 0x000080};
    look.markers = {
        {.class_name = "CHero", .shape = EAutomapShape::kDisc, .colour = 0xffffff, .radius = 1}};
    look.text = {.colour = 0xff0000,
                 .faded_colour = 0x00ff00,
                 .padding = kPadding,
                 .swatch_gap = 1,
                 .item_gap = 2,
                 .control_gap = 4};
    look.legend = {{.label = "A", .swatch = EAutomapSwatch::kPlayer, .class_name = {}},
                   {.label = "B", .swatch = EAutomapSwatch::kItem, .class_name = {}},
                   {.label = "C", .swatch = EAutomapSwatch::kChest, .class_name = {}},
                   {.label = "D", .swatch = EAutomapSwatch::kDoorOpen, .class_name = {}},
                   {.label = "E", .swatch = EAutomapSwatch::kDoorFree, .class_name = {}},
                   {.label = "F", .swatch = EAutomapSwatch::kDoorOneWay, .class_name = {}},
                   {.label = "G", .swatch = EAutomapSwatch::kDoorLocked, .class_name = {}},
                   {.label = "H", .swatch = EAutomapSwatch::kMarker, .class_name = "CHero"}};
    return look;
}

class CAutomapOverlayTest : public engine::CPodFixture {
protected:
    CAutomapOverlayTest() {
        givenFile("art\\map.act", palette());
        givenFile("art\\font.act", palette());
        givenFile("art\\font.raw", engine::makeBlockFontSheet(kSheetWidth, kSheetHeight, 'Z',
                                                              kGlyphWidth, kGlyphHeight));
        two_d_.loadPaletteFile("map.act");
        two_d_.setupViewportAndClipping(0, 0, kWidth - 1, kHeight - 1);
        font_.openFontFile("font.raw", kSheetWidth, kSheetHeight, 0);
        text_.font = &font_;
        text_.legend = {"A", "B", "C", "D", "E", "F", "G", "H"};
    }

    [[nodiscard]] int lineHeight() const {
        return font_.getCharHeightScaled('X', 1.0F);
    }

    // How many pixels between the rows are the colour.
    [[nodiscard]] int count(int colour, int top, int bottom) const {
        int found = 0;
        for (int y = top; y < bottom; ++y) {
            for (int x = 0; x < kWidth; ++x) {
                found += std::cmp_equal(screen_.pixel(x, y), colour) ? 1 : 0;
            }
        }
        return found;
    }

    engine::CMemoryScreen screen_{kWidth, kHeight, 8};
    NiceMock<engine::MockRawInput> raw_input_;
    engine::C2d two_d_{dosio_, screen_, raw_input_};
    engine::CLight light_;
    engine::CMatrix matrix_{two_d_, light_};
    engine::C3d three_d_{matrix_};
    engine::CFontColors colors_;
    engine::CBitFont font_{dosio_, screen_, two_d_, three_d_, colors_};
    engine::SAutomapLook look_ = look();
    SAutomapText text_;
};

TEST_F(CAutomapOverlayTest, WithoutAFontTheBandsAreTheMarginAndNothingDraws) {
    const SAutomapText none{.font = nullptr, .place = {}, .complete = {}, .legend = {}, .help = {}};
    const CAutomapOverlay overlay(two_d_, look_, none, kWidth, kHeight);
    EXPECT_EQ(overlay.getTopBand(), kMargin);
    EXPECT_EQ(overlay.getBottomBand(), kMargin);
    overlay.draw("MAP", true, kHeight - kMargin);
    EXPECT_EQ(count(0, 0, kHeight), kWidth * kHeight);
}

// The ring of the player's swatch reaches 2, as tall as a row of text with its middle row.
TEST_F(CAutomapOverlayTest, TheTopBandFitsTheTallerOfTheHeadingAndTheKey) {
    const CAutomapOverlay overlay(two_d_, look_, text_, kWidth, kHeight);
    EXPECT_EQ(overlay.getTopBand(), std::max(lineHeight(), 5) + (kPadding * 2));
    look_.player_radius = 10;
    const CAutomapOverlay tall(two_d_, look_, text_, kWidth, kHeight);
    EXPECT_EQ(tall.getTopBand(), 23 + (kPadding * 2));
}

TEST_F(CAutomapOverlayTest, AKeyTooWideForItsRowWrapsAndItsBandGrows) {
    const CAutomapOverlay wide(two_d_, look_, text_, kWidth, kHeight);
    const CAutomapOverlay narrow(two_d_, look_, text_, 20, kHeight);
    EXPECT_GT(narrow.getTopBand(), wide.getTopBand());
}

TEST_F(CAutomapOverlayTest, TheBottomBandFitsTheHelpLinesRowsOrIsTheMargin) {
    const CAutomapOverlay none(two_d_, look_, text_, kWidth, kHeight);
    EXPECT_EQ(none.getBottomBand(), kMargin);
    text_.help = {{.label = "PAN ", .names = {"W"}}};
    const CAutomapOverlay one(two_d_, look_, text_, kWidth, kHeight);
    EXPECT_EQ(one.getBottomBand(), lineHeight() + (kPadding * 2));
    text_.help = {{.label = "PAN ", .names = {"W"}}, {.label = "ZOOM ", .names = {"Q", "E"}}};
    const CAutomapOverlay two(two_d_, look_, text_, 30, kHeight);
    EXPECT_EQ(two.getBottomBand(), (lineHeight() * 2) + (kPadding * 2));
}

TEST_F(CAutomapOverlayTest, TheHeadingIsDrawnInTheTopBandInTheTextsColour) {
    const CAutomapOverlay overlay(two_d_, look_, text_, kWidth, kHeight);
    overlay.draw("MAP", false, kHeight - kMargin);
    EXPECT_GT(count(kText, 0, overlay.getTopBand()), 0);
    EXPECT_EQ(count(kText, overlay.getTopBand(), kHeight), 0);
    for (const int swatch : kSwatches) {
        EXPECT_EQ(count(swatch, 0, kHeight), 0) << swatch;
    }
}

TEST_F(CAutomapOverlayTest, TheKeyDrawsEachSwatchInItsOwnColourBesideItsLabel) {
    const CAutomapOverlay overlay(two_d_, look_, text_, kWidth, kHeight);
    overlay.draw("MAP", true, kHeight - kMargin);
    const int top = overlay.getTopBand();
    for (const int swatch : kSwatches) {
        EXPECT_GT(count(swatch, 0, top), 0) << swatch;
    }
    EXPECT_GT(count(kHalo, 0, top), 0);
    EXPECT_GT(count(kText, 0, top), 0);
    EXPECT_EQ(count(kText, top, kHeight), 0);
}

TEST_F(CAutomapOverlayTest, TheHelpLinesNamesStandOutFromItsLabelsInTheBottomBand) {
    text_.help = {{.label = "PAN ", .names = {"W", "S"}}};
    const CAutomapOverlay overlay(two_d_, look_, text_, kWidth, kHeight);
    const int top = kHeight - overlay.getBottomBand();
    overlay.draw("MAP", false, top);
    EXPECT_GT(count(kText, top, kHeight), 0);
    EXPECT_GT(count(kFaded, top, kHeight), 0);
    EXPECT_EQ(count(kFaded, 0, top), 0);
}

} // namespace
} // namespace nocturne::core
