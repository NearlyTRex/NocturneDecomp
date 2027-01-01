#pragma once

#include "common/video/presentation.h"

#include <cstdint>
#include <optional>
#include <span>

namespace nocturne::platform {

// An image the renderer keeps, or a part of one: its texture, and the part in texels.
struct SSpriteImage {
    std::uint32_t texture = 0;
    float left = 0.0F;
    float top = 0.0F;
    float width = 0.0F;
    float height = 0.0F;
    float texture_width = 0.0F;
    float texture_height = 0.0F;

    bool operator==(const SSpriteImage &) const = default;
};

enum class ESpriteBlend : std::uint8_t {
    // Laid over what is there, by its alpha.
    Over,
    Add,
};

// How an enlarged image fills its pixels.
enum class ESpriteFilter : std::uint8_t {
    Nearest,
    Linear,
};

// A rectangle of the frame, in its pixels.
struct SSprite {
    float x = 0.0F;
    float y = 0.0F;
    float width = 0.0F;
    float height = 0.0F;
    // 0xAARRGGBB, scaling the image's; not itself scaled by its alpha.
    std::uint32_t color = 0xffffffff;
    ESpriteBlend blend = ESpriteBlend::Over;
    ESpriteFilter filter = ESpriteFilter::Nearest;

    bool operator==(const SSprite &) const = default;
};

// A line a pixel thick through both end pixels, in plain colour, 0xAARRGGBB. The pixels left out at
// its first and last ends leave the rest of it where it is.
struct SSpriteLine {
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
    int left_out_first = 0;
    int left_out_last = 0;
    std::uint32_t color = 0xffffffff;

    bool operator==(const SSpriteLine &) const = default;
};

// 2D drawn by the hardware renderer over the frame it holds. Images are kept by a key made from
// their contents, so a changed one is another image and nothing has to say so; the renderer may
// let any go between two draws.
class ISpriteRenderer {
public:
    virtual ~ISpriteRenderer() = default;

    // The image kept as key, if it still is.
    [[nodiscard]] virtual std::optional<SSpriteImage> findImage(std::uint64_t key) = 0;
    // Keeps size's pixels, 0xAARRGGBB scaled by their alpha, a row at a time from the top: a
    // picture in a texture of its own, or something small, as a letter, on a shared one.
    virtual SSpriteImage keepImage(std::uint64_t key, const common::SExtent &size,
                                   std::span<const std::uint32_t> pixels) = 0;
    virtual SSpriteImage keepSmallImage(std::uint64_t key, const common::SExtent &size,
                                        std::span<const std::uint32_t> pixels) = 0;
    virtual void drawSprite(const SSprite &sprite, const SSpriteImage &image) = 0;
    // The rectangle in plain colour.
    virtual void drawSolidSprite(const SSprite &sprite) = 0;
    virtual void drawLine(const SSpriteLine &line) = 0;
};

// Cuts the sprite to area, and its image to the part still shown; false when none is.
[[nodiscard]] bool cropSprite(SSprite &sprite, SSpriteImage &image, const common::SViewport &area);

} // namespace nocturne::platform
