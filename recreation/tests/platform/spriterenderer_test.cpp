#include "platform/spriterenderer.h"
#include "tests/mocks/platform/mockspriterenderer.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <optional>
#include <span>
#include <type_traits>

namespace nocturne::platform {
namespace {

TEST(ISpriteRenderer, Interface) {
    static_assert(std::has_virtual_destructor_v<ISpriteRenderer>);
    static_assert(std::is_abstract_v<ISpriteRenderer>);
    static_assert(!std::is_abstract_v<MockSpriteRenderer>);
    static_assert(std::is_same_v<decltype(&ISpriteRenderer::findImage),
                                 std::optional<SSpriteImage> (ISpriteRenderer::*)(std::uint64_t)>);
    using Keep = SSpriteImage (ISpriteRenderer::*)(std::uint64_t, const common::SExtent &,
                                                   std::span<const std::uint32_t>);
    static_assert(std::is_same_v<decltype(&ISpriteRenderer::keepImage), Keep>);
    static_assert(std::is_same_v<decltype(&ISpriteRenderer::keepSmallImage), Keep>);
    static_assert(std::is_same_v<decltype(&ISpriteRenderer::drawSprite),
                                 void (ISpriteRenderer::*)(const SSprite &, const SSpriteImage &)>);
    static_assert(std::is_same_v<decltype(&ISpriteRenderer::drawSolidSprite),
                                 void (ISpriteRenderer::*)(const SSprite &)>);
}

// 8x4 texels drawn twice as large at (10, 20).
struct SCrop {
    SSprite sprite{.x = 10.0F, .y = 20.0F, .width = 16.0F, .height = 8.0F};
    SSpriteImage image{.texture = 3,
                       .left = 100.0F,
                       .top = 50.0F,
                       .width = 8.0F,
                       .height = 4.0F,
                       .texture_width = 256.0F,
                       .texture_height = 256.0F};
};

TEST(CropSprite, OneWithinTheAreaIsLeftWhole) {
    SCrop crop;
    const SCrop before;
    EXPECT_TRUE(cropSprite(crop.sprite, crop.image, {.x = 0, .y = 0, .width = 640, .height = 480}));
    EXPECT_EQ(crop.sprite, before.sprite);
    EXPECT_EQ(crop.image, before.image);
}

TEST(CropSprite, EveryEdgeCutTakesItsTexelsWithIt) {
    SCrop crop;
    // Two pixels off the left, one off the top, six off the right and two off the bottom.
    ASSERT_TRUE(cropSprite(crop.sprite, crop.image, {.x = 12, .y = 21, .width = 8, .height = 5}));
    EXPECT_EQ(crop.sprite, (SSprite{.x = 12.0F, .y = 21.0F, .width = 8.0F, .height = 5.0F}));
    EXPECT_EQ(crop.image, (SSpriteImage{.texture = 3,
                                        .left = 101.0F,
                                        .top = 50.5F,
                                        .width = 4.0F,
                                        .height = 2.5F,
                                        .texture_width = 256.0F,
                                        .texture_height = 256.0F}));
}

TEST(CropSprite, OneOutsideTheAreaIsNotDrawn) {
    SCrop crop;
    EXPECT_FALSE(cropSprite(crop.sprite, crop.image, {.x = 26, .y = 0, .width = 9, .height = 99}));
    EXPECT_FALSE(cropSprite(crop.sprite, crop.image, {.x = 0, .y = 28, .width = 99, .height = 9}));
}

} // namespace
} // namespace nocturne::platform
