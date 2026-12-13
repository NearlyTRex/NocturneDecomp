#pragma once

#include "platform/window.h"

#include <gmock/gmock.h>

namespace nocturne::platform {

// The mouse capture is kept as set, In game until then, as the window keeps it.
class MockWindow : public IWindow {
public:
    MockWindow() {
        ON_CALL(*this, setMouseCapture).WillByDefault([this](EMouseCapture capture) {
            mouse_capture_ = capture;
        });
        ON_CALL(*this, getMouseCapture).WillByDefault([this] { return mouse_capture_; });
    }

    MOCK_METHOD(bool, pollEvent, (SWindowEvent & event), (override));
    MOCK_METHOD(void, warpMouse, (int x, int y), (override));
    MOCK_METHOD(void, setMouseCapture, (EMouseCapture capture), (override));
    MOCK_METHOD(EMouseCapture, getMouseCapture, (), (const, override));
    MOCK_METHOD(std::string, getScancodeName, (std::uint16_t scancode), (override));
    MOCK_METHOD(void, showMessageBox, (std::string_view message, std::string_view title),
                (override));
    MOCK_METHOD(void, setTitle, (std::string_view title), (override));

private:
    EMouseCapture mouse_capture_ = EMouseCapture::InGame;
};

} // namespace nocturne::platform
