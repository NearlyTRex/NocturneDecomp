#include "tests/platform/gl/gldevice_fixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

namespace nocturne::platform::gl {
namespace {

using ::testing::ElementsAre;
using ::testing::Return;
using ::testing::StrictMock;

using SFixture = SGlDeviceFixture;
constexpr int kWidth = SFixture::kWidth;
constexpr int kHeight = SFixture::kHeight;

std::vector<std::string> callNames(const CGlRecorder &gl) {
    std::vector<std::string> names;
    std::ranges::transform(gl.getCalls(), std::back_inserter(names),
                           [](const SGlCall &call) { return call.name; });
    return names;
}

// Times the image went up to the target, the first of a size making its texture.
std::size_t countUploads(const CGlRecorder &gl) {
    return gl.count("TexImage2D") + gl.count("TexSubImage2D");
}

TEST(CGlDeviceFrame, NothingLocksWithoutAMode) {
    const CGlRecorder gl;
    StrictMock<MockGlFramePresenter> presenter;
    CNullLog log;
    CGlDevice device(gl.getApi(), presenter, log);
    EXPECT_FALSE(device.lockFrame());
    EXPECT_FALSE(device.lockHoldBuffer());
    EXPECT_FALSE(device.unlockHoldBuffer());
    EXPECT_FALSE(device.isFrameLocked());
}

TEST(CGlDeviceFrame, UnlockingNeedsALock) {
    SFixture f;
    EXPECT_FALSE(f.device.unlockFrame());
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_TRUE(f.device.isFrameLocked());
    EXPECT_TRUE(f.device.unlockFrame());
    EXPECT_FALSE(f.device.isFrameLocked());
    EXPECT_FALSE(f.device.unlockFrame());
}

// The engine draws its 2D straight into the image; reading back with nothing new in the
// target would erase it, and a screen with no 3D would never appear.
TEST(CGlDeviceFrame, ALockWithNothingDrawnKeepsTheImage) {
    SFixture f;
    f.pixel(0) = std::byte{0x11};
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("ReadPixels"), 0U);
    EXPECT_EQ(f.pixel(0), std::byte{0x11});
}

TEST(CGlDeviceFrame, ALockEndsTheSceneSoItsGeometryLandsBeforeTheRead) {
    SFixture f;
    f.drawTriangle();
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_FALSE(f.device.isInScene());
    const std::vector<std::string> order = callNames(f.gl);
    const auto drawn = std::ranges::find(order, "DrawElements");
    const auto read = std::ranges::find(order, "ReadPixels");
    EXPECT_NE(read, order.end());
    EXPECT_LT(drawn, read);
}

TEST(CGlDeviceFrame, ALockAfterDrawingReadsTheTargetIntoTheImage) {
    SFixture f;
    f.drawTriangle();
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    ASSERT_EQ(f.gl.count("ReadPixels"), 1U);
    EXPECT_EQ(f.gl.getCalls("ReadPixels")[0].pointer, f.scanlines[0]);
    EXPECT_EQ(f.pixel(kHeight - 1), std::byte{0x5A});
}

TEST(CGlDeviceFrame, AfterAnUnlockTheNextLockReadsNothing) {
    SFixture f;
    f.drawTriangle();
    ASSERT_TRUE(f.device.lockFrame());
    ASSERT_TRUE(f.device.unlockFrame());
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("ReadPixels"), 0U);
}

TEST(CGlDeviceFrame, UnlockingPutsTheCompositeBackInTheTarget) {
    SFixture f;
    ASSERT_TRUE(f.device.lockFrame());
    const std::uint32_t epoch = f.device.getPipeline().getEpoch();
    f.gl.clear();
    ASSERT_TRUE(f.device.unlockFrame());
    EXPECT_THAT(f.gl.getCalls("TexImage2D"),
                ElementsAre(glCall("TexImage2D", GL_TEXTURE_2D, 0, GL_RGBA8, kWidth, kHeight, 0,
                                   GL_BGRA, GL_UNSIGNED_BYTE)));
    EXPECT_EQ(f.gl.getCalls("TexImage2D")[0].pointer, f.scanlines[0]);
    EXPECT_EQ(f.device.getPipeline().getEpoch(), epoch + 1);
}

// Above 480 lines, at 16 bits per pixel.
struct SHoldFixture {
    SHoldFixture() {
        EXPECT_TRUE(device.setMode(1024, 768, 16, scanlines));
        frame = scanlines;
    }

    CGlRecorder gl;
    StrictMock<MockGlFramePresenter> presenter;
    CNullLog log;
    CGlDevice device{gl.getApi(), presenter, log};
    std::vector<void *> scanlines = std::vector<void *>(768);
    std::vector<void *> frame;
};

// The rows the engine sees while the hold buffer is locked.
std::vector<void *> holdRows(const std::vector<void *> &frame, void *hold) {
    std::vector<void *> rows = frame;
    auto *row = static_cast<std::byte *>(hold);
    for (std::size_t y = 0; y < CGlDevice::kHoldHeight; ++y) {
        rows[y] = row + (y * CGlDevice::kHoldWidth * 2);
    }
    return rows;
}

TEST(CGlDeviceFrame, LockingTheHoldBufferPointsTheFirstRowsAtIt) {
    SHoldFixture f;
    ASSERT_TRUE(f.device.beginScene());
    ASSERT_TRUE(f.device.lockHoldBuffer());
    EXPECT_FALSE(f.device.isInScene());
    EXPECT_NE(f.scanlines[0], f.frame[0]);
    EXPECT_EQ(f.scanlines, holdRows(f.frame, f.scanlines[0]));
}

TEST(CGlDeviceFrame, UnlockingTheHoldBufferStretchesItOverTheTarget) {
    SHoldFixture f;
    ASSERT_TRUE(f.device.lockHoldBuffer());
    void *const hold = f.scanlines[0];
    const std::uint32_t epoch = f.device.getPipeline().getEpoch();
    f.gl.clear();
    ASSERT_TRUE(f.device.unlockHoldBuffer());
    EXPECT_EQ(f.scanlines, f.frame);
    EXPECT_THAT(f.gl.getCalls("TexImage2D"),
                ElementsAre(glCall("TexImage2D", GL_TEXTURE_2D, 0, GL_RGBA8, 640, 480, 0, GL_RGB,
                                   GL_UNSIGNED_SHORT_5_6_5)));
    EXPECT_EQ(f.gl.getCalls("TexImage2D")[0].pointer, hold);
    EXPECT_EQ(f.gl.getCalls("Viewport")[0], glCall("Viewport", 0, 0, 1024, 768));
    EXPECT_EQ(f.device.getPipeline().getEpoch(), epoch + 1);
}

// The stretched composite is in the target and not in the frame image.
TEST(CGlDeviceFrame, AStretchedHoldBufferIsReadBackAtTheNextLock) {
    SHoldFixture f;
    ASSERT_TRUE(f.device.lockHoldBuffer());
    ASSERT_TRUE(f.device.unlockHoldBuffer());
    f.gl.read_pixels.assign(std::size_t{1024} * 2 * 768, std::byte{0});
    f.gl.clear();
    EXPECT_CALL(f.presenter, getAntialias()).WillOnce(Return(EAntialias::Off));
    EXPECT_CALL(f.presenter, getSceneReframe(1024, 768)).WillOnce(Return(std::nullopt));
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("ReadPixels"), 1U);
    EXPECT_EQ(f.gl.count("DrawArrays"), 0U);
    EXPECT_EQ(f.gl.count("BlitFramebuffer"), 0U);
}

// After the smoothing, at the scene's own pixels, and before the 2D is read back.
TEST(CGlDeviceFrame, AStretchedSceneIsReframedForAWideScreen) {
    SHoldFixture f;
    ASSERT_TRUE(f.device.lockHoldBuffer());
    ASSERT_TRUE(f.device.unlockHoldBuffer());
    f.gl.read_pixels.assign(std::size_t{1024} * 2 * 768, std::byte{0});
    const std::uint32_t epoch = f.device.getPipeline().getEpoch();
    f.gl.clear();
    const ::testing::InSequence in_order;
    EXPECT_CALL(f.presenter, getAntialias()).WillOnce(Return(EAntialias::Fxaa));
    EXPECT_CALL(f.presenter, getSceneReframe(1024, 768))
        .WillOnce(Return(
            common::SSceneReframe{.source = {.x = 0, .y = 0, .width = 1024, .height = 768},
                                  .destination = {.x = 0, .y = 0, .width = 512, .height = 768}}));
    ASSERT_TRUE(f.device.lockFrame());
    const std::vector<std::string> names = callNames(f.gl);
    const auto smoothed = std::ranges::find(names, "DrawArrays");
    const auto reframed = std::ranges::find(names.rbegin(), names.rend(), "BlitFramebuffer");
    ASSERT_NE(reframed, names.rend());
    EXPECT_LT(smoothed, reframed.base());
    EXPECT_LT(reframed.base(), std::ranges::find(names, "ReadPixels"));
    EXPECT_EQ(
        f.gl.getCalls("BlitFramebuffer").back(),
        glCall("BlitFramebuffer", 0, 0, 1024, 768, 0, 0, 512, 768, GL_COLOR_BUFFER_BIT, GL_LINEAR));
    EXPECT_NE(f.device.getPipeline().getEpoch(), epoch);
}

// A camera's scene is smoothed before the 2D drawn over it is read back, and once only.
TEST(CGlDeviceFrame, AStretchedSceneIsAntialiasedOnceBeforeItIsReadBack) {
    SHoldFixture f;
    ASSERT_TRUE(f.device.lockHoldBuffer());
    ASSERT_TRUE(f.device.unlockHoldBuffer());
    f.gl.read_pixels.assign(std::size_t{1024} * 2 * 768, std::byte{0});
    const std::uint32_t epoch = f.device.getPipeline().getEpoch();
    f.gl.clear();
    EXPECT_CALL(f.presenter, getAntialias()).WillOnce(Return(EAntialias::Fxaa));
    EXPECT_CALL(f.presenter, getSceneReframe(1024, 768)).WillOnce(Return(std::nullopt));
    ASSERT_TRUE(f.device.lockFrame());
    const std::vector<std::string> names = callNames(f.gl);
    const auto drawn = std::ranges::find(names, "DrawArrays");
    ASSERT_NE(drawn, names.end());
    EXPECT_LT(drawn, std::ranges::find(names, "ReadPixels"));
    EXPECT_NE(f.device.getPipeline().getEpoch(), epoch);
    ASSERT_TRUE(f.device.unlockFrame());
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("DrawArrays"), 0U);
}

// Without a copy of the scene there is nothing to redraw it from, so it stays as drawn.
TEST(CGlDeviceFrame, AReframeThatCannotCopyTheSceneLeavesIt) {
    SHoldFixture f;
    ASSERT_TRUE(f.device.lockHoldBuffer());
    ASSERT_TRUE(f.device.unlockHoldBuffer());
    f.gl.read_pixels.assign(std::size_t{1024} * 2 * 768, std::byte{0});
    f.gl.framebuffer_status = GL_FRAMEBUFFER_UNSUPPORTED;
    const std::uint32_t epoch = f.device.getPipeline().getEpoch();
    f.gl.clear();
    EXPECT_CALL(f.presenter, getAntialias()).WillOnce(Return(EAntialias::Off));
    EXPECT_CALL(f.presenter, getSceneReframe(1024, 768))
        .WillOnce(Return(
            common::SSceneReframe{.source = {.x = 0, .y = 0, .width = 1024, .height = 768},
                                  .destination = {.x = 0, .y = 0, .width = 512, .height = 768}}));
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("BlitFramebuffer"), 0U);
    EXPECT_EQ(f.device.getPipeline().getEpoch(), epoch);
}

// A screen below the hold buffer's size, the menu's moon among them, draws its 3D straight to
// the frame: smoothed at the lock before its 2D, not reframed, and not again after the 2D
// until the next frame.
TEST(CGlDeviceFrame, GeometryDrawnStraightToTheFrameIsAntialiasedBeforeTheTwoD) {
    SFixture f;
    EXPECT_CALL(f.presenter, getAntialias()).WillRepeatedly(Return(EAntialias::Fxaa));
    EXPECT_CALL(f.presenter, presentScene(::testing::_, kWidth, kHeight)).Times(1);
    f.drawTriangle();
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
    const std::vector<std::string> names = callNames(f.gl);
    EXPECT_LT(std::ranges::find(names, "DrawArrays"), std::ranges::find(names, "ReadPixels"));
    ASSERT_TRUE(f.device.unlockFrame());

    f.drawTriangle();
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("DrawArrays"), 0U);
    ASSERT_TRUE(f.device.unlockFrame());

    f.device.present();
    f.drawTriangle();
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
}

// The menu's moon is drawn in an overlay before the 2D, so it is smoothed too; geometry after a
// scene already smoothed this frame is not, so the scene isn't smoothed twice.
TEST(CGlDeviceFrame, AnOverlaysGeometryBeforeTheTwoDIsAntialiasedOnce) {
    SFixture f;
    EXPECT_CALL(f.presenter, getAntialias()).WillRepeatedly(Return(EAntialias::Fxaa));
    ASSERT_TRUE(f.device.beginOverlay({}));
    EXPECT_EQ(f.device.getBatch().addPolygon(3).size(), 3U);
    f.device.endOverlay();
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
    ASSERT_TRUE(f.device.unlockFrame());

    EXPECT_CALL(f.presenter, presentScene(::testing::_, kWidth, kHeight)).Times(1);
    f.device.present();
    f.drawTriangle();
    f.gl.clear();
    ASSERT_TRUE(f.device.beginOverlay({}));
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
    EXPECT_EQ(f.device.getBatch().addPolygon(3).size(), 3U);
    f.device.endOverlay();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
}

TEST(CGlDeviceFrame, AnOverlayNeedsAMode) {
    CGlRecorder gl;
    StrictMock<MockGlFramePresenter> presenter;
    CNullLog log;
    CGlDevice device(gl.getApi(), presenter, log);
    gl.clear();
    EXPECT_FALSE(device.beginOverlay({.scale_x = 2.0F}));
    EXPECT_FALSE(device.getOverlay().has_value());
    device.endOverlay();
    EXPECT_TRUE(gl.getCalls().empty());
}

// What was queued lands in the scene's space; the overlay draws over a cleared depth, and the
// scene's comes back after it.
TEST(CGlDeviceFrame, AnOverlayHasDepthOfItsOwnAndPutsTheScenesBack) {
    SFixture f;
    f.drawTriangle();
    f.gl.clear();
    const SOverlayPlacement placement{
        .scale_x = 1.5F, .scale_y = 1.0F, .offset_x = 4.0F, .offset_y = 0.0F};
    ASSERT_TRUE(f.device.beginOverlay(placement));
    EXPECT_EQ(f.device.getOverlay(), placement);
    const std::vector<std::string> names = callNames(f.gl);
    const auto drawn = std::ranges::find(names, "DrawElements");
    const auto held = std::ranges::find(names, "BlitFramebuffer");
    const auto cleared = std::ranges::find(names, "Clear");
    ASSERT_NE(cleared, names.end());
    EXPECT_LT(drawn, held);
    EXPECT_LT(held, cleared);
    EXPECT_EQ(f.gl.getCalls("Clear")[0], glCall("Clear", GL_DEPTH_BUFFER_BIT));
    EXPECT_EQ(f.device.getBatch().addPolygon(3).size(), 3U);
    f.gl.clear();
    f.device.endOverlay();
    EXPECT_FALSE(f.device.getOverlay().has_value());
    EXPECT_EQ(f.gl.count("DrawElements"), 1U);
    EXPECT_EQ(f.gl.getCalls("BlitFramebuffer"),
              (std::vector{glCall("BlitFramebuffer", 0, 0, kWidth, kHeight, 0, 0, kWidth, kHeight,
                                  GL_DEPTH_BUFFER_BIT, GL_NEAREST)}));
    f.gl.clear();
    f.device.endOverlay();
    EXPECT_TRUE(f.gl.getCalls().empty());
}

// So the overlay is drawn over the smoothed scene, not smoothed with it.
TEST(CGlDeviceFrame, AnOverlayAntialiasesTheStretchedSceneFirst) {
    SHoldFixture f;
    ASSERT_TRUE(f.device.lockHoldBuffer());
    ASSERT_TRUE(f.device.unlockHoldBuffer());
    f.gl.clear();
    EXPECT_CALL(f.presenter, getAntialias()).WillOnce(Return(EAntialias::Fxaa));
    EXPECT_CALL(f.presenter, getSceneReframe(1024, 768)).WillOnce(Return(std::nullopt));
    ASSERT_TRUE(f.device.beginOverlay({}));
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
    f.device.endOverlay();
}

TEST(CGlDeviceFrame, ANewModeEndsAnOverlay) {
    SFixture f;
    ASSERT_TRUE(f.device.beginOverlay({}));
    ASSERT_TRUE(f.device.setMode(kWidth, kHeight, 32, f.scanlines));
    EXPECT_FALSE(f.device.getOverlay().has_value());
    ASSERT_TRUE(f.device.beginOverlay({}));
    f.gl.framebuffer_status = GL_FRAMEBUFFER_UNSUPPORTED;
    EXPECT_FALSE(f.device.setMode(kWidth * 2, kHeight, 32, f.scanlines));
    EXPECT_FALSE(f.device.getOverlay().has_value());
}

TEST(CGlDeviceFrame, AnOverlayIsASceneOfItsOwnOutsideOne) {
    SFixture f;
    ASSERT_TRUE(f.device.beginOverlay({}));
    EXPECT_TRUE(f.device.isInScene());
    f.device.endOverlay();
    EXPECT_FALSE(f.device.isInScene());

    ASSERT_TRUE(f.device.beginScene());
    ASSERT_TRUE(f.device.beginOverlay({}));
    f.device.endOverlay();
    EXPECT_TRUE(f.device.isInScene());
}

// 2D drawn on the rows before it is under the overlay, not lost to the target's older frame.
TEST(CGlDeviceFrame, AnOverlayTakesTheImageWithItWhereThatIsTheNewest) {
    SFixture f;
    f.gl.clear();
    ASSERT_TRUE(f.device.beginOverlay({}));
    EXPECT_EQ(countUploads(f.gl), 1U);
    f.device.endOverlay();

    f.device.clearColor();
    f.gl.clear();
    ASSERT_TRUE(f.device.beginOverlay({}));
    f.device.endOverlay();
    EXPECT_EQ(countUploads(f.gl), 0U);

    ASSERT_TRUE(f.device.lockFrame());
    f.gl.clear();
    ASSERT_TRUE(f.device.beginOverlay({}));
    EXPECT_EQ(countUploads(f.gl), 0U);
}

// Queued geometry in a scene is already newer than the image.
TEST(CGlDeviceFrame, AnOverlayWithinASceneLeavesTheImageAlone) {
    SFixture f;
    ASSERT_TRUE(f.device.beginScene());
    f.gl.clear();
    ASSERT_TRUE(f.device.beginOverlay({}));
    EXPECT_EQ(countUploads(f.gl), 0U);
}

TEST(CGlDeviceFrame, TheFrameIsOnTheTargetOnceDrawnThereUntilItIsLockedOrOpen) {
    SFixture f;
    EXPECT_FALSE(f.device.isFrameOnTarget());
    f.device.clearColor();
    EXPECT_TRUE(f.device.isFrameOnTarget());
    ASSERT_TRUE(f.device.beginScene());
    EXPECT_FALSE(f.device.isFrameOnTarget());
    ASSERT_TRUE(f.device.endScene());
    EXPECT_TRUE(f.device.isFrameOnTarget());
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_FALSE(f.device.isFrameOnTarget());
    ASSERT_TRUE(f.device.unlockFrame());
    EXPECT_FALSE(f.device.isFrameOnTarget());
}

// Unlocking puts the image over it, 2D and all.
TEST(CGlDeviceFrame, ASceneDrawnWhileLockedLeavesTheFrameInTheImage) {
    SFixture f;
    ASSERT_TRUE(f.device.lockFrame());
    f.drawTriangle();
    ASSERT_TRUE(f.device.endScene());
    EXPECT_FALSE(f.device.isFrameOnTarget());
    f.gl.clear();
    f.device.settleFrame();
    EXPECT_EQ(f.gl.count("ReadPixels"), 0U);
    EXPECT_TRUE(f.device.isFrameLocked());
}

TEST(CGlDeviceFrame, WithTheHoldBufferLockedTheFrameIsNotOnTheTarget) {
    SHoldFixture f;
    f.device.clearColor();
    ASSERT_TRUE(f.device.lockHoldBuffer());
    EXPECT_FALSE(f.device.isFrameOnTarget());
    ASSERT_TRUE(f.device.unlockHoldBuffer());
    EXPECT_TRUE(f.device.isFrameOnTarget());
}

// The rows then hold the frame, and what is drawn on them waits for the next lock's upload.
TEST(CGlDeviceFrame, SettlingReadsTheTargetBackAndLeavesTheImageTheNewest) {
    SFixture f;
    f.device.settleFrame();
    f.device.clearColor();
    f.gl.clear();
    f.device.settleFrame();
    EXPECT_EQ(f.gl.count("ReadPixels"), 1U);
    EXPECT_EQ(countUploads(f.gl), 0U);
    EXPECT_FALSE(f.device.isFrameLocked());
    EXPECT_FALSE(f.device.isFrameOnTarget());
    EXPECT_EQ(f.pixel(0), std::byte{0x5A});
    f.device.settleFrame();
    EXPECT_EQ(f.gl.count("ReadPixels"), 1U);
}

constexpr common::SViewport kHeldArea{.x = 1, .y = 1, .width = 4, .height = 2};

// What is queued lands before the copy, and only a frame on the target can be held.
TEST(CGlDeviceFrame, AnAreaIsHeldFromAFrameOnTheTarget) {
    SFixture f;
    EXPECT_FALSE(f.device.holdArea(0, kHeldArea));
    f.device.clearColor();
    static_cast<void>(f.device.getBatch().addPolygon(3));
    f.gl.clear();
    ASSERT_TRUE(f.device.holdArea(0, kHeldArea));
    EXPECT_EQ(f.gl.count("DrawElements"), 1U);
    EXPECT_EQ(f.gl.count("BlitFramebuffer"), 1U);
    EXPECT_FALSE(f.device.returnArea(1));
}

// As an overlay taken off a shown frame returns one: the next frame's clear starts it without 2D,
// so its geometry is still smoothed.
TEST(CGlDeviceFrame, AClearAfterAnAreaIsReturnedStartsAFrameWithoutTwoD) {
    SFixture f;
    EXPECT_CALL(f.presenter, getAntialias()).WillRepeatedly(Return(EAntialias::Fxaa));
    EXPECT_CALL(f.presenter, presentScene(::testing::_, kWidth, kHeight)).Times(1);
    f.device.clearColor();
    ASSERT_TRUE(f.device.holdArea(0, kHeldArea));
    f.device.present();
    ASSERT_TRUE(f.device.returnArea(0));
    f.device.clearColor();
    f.drawTriangle();
    f.gl.clear();
    ASSERT_TRUE(f.device.lockFrame());
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
}

// An image that is the newest goes up first, so the frame round the area is kept.
TEST(CGlDeviceFrame, ReturningAnAreaPutsTheFrameOnTheTarget) {
    SFixture f;
    f.device.clearColor();
    ASSERT_TRUE(f.device.holdArea(0, kHeldArea));
    f.gl.clear();
    ASSERT_TRUE(f.device.returnArea(0));
    EXPECT_EQ(countUploads(f.gl), 0U);
    f.device.settleFrame();
    f.gl.clear();
    ASSERT_TRUE(f.device.returnArea(0));
    EXPECT_EQ(countUploads(f.gl), 1U);
    EXPECT_EQ(f.gl.count("BlitFramebuffer"), 1U);
    EXPECT_EQ(f.gl.count("ReadPixels"), 0U);
    EXPECT_TRUE(f.device.isFrameOnTarget());
}

TEST(CGlDeviceFrame, AnAreaReturnedToALockedFrameReachesItsImage) {
    SFixture f;
    f.device.clearColor();
    ASSERT_TRUE(f.device.holdArea(0, kHeldArea));
    ASSERT_TRUE(f.device.lockFrame());
    f.gl.clear();
    ASSERT_TRUE(f.device.returnArea(0));
    EXPECT_EQ(f.gl.count("ReadPixels"), 1U);
    EXPECT_TRUE(f.device.isFrameLocked());
    EXPECT_FALSE(f.device.isFrameOnTarget());
}

TEST(CGlDeviceFrame, AHeldAreaGoesWhenDroppedOrTheModeChanges) {
    SFixture f;
    f.device.clearColor();
    ASSERT_TRUE(f.device.holdArea(0, kHeldArea));
    ASSERT_TRUE(f.device.holdArea(1, kHeldArea));
    f.device.dropArea(0);
    EXPECT_FALSE(f.device.returnArea(0));
    ASSERT_TRUE(f.device.setMode(SFixture::kWidth, SFixture::kHeight, 32, f.scanlines));
    EXPECT_TRUE(f.device.returnArea(1));
    ASSERT_TRUE(f.device.setMode(SFixture::kWidth, SFixture::kHeight, 16, f.scanlines));
    EXPECT_FALSE(f.device.returnArea(1));
    f.device.clearColor();
    ASSERT_TRUE(f.device.holdArea(1, kHeldArea));
    f.gl.framebuffer_status = GL_FRAMEBUFFER_UNSUPPORTED;
    ASSERT_FALSE(f.device.setMode(SFixture::kWidth * 2, SFixture::kHeight, 32, f.scanlines));
    EXPECT_FALSE(f.device.returnArea(1));
}

TEST(CGlDeviceFrame, AFrameLeftOnTheTargetIsSmoothedAsItIsPresented) {
    SFixture f;
    f.drawTriangle();
    EXPECT_CALL(f.presenter, getAntialias()).WillRepeatedly(Return(EAntialias::Fxaa));
    EXPECT_CALL(f.presenter, presentScene(::testing::_, kWidth, kHeight));
    f.gl.clear();
    f.device.present();
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
}

// 2D over the scene is not smoothed with it.
TEST(CGlDeviceFrame, SpritesSmoothTheSceneUnderThemOnce) {
    SFixture f;
    f.drawTriangle();
    ASSERT_TRUE(f.device.endScene());
    EXPECT_CALL(f.presenter, getAntialias()).WillRepeatedly(Return(EAntialias::Fxaa));
    EXPECT_CALL(f.presenter, presentScene(::testing::_, kWidth, kHeight));
    f.gl.clear();
    f.device.beginSprites();
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
    f.device.present();
    EXPECT_EQ(f.gl.count("DrawArrays"), 1U);
}

} // namespace
} // namespace nocturne::platform::gl
