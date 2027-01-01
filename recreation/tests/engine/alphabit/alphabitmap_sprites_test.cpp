#include "common/image/premultiply.h"
#include "engine/3d/3d.h"
#include "engine/alphabit/alphabitmap.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/engine/alphabitmapfixture.h"
#include "tests/mocks/platform/memorysprites.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <string>
#include <type_traits>

namespace nocturne::engine {
namespace {

using ::testing::ElementsAre;
using ::testing::SizeIs;

// A bitmap on a 4x2 screen the hardware renderer draws. Entry i of its palette is (i, 2i, 3i).
class CAlphaBitmapSpritesTest : public CAlphaBitmapFixture {
protected:
    CAlphaBitmapSpritesTest() {
        screen_.sprites = &sprites_;
        givenImage("pic", std::string("\x01\x02", 2));
        givenFile("art\\pic.opa", std::string("\xff\x80", 2));
        bitmap_.load("pic", 2, 1);
    }

    platform::CMemorySprites sprites_;
};

TEST_F(CAlphaBitmapSpritesTest, TheContentKeyFollowsTheContents) {
    static_assert(
        std::is_same_v<decltype(&CAlphaBitmap::getContentKey), std::uint64_t (CAlphaBitmap::*)()>);
    const std::uint64_t key = bitmap_.getContentKey();
    EXPECT_EQ(bitmap_.getContentKey(), key);
    CAlphaBitmap same(dosio_, screen_, special_);
    same.load("pic", 2, 1);
    EXPECT_EQ(same.getContentKey(), key);
    bitmap_.scale(4, 2);
    EXPECT_NE(bitmap_.getContentKey(), key);
    bitmap_.free();
    EXPECT_NE(bitmap_.getContentKey(), key);
}

TEST_F(CAlphaBitmapSpritesTest, TheImageIsKeptOnceInItsColoursScaledByItsOpacity) {
    bitmap_.display(1, 0, kFullAlpha);
    bitmap_.display(1, 1, kFullAlpha);
    ASSERT_THAT(sprites_.kept, SizeIs(1));
    EXPECT_EQ(sprites_.kept[0].size, (common::SExtent{.width = 2, .height = 1}));
    EXPECT_FALSE(sprites_.kept[0].small);
    EXPECT_THAT(sprites_.kept[0].pixels,
                ElementsAre(0xff010203U, common::premultiply(0x80020406U)));
    ASSERT_THAT(sprites_.drawn, SizeIs(2));
    EXPECT_EQ(sprites_.drawn[1].sprite,
              (platform::SSprite{.x = 1.0F, .y = 1.0F, .width = 2.0F, .height = 1.0F}));
    EXPECT_EQ(screen_.pixel(1, 0), 0U);
}

TEST_F(CAlphaBitmapSpritesTest, TheGlobalAlphaIsTheSpritesHeldToAByte) {
    bitmap_.display(0, 0, 0x4000);
    bitmap_.display(0, 0, 0x20000);
    bitmap_.display(0, 0, -1);
    ASSERT_THAT(sprites_.drawn, SizeIs(3));
    EXPECT_EQ(sprites_.drawn[0].sprite.color, 0x40ffffffU);
    EXPECT_EQ(sprites_.drawn[1].sprite.color, 0xffffffffU);
    EXPECT_EQ(sprites_.drawn[2].sprite.color, 0x00ffffffU);
}

TEST_F(CAlphaBitmapSpritesTest, WhileBlendingAddsTheSpriteIsAdded) {
    three_d_.setBlendMode(C3d::kAdditiveBlend);
    bitmap_.display(0, 0, kFullAlpha);
    three_d_.setBlendMode(C3d::kMixedBlend);
    bitmap_.display(0, 0, kFullAlpha);
    ASSERT_THAT(sprites_.drawn, SizeIs(2));
    EXPECT_EQ(sprites_.drawn[0].sprite.blend, platform::ESpriteBlend::Add);
    EXPECT_EQ(sprites_.drawn[1].sprite.blend, platform::ESpriteBlend::Over);
}

TEST_F(CAlphaBitmapSpritesTest, ScaledTheRendererEnlargesItInTheFilterAsked) {
    bitmap_.displayScaled(0, 0, 4, 2, kFullAlpha, EBitmapFilter::Smooth);
    bitmap_.displayScaled(0, 0, 4, 2, kFullAlpha, EBitmapFilter::Nearest);
    ASSERT_THAT(sprites_.drawn, SizeIs(2));
    EXPECT_EQ(sprites_.drawn[0].sprite.filter, platform::ESpriteFilter::Linear);
    EXPECT_EQ(sprites_.drawn[0].sprite.width, 4.0F);
    EXPECT_EQ(common::required(sprites_.drawn[0].image).width, 2.0F);
    EXPECT_EQ(sprites_.drawn[1].sprite.filter, platform::ESpriteFilter::Nearest);
}

TEST_F(CAlphaBitmapSpritesTest, OnlyThePartWithinTheBoundsIsDrawn) {
    bitmap_.displayScaledWithin(-2, 0, 4, 2, kFullAlpha, EBitmapFilter::Nearest,
                                {.left = 0, .top = 0, .right = 4, .bottom = 1});
    ASSERT_THAT(sprites_.drawn, SizeIs(1));
    EXPECT_EQ(sprites_.drawn[0].sprite,
              (platform::SSprite{.x = 0.0F, .y = 0.0F, .width = 2.0F, .height = 1.0F}));
    const platform::SSpriteImage &shown = common::required(sprites_.drawn[0].image);
    EXPECT_EQ(shown.left, 1.0F);
    EXPECT_EQ(shown.width, 1.0F);
    bitmap_.display(4, 0, kFullAlpha);
    EXPECT_THAT(sprites_.drawn, SizeIs(1));
}

} // namespace
} // namespace nocturne::engine
