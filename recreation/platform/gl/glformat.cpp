#include "platform/gl/glformat.h"

#include "common/video/framebuffer.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <span>
#include <stdexcept>

namespace nocturne::platform::gl {
namespace {

// Indexed by EPixelLayout, from Rgb565. Bgra8888 is B, G, R, A in memory: the little-endian
// bytes of 0xAARRGGBB.
constexpr std::array<SGlPixelFormat, 2> kFormats = {{
    {.format = GL_RGB, .type = GL_UNSIGNED_SHORT_5_6_5},
    {.format = GL_BGRA, .type = GL_UNSIGNED_BYTE},
}};

} // namespace

SGlPixelFormat getGlPixelFormat(common::EPixelLayout layout) {
    if (layout == common::EPixelLayout::Indexed8) {
        throw std::invalid_argument("GL has no format for 8-bit indexed pixels");
    }
    return kFormats.at(static_cast<std::size_t>(layout) - 1);
}

void flipRows(std::span<std::byte> pixels, int pitch, int height) {
    const auto row = static_cast<std::size_t>(pitch);
    for (int top = 0, bottom = height - 1; top < bottom; ++top, --bottom) {
        std::ranges::swap_ranges(pixels.subspan(static_cast<std::size_t>(top) * row, row),
                                 pixels.subspan(static_cast<std::size_t>(bottom) * row, row));
    }
}

} // namespace nocturne::platform::gl
