#include "common/image/contentkey.h"
#include "common/image/premultiply.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/pixelblend.h"
#include "engine/screendevice.h"
#include "platform/spriterenderer.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::engine {
namespace {

constexpr std::uint32_t kAlphaShift = 24;
constexpr std::uint32_t kWhite = 0xffffff;
constexpr float kColorChannels = 3.0F;

} // namespace

// A blended font's red, green and blue each cover by their own level; a sprite has one alpha, so
// it takes their mean, the levels of a grey sheet.
std::uint32_t CBitFont::getSpritePixel(const SCoverage &coverage, bool sheet_colors) const {
    const float level =
        is_initialized_
            ? (coverage.channel[0] + coverage.channel[1] + coverage.channel[2]) / kColorChannels
            : coverage.amount * static_cast<float>(kMaxLevel);
    const std::uint32_t color = sheet_colors ? coverage.color & kWhite : kWhite;
    return common::premultiply((static_cast<std::uint32_t>(std::lround(level)) << kAlphaShift) |
                               color);
}

platform::SSpriteImage CBitFont::findGlyphImage(platform::ISpriteRenderer &sprites,
                                                std::size_t char_code, float scale,
                                                bool sheet_colors) const {
    const SGlyphSource glyph = getGlyphSource(char_code);
    const std::array parts{static_cast<std::uint32_t>(glyph.position),
                           static_cast<std::uint32_t>(char_widths_[char_code]),
                           static_cast<std::uint32_t>(char_heights_[char_code]),
                           std::bit_cast<std::uint32_t>(scale),
                           static_cast<std::uint32_t>(load_flags_),
                           static_cast<std::uint32_t>(is_initialized_),
                           static_cast<std::uint32_t>(sheet_colors)};
    const std::uint64_t key = common::getContentKey(std::span(parts), glyph.sheet->content_key);
    if (const std::optional<platform::SSpriteImage> kept = sprites.findImage(key)) {
        return *kept;
    }
    const common::SExtent size = getScaledSize(char_code, scale);
    std::vector<std::uint32_t> pixels;
    pixels.reserve(static_cast<std::size_t>(size.width) * static_cast<std::size_t>(size.height));
    for (int y = 0; y < size.height; ++y) {
        for (int x = 0; x < size.width; ++x) {
            pixels.push_back(getSpritePixel(
                measureCoverage(glyph, getPixelArea(char_code, x, y, scale)), sheet_colors));
        }
    }
    return sprites.keepSmallImage(key, size, pixels);
}

bool CBitFont::drawGlyphSprite(std::size_t char_code, const common::SPoint &corner, float scale,
                               int magnified, int color_mode) {
    platform::ISpriteRenderer *const sprites = screen_.getSprites();
    if (sprites == nullptr) {
        return false;
    }
    const common::SExtent size = getScaledSize(char_code, scale);
    // A blank glyph is wide but has no height.
    if (size.height == 0) {
        return true;
    }
    const bool sheet_colors = color_mode == kSheetColors;
    platform::SSpriteImage image = findGlyphImage(*sprites, char_code, scale, sheet_colors);
    const std::uint32_t alpha =
        is_initialized_ ? static_cast<std::uint32_t>(three_d_.getCurrentAlphaValue()) : kMaxLevel;
    const std::uint32_t color = sheet_colors ? kWhite : getSolidColor32(color_mode) & kWhite;
    platform::SSprite sprite{.x = static_cast<float>(corner.x),
                             .y = static_cast<float>(corner.y),
                             .width = static_cast<float>(size.width * magnified),
                             .height = static_cast<float>(size.height * magnified),
                             .color = (alpha << kAlphaShift) | color};
    const SClipRect clip = two_d_.getClipRect();
    if (platform::cropSprite(sprite, image,
                             {.x = clip.left,
                              .y = clip.top,
                              .width = clip.right - clip.left + 1,
                              .height = clip.bottom - clip.top + 1})) {
        sprites->drawSprite(sprite, image);
    }
    return true;
}

} // namespace nocturne::engine
