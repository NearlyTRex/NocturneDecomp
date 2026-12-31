#include "common/image/premultiply.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/engine/bitfontfixture.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/platform/memorysprites.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>

namespace nocturne::engine {
namespace {

using ::testing::ElementsAre;
using ::testing::SizeIs;

constexpr std::uint32_t kWhite = 0xffffffff;
constexpr std::uint32_t kRed = 0xffff0000;
constexpr int kColor = 7;

// The two-glyph font on a screen the hardware renderer draws: '!' is "#." over "##", with a blank
// row the glyph's height leaves out, and '"' is "#+#".
class CBitFontSpritesTest : public CBitFontFixture {
protected:
    CBitFontSpritesTest() {
        rig_.screen.sprites = &sprites_;
        open(rig_);
    }

    platform::CMemorySprites sprites_;
    SRig rig_{*this, 32};
};

TEST_F(CBitFontSpritesTest, AGlyphIsKeptOnceInWhiteAndColouredAsItIsDrawn) {
    EXPECT_EQ(rig_.font.drawText("!!", 1, 2, kColor, CBitFont::kNoShadow), 6);
    ASSERT_THAT(sprites_.kept, SizeIs(1));
    EXPECT_TRUE(sprites_.kept[0].small);
    EXPECT_EQ(sprites_.kept[0].size, (common::SExtent{.width = 2, .height = 2}));
    EXPECT_THAT(sprites_.kept[0].pixels, ElementsAre(kWhite, 0U, kWhite, kWhite));
    ASSERT_THAT(sprites_.drawn, SizeIs(2));
    EXPECT_EQ(sprites_.drawn[1].sprite,
              (platform::SSprite{
                  .x = 4.0F, .y = 2.0F, .width = 2.0F, .height = 2.0F, .color = 0xff070707U}));
    EXPECT_EQ(rig_.screen.pixel(1, 2), 0U);
}

TEST_F(CBitFontSpritesTest, ABlankGlyphMovesThePenAndIsNoSprite) {
    const SFontSheet sheet = makeFontSheet({{".."}, {"#"}}, 1);
    givenFile("art\\blank.raw", sheet.pixels);
    givenFile("art\\blank.act", twoGlyphPalette());
    SRig rig(*this, 32);
    rig.screen.sprites = &sprites_;
    rig.font.openFontFile("blank.raw", sheet.width, sheet.height, 0);
    rig.font.drawText("!\"", 0, 0, kColor, CBitFont::kNoShadow);
    ASSERT_THAT(sprites_.drawn, SizeIs(1));
    EXPECT_EQ(sprites_.drawn[0].sprite.x, 3.0F);
}

TEST_F(CBitFontSpritesTest, TheSheetsOwnColoursAreAnImageOfTheirOwn) {
    rig_.font.drawText("!", 0, 0, CBitFont::kSheetColors, CBitFont::kNoShadow);
    rig_.font.drawText("!", 0, 0, kColor, CBitFont::kNoShadow);
    ASSERT_THAT(sprites_.kept, SizeIs(2));
    EXPECT_THAT(sprites_.kept[0].pixels, ElementsAre(kRed, 0U, kRed, kRed));
    EXPECT_EQ(sprites_.drawn[0].sprite.color, kWhite);
}

TEST_F(CBitFontSpritesTest, AShadowGoesUnderItsGlyph) {
    rig_.font.drawText("!", 0, 0, kColor, 1);
    ASSERT_THAT(sprites_.drawn, SizeIs(2));
    EXPECT_EQ(sprites_.drawn[0].sprite.x, 2.0F);
    EXPECT_EQ(sprites_.drawn[0].sprite.color, 0xff010101U);
    EXPECT_EQ(sprites_.drawn[1].sprite.x, 0.0F);
}

TEST_F(CBitFontSpritesTest, AWholeScaleEnlargesTheOneImage) {
    rig_.font.drawText("!", 0, 0, kColor, CBitFont::kNoShadow, 1);
    rig_.font.drawText("!", 0, 0, kColor, CBitFont::kNoShadow, 3);
    EXPECT_THAT(sprites_.kept, SizeIs(1));
    EXPECT_EQ(sprites_.drawn[1].sprite.width, 6.0F);
    EXPECT_EQ(common::required(sprites_.drawn[1].image).width, 2.0F);
}

// At a half, '!' is one pixel three quarters covered.
TEST_F(CBitFontSpritesTest, AFractionalScaleIsMadeAtThatScale) {
    rig_.font.drawTextScaled("!", 3, 4, kColor, CBitFont::kNoShadow, 0.5F);
    ASSERT_THAT(sprites_.kept, SizeIs(1));
    EXPECT_THAT(sprites_.kept[0].pixels, ElementsAre(common::premultiply(0xbfffffffU)));
    EXPECT_EQ(sprites_.drawn[0].sprite,
              (platform::SSprite{
                  .x = 3.0F, .y = 4.0F, .width = 1.0F, .height = 1.0F, .color = 0xff070707U}));
}

// '+' is half grey, so half covered; '#', all red, covers by the mean of its channels. The font's
// alpha is the renderer's.
TEST_F(CBitFontSpritesTest, ABlendedFontsLevelsAreItsAlpha) {
    rig_.font.setInitializedFlag();
    rig_.three_d.setRenderAlpha(0x4000);
    rig_.font.drawText("\"", 0, 0, kColor, CBitFont::kNoShadow);
    ASSERT_THAT(sprites_.kept, SizeIs(1));
    EXPECT_THAT(sprites_.kept[0].pixels, ElementsAre(0x55555555U, 0x80808080U, 0x55555555U));
    EXPECT_EQ(sprites_.drawn[0].sprite.color, 0x40070707U);
}

TEST_F(CBitFontSpritesTest, AReadyFontsGlyphIsCutToTheClip) {
    rig_.font.setFontReady(1);
    rig_.two_d.setupViewportAndClipping(1, 1, 8, 8);
    rig_.font.drawText("!", 0, 0, kColor, CBitFont::kNoShadow);
    ASSERT_THAT(sprites_.drawn, SizeIs(1));
    EXPECT_EQ(sprites_.drawn[0].sprite.x, 1.0F);
    EXPECT_EQ(sprites_.drawn[0].sprite.width, 1.0F);
    EXPECT_EQ(common::required(sprites_.drawn[0].image).left, 1.0F);
    rig_.font.drawTextScaled("!", 9, 0, kColor, CBitFont::kNoShadow, 0.5F);
    EXPECT_THAT(sprites_.drawn, SizeIs(1));
}

} // namespace
} // namespace nocturne::engine
