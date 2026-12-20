#include "platform/gl/glwindowpicture.h"

#include "platform/gl/glformat.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::platform::gl {
namespace {

constexpr int kRgbBytes = 3;

} // namespace

std::vector<std::uint8_t> readWindowRgb(const SGlApi &gl, int width, int height) {
    const int pitch = width * kRgbBytes;
    std::vector<std::uint8_t> rgb(static_cast<std::size_t>(pitch) *
                                  static_cast<std::size_t>(height));
    gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
    gl.ReadBuffer(GL_BACK);
    gl.PixelStorei(GL_PACK_ALIGNMENT, 1);
    gl.ReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
    flipRows(std::as_writable_bytes(std::span(rgb)), pitch, height);
    return rgb;
}

} // namespace nocturne::platform::gl
