#include "platform/gl/gldevice.h"

#include "platform/gl/glframepresenter.h"
#include "platform/log.h"

#include <algorithm>
#include <optional>

namespace nocturne::platform::gl {
namespace {

std::vector<void *> makeRows(std::vector<std::byte> &pixels, int pitch, int height) {
    std::vector<void *> rows(static_cast<std::size_t>(height));
    for (std::size_t y = 0; y < rows.size(); ++y) {
        rows[y] = &pixels[y * static_cast<std::size_t>(pitch)];
    }
    return rows;
}

} // namespace

CGlDevice::CGlDevice(const SGlApi &gl, IGlFramePresenter &presenter, ILog &log)
    : gl_(gl), presenter_(presenter), log_(log), quad_(gl), pipeline_(gl), textures_(gl, log),
      scene_(gl, quad_), depth_(gl, log), held_areas_(gl, log), filter_(gl, quad_, log),
      batch_(kBatchVertices, kBatchIndices), sprites_(gl, *this) {}

bool CGlDevice::setMode(int width, int height, int bits_per_pixel, std::span<void *> scanlines) {
    const std::optional<common::EPixelLayout> layout = common::layoutForDepth(bits_per_pixel);
    if (!layout || *layout == common::EPixelLayout::Indexed8 || width <= 0 || height <= 0) {
        log_.print(ELogSubsystem::Render, "{}x{} at {} bits per pixel is no mode this renderer has",
                   width, height, bits_per_pixel);
        return false;
    }
    if (!scene_.resize(width, height)) {
        // The old target is gone, so the mode is too; the image stays allocated because the
        // engine's rows still point into it.
        in_scene_ = false;
        frame_locked_ = false;
        hold_locked_ = false;
        target_ahead_ = false;
        closeOverlay();
        held_areas_.dropAll();
        batch_.reset();
        log_.print(ELogSubsystem::Render, "no scene target at {}x{}", width, height);
        return false;
    }
    // A new target was cleared with depth writes on.
    invalidate();
    const bool moved = width != width_ || height != height_ || *layout != layout_;
    layout_ = *layout;
    width_ = width;
    height_ = height;
    const int bytes = common::getBytesPerPixel(layout_);
    pitch_ = width * bytes;
    image_.assign(static_cast<std::size_t>(pitch_) * static_cast<std::size_t>(height),
                  std::byte{0});
    rows_ = makeRows(image_, pitch_, height);
    const int hold_pitch = kHoldWidth * bytes;
    hold_.assign(static_cast<std::size_t>(hold_pitch) * kHoldHeight, std::byte{0});
    hold_rows_ = makeRows(hold_, hold_pitch, kHoldHeight);
    engine_rows_ = scanlines;
    pointEngineAt(rows_);
    frame_locked_ = false;
    hold_locked_ = false;
    target_ahead_ = false;
    scene_stretched_ = false;
    geometry_drawn_ = false;
    frame_has_2d_ = false;
    frame_filtered_ = false;
    closeOverlay();
    pipeline_.setTargetSize(width, height);
    // The engine reloads its assets around a resolution change, so a name can come back
    // naming different pixels at the same dimension. A mode re-asserted unchanged keeps them.
    if (moved) {
        textures_.release();
        sprites_.release();
        held_areas_.dropAll();
    }
    log_.print(ELogSubsystem::Render, "mode {}x{} at {} bits per pixel{}", width, height,
               bits_per_pixel, moved ? ", textures dropped" : "");
    return true;
}

int CGlDevice::getWidth() const {
    return width_;
}

int CGlDevice::getHeight() const {
    return height_;
}

int CGlDevice::getBitsPerPixel() const {
    return hasMode() ? common::getBytesPerPixel(layout_) * 8 : 0;
}

bool CGlDevice::beginScene() {
    if (!hasMode() || in_scene_) {
        return false;
    }
    sprites_.endRun();
    in_scene_ = true;
    return true;
}

bool CGlDevice::endScene() {
    if (!in_scene_) {
        return false;
    }
    finishScene();
    return true;
}

bool CGlDevice::isInScene() const {
    return in_scene_;
}

common::CPolygonBatch &CGlDevice::getBatch() {
    return batch_;
}

void CGlDevice::flush() {
    if (!batch_.getIndices().empty()) {
        scene_.bind();
        pipeline_.draw(batch_.getVertices(), batch_.getIndices());
        target_ahead_ = true;
        geometry_drawn_ = true;
    }
    batch_.reset();
}

CGlPipeline &CGlDevice::getPipeline() {
    return pipeline_;
}

CGlTextureCache &CGlDevice::getTextures() {
    return textures_;
}

void CGlDevice::beginReflectionPass() {
    ++reflection_depth_;
}

void CGlDevice::endReflectionPass() {
    reflection_depth_ = std::max(reflection_depth_ - 1, 0);
}

void CGlDevice::bindTexture(GLuint texture) {
    const bool reflection = reflection_depth_ > 0;
    pipeline_.setReflection(reflection);
    textures_.bind(texture, pipeline_.getState(), reflection);
}

bool CGlDevice::saveDepth(int slot) {
    if (!hasMode()) {
        return false;
    }
    flush();
    return depth_.save(slot, scene_.getFramebuffer(), width_, height_);
}

bool CGlDevice::restoreDepth(int slot, const SDepthRect &rect) {
    if (!hasMode()) {
        return false;
    }
    flush();
    return depth_.restore(slot, scene_.getFramebuffer(), rect, height_);
}

void CGlDevice::present() {
    if (!hasMode()) {
        return;
    }
    finishScene();
    // A frame whose 2D never went through the image has had no lock to filter its scene.
    if (isFrameOnTarget()) {
        filterScene();
    }
    presenter_.presentScene(scene_.getColorTexture(), width_, height_);
    invalidate();
    geometry_drawn_ = false;
    frame_has_2d_ = false;
    frame_filtered_ = false;
}

void CGlDevice::finishScene() {
    flush();
    in_scene_ = false;
}

void CGlDevice::invalidate() {
    pipeline_.invalidate();
    textures_.invalidateBinding();
}

void CGlDevice::pointEngineAt(std::span<void *const> rows) {
    const std::size_t count = std::min(rows.size(), engine_rows_.size());
    std::ranges::copy(rows.first(count), engine_rows_.begin());
}

bool CGlDevice::hasMode() const {
    return scene_.getFramebuffer() != 0;
}

} // namespace nocturne::platform::gl
