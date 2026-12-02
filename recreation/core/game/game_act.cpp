#include "core/dfont/dfont.h"
#include "core/frontend.h"
#include "core/game/acttime.h"
#include "core/game/game.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/alphabit/alphabitmap.h"
#include "engine/font/bitfont.h"
#include "engine/package/gamecontent.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/display.h"
#include "support/newmsg/newmsg.h"

#include <format>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr int kImageWidth = 640;
constexpr int kImageHeight = 480;
constexpr int kFullAlpha = 0xffff;
// The character whose height spaces the lines.
constexpr int kLineHeightChar = 'X';
// The text's buffer held 20 lines of 256 characters.
constexpr int kMaxStatsLines = 20;
constexpr int kStatsLineLength = 0x100;

} // namespace

// The original drew the time then the body count at 640x480 whatever the screen; the layout
// names its stats in its own order, placed and scaled by its fit.
// nocedit 0x004e3800
// bw1 0x004d8700
// bw2 0x004bdc20
// bw3 0x004bfb50
void CGame::displayActStats(const support::CNewMsg &messages, const engine::SActStats &layout) {
    const std::string time = formatActTime(total_play_time_);
    const int body_count = damageable_enemy_count_;
    total_game_time_ += total_play_time_;
    total_kill_count_ += damageable_enemy_count_;
    total_play_time_ = 0.0F;
    const SPictureArea picture = getPictureArea(owners_.screen.getWindowWidth(),
                                                owners_.screen.getWindowHeight(), layout.fit);
    engine::CAlphaBitmap image(owners_.dosio, owners_.screen, owners_.special);
    image.load(layout.image, kImageWidth, kImageHeight);
    owners_.special.clearScreen();
    displayInPicture(image, picture, {.x = 0, .y = 0, .width = kImageWidth, .height = kImageHeight},
                     kFullAlpha, owners_.display.getUpscaler());
    std::string text;
    for (const engine::EActStat stat : layout.lines) {
        text += stat == engine::EActStat::Time
                    ? std::format("{}\n\n{}\n\n", messages.getLocalizedString("Level time"), time)
                    : std::format("{}\n\n{}\n\n", messages.getLocalizedString("Body count"),
                                  body_count);
    }
    engine::CBitFont &font = owners_.fonts.findFont(layout.font);
    const float scale = picture.getScale();
    owners_.three_d.setRenderAlpha(kFullAlpha);
    const engine::CBitFont::SWrappedText wrapped = font.wrapTextScaled(
        text, kMaxStatsLines, kStatsLineLength, picture.getWidth(layout.wrap_width), scale);
    const int left = picture.getX(layout.column_left);
    const int right = picture.getX(layout.column_right);
    int y = picture.getY(layout.top);
    for (const std::string &line : wrapped.lines) {
        const int width = font.getTextWidthScaled(line, scale);
        font.drawTextScaled(line, (left + right + 1 - width) / 2, y, layout.text_colour,
                            layout.shadow_colour, scale);
        y += wrapped.line_pitch;
    }
}

// The prompt is in the layout's corner, placed and scaled by its fit; without a layout there is
// none, and only the key is waited for.
void CGame::waitToContinue(const support::CNewMsg &messages, const engine::SActStats *layout) {
    const engine::EContinueWait wait =
        getContent().next_mission.value_or(engine::SNextMission{}).continue_wait;
    if (wait == engine::EContinueWait::None) {
        return;
    }
    if (wait == engine::EContinueWait::Key && layout != nullptr) {
        const SPictureArea picture = getPictureArea(owners_.screen.getWindowWidth(),
                                                    owners_.screen.getWindowHeight(), layout->fit);
        const float scale = picture.getScale();
        engine::CBitFont &font = owners_.fonts.findFont(layout->font);
        const std::string_view text = messages.getLocalizedString("Press any key to continue...");
        font.drawTextScaled(
            text, picture.getX(layout->prompt_right + 1) - font.getTextWidthScaled(text, scale),
            picture.getY(layout->prompt_foot) - font.getCharHeightScaled(kLineHeightChar, scale),
            layout->text_colour, layout->shadow_colour, scale);
    }
    owners_.screen.swapBuffers();
    owners_.two_d.clearInputAndWait();
    if (wait == engine::EContinueWait::Key) {
        static_cast<void>(owners_.raw_input.getNextKeypress(owners_.screen));
    }
}

} // namespace nocturne::core
