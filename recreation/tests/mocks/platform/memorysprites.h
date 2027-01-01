#pragma once

#include "platform/spriterenderer.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::platform {

// Keeps every image it is given and every sprite drawn, for a test to look at.
class CMemorySprites final : public ISpriteRenderer {
public:
    struct SKept {
        SSpriteImage image;
        common::SExtent size;
        std::vector<std::uint32_t> pixels;
        bool small = false;
    };
    struct SDrawn {
        SSprite sprite;
        // None for plain colour.
        std::optional<SSpriteImage> image;
    };

    [[nodiscard]] std::optional<SSpriteImage> findImage(std::uint64_t key) override {
        const auto found = keys_.find(key);
        return found == keys_.end() ? std::nullopt : std::optional(kept[found->second].image);
    }
    SSpriteImage keepImage(std::uint64_t key, const common::SExtent &size,
                           std::span<const std::uint32_t> pixels) override {
        return keep(key, size, pixels, false);
    }
    SSpriteImage keepSmallImage(std::uint64_t key, const common::SExtent &size,
                                std::span<const std::uint32_t> pixels) override {
        return keep(key, size, pixels, true);
    }
    void drawSprite(const SSprite &sprite, const SSpriteImage &image) override {
        drawn.push_back({.sprite = sprite, .image = image});
    }
    void drawSolidSprite(const SSprite &sprite) override {
        drawn.push_back({.sprite = sprite, .image = std::nullopt});
    }
    void drawLine(const SSpriteLine &line) override {
        lines.push_back(line);
    }

    std::vector<SKept> kept;
    std::vector<SDrawn> drawn;
    std::vector<SSpriteLine> lines;

private:
    SSpriteImage keep(std::uint64_t key, const common::SExtent &size,
                      std::span<const std::uint32_t> pixels, bool small) {
        const auto width = static_cast<float>(size.width);
        const auto height = static_cast<float>(size.height);
        const SSpriteImage image{.texture = static_cast<std::uint32_t>(kept.size()) + 1,
                                 .left = 0.0F,
                                 .top = 0.0F,
                                 .width = width,
                                 .height = height,
                                 .texture_width = width,
                                 .texture_height = height};
        keys_[key] = kept.size();
        kept.push_back({.image = image,
                        .size = size,
                        .pixels = {pixels.begin(), pixels.end()},
                        .small = small});
        return image;
    }

    std::map<std::uint64_t, std::size_t> keys_;
};

} // namespace nocturne::platform
