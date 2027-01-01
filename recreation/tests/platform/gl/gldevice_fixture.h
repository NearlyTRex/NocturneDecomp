#pragma once

#include "platform/gl/gldevice.h"
#include "tests/mocks/platform/glrecorder.h"
#include "tests/mocks/platform/mockglframepresenter.h"
#include "tests/mocks/platform/mocklog.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <vector>

namespace nocturne::platform::gl {

// A device in a small 32-bit mode, so a row is four bytes a pixel.
struct SGlDeviceFixture {
    static constexpr GLuint kSceneFramebuffer = 15;
    static constexpr int kWidth = 8;
    static constexpr int kHeight = 4;
    static constexpr int kPitch = kWidth * 4;

    // Geometry drawn before the 2D asks whether to smooth it; Off unless a test says otherwise.
    SGlDeviceFixture() {
        EXPECT_CALL(presenter, getAntialias())
            .Times(::testing::AnyNumber())
            .WillRepeatedly(::testing::Return(EAntialias::Off));
        EXPECT_TRUE(device.setMode(kWidth, kHeight, 32, scanlines));
        gl.read_pixels.assign(static_cast<std::size_t>(kPitch) * kHeight, std::byte{0x5A});
    }

    std::byte &pixel(std::size_t row) {
        return *static_cast<std::byte *>(scanlines[row]);
    }
    void drawTriangle() {
        EXPECT_TRUE(device.beginScene());
        EXPECT_EQ(device.getBatch().addPolygon(3).size(), 3U);
    }

    CGlRecorder gl;
    ::testing::StrictMock<MockGlFramePresenter> presenter;
    CNullLog log;
    CGlDevice device{gl.getApi(), presenter, log};
    std::vector<void *> scanlines = std::vector<void *>(kHeight);
};

} // namespace nocturne::platform::gl
