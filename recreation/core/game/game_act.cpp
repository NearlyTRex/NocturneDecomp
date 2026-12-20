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

struct SStatValues {
    float act_time = 0.0F;
    int act_kills = 0;
    float total_time = 0.0F;
    int total_kills = 0;
};

// The stat's heading and value, each followed by a blank line.
std::string formatStat(const support::CNewMsg &messages, engine::EActStat stat,
                       const SStatValues &values) {
    const auto line = [&messages](std::string_view heading, const auto &value) {
        return std::format("{}\n\n{}\n\n", messages.getLocalizedString(heading), value);
    };
    if (stat == engine::EActStat::Time) {
        return line("Level time", formatActTime(values.act_time));
    }
    if (stat == engine::EActStat::Kills) {
        return line("Body count", values.act_kills);
    }
    if (stat == engine::EActStat::TotalTime) {
        return line("Mission time", formatActTime(values.total_time));
    }
    return line("Total body count", values.total_kills);
}

} // namespace

// The original drew the time then the body count at 640x480 whatever the screen; the layout
// names its stats in its own order, placed and scaled by its fit, as the enhanced stats screen
// centres and scales them (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x004e3800
// bw1 0x004d8700
// bw2 0x004bdc20
// bw3 0x004bfb50
void CGame::displayActStats(const support::CNewMsg &messages, const engine::SActStats &layout) {
    const float act_time = total_play_time_;
    total_game_time_ += total_play_time_;
    total_kill_count_ += damageable_enemy_count_;
    total_play_time_ = 0.0F;
    drawStats(messages, layout, act_time, damageable_enemy_count_);
}

void CGame::drawStats(const support::CNewMsg &messages, const engine::SActStats &layout,
                      float act_time, int act_kills) {
    const SPictureArea picture = getPictureArea(owners_.screen.getWindowWidth(),
                                                owners_.screen.getWindowHeight(), layout.fit);
    engine::CAlphaBitmap image(owners_.dosio, owners_.screen, owners_.special);
    image.load(layout.image, kImageWidth, kImageHeight);
    owners_.special.clearScreen();
    displayInPicture(image, picture, {.x = 0, .y = 0, .width = kImageWidth, .height = kImageHeight},
                     kFullAlpha, owners_.display.getUpscaler());
    std::string text;
    for (const engine::EActStat stat : layout.lines) {
        text += formatStat(messages, stat,
                           {.act_time = act_time,
                            .act_kills = act_kills,
                            .total_time = total_game_time_,
                            .total_kills = total_kill_count_});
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

// The original's finished act showed its stats at 640x480 and left the game's time at its part of
// a second; the game's time stays whole here, and the play time starts again from nothing, as
// displayActStats has it. Nocturne showed "To be continued..." in the small editor font on a
// screen under 480 wide; here it is the layout's font, scaled. BW2's "To be continued..." ran
// for no time, and BW2 and BW3 went on from the credits to the stats; the packages say whether
// each comes. The whole time and the scaled layout are the enhanced screen's (the decomp's
// NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x004e3b90
// bw1 0x004d8a90
// bw2 0x004bdfb0
// bw3 0x004bfee0
void CGame::finishAct(const support::CNewMsg &messages) {
    const engine::SGameContent &content = getContent();
    const engine::SFinishedAct finished = content.finished_act.value_or(engine::SFinishedAct{});
    const engine::SActStats *layout =
        finished.act_stats ? engine::findActStats(content, *finished.act_stats) : nullptr;
    if (act_end == EActEnd::Credits) {
        if (layout != nullptr && finished.to_be_continued_seconds) {
            showToBeContinued(messages, *layout, *finished.to_be_continued_seconds);
        }
        owners_.two_d.clearInputAndWait();
        rollCredits();
        if (!finished.stats_after_credits) {
            return;
        }
    }
    const float act_time = total_play_time_;
    total_game_time_ += total_play_time_;
    total_kill_count_ += damageable_enemy_count_;
    total_play_time_ = 0.0F;
    if (layout == nullptr) {
        return;
    }
    drawStats(messages, *layout, act_time, damageable_enemy_count_);
    owners_.screen.swapBuffers();
    owners_.two_d.clearInputAndWait();
    static_cast<void>(owners_.raw_input.getNextKeypress(owners_.screen));
    owners_.two_d.clearInputAndWait();
}

void CGame::showToBeContinued(const support::CNewMsg &messages, const engine::SActStats &layout,
                              double seconds) {
    const int width = owners_.screen.getWindowWidth();
    const int height = owners_.screen.getWindowHeight();
    const float scale = getPictureArea(width, height, layout.fit).getScale();
    engine::CBitFont &font = owners_.fonts.findFont(layout.font);
    const std::string_view text = messages.getLocalizedString("To be continued...");
    const int x = (width - font.getTextWidthScaled(text, scale)) / 2;
    const int y = (height - font.getCharHeightScaled(kLineHeightChar, scale)) / 2;
    saveClockTime();
    double left = seconds;
    while (left > 0.0) {
        owners_.special.clearScreen();
        font.drawTextScaled(text, x, y, layout.text_colour, layout.shadow_colour, scale);
        owners_.screen.swapBuffers();
        updateDT();
        left -= getDeltaTimeFloat();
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
