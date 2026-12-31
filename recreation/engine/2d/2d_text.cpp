#include "common/image/contentkey.h"
#include "common/video/presentation.h"
#include "engine/2d/2d.h"
#include "engine/screendevice.h"
#include "platform/spriterenderer.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::engine {
namespace {

constexpr int kLineHeight = 11;
constexpr unsigned char kFirstPrintable = 0x20;
constexpr unsigned char kNewline = '\n';
// The palette index of the font's set pixels; the rest are index 0.
constexpr std::uint8_t kFontInk = 0xf8;
constexpr std::uint32_t kOpaque = 0xff000000;

// Each row's pixels, then the column after them cleared to 0 when clear_after is set.
template <typename TPixel, typename TColor>
void drawGlyph(std::span<void *> rows, const SFontGlyph &glyph, int x, int y, bool clear_after,
               TColor color_of) {
    for (std::size_t row = 0; row < SFontGlyph::kRows; ++row) {
        auto *pixels = static_cast<TPixel *>(rows[static_cast<std::size_t>(y) + row]) + x;
        const unsigned bits = glyph.rows.at(row);
        for (int column = 0; std::cmp_less(column, glyph.width); ++column) {
            const bool ink = ((bits >> static_cast<unsigned>(glyph.width - 1 - column)) & 1U) != 0;
            pixels[column] = color_of(ink ? kFontInk : std::uint8_t{0});
        }
        if (clear_after) {
            pixels[glyph.width] = 0;
        }
    }
}

// The glyph's set pixels in ink, each a scale x scale block, its other pixels left as they are.
template <typename TPixel>
void drawMaskedGlyph(std::span<void *> rows, const SFontGlyph &glyph, int x, int y, int scale,
                     TPixel ink) {
    const auto step = static_cast<std::size_t>(scale);
    for (std::size_t row = 0; row < SFontGlyph::kRows * step; ++row) {
        auto *pixels = static_cast<TPixel *>(rows[static_cast<std::size_t>(y) + row]) + x;
        const unsigned bits = glyph.rows.at(row / step);
        for (int column = 0; column < glyph.width * scale; ++column) {
            const int bit = glyph.width - 1 - (column / scale);
            if (((bits >> static_cast<unsigned>(bit)) & 1U) != 0) {
                pixels[column] = ink;
            }
        }
    }
}

} // namespace

bool C2d::drawCellSprite(const SFontGlyph &glyph, const common::SPoint &corner,
                         const SCellColors &colors, int scale) {
    platform::ISpriteRenderer *const sprites = screen_.getSprites();
    if (sprites == nullptr) {
        return false;
    }
    const common::SExtent size{.width = glyph.width + (colors.after ? 1 : 0),
                               .height = static_cast<int>(SFontGlyph::kRows)};
    std::vector<std::uint32_t> pixels;
    pixels.reserve(static_cast<std::size_t>(size.width) * SFontGlyph::kRows);
    for (const std::uint16_t bits : glyph.rows) {
        for (int bit = glyph.width - 1; bit >= 0; --bit) {
            const bool ink = ((unsigned{bits} >> static_cast<unsigned>(bit)) & 1U) != 0;
            pixels.push_back(ink ? colors.ink : colors.paper);
        }
        if (colors.after) {
            pixels.push_back(*colors.after);
        }
    }
    const std::uint64_t key = common::getContentKey(std::span(std::as_const(pixels)));
    std::optional<platform::SSpriteImage> image = sprites->findImage(key);
    if (!image) {
        image = sprites->keepSmallImage(key, size, pixels);
    }
    sprites->drawSprite({.x = static_cast<float>(corner.x),
                         .y = static_cast<float>(corner.y),
                         .width = static_cast<float>(size.width * scale),
                         .height = static_cast<float>(size.height * scale)},
                        *image);
    return true;
}

// The hardware renderer draws its cell as a small image (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x00401610
int C2d::drawCharacter(unsigned char char_code, int x_pos, int y_pos) {
    const SFontGlyph &glyph = getFontGlyph(char_code);
    if (x_pos < clip_left_ || y_pos < clip_top_ || x_pos > clip_right_ + 1 - glyph.width ||
        y_pos > clip_bottom_ - (kLineHeight - 1)) {
        return 0;
    }
    // The original also clears that column when it lies just past the clip's right edge.
    const bool clear_after = x_pos + glyph.width <= clip_right_;
    const std::span<const std::uint32_t, 256> colors = screen_.getColorTable32();
    if (drawCellSprite(glyph, {.x = x_pos, .y = y_pos},
                       {.ink = colors[kFontInk] | kOpaque,
                        .paper = colors[0] | kOpaque,
                        .after = clear_after ? std::optional(kOpaque) : std::nullopt},
                       1)) {
        return glyph.width + 1;
    }
    const std::span<void *> rows = screen_.getScreenRows();
    switch (screen_.getBitsPerPixel()) {
    case 8:
        drawGlyph<std::uint8_t>(rows, glyph, x_pos, y_pos, clear_after,
                                [](std::uint8_t index) { return index; });
        break;
    case 16:
        drawGlyph<std::uint16_t>(
            rows, glyph, x_pos, y_pos, clear_after,
            [table = screen_.getColorTable16()](std::uint8_t index) { return table[index]; });
        break;
    case 32:
        drawGlyph<std::uint32_t>(
            rows, glyph, x_pos, y_pos, clear_after,
            [table = screen_.getColorTable32()](std::uint8_t index) { return table[index]; });
        break;
    default:
        return 0;
    }
    return glyph.width + 1;
}

// The scale is the decomp's console shim's (nocturne_console_draw_char), for a console readable
// on a large screen; at 1 it draws as the original does. The hardware renderer draws it as
// drawCharacter's (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x00401a10
// bw1 0x00401a20
// bw2 0x00401a20
// bw3 0x00401a20
int C2d::drawCharacterMaskedColor(unsigned char char_code, int x_pos, int y_pos, int color,
                                  int scale) {
    const SFontGlyph &glyph = getFontGlyph(char_code);
    const int width = glyph.width * scale;
    const int height = kLineHeight * scale;
    if (x_pos < clip_left_ || y_pos < clip_top_ || x_pos + width - 1 > clip_right_ ||
        y_pos + height - 1 > clip_bottom_) {
        return 0;
    }
    const auto index = static_cast<std::uint8_t>(color);
    if (drawCellSprite(
            glyph, {.x = x_pos, .y = y_pos},
            {.ink = screen_.getColorTable32()[index] | kOpaque, .paper = 0, .after = std::nullopt},
            scale)) {
        return (glyph.width + 1) * scale;
    }
    const std::span<void *> rows = screen_.getScreenRows();
    switch (screen_.getBitsPerPixel()) {
    case 8:
        drawMaskedGlyph<std::uint8_t>(rows, glyph, x_pos, y_pos, scale, index);
        break;
    case 16:
        drawMaskedGlyph<std::uint16_t>(rows, glyph, x_pos, y_pos, scale,
                                       screen_.getColorTable16()[index]);
        break;
    case 32:
        drawMaskedGlyph<std::uint32_t>(rows, glyph, x_pos, y_pos, scale,
                                       screen_.getColorTable32()[index]);
        break;
    default:
        return 0;
    }
    return (glyph.width + 1) * scale;
}

// The original drops a character that would cross x_max instead of breaking the line before it,
// and draws the next one that fits in its place.
// nocedit 0x00401c60
void C2d::drawTextWrapped(std::string_view text, int x_start, int y_start, int x_max, int y_max) {
    int x = x_start;
    int y = y_start;
    const auto breakLine = [&] {
        x = x_start;
        y += kLineHeight;
        return y <= y_max;
    };
    for (const char byte : text) {
        const auto char_code = static_cast<unsigned char>(byte);
        if (char_code == kNewline && !breakLine()) {
            return;
        }
        if (char_code < kFirstPrintable) {
            continue;
        }
        if (x > x_max + 1 - getFontGlyph(char_code).width && x != x_start && !breakLine()) {
            return;
        }
        x += drawCharacter(char_code, x, y);
        if (x > x_max && !breakLine()) {
            return;
        }
    }
}

// nocedit 0x00401cf0
void C2d::drawTextMultiline(std::string_view text, int x_start, int y_start, int y_max) {
    int x = x_start;
    int y = y_start;
    for (const char byte : text) {
        const auto char_code = static_cast<unsigned char>(byte);
        if (char_code == kNewline) {
            x = x_start;
            y += kLineHeight;
            if (y > y_max) {
                return;
            }
        }
        if (char_code < kFirstPrintable) {
            continue;
        }
        drawCharacter(char_code, x, y);
        x += getFontGlyph(char_code).width + 1;
    }
}

// deferred: text drawn during the scene kept and drawn once the frame is locked, so the motion
//   debug's names show over the hardware scene (the decomp's NOCTURNE_AUTHENTIC_HOTKEYS), with
//   the scene overlay that CGame's frame defers with those debug views
// The hardware renderer draws the scaled text (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x00401fd0
void C2d::drawText(std::string_view text, int x, int y) {
    if (text_wrap_enabled_) {
        drawTextWrapped(text, x, y, clip_right_, clip_bottom_);
        return;
    }
    drawTextMultiline(text, x, y, clip_bottom_);
}

// nocedit 0x00402800
void C2d::setTextWrapEnabled(bool enabled) {
    text_wrap_enabled_ = enabled;
}

} // namespace nocturne::engine
