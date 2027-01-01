#include "platform/gl/gldevice.h"
#include "platform/gl/glframepresenter.h"

#include <algorithm>
#include <utility>

namespace nocturne::platform::gl {

bool CGlDevice::lockFrame() {
    if (!hasMode()) {
        return false;
    }
    finishScene();
    if (target_ahead_) {
        filterScene();
        scene_.readBack(image_, layout_, pitch_);
        target_ahead_ = false;
    }
    scene_stretched_ = false;
    geometry_drawn_ = false;
    frame_locked_ = true;
    return true;
}

bool CGlDevice::unlockFrame() {
    if (!frame_locked_) {
        return false;
    }
    frame_locked_ = false;
    // The image is now the composite: the 3D read back at lock with the engine's 2D over it.
    scene_.upload(image_, layout_, width_, height_, pitch_);
    invalidate();
    frame_has_2d_ = true;
    return true;
}

bool CGlDevice::isFrameLocked() const {
    return frame_locked_;
}

bool CGlDevice::isFrameOnTarget() const {
    return target_ahead_ && !frame_locked_ && !hold_locked_ && !in_scene_;
}

void CGlDevice::settleFrame() {
    if (!isFrameOnTarget()) {
        return;
    }
    static_cast<void>(lockFrame());
    // Unlocked without an upload: the image is what the target holds.
    frame_locked_ = false;
}

bool CGlDevice::holdArea(int place, const common::SViewport &area) {
    if (!isFrameOnTarget()) {
        return false;
    }
    flush();
    filterScene();
    return held_areas_.hold(place, scene_.getFramebuffer(), area, height_);
}

bool CGlDevice::returnArea(int place) {
    if (!held_areas_.has(place)) {
        return false;
    }
    flush();
    // The rest of the image goes up first where it is the newest.
    if (!target_ahead_) {
        scene_.upload(image_, layout_, width_, height_, pitch_);
        invalidate();
    }
    held_areas_.giveBack(place, scene_.getFramebuffer(), height_);
    frame_has_2d_ = true;
    target_ahead_ = !frame_locked_;
    if (frame_locked_) {
        scene_.readBack(image_, layout_, pitch_);
    }
    return true;
}

void CGlDevice::dropArea(int place) {
    held_areas_.drop(place);
}

CGlSprites &CGlDevice::getSprites() {
    return sprites_;
}

void CGlDevice::beginSprites() {
    flush();
    filterScene();
    frame_has_2d_ = true;
    invalidate();
}

bool CGlDevice::lockHoldBuffer() {
    if (!hasMode()) {
        return false;
    }
    finishScene();
    pointEngineAt(hold_rows_);
    hold_locked_ = true;
    return true;
}

bool CGlDevice::unlockHoldBuffer() {
    if (!hasMode()) {
        return false;
    }
    pointEngineAt(rows_);
    hold_locked_ = false;
    // Stretched over the whole target, as the engine's own blit from the hold buffer was.
    scene_.upload(hold_, layout_, kHoldWidth, kHoldHeight,
                  kHoldWidth * common::getBytesPerPixel(layout_));
    invalidate();
    // The stretched composite is in the target and not in the frame image.
    target_ahead_ = true;
    scene_stretched_ = true;
    return true;
}

bool CGlDevice::beginOverlay(const SOverlayPlacement &placement) {
    if (!hasMode()) {
        return false;
    }
    flush();
    // A locked image goes up when it is unlocked.
    if (!target_ahead_ && !frame_locked_ && !in_scene_) {
        scene_.upload(image_, layout_, width_, height_, pitch_);
        invalidate();
    }
    filterScene();
    static_cast<void>(depth_.hold(scene_.getFramebuffer(), width_, height_));
    clearDepth();
    overlay_ = placement;
    overlay_opened_scene_ = beginScene();
    return true;
}

void CGlDevice::endOverlay() {
    if (!overlay_) {
        return;
    }
    flush();
    static_cast<void>(depth_.giveBack(scene_.getFramebuffer(), width_, height_));
    closeOverlay();
}

void CGlDevice::closeOverlay() {
    overlay_.reset();
    if (std::exchange(overlay_opened_scene_, false)) {
        in_scene_ = false;
    }
}

const std::optional<SOverlayPlacement> &CGlDevice::getOverlay() const {
    return overlay_;
}

// Smoothed at the scene's own pixels, then reframed for a wide screen, before anything is drawn
// over it.
void CGlDevice::filterScene() {
    const bool stretched = std::exchange(scene_stretched_, false);
    const bool geometry =
        std::exchange(geometry_drawn_, false) && !frame_has_2d_ && !frame_filtered_;
    if (!stretched && !geometry) {
        return;
    }
    frame_filtered_ = true;
    const GLuint scene = scene_.getFramebuffer();
    if (filter_.antialias(scene, width_, height_, presenter_.getAntialias())) {
        invalidate();
    }
    if (!stretched) {
        return;
    }
    const std::optional<common::SSceneReframe> reframe =
        presenter_.getSceneReframe(width_, height_);
    if (reframe && filter_.reframe(scene, width_, height_, *reframe)) {
        invalidate();
    }
}

void CGlDevice::clearColor() {
    if (!hasMode()) {
        return;
    }
    flush();
    scene_.bind();
    gl_.ClearColor(0.0F, 0.0F, 0.0F, 1.0F);
    gl_.Clear(GL_COLOR_BUFFER_BIT);
    frame_has_2d_ = false;
    // While locked the image is the frame, and unlocking would upload it over the clear.
    if (frame_locked_) {
        std::ranges::fill(image_, std::byte{0});
        target_ahead_ = false;
        return;
    }
    target_ahead_ = true;
}

void CGlDevice::clearDepth() {
    if (!hasMode()) {
        return;
    }
    flush();
    scene_.bind();
    pipeline_.enableDepthWrite();
    gl_.ClearDepth(1.0);
    gl_.Clear(GL_DEPTH_BUFFER_BIT);
}

void CGlDevice::clearDepthBox(const SDepthRect &rect) {
    if (!hasMode() || rect.right <= rect.left || rect.bottom <= rect.top) {
        return;
    }
    flush();
    scene_.bind();
    // A clear honours the scissor, which makes it the engine's rectangle fill of the depth
    // surface.
    gl_.Enable(GL_SCISSOR_TEST);
    gl_.Scissor(rect.left, height_ - rect.bottom, rect.right - rect.left, rect.bottom - rect.top);
    pipeline_.enableDepthWrite();
    gl_.ClearDepth(1.0);
    gl_.Clear(GL_DEPTH_BUFFER_BIT);
    gl_.Disable(GL_SCISSOR_TEST);
}

} // namespace nocturne::platform::gl
