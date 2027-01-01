#include "common/image/premultiply.h"
#include "engine/alphabit/alphabitmap.h"
#include "engine/alphabit/smoothrows.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/spriterenderer.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::engine {
namespace {

constexpr int kFullLevel = 0xff;
constexpr std::uint32_t kAlphaShift = 24;
constexpr std::uint32_t kColorMask = 0xffffff;

template <typename TPixel>
std::span<TPixel> getPixels(void *row, int left, std::size_t count) {
    return {static_cast<TPixel *>(row) + left, count};
}

} // namespace

// nocedit 0x00410cf0
void CAlphaBitmap::initPalette() {
    std::ranges::copy(act_, screen_.getHardwarePalette32().begin());
}

// The original clipped the right edge from x rather than from the screen's left, so an image
// overhanging both edges ran off the end of each row; and it drew an 8-bit screen as 16-bit.
// The hardware renderer draws it as a sprite (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x00410950
void CAlphaBitmap::display(int x, int y, int alpha) {
    displayWithin(x, y, alpha, getScreenBounds());
}

CAlphaBitmap::SBounds CAlphaBitmap::getScreenBounds() const {
    return {.left = 0,
            .top = 0,
            .right = screen_.getWindowWidth(),
            .bottom = screen_.getWindowHeight()};
}

void CAlphaBitmap::displayWithin(int x, int y, int alpha, const SBounds &bounds) {
    if (x + width_ < bounds.left || x >= bounds.right || y + height_ < bounds.top ||
        y >= bounds.bottom) {
        return;
    }
    // An image touching the screen installs its palette even when none of it is visible.
    initPalette();
    const int left = std::max(x, bounds.left);
    const int top = std::max(y, bounds.top);
    const int right = std::min(x + width_, bounds.right);
    const int bottom = std::min(y + height_, bounds.bottom);
    if (left >= right || top >= bottom ||
        displaySprite({.x = x, .y = y, .width = width_, .height = height_}, alpha,
                      EBitmapFilter::Nearest, bounds)) {
        return;
    }
    const int bits_per_pixel = screen_.getBitsPerPixel();
    const std::span<void *> rows = screen_.getScreenRows();
    const auto count = static_cast<std::size_t>(right - left);
    for (int row = top; row < bottom; ++row) {
        const std::size_t offset =
            (static_cast<std::size_t>(row - y) * static_cast<std::size_t>(width_)) +
            static_cast<std::size_t>(left - x);
        const std::span<const std::uint8_t> indices = std::span(raw_).subspan(offset, count);
        const std::span<const std::uint8_t> opacity = std::span(opa_).subspan(offset, count);
        void *pixels = rows[static_cast<std::size_t>(row)];
        if (bits_per_pixel == 32) {
            special_.renderAlphaRow32(getPixels<std::uint32_t>(pixels, left, count), indices,
                                      opacity, alpha);
        } else if (bits_per_pixel == 16) {
            special_.renderAlphaRow16(getPixels<std::uint16_t>(pixels, left, count), indices,
                                      opacity, alpha);
        }
    }
}

// Drawn a row at a time through the same blends as display: the image's indices picked for
// Nearest, colours mixed for Smooth.
void CAlphaBitmap::displayScaled(int x, int y, int width, int height, int alpha,
                                 EBitmapFilter filter) {
    displayScaledWithin(x, y, width, height, alpha, filter, getScreenBounds());
}

void CAlphaBitmap::displayScaledWithin(int x, int y, int width, int height, int alpha,
                                       EBitmapFilter filter, const SBounds &within) {
    const SBounds screen = getScreenBounds();
    const SBounds bounds{.left = std::max(within.left, screen.left),
                         .top = std::max(within.top, screen.top),
                         .right = std::min(within.right, screen.right),
                         .bottom = std::min(within.bottom, screen.bottom)};
    if (width == width_ && height == height_) {
        displayWithin(x, y, alpha, bounds);
        return;
    }
    if (width <= 0 || height <= 0 || width_ <= 0 || height_ <= 0 || x + width < bounds.left ||
        x >= bounds.right || y + height < bounds.top || y >= bounds.bottom) {
        return;
    }
    initPalette();
    const int left = std::max(x, bounds.left);
    const int top = std::max(y, bounds.top);
    const int right = std::min(x + width, bounds.right);
    const int bottom = std::min(y + height, bounds.bottom);
    if (left >= right || top >= bottom ||
        displaySprite({.x = x, .y = y, .width = width, .height = height}, alpha, filter, bounds)) {
        return;
    }
    const int bits_per_pixel = screen_.getBitsPerPixel();
    const std::span<void *> rows = screen_.getScreenRows();
    const auto count = static_cast<std::size_t>(right - left);
    // Where each drawn column reads the image, the same on every row.
    std::vector<SScaleSpan> columns(count);
    for (std::size_t i = 0; i < count; ++i) {
        columns[i] = getScaleSpan(left + static_cast<int>(i) - x, width, width_);
    }
    std::vector<std::uint8_t> indices(count);
    std::vector<std::uint32_t> colors(count);
    std::vector<std::uint8_t> opacity(count);
    CSmoothRows smooth({.indices = raw_, .opacity = opa_, .palette = act_, .width = width_},
                       columns);
    const bool nearest = filter == EBitmapFilter::Nearest;
    for (int row = top; row < bottom; ++row) {
        const SScaleSpan source = getScaleSpan(row - y, height, height_);
        if (nearest) {
            pickRow(source.nearest, columns, indices, opacity);
        } else if (!smooth.mixRow(source, colors, opacity)) {
            continue;
        }
        void *pixels = rows[static_cast<std::size_t>(row)];
        if (bits_per_pixel == 32) {
            const auto dest = getPixels<std::uint32_t>(pixels, left, count);
            if (nearest) {
                special_.renderAlphaRow32(dest, indices, opacity, alpha);
            } else {
                special_.renderColorRow32(dest, colors, opacity, alpha);
            }
        } else if (bits_per_pixel == 16) {
            const auto dest = getPixels<std::uint16_t>(pixels, left, count);
            if (nearest) {
                special_.renderAlphaRow16(dest, indices, opacity, alpha);
            } else {
                special_.renderColorRow16(dest, colors, opacity, alpha);
            }
        }
    }
}

bool CAlphaBitmap::displaySprite(const common::SViewport &place, int alpha, EBitmapFilter filter,
                                 const SBounds &bounds) {
    platform::ISpriteRenderer *const sprites = screen_.getSprites();
    if (sprites == nullptr) {
        return false;
    }
    const std::uint64_t key = getContentKey();
    std::optional<platform::SSpriteImage> image = sprites->findImage(key);
    if (!image) {
        image = sprites->keepImage(key, {.width = width_, .height = height_}, makeSpritePixels());
    }
    const auto level = static_cast<std::uint32_t>(std::clamp(alpha >> 8, 0, kFullLevel));
    platform::SSprite sprite{.x = static_cast<float>(place.x),
                             .y = static_cast<float>(place.y),
                             .width = static_cast<float>(place.width),
                             .height = static_cast<float>(place.height),
                             .color = (level << kAlphaShift) | kColorMask,
                             .blend = special_.isBlendAdditive() ? platform::ESpriteBlend::Add
                                                                 : platform::ESpriteBlend::Over,
                             .filter = filter == EBitmapFilter::Smooth
                                           ? platform::ESpriteFilter::Linear
                                           : platform::ESpriteFilter::Nearest};
    // Some of the image is within the bounds, so there is always a part to draw.
    static_cast<void>(platform::cropSprite(sprite, *image,
                                           {.x = bounds.left,
                                            .y = bounds.top,
                                            .width = bounds.right - bounds.left,
                                            .height = bounds.bottom - bounds.top}));
    sprites->drawSprite(sprite, *image);
    return true;
}

std::vector<std::uint32_t> CAlphaBitmap::makeSpritePixels() const {
    std::vector<std::uint32_t> pixels(raw_.size());
    std::ranges::transform(raw_, opa_, pixels.begin(),
                           [this](std::uint8_t index, std::uint8_t opa) {
                               return common::premultiply((std::uint32_t{opa} << kAlphaShift) |
                                                          (act_[index] & kColorMask));
                           });
    return pixels;
}

void CAlphaBitmap::pickRow(int row, std::span<const SScaleSpan> columns,
                           std::span<std::uint8_t> indices, std::span<std::uint8_t> opacity) const {
    const std::size_t start = static_cast<std::size_t>(row) * static_cast<std::size_t>(width_);
    for (std::size_t i = 0; i < columns.size(); ++i) {
        const std::size_t at = start + static_cast<std::size_t>(columns[i].nearest);
        indices[i] = raw_[at];
        opacity[i] = opa_[at];
    }
}

} // namespace nocturne::engine
