#pragma once

#include "platform/gl/glapi.h"

#include <cstdint>
#include <vector>

namespace nocturne::platform::gl {

// The window's picture as just drawn, before it is shown: width by height red, green and blue
// bytes, rows top down. Leaves the window's framebuffer bound.
[[nodiscard]] std::vector<std::uint8_t> readWindowRgb(const SGlApi &gl, int width, int height);

} // namespace nocturne::platform::gl
