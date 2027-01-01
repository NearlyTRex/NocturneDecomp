#include "platform/gl/gldevice.h"
#include "platform/gl/glsprites.h"
#include "tests/platform/gl/glrenderer_fixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <type_traits>
#include <vector>

namespace nocturne::platform::gl {
namespace {

using ::testing::ElementsAre;
using ::testing::NiceMock;

constexpr int kSide = 64;

// A device whose target holds a cleared frame, as the front end leaves it before its 2D.
struct SSpriteFixture {
    SSpriteFixture() {
        EXPECT_TRUE(device.setMode(kSide, kSide, 32, scanlines));
        device.clearColor();
        gl.clear();
    }

    SSpriteImage keep(std::uint64_t key, int width = 2, int height = 2) {
        return sprites.keepImage(key, {.width = width, .height = height}, texels(width, height));
    }
    SSpriteImage keepSmall(std::uint64_t key, int width = 2, int height = 2) {
        return sprites.keepSmallImage(key, {.width = width, .height = height},
                                      texels(width, height));
    }
    static std::vector<std::uint32_t> texels(int width, int height) {
        return std::vector<std::uint32_t>(static_cast<std::size_t>(width) *
                                          static_cast<std::size_t>(height));
    }
    // What the flush after the sprites drew, in indices a draw.
    std::vector<std::size_t> draws() {
        device.flush();
        return drawnIndexCounts(gl);
    }

    CGlRecorder gl;
    NiceMock<MockGlFramePresenter> presenter;
    CNullLog log;
    CGlDevice device{gl.getApi(), presenter, log};
    std::vector<void *> scanlines = std::vector<void *>(kSide);
    CGlSprites &sprites = device.getSprites();
};

constexpr SSprite kSprite{.x = 8.0F, .y = 4.0F, .width = 16.0F, .height = 12.0F};
constexpr std::size_t kQuadIndices = 6;

TEST(CGlSprites, Interface) {
    static_assert(std::is_base_of_v<ISpriteRenderer, CGlSprites>);
    static_assert(!std::is_copy_constructible_v<CGlSprites>);
    static_assert(std::is_same_v<decltype(&CGlSprites::endRun), void (CGlSprites::*)()>);
    static_assert(std::is_same_v<decltype(&CGlSprites::release), void (CGlSprites::*)()>);
}

TEST(CGlSprites, AnImageIsFoundByItsKeyOnceKept) {
    SSpriteFixture f;
    EXPECT_EQ(f.sprites.findImage(7), std::nullopt);
    const SSpriteImage image = f.keep(7, 4, 3);
    EXPECT_EQ(image.width, 4.0F);
    EXPECT_EQ(image.height, 3.0F);
    EXPECT_EQ(image.texture_width, 4.0F);
    EXPECT_EQ(f.sprites.findImage(7), image);
    EXPECT_EQ(f.sprites.findImage(8), std::nullopt);
    ASSERT_EQ(f.gl.count("TexImage2D"), 1U);
    EXPECT_EQ(f.gl.getCalls("TexImage2D")[0],
              glCall("TexImage2D", GL_TEXTURE_2D, 0, GL_RGBA8, 4, 3, 0, GL_BGRA, GL_UNSIGNED_BYTE));
}

// Left at the default of a thousand levels, a sampler finds the texture incomplete.
TEST(CGlSprites, AnImagesTextureIsSaidToHaveOneLevel) {
    SSpriteFixture f;
    f.keep(1);
    EXPECT_THAT(
        f.gl.getCalls("TexParameteri"),
        ::testing::IsSupersetOf({glCall("TexParameteri", GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0),
                                 glCall("TexParameteri", GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0)}));
}

TEST(CGlSprites, ASpriteIsAQuadOfItsImageInItsColourScaledByAlpha) {
    SSpriteFixture f;
    SSpriteImage image = f.keep(1, 8, 4);
    image.left = 2.0F;
    image.width = 4.0F;
    f.gl.clear();
    SSprite sprite = kSprite;
    sprite.color = 0x80ffffffU;
    f.sprites.drawSprite(sprite, image);
    EXPECT_THAT(f.draws(), ElementsAre(kQuadIndices));
    const std::vector<SHardwareVertex> corners = uploadedVertices(f.gl);
    ASSERT_EQ(corners.size(), 4U);
    EXPECT_THAT(corners[0].position, ElementsAre(8.0F, 4.0F, 0.0F, 1.0F));
    EXPECT_THAT(corners[2].position, ElementsAre(24.0F, 16.0F, 0.0F, 1.0F));
    EXPECT_THAT(corners[0].uv, ElementsAre(0.25F, 0.0F));
    EXPECT_THAT(corners[1].uv, ElementsAre(0.75F, 0.0F));
    EXPECT_THAT(corners[3].uv, ElementsAre(0.25F, 1.0F));
    EXPECT_THAT(corners[0].diffuse, ::testing::Each(0x80));
}

// The strip's corners round from the top left, x then y.
std::vector<std::array<float, 2>> lineCorners(SSpriteFixture &f, const SSpriteLine &line) {
    f.gl.clear();
    f.sprites.drawLine(line);
    f.device.flush();
    std::vector<std::array<float, 2>> corners;
    for (const SHardwareVertex &vertex : uploadedVertices(f.gl)) {
        corners.push_back({vertex.position[0], vertex.position[1]});
    }
    return corners;
}

using SCorners = std::vector<std::array<float, 2>>;

TEST(CGlSprites, AShallowLineIsAStripAPixelHighThroughItsEndPixels) {
    SSpriteFixture f;
    const SCorners expected{{2.0F, 4.75F}, {7.0F, 7.25F}, {7.0F, 8.25F}, {2.0F, 5.75F}};
    EXPECT_EQ(lineCorners(f, {.x1 = 2, .y1 = 5, .x2 = 6, .y2 = 7}), expected);
    EXPECT_EQ(lineCorners(f, {.x1 = 6, .y1 = 7, .x2 = 2, .y2 = 5}), expected);
}

TEST(CGlSprites, ASteepLineIsAStripAPixelWideThroughItsEndPixels) {
    SSpriteFixture f;
    const SCorners expected{{5.25F, 2.0F}, {6.25F, 2.0F}, {3.75F, 7.0F}, {2.75F, 7.0F}};
    EXPECT_EQ(lineCorners(f, {.x1 = 5, .y1 = 2, .x2 = 3, .y2 = 6}), expected);
    EXPECT_EQ(lineCorners(f, {.x1 = 3, .y1 = 6, .x2 = 5, .y2 = 2}), expected);
}

// The strip keeps the whole line's slope, whichever way the line was given.
TEST(CGlSprites, ALineCutShortKeepsItsPlace) {
    SSpriteFixture f;
    const SCorners shallow{{3.0F, 5.25F}, {5.0F, 6.25F}, {5.0F, 7.25F}, {3.0F, 6.25F}};
    EXPECT_EQ(lineCorners(
                  f, {.x1 = 2, .y1 = 5, .x2 = 6, .y2 = 7, .left_out_first = 1, .left_out_last = 2}),
              shallow);
    EXPECT_EQ(lineCorners(
                  f, {.x1 = 6, .y1 = 7, .x2 = 2, .y2 = 5, .left_out_first = 2, .left_out_last = 1}),
              shallow);
    EXPECT_EQ(lineCorners(
                  f, {.x1 = 5, .y1 = 2, .x2 = 3, .y2 = 6, .left_out_first = 1, .left_out_last = 2}),
              (SCorners{{4.75F, 3.0F}, {5.75F, 3.0F}, {4.75F, 5.0F}, {3.75F, 5.0F}}));
}

TEST(CGlSprites, ALineOfOnePixelIsThatPixel) {
    SSpriteFixture f;
    EXPECT_EQ(lineCorners(f, {.x1 = 3, .y1 = 4, .x2 = 3, .y2 = 4}),
              (SCorners{{3.0F, 4.0F}, {4.0F, 4.0F}, {4.0F, 5.0F}, {3.0F, 5.0F}}));
}

TEST(CGlSprites, LinesAndPlainSpritesAreOneDraw) {
    SSpriteFixture f;
    f.sprites.drawSolidSprite(kSprite);
    f.sprites.drawLine({.x1 = 1, .y1 = 1, .x2 = 9, .y2 = 3, .color = 0xff102030});
    EXPECT_THAT(f.draws(), ElementsAre(kQuadIndices * 2));
}

TEST(CGlSprites, SpritesOfOneKindAreOneDraw) {
    SSpriteFixture f;
    const SSpriteImage first = f.keepSmall(1);
    const SSpriteImage second = f.keepSmall(2);
    f.gl.clear();
    f.sprites.drawSprite(kSprite, first);
    f.sprites.drawSprite(kSprite, second);
    EXPECT_THAT(f.draws(), ElementsAre(kQuadIndices * 2));
}

TEST(CGlSprites, AnotherTextureBlendOrFilterIsAnotherDraw) {
    SSpriteFixture f;
    const SSpriteImage image = f.keep(1);
    f.gl.clear();
    SSprite sprite = kSprite;
    f.sprites.drawSprite(sprite, image);
    sprite.blend = ESpriteBlend::Add;
    f.sprites.drawSprite(sprite, image);
    sprite.filter = ESpriteFilter::Linear;
    f.sprites.drawSprite(sprite, image);
    f.sprites.drawSolidSprite(sprite);
    EXPECT_THAT(f.draws(), ElementsAre(kQuadIndices, kQuadIndices, kQuadIndices, kQuadIndices));
    EXPECT_THAT(f.gl.getCalls("BlendFunc"),
                ElementsAre(glCall("BlendFunc", GL_ONE, GL_ONE_MINUS_SRC_ALPHA),
                            glCall("BlendFunc", GL_ONE, GL_ONE),
                            glCall("BlendFunc", GL_ONE, GL_ONE),
                            glCall("BlendFunc", GL_ONE, GL_ONE)));
}

// The renderer's own draw between them stated a state of its own.
TEST(CGlSprites, ARunEndedStatesItselfAgain) {
    SSpriteFixture f;
    f.sprites.drawSolidSprite(kSprite);
    f.sprites.endRun();
    f.sprites.drawSolidSprite(kSprite);
    EXPECT_THAT(f.draws(), ElementsAre(kQuadIndices, kQuadIndices));
}

// What waits in the batch would draw with the new image's texture otherwise.
TEST(CGlSprites, KeepingAnImageLandsWhatWaitsFirst) {
    SSpriteFixture f;
    f.sprites.drawSolidSprite(kSprite);
    f.gl.clear();
    f.keep(1);
    EXPECT_THAT(drawnIndexCounts(f.gl), ElementsAre(kQuadIndices));
    EXPECT_EQ(f.gl.getCalls().back().name, "TexParameteri");
    f.sprites.drawSolidSprite(kSprite);
    f.gl.clear();
    f.keepSmall(2);
    EXPECT_THAT(drawnIndexCounts(f.gl), ElementsAre(kQuadIndices));
}

TEST(CGlSprites, SmallImagesShareATextureWithAGapBetween) {
    SSpriteFixture f;
    const SSpriteImage first = f.keepSmall(1, 10, 5);
    const SSpriteImage second = f.keepSmall(2, 10, 5);
    EXPECT_EQ(first.texture, second.texture);
    EXPECT_EQ(second.left, 11.0F);
    EXPECT_EQ(second.top, 0.0F);
    EXPECT_EQ(second.texture_width, static_cast<float>(CGlSprites::kSheetSide));
    EXPECT_EQ(f.gl.count("GenTextures"), 1U);
    EXPECT_EQ(f.gl.getCalls("TexSubImage2D")[1],
              glCall("TexSubImage2D", GL_TEXTURE_2D, 0, 11, 0, 10, 5, GL_BGRA, GL_UNSIGNED_BYTE));
}

TEST(CGlSprites, AFullRowStartsAnotherAndAFullSheetStartsAgain) {
    SSpriteFixture f;
    constexpr int kWide = 1500;
    constexpr int kTall = 1000;
    EXPECT_EQ(f.keepSmall(1, kWide, kTall).top, 0.0F);
    const SSpriteImage below = f.keepSmall(2, kWide, kTall);
    EXPECT_EQ(below.left, 0.0F);
    EXPECT_EQ(below.top, 1001.0F);
    const SSpriteImage picture = f.keep(3);
    const SSpriteImage again = f.keepSmall(4, kWide, kTall);
    EXPECT_EQ(again.top, 0.0F);
    EXPECT_EQ(again.texture, below.texture);
    EXPECT_EQ(f.sprites.findImage(1), std::nullopt);
    EXPECT_EQ(f.sprites.findImage(2), std::nullopt);
    EXPECT_EQ(f.sprites.findImage(3), picture);
    EXPECT_EQ(f.sprites.findImage(4), again);
}

TEST(CGlSprites, ASmallImageLargerThanTheSheetIsAPicture) {
    SSpriteFixture f;
    constexpr int kLarge = CGlSprites::kSheetSide + 1;
    EXPECT_EQ(f.keepSmall(1, kLarge, 1).texture_width, static_cast<float>(kLarge));
    EXPECT_EQ(f.keepSmall(2, 1, kLarge).texture_height, static_cast<float>(kLarge));
    EXPECT_EQ(f.gl.count("TexSubImage2D"), 0U);
}

TEST(CGlSprites, PastTheirCapacityThePictureLongestUndrawnGoes) {
    SSpriteFixture f;
    f.keepSmall(1000);
    std::vector<GLuint> textures;
    textures.reserve(CGlSprites::kPictureCapacity);
    for (std::uint64_t key = 0; key < CGlSprites::kPictureCapacity; ++key) {
        textures.push_back(f.keep(key).texture);
    }
    EXPECT_TRUE(f.sprites.findImage(0).has_value());
    f.gl.clear();
    f.keep(500);
    EXPECT_THAT(f.gl.getCalls("DeleteTextures"),
                ElementsAre(glCall("DeleteTextures", 1, textures[1])));
    EXPECT_EQ(f.sprites.findImage(1), std::nullopt);
    EXPECT_TRUE(f.sprites.findImage(0).has_value());
    EXPECT_TRUE(f.sprites.findImage(1000).has_value());
}

TEST(CGlSprites, ANewModesImagesStartAgain) {
    SSpriteFixture f;
    f.keep(1);
    f.keepSmall(2);
    f.gl.clear();
    ASSERT_TRUE(f.device.setMode(kSide, kSide, 32, f.scanlines));
    EXPECT_TRUE(f.sprites.findImage(1).has_value());
    std::vector<void *> taller(static_cast<std::size_t>(kSide) * 2);
    ASSERT_TRUE(f.device.setMode(kSide, kSide * 2, 32, taller));
    EXPECT_EQ(f.sprites.findImage(1), std::nullopt);
    EXPECT_EQ(f.sprites.findImage(2), std::nullopt);
}

TEST(CGlSprites, AFullBatchIsDrawnBeforeTheNextSprite) {
    SSpriteFixture f;
    const std::size_t quads = CGlDevice::kBatchVertices / 4;
    for (std::size_t i = 0; i < quads; ++i) {
        f.sprites.drawSolidSprite(kSprite);
    }
    EXPECT_EQ(f.gl.count("DrawElements"), 1U);
    std::size_t indices = 0;
    for (const std::size_t count : f.draws()) {
        indices += count;
    }
    EXPECT_EQ(indices, quads * kQuadIndices);
}

} // namespace
} // namespace nocturne::platform::gl
