#include "common/video/framestats.h"

#include <algorithm>

namespace nocturne::common {
namespace {

constexpr double kWindowSeconds = 0.5;

} // namespace

void CFrameStats::addFrame(double now_seconds) {
    if (!started_) {
        started_ = true;
        window_start_ = now_seconds;
        last_frame_ = now_seconds;
        return;
    }
    ++frames_;
    worst_ = std::max(worst_, now_seconds - last_frame_);
    last_frame_ = now_seconds;
    const double elapsed = now_seconds - window_start_;
    if (elapsed < kWindowSeconds) {
        return;
    }
    stats_ = {.frames_per_second = frames_ / elapsed,
              .mean_seconds = elapsed / frames_,
              .worst_seconds = worst_,
              .present_seconds = present_ / frames_};
    window_start_ = now_seconds;
    frames_ = 0;
    worst_ = 0.0;
    present_ = 0.0;
}

void CFrameStats::addPresent(double seconds) {
    present_ += seconds;
}

void CFrameStats::reset() {
    *this = {};
}

const SFrameStats &CFrameStats::get() const {
    return stats_;
}

} // namespace nocturne::common
