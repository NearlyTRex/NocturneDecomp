#pragma once

#include "platform/spriterenderer.h"

#include <gmock/gmock.h>

namespace nocturne::platform {

class MockSpriteRenderer : public ISpriteRenderer {
public:
    MOCK_METHOD(std::optional<SSpriteImage>, findImage, (std::uint64_t key), (override));
    MOCK_METHOD(SSpriteImage, keepImage,
                (std::uint64_t key, const common::SExtent &size,
                 std::span<const std::uint32_t> pixels),
                (override));
    MOCK_METHOD(SSpriteImage, keepSmallImage,
                (std::uint64_t key, const common::SExtent &size,
                 std::span<const std::uint32_t> pixels),
                (override));
    MOCK_METHOD(void, drawSprite, (const SSprite &sprite, const SSpriteImage &image), (override));
    MOCK_METHOD(void, drawSolidSprite, (const SSprite &sprite), (override));
    MOCK_METHOD(void, drawLine, (const SSpriteLine &line), (override));
};

} // namespace nocturne::platform
