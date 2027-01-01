#pragma once

#include "common/fwd.h"
#include "common/video/presentation.h"
#include "core/color3i.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/frontend.h"
#include "core/fwd.h"
#include "core/loadingscreen.h"
#include "engine/alphabit/alphabitmap.h"
#include "engine/fwd.h"
#include "platform/fwd.h"
#include "platform/mrgltexturebasic.h"

#include <cstdint>
#include <string_view>

namespace nocturne::core {

// What the loading screen loads from, draws with, and reports its update count to.
struct SLevelLoaderOwners {
    const engine::CDosIo &dosio;
    engine::IScreenDevice &screen;
    engine::CSpecial &special;
    engine::C2d &two_d;
    const engine::CMatrix &matrix;
    engine::CDemonRenderer &renderer;
    CDemonSet &set;
    const CDFont &fonts;
    common::CWatcomRandom &crt_random;
    engine::CConsole &console;
    // The packages' loading pictures.
    const engine::SGameContent &content;
    // Its Upscaler, which the picture is enlarged as.
    const platform::IDisplay &display;
    // What the screen's least time up is measured by, and the window kept answering meanwhile.
    platform::IClock &clock;
    engine::IRawInput &raw_input;
};

// The loading screen: the moon, lit by a light that swings round it as loading goes on, behind
// a glow that fades in, either over the whole screen or in a window of its own, with a line of
// status text under it when it has the screen.
class CLevelLoader : public ILoadingScreen {
public:
    // show's image_variant for one of the pictures marked random, picked at random.
    static constexpr int kRandomImage = -1;
    static constexpr int kNoImage = -2;

    explicit CLevelLoader(const SLevelLoaderOwners &owners);

    void reset();
    // Starts a loading screen that is done after total_frames updates. The moon has the cleared
    // screen to itself, or a window in the top-right corner when use_custom_viewport is set.
    // image_variant, an index into the packages' pictures, draws that picture instead and puts
    // the moon in its window where it has one; kRandomImage picks one when the moon would have
    // had the screen.
    void show(int total_frames, bool use_custom_viewport, int image_variant) override;
    // Draws the picture again after a mode set has blanked the screen, placed for the new mode.
    // An indicator in the corner of another screen's picture, now gone, stops instead.
    void resume();
    // Without a window the step's text is centred in a black box near the bottom.
    void update(std::string_view text, bool clear_screen) override;
    // With everything loaded, keeps a screen still showing up for the packages' least time since
    // it was shown.
    void hold();
    // Stops the screen drawing and frees the moon, telling the console how many updates it had.
    void cleanup();

private:
    // An index into the pictures, or kNoImage when none is marked random.
    [[nodiscard]] int pickRandomPicture();
    // The picture shown, with the indicator's place on it.
    void drawPicture();
    enum class EIndicator : std::uint8_t { Moon, ProgressBar, Icon };
    // The packages' loading indicator; a style this build doesn't draw is fatal.
    [[nodiscard]] EIndicator getIndicator() const;
    // The packages' look for the style; without one, fatal.
    [[nodiscard]] const engine::SMoonIndicator &getMoonIndicator() const;
    [[nodiscard]] const engine::SProgressBarIndicator &getProgressBarIndicator() const;
    [[nodiscard]] const engine::SIconIndicator &getIconIndicator() const;
    void renderMoon();
    void renderGlow();
    void drawProgressBar(int window_width);
    void drawIcon();
    void drawStatus(const engine::SLoadingStatus &look, std::string_view text, int window_width,
                    int window_height);

    SLevelLoaderOwners owners_;
    CKeyFramedModel moon_;
    platform::SMRGLTextureBasic glow_texture_;
    bool enabled_ = false;
    // The clock's counter as the screen was shown.
    std::uint64_t shown_ = 0;
    // The picture shown, an index into the packages', or kNoImage.
    int picture_ = kNoImage;
    int current_frame_ = 0;
    int total_frames_ = 0;
    bool use_custom_viewport_ = false;
    int viewport_x_ = 0;
    int viewport_y_ = 0;
    int viewport_width_ = 0;
    int viewport_height_ = 0;
    // The moon's and the glow's colour, each channel 0 to 0xff00.
    CColor3i color_;
    // The icon indicator's: the picture's icon, if it has one, where the picture is, and where
    // the icon is on it.
    engine::CAlphaBitmap icon_;
    bool has_icon_ = false;
    SPictureArea icon_picture_;
    common::SViewport icon_place_;
};

} // namespace nocturne::core
