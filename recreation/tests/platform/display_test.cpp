#include "platform/display.h"
#include "platform/upscaler.h"

#include <gtest/gtest.h>

#include <optional>
#include <type_traits>
#include <vector>

namespace nocturne::platform {
namespace {

TEST(IDisplay, IsAbstractWithVirtualDestructor) {
    static_assert(std::is_abstract_v<IDisplay>);
    static_assert(std::has_virtual_destructor_v<IDisplay>);
}

TEST(IDisplay, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&IDisplay::setDisplayMode), bool (IDisplay::*)(int, int, int)>);
    static_assert(
        std::is_same_v<decltype(&IDisplay::getPixelFormat), common::SPixelFormat (IDisplay::*)()>);
    static_assert(std::is_same_v<decltype(&IDisplay::setPalette),
                                 void (IDisplay::*)(std::span<const std::uint8_t, 768>)>);
    static_assert(std::is_same_v<decltype(&IDisplay::present),
                                 void (IDisplay::*)(std::span<const std::byte>, int)>);
    static_assert(
        std::is_same_v<decltype(&IDisplay::setWindowMode), void (IDisplay::*)(EWindowMode)>);
    static_assert(
        std::is_same_v<decltype(&IDisplay::getWindowMode), EWindowMode (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::setWindowSize), void (IDisplay::*)(int, int)>);
    static_assert(std::is_same_v<decltype(&IDisplay::setDisplayIndex), void (IDisplay::*)(int)>);
    static_assert(std::is_same_v<decltype(&IDisplay::getDisplayIndex), int (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::setFullscreenSize),
                                 void (IDisplay::*)(EFullscreenSize)>);
    static_assert(std::is_same_v<decltype(&IDisplay::getFullscreenSize),
                                 EFullscreenSize (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::setRefreshRate), void (IDisplay::*)(int)>);
    static_assert(std::is_same_v<decltype(&IDisplay::getRefreshRate), int (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::setVsync), void (IDisplay::*)(bool)>);
    static_assert(std::is_same_v<decltype(&IDisplay::getVsync), bool (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::setFrameLimit), void (IDisplay::*)(int)>);
    static_assert(std::is_same_v<decltype(&IDisplay::getFrameLimit), int (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::getDisplays),
                                 std::vector<SDisplayInfo> (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::setUpscaler), void (IDisplay::*)(EUpscaler)>);
    static_assert(
        std::is_same_v<decltype(&IDisplay::getUpscaler), EUpscaler (IDisplay::*)() const>);
    static_assert(
        std::is_same_v<decltype(&IDisplay::setUpscalerSharpness), void (IDisplay::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&IDisplay::getUpscalerSharpness), int (IDisplay::*)() const>);
    static_assert(
        std::is_same_v<decltype(&IDisplay::setAntialias), void (IDisplay::*)(EAntialias)>);
    static_assert(
        std::is_same_v<decltype(&IDisplay::getAntialias), EAntialias (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::setWidescreen),
                                 void (IDisplay::*)(common::EWidescreen)>);
    static_assert(std::is_same_v<decltype(&IDisplay::getWidescreen),
                                 common::EWidescreen (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::setSceneCropTop),
                                 void (IDisplay::*)(std::optional<float>)>);
    static_assert(std::is_same_v<decltype(&IDisplay::getSceneCropTop),
                                 std::optional<float> (IDisplay::*)() const>);
    static_assert(std::is_same_v<decltype(&IDisplay::captureNextFrame), void (IDisplay::*)()>);
    static_assert(std::is_same_v<decltype(&IDisplay::takeCapturedFrame),
                                 std::optional<SWindowPicture> (IDisplay::*)()>);
}

// A picture starts empty: no size and no pixels.
TEST(SWindowPicture, StartsEmpty) {
    const SWindowPicture picture;
    EXPECT_EQ(picture.width, 0);
    EXPECT_EQ(picture.height, 0);
    EXPECT_TRUE(picture.rgb.empty());
}

TEST(EAntialias, KeepsThePersistedValues) {
    static_assert(static_cast<int>(EAntialias::Off) == 0);
    static_assert(static_cast<int>(EAntialias::Fxaa) == 1);
    static_assert(kAntialiasCount == 2);
}

TEST(EUpscaler, KeepsThePersistedValues) {
    static_assert(static_cast<int>(EUpscaler::Standard) == 0);
    static_assert(static_cast<int>(EUpscaler::Nearest) == 1);
    static_assert(static_cast<int>(EUpscaler::Smooth) == 2);
    static_assert(static_cast<int>(EUpscaler::Fsr) == 3);
    static_assert(static_cast<int>(EUpscaler::Lanczos) == 4);
    static_assert(static_cast<int>(EUpscaler::Gsr) == 5);
    static_assert(static_cast<int>(EUpscaler::Nis) == 6);
    static_assert(static_cast<int>(EUpscaler::Xbr) == 7);
    static_assert(kUpscalerCount == 8);
}

TEST(EUpscaler, FsrGsrAndNisSharpen) {
    std::vector<EUpscaler> sharpening;
    for (int value = 0; value < kUpscalerCount; ++value) {
        const auto upscaler = static_cast<EUpscaler>(value);
        if (getUpscalerSharpens(upscaler)) {
            sharpening.push_back(upscaler);
        }
    }
    EXPECT_EQ(sharpening, (std::vector{EUpscaler::Fsr, EUpscaler::Gsr, EUpscaler::Nis}));
}

TEST(EWindowMode, KeepsThePersistedValues) {
    static_assert(static_cast<int>(EWindowMode::Windowed) == 0);
    static_assert(static_cast<int>(EWindowMode::Fullscreen) == 1);
    static_assert(static_cast<int>(EWindowMode::Borderless) == 2);
}

} // namespace
} // namespace nocturne::platform
