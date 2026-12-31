#include "tests/platform/gl/gldevice_fixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <vector>

namespace nocturne::platform::gl {
namespace {

using ::testing::ElementsAre;
using ::testing::StrictMock;

using SFixture = SGlDeviceFixture;
constexpr GLuint kSceneFramebuffer = SFixture::kSceneFramebuffer;

TEST(CGlDeviceClear, ClearingColourDrawsWhatIsPendingThenClearsTheTarget) {
    SFixture f;
    f.drawTriangle();
    f.gl.clear();
    f.device.clearColor();
    const std::vector<SGlCall> &calls = f.gl.getCalls();
    EXPECT_THAT(std::vector(calls.end() - 3, calls.end()),
                ElementsAre(glCall("BindFramebuffer", GL_FRAMEBUFFER, kSceneFramebuffer),
                            glCall("ClearColor", 0.0F, 0.0F, 0.0F, 1.0F),
                            glCall("Clear", GL_COLOR_BUFFER_BIT)));
    EXPECT_EQ(f.gl.count("DrawElements"), 1U);
}

TEST(CGlDeviceClear, AClearedTargetIsReadBackAtTheNextLock) {
    SFixture f;
    f.device.clearColor();
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("ReadPixels"), 1U);
}

// Unlocking uploads the image over the target, so a clear while locked has to reach it.
TEST(CGlDeviceClear, ClearingColourWhileLockedClearsTheImageToo) {
    SFixture f;
    ASSERT_TRUE(f.device.lockFrame());
    f.pixel(1) = std::byte{0x22};
    f.device.clearColor();
    EXPECT_EQ(f.pixel(1), std::byte{0});
    ASSERT_TRUE(f.device.unlockFrame());
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("ReadPixels"), 0U);
}

TEST(CGlDeviceClear, ClearingDepthTurnsWritesOnThroughThePipeline) {
    SFixture f;
    f.device.getPipeline().apply({.depth_write_enabled = false});
    f.gl.clear();
    f.device.clearDepth();
    EXPECT_THAT(f.gl.getCalls(),
                ElementsAre(glCall("BindFramebuffer", GL_FRAMEBUFFER, kSceneFramebuffer),
                            glCall("DepthMask", GL_TRUE), glCall("ClearDepth", 1.0),
                            glCall("Clear", GL_DEPTH_BUFFER_BIT)));
    EXPECT_TRUE(f.device.getPipeline().getState().depth_write_enabled);
}

TEST(CGlDeviceClear, ABoxClearIsScissoredBottomUp) {
    SFixture f;
    f.gl.clear();
    f.device.clearDepthBox({.left = 1, .top = 1, .right = 5, .bottom = 3});
    EXPECT_THAT(f.gl.getCalls(),
                ElementsAre(glCall("BindFramebuffer", GL_FRAMEBUFFER, kSceneFramebuffer),
                            glCall("Enable", GL_SCISSOR_TEST), glCall("Scissor", 1, 1, 4, 2),
                            glCall("DepthMask", GL_TRUE), glCall("ClearDepth", 1.0),
                            glCall("Clear", GL_DEPTH_BUFFER_BIT),
                            glCall("Disable", GL_SCISSOR_TEST)));
}

TEST(CGlDeviceClear, AnEmptyBoxClearsNothing) {
    SFixture f;
    f.gl.clear();
    f.device.clearDepthBox({.left = 5, .top = 1, .right = 5, .bottom = 3});
    f.device.clearDepthBox({.left = 1, .top = 3, .right = 5, .bottom = 3});
    EXPECT_TRUE(f.gl.getCalls().empty());
}

TEST(CGlDeviceClear, NothingClearsWithoutAMode) {
    CGlRecorder gl;
    StrictMock<MockGlFramePresenter> presenter;
    CNullLog log;
    CGlDevice device(gl.getApi(), presenter, log);
    gl.clear();
    device.clearColor();
    device.clearDepth();
    device.clearDepthBox({.left = 0, .top = 0, .right = 4, .bottom = 4});
    EXPECT_TRUE(gl.getCalls().empty());
}

} // namespace
} // namespace nocturne::platform::gl
