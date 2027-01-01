#pragma once

#include "common/video/presentation.h"

#include <optional>

namespace nocturne::common {

// What a scene hands the crop that fills a screen wider than 4:3.
struct SPanAndScanScene {
    SExtent screen;
    // A change of camera is a cut.
    int camera = 0;
    // The focus's height in scene rows; none while it is out of shot.
    std::optional<float> focus_row;
    // The letterbox is up, the shot framed by the cutscene.
    bool cinematic = false;
    // The player's look, 1 all the way up and -1 all the way down.
    float look = 0.0F;
    // A look moves the crop and leaves it there until a cut, rather than going back once let go.
    bool look_stays = false;
    float seconds = 0.0F;
};

// Where the pan-and-scan crop's top is: eased after the focus once that drifts from its middle,
// moved by the player's look, centred under a letterbox. The original had no crop; this is the
// decomp's gl/widescreen.h.
class CPanAndScan {
public:
    // Once a scene. A screen that isn't cropped leaves it where it was.
    void track(const SPanAndScanScene &scene);
    // In scene rows; none before the first scene.
    [[nodiscard]] std::optional<float> getTop() const;

private:
    void follow(float target, float travel, float step);
    void lookAround(const SPanAndScanScene &scene, float travel, float step);

    // None before the first scene.
    std::optional<int> camera_;
    // The top as tracking has it, how far the look moves it up from there, and where that is.
    float tracked_ = 0.0F;
    float look_ = 0.0F;
    float shown_ = 0.0F;
    // The player moved it there to stay.
    bool left_ = false;
};

} // namespace nocturne::common
