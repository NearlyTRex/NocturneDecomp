#pragma once

namespace nocturne::engine {

// Drawn over each frame as it is shown, whatever screen drew it, and taken off once it has been:
// a screen may show one picture for many frames, or keep the frame behind a window it opens.
class IFrameOverlay {
public:
    virtual ~IFrameOverlay() = default;

    // Before the frame is shown, the rows being those it is shown from.
    virtual void drawOverFrame() = 0;
    // After it, with how long showing it took.
    virtual void takeOffFrame(double present_seconds) = 0;
};

} // namespace nocturne::engine
