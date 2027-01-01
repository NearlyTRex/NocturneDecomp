#pragma once

namespace nocturne::common {

// The last half second's frames; all zero until one has passed.
struct SFrameStats {
    double frames_per_second = 0.0;
    double mean_seconds = 0.0;
    double worst_seconds = 0.0;
    // How much of the mean went on showing the frame.
    double present_seconds = 0.0;

    bool operator==(const SFrameStats &) const = default;
};

// Frame times for a readout on the screen, renewed every half second so they can be read.
class CFrameStats {
public:
    // A frame at `now_seconds`, on a clock that only goes forward.
    void addFrame(double now_seconds);
    // How long showing that frame took.
    void addPresent(double seconds);
    // The next frame is the first.
    void reset();
    [[nodiscard]] const SFrameStats &get() const;

private:
    bool started_ = false;
    double window_start_ = 0.0;
    double last_frame_ = 0.0;
    int frames_ = 0;
    double worst_ = 0.0;
    double present_ = 0.0;
    SFrameStats stats_;
};

} // namespace nocturne::common
