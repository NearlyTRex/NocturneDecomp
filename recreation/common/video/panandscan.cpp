#include "common/video/panandscan.h"

#include "common/video/widescreen.h"

#include <algorithm>
#include <cmath>

namespace nocturne::common {
namespace {

// How far, in scene rows, the focus drifts from the crop's middle before the crop follows, and
// how fast it closes the rest, a second.
constexpr float kDeadBand = 16.0F;
constexpr float kFollowRate = 6.0F;
// How fast a look reaches what is asked and goes back, a second.
constexpr float kLookRate = 5.0F;
// How much of the crop's travel a full look that stays covers in a second.
constexpr float kMoveRate = 1.5F;
// A longer frame counts as this, so a hitch doesn't jump.
constexpr float kLongestStep = 0.1F;

// The share of a distance closed in a step at a rate.
float easedShare(float rate, float step) {
    return 1.0F - std::exp(-rate * step);
}

} // namespace

void CPanAndScan::track(const SPanAndScanScene &scene) {
    if (!getSceneReframe(EWidescreen::PanAndScan, scene.screen)) {
        return;
    }
    const float rows = getSceneRowsShown(scene.screen);
    const float travel = static_cast<float>(kSceneSpace.height) - rows;
    const bool cut = camera_ != scene.camera;
    camera_ = scene.camera;
    // Held where it is while the focus is out of shot, but for a cut, which is centred.
    float target = tracked_;
    if (scene.cinematic || (cut && !scene.focus_row)) {
        target = travel * 0.5F;
    } else if (scene.focus_row) {
        target = std::clamp(*scene.focus_row - (rows * 0.5F), 0.0F, travel);
    }
    if (cut) {
        tracked_ = target;
        look_ = 0.0F;
        left_ = false;
    } else {
        const float step = std::clamp(scene.seconds, 0.0F, kLongestStep);
        follow(target, travel, step);
        lookAround(scene, travel, step);
    }
    shown_ = std::clamp(tracked_ - look_, 0.0F, travel);
}

std::optional<float> CPanAndScan::getTop() const {
    return camera_ ? std::optional(shown_) : std::nullopt;
}

void CPanAndScan::follow(float target, float travel, float step) {
    const float difference = target - tracked_;
    const float beyond = std::max(std::fabs(difference) - kDeadBand, 0.0F);
    tracked_ += std::copysign(beyond, difference) * easedShare(kFollowRate, step);
    // The screen may have changed since.
    tracked_ = std::clamp(tracked_, 0.0F, travel);
}

// Under a letterbox nothing moves the shot, and a look goes back whether it was to stay or not.
void CPanAndScan::lookAround(const SPanAndScanScene &scene, float travel, float step) {
    const float look = scene.cinematic ? 0.0F : scene.look;
    left_ = scene.look_stays && !scene.cinematic && (left_ || look != 0.0F);
    if (left_) {
        // The look is a speed, so a stick let go doesn't drag the view back with it; the crop
        // holds still as tracking moves on.
        look_ = tracked_ - std::clamp(shown_ - (look * travel * kMoveRate * step), 0.0F, travel);
        return;
    }
    // A full look reaches that edge of the shot from wherever the crop is.
    const float wanted = look >= 0.0F ? look * tracked_ : look * (travel - tracked_);
    look_ += (wanted - look_) * easedShare(kLookRate, step);
}

} // namespace nocturne::common
