#pragma once

#include "common/video/presentation.h"
#include "platform/clock.h"

#include <cstdint>

namespace nocturne::platform {

// When the window holds the mouse pointer. The values are what [Control] mouseCapture stores.
enum class EMouseCapture : std::uint8_t {
    // Never: the cursor is warped as the original warped it.
    Off,
    // While mouse-look runs, which puts the cursor back in the middle every frame.
    InGame,
    // All the time, menus too.
    Always,
};
inline constexpr int kMouseCaptureCount = 3;

// The pointer held by the window. Mouse-look reads how far the cursor has moved from the middle
// of the screen and warps it back there every frame, so the system's pointer, hidden, is flung
// about and pulled back all through play. macOS takes a quick flick of it for a shake and draws
// its giant locate-me pointer over the game, and a flick faster than a frame carries it out of
// the window, where a click is another program's.
//
// Held, the window reads only the pointer's movement and the system's pointer stays put; the
// game's point is kept here instead, in window units so movement smaller than a game pixel adds
// up, and a warp moves it rather than the system's pointer. The window holds it only while it is
// shown and has the focus, so switching to another program always hands the pointer back.
class CMouseCapture {
public:
    // The clock times the game's warps, for InGame.
    explicit CMouseCapture(IClock &clock);

    void setMode(EMouseCapture mode);
    [[nodiscard]] EMouseCapture getMode() const;

    // The game warped the cursor, as mouse-look does every frame.
    void noteWarp();
    // Whether the pointer is to be held now by a window that is, or is not, shown with the focus.
    // InGame wants it once the game has warped at least twice, each within half a second of the
    // one before and the last within half a second of now: menus warp once if at all.
    [[nodiscard]] bool isWanted(bool focused);
    // The window could not hold the pointer; it is never wanted again.
    void refuse();

    // Held from the system pointer's window point.
    void hold(double window_x, double window_y, const common::SPresentation &presentation);
    void release();
    [[nodiscard]] bool isHeld() const;

    // Moves the held point by window units, kept inside the window; the game's point after it.
    common::SPoint move(double dx, double dy, const common::SPresentation &presentation);
    // The held point in the game's coordinates.
    [[nodiscard]] common::SPoint getPoint(const common::SPresentation &presentation) const;
    // Puts the held point on the game's `point`, as a warp asks. What was left over within the
    // game pixel goes with it, so slow movement still adds up; the game's point is `point`
    // afterwards either way.
    void place(common::SPoint point, const common::SPresentation &presentation);

private:
    void keepInside(const common::SPresentation &presentation);

    IClock &clock_;
    EMouseCapture mode_ = EMouseCapture::InGame;
    bool refused_ = false;
    bool held_ = false;
    // The game's last two warps, by the clock's counter, and how many there have been, up to two.
    std::uint64_t last_warp_ = 0;
    std::uint64_t warp_before_ = 0;
    int warps_ = 0;
    // The held point, in window units.
    double x_ = 0.0;
    double y_ = 0.0;
};

} // namespace nocturne::platform
