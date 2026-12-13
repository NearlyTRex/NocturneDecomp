#include "platform/mousecapture.h"

#include <algorithm>
#include <cstdint>

namespace nocturne::platform {
namespace {

// How close together mouse-look's warps come, and how recently the last came, in fractions of a
// second: a frame every half second is slower than any play.
constexpr std::uint64_t kLookWithinDivisor = 2;
// Mouse-look is two warps close together; one alone is a menu's.
constexpr int kWarpsTimed = 2;

double clampInto(double value, int size) {
    return std::clamp(value, 0.0, static_cast<double>(std::max(size - 1, 0)));
}

} // namespace

CMouseCapture::CMouseCapture(IClock &clock) : clock_(clock) {}

void CMouseCapture::setMode(EMouseCapture mode) {
    mode_ = mode;
}

EMouseCapture CMouseCapture::getMode() const {
    return mode_;
}

void CMouseCapture::noteWarp() {
    warp_before_ = last_warp_;
    last_warp_ = clock_.getCounter();
    warps_ = std::min(warps_ + 1, kWarpsTimed);
}

bool CMouseCapture::isWanted(bool focused) {
    if (refused_ || !focused || mode_ == EMouseCapture::Off) {
        return false;
    }
    if (mode_ == EMouseCapture::Always) {
        return true;
    }
    if (warps_ < kWarpsTimed) {
        return false;
    }
    const std::uint64_t within = clock_.getCounterFrequency() / kLookWithinDivisor;
    return clock_.getCounter() - last_warp_ <= within && last_warp_ - warp_before_ <= within;
}

void CMouseCapture::refuse() {
    refused_ = true;
}

void CMouseCapture::hold(double window_x, double window_y,
                         const common::SPresentation &presentation) {
    x_ = window_x;
    y_ = window_y;
    keepInside(presentation);
    held_ = true;
}

void CMouseCapture::release() {
    held_ = false;
}

bool CMouseCapture::isHeld() const {
    return held_;
}

common::SPoint CMouseCapture::move(double dx, double dy,
                                   const common::SPresentation &presentation) {
    x_ += dx;
    y_ += dy;
    keepInside(presentation);
    return getPoint(presentation);
}

common::SPoint CMouseCapture::getPoint(const common::SPresentation &presentation) const {
    return common::windowToLogical(presentation,
                                   {.x = static_cast<int>(x_), .y = static_cast<int>(y_)});
}

void CMouseCapture::place(common::SPoint point, const common::SPresentation &presentation) {
    const common::SPoint from = common::logicalToWindow(presentation, getPoint(presentation));
    const common::SPoint to = common::logicalToWindow(presentation, point);
    x_ += to.x - from.x;
    y_ += to.y - from.y;
    keepInside(presentation);
    // What was left over can carry the point over a pixel's edge, as past the frame's edge in a
    // letterbox; then the middle of the asked-for pixel, which is always on it.
    if (getPoint(presentation) != point) {
        x_ = to.x;
        y_ = to.y;
    }
}

void CMouseCapture::keepInside(const common::SPresentation &presentation) {
    x_ = clampInto(x_, presentation.window.width);
    y_ = clampInto(y_, presentation.window.height);
}

} // namespace nocturne::platform
