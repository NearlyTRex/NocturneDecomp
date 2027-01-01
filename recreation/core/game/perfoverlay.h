#pragma once

#include "common/video/framestats.h"
#include "common/video/presentation.h"
#include "core/fwd.h"
#include "engine/frameoverlay.h"
#include "engine/fwd.h"
#include "platform/fwd.h"

#include <cstddef>
#include <functional>
#include <span>
#include <vector>

namespace nocturne::core {

struct SPerfOverlayOwners {
    CGame &game;
    const CDFont &fonts;
    engine::IScreenDevice &screen;
    engine::CSpecial &special;
    engine::C2d &two_d;
    engine::C3d &three_d;
    platform::IClock &clock;
    // The settings written to nocturne.ini, as the key changes one.
    std::function<void()> save_settings;
};

// The decomp's performance stats (its perf_overlay.h, NOCTURNE_AUTHENTIC_HOTKEYS), switched by a
// hotkey on any screen but a movie: in the top right corner, the frame rate, the mean and worst
// frame time over the last half second, how much of a frame went on showing it, and the
// resolution with the renderer in use.
class CPerfOverlay final : public engine::IFrameOverlay {
public:
    explicit CPerfOverlay(SPerfOverlayOwners owners);

    void drawOverFrame() override;
    void takeOffFrame(double present_seconds) override;

private:
    void drawLines(engine::CBitFont &font);
    // The rows' pixels under the area, kept as it is drawn over and then put back.
    void copyArea(bool put_back);

    SPerfOverlayOwners owners_;
    common::CFrameStats stats_;
    // Where the frame being shown has the readout, and what is under it: the renderer's held area,
    // or the rows' bytes. Neither once it is off.
    common::SViewport area_;
    bool held_ = false;
    std::vector<std::byte> under_;
};

} // namespace nocturne::core
