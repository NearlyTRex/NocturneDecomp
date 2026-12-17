#pragma once

#include "common/fwd.h"

#include <GL/glcorearb.h>
#include <cstddef>
#include <span>

namespace nocturne::platform::gl {

struct SGlPixelFormat {
    GLenum format = 0;
    GLenum type = 0;

    bool operator==(const SGlPixelFormat &) const = default;
};

// How a framebuffer layout reads and writes in GL. Throws std::invalid_argument for Indexed8,
// which GL has no format for.
[[nodiscard]] SGlPixelFormat getGlPixelFormat(common::EPixelLayout layout);

// Rows of pitch bytes turned over, as GL reads from the bottom row up and the engine's images run
// top down.
void flipRows(std::span<std::byte> pixels, int pitch, int height);

} // namespace nocturne::platform::gl
