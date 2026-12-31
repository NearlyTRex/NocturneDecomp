#include "platform/spriterenderer.h"

#include <algorithm>

namespace nocturne::platform {

bool cropSprite(SSprite &sprite, SSpriteImage &image, const common::SViewport &area) {
    const float left = std::max(sprite.x, static_cast<float>(area.x));
    const float top = std::max(sprite.y, static_cast<float>(area.y));
    const float right = std::min(sprite.x + sprite.width, static_cast<float>(area.x + area.width));
    const float bottom =
        std::min(sprite.y + sprite.height, static_cast<float>(area.y + area.height));
    if (left >= right || top >= bottom) {
        return false;
    }
    const float texels_across = image.width / sprite.width;
    const float texels_down = image.height / sprite.height;
    image.left += (left - sprite.x) * texels_across;
    image.top += (top - sprite.y) * texels_down;
    image.width = (right - left) * texels_across;
    image.height = (bottom - top) * texels_down;
    sprite.x = left;
    sprite.y = top;
    sprite.width = right - left;
    sprite.height = bottom - top;
    return true;
}

} // namespace nocturne::platform
