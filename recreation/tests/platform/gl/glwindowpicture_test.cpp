#include "platform/gl/glwindowpicture.h"
#include "tests/mocks/platform/glrecorder.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace nocturne::platform::gl {
namespace {

using ::testing::ElementsAre;

// The window's own framebuffer is read, its back buffer where the frame was just drawn, as red,
// green and blue bytes packed row on row, and turned top down.
TEST(ReadWindowRgb, ReadsTheDrawnBackBufferTopDown) {
    CGlRecorder gl;
    // Two pixels a row, three rows, bottom first: each row's bytes its number.
    constexpr std::size_t kRowBytes = 6;
    for (const int row : {0, 1, 2}) {
        gl.read_pixels.insert(gl.read_pixels.end(), kRowBytes, static_cast<std::byte>(row));
    }
    gl.clear();
    const std::vector<std::uint8_t> rgb = readWindowRgb(gl.getApi(), 2, 3);
    EXPECT_THAT(gl.getCalls(),
                ElementsAre(glCall("BindFramebuffer", GL_FRAMEBUFFER, 0),
                            glCall("ReadBuffer", GL_BACK),
                            glCall("PixelStorei", GL_PACK_ALIGNMENT, 1),
                            glCall("ReadPixels", 0, 0, 2, 3, GL_RGB, GL_UNSIGNED_BYTE)));
    std::vector<std::uint8_t> expected;
    for (const std::uint8_t row : {2, 1, 0}) {
        expected.insert(expected.end(), kRowBytes, row);
    }
    EXPECT_EQ(rgb, expected);
}

} // namespace
} // namespace nocturne::platform::gl
