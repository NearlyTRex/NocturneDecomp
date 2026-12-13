#pragma once

#include "common/video/presentation.h"
#include "platform/window.h"

#include <deque>
#include <memory>

struct SDL_Window;

namespace nocturne::platform::sdl {

// An OpenGL window. Mouse positions arrive, and warps leave, in the game's render pixels,
// mapped through the letterbox CSdlDisplay draws. Needs a CSdlContext. While CMouseCapture
// wants the pointer it is held in SDL's relative mode, settled each time the events run out.
class CSdlWindow final : public IWindow {
public:
    // The clock times the game's warps, for the mouse capture.
    CSdlWindow(std::string_view title, int width, int height, IClock &clock);

    // For the display, which presents into this window.
    [[nodiscard]] SDL_Window *getSdlWindow() const;
    // The render resolution the mouse maps to; set by the display with each mode.
    void setLogicalSize(common::SExtent logical);

    [[nodiscard]] bool pollEvent(SWindowEvent &event) override;
    void warpMouse(int x, int y) override;
    void setMouseCapture(EMouseCapture capture) override;
    [[nodiscard]] EMouseCapture getMouseCapture() const override;
    [[nodiscard]] std::string getScancodeName(std::uint16_t scancode) override;
    void showMessageBox(std::string_view message, std::string_view title) override;
    void setTitle(std::string_view title) override;

private:
    struct SWindowDeleter {
        void operator()(SDL_Window *window) const;
    };

    [[nodiscard]] common::SPresentation getPresentation() const;
    // Holds or lets go of the pointer as the capture now wants; a pointer let go in the focused
    // window is warped to the game's point, so the game's cursor does not jump.
    void settlePointer();
    void warpTo(common::SPoint point);

    std::unique_ptr<SDL_Window, SWindowDeleter> window_;
    common::SExtent logical_;
    CMouseCapture capture_;
    // One SDL event can become several, such as a text event of several characters.
    std::deque<SWindowEvent> pending_;
};

} // namespace nocturne::platform::sdl
