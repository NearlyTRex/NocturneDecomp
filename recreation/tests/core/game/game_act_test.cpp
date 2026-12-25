#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/dfont/dfont.h"
#include "core/game/game.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/font/font.h"
#include "engine/keys/keys.h"
#include "engine/light/light.h"
#include "engine/matrix/matrix.h"
#include "engine/menuinput.h"
#include "engine/package/gamecontent.h"
#include "engine/special/special.h"
#include "engine/texture/currenttexture.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/menufontfiles.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/engine/gamepadinputparts.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/shippedgamecontent.h"
#include "tests/mocks/platform/mockclipboard.h"
#include "tests/mocks/platform/mockclock.h"
#include "tests/mocks/platform/mockdisplay.h"
#include "tests/mocks/platform/mockosfontfactory.h"
#include "tests/mocks/platform/mockrenderer.h"
#include "tests/mocks/sound/sndmainfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

constexpr int kWidth = 640;
constexpr int kHeight = 480;
// The default text colour, as the font colours give it.
constexpr std::uint32_t kTextPixel = 0xf6f6f6U;
// Nocturne's stats: the column, its top, and the prompt's right edge and foot.
constexpr int kColumnLeft = 448;
constexpr int kColumnRight = 639;
constexpr int kColumnTop = 240;
constexpr int kPromptRight = 639;
constexpr int kPromptFoot = 475;

// The act's screens on a 640x480 screen with Nocturne's packages, the menus' block fonts drawing
// them over a stats image of one colour.
class CGameActTest : public sound::CSndMainFixture {
protected:
    CGameActTest() {
        givenMenuFontFiles([this](const std::string &name, const std::string &contents) {
            givenFile(name, contents);
        });
        givenFile("msglist.txt", "; version\n0\n; use OS fonts\n0\n; font\n\"Arial\"\n");
        messages_.readMessageFile("msglist.txt");
        fonts_.initFonts();
        two_d_.setupViewportAndClipping(0, 0, kWidth - 1, kHeight - 1);
        givenStatsImage(0x11, 0x22, 0x33);
        ON_CALL(raw_input_, getKeyboardState()).WillByDefault([this] {
            return std::span<std::uint8_t, engine::IRawInput::kInputCodeCount>(keyboard_);
        });
    }

    void givenStatsImage(std::uint8_t red, std::uint8_t green, std::uint8_t blue) {
        givenFile("art\\stats.raw", std::string(std::size_t{kWidth} * kHeight, '\x01'));
        givenFile("art\\stats.act", engine::makePalette({0, 0, 0, red, green, blue}));
    }

    void givenStats(std::string_view stats) {
        const std::string text = std::string("Game stats\n") + std::string(stats);
        common::CTextScanner scanner(text);
        game_.loadGameStats(scanner);
    }

    [[nodiscard]] std::string savedStats() const {
        CSaveText save;
        game_.saveGameStats(save);
        return save.getText();
    }

    [[nodiscard]] std::vector<std::uint32_t> shot() const {
        std::vector<std::uint32_t> pixels;
        for (int y = 0; y < kHeight; ++y) {
            for (int x = 0; x < kWidth; ++x) {
                pixels.push_back(screen_.pixel(x, y));
            }
        }
        return pixels;
    }

    // The lines centred in the column a pitch apart from its top, on a black screen.
    [[nodiscard]] std::vector<std::uint32_t> drawnLines(const std::vector<std::string> &lines) {
        screen_.fill(0);
        engine::CBitFont &font = *fonts_.getThemeFont();
        int y = kColumnTop;
        for (const std::string &line : lines) {
            font.drawText(line, (kColumnLeft + kColumnRight + 1 - font.getTextWidth(line)) / 2, y,
                          0xf8, 0);
            y += font.getCharHeight('X');
        }
        return shot();
    }

    // Whether any text pixel is outside the box.
    [[nodiscard]] bool textOutside(int left, int top, int right, int bottom) const {
        for (int y = 0; y < kHeight; ++y) {
            for (int x = 0; x < kWidth; ++x) {
                const bool inside = x >= left && x <= right && y >= top && y <= bottom;
                if (!inside && screen_.pixel(x, y) == kTextPixel) {
                    return true;
                }
            }
        }
        return false;
    }

    [[nodiscard]] bool anyText() const {
        return textOutside(kWidth, kHeight, -1, -1);
    }

    void givenContinue(engine::EContinueWait wait) {
        content_.next_mission = engine::SNextMission{.continue_wait = wait};
    }

    // Nocturne's layout.
    [[nodiscard]] const engine::SActStats &layout() const {
        return common::required(engine::findActStats(content_, "standard"));
    }

    std::array<std::uint8_t, engine::IRawInput::kInputCodeCount> keyboard_{};
    engine::CMemoryScreen screen_{kWidth, kHeight, 32};
    NiceMock<engine::MockRawInput> raw_input_;
    engine::C2d two_d_{dosio_, screen_, raw_input_};
    engine::CLight light_;
    engine::CMatrix matrix_{two_d_, light_};
    engine::C3d three_d_{matrix_};
    NiceMock<platform::MockRenderer> renderer_;
    engine::SCurrentTexture current_texture_;
    engine::CSpecial special_{renderer_, screen_, two_d_, matrix_, three_d_, current_texture_};
    engine::CKeys keys_{raw_input_, screen_};
    engine::SGamepadInputParts gamepad_;
    engine::CMenuInput menu_input_{keys_, gamepad_.input};
    NiceMock<engine::MockGameClock> game_clock_;
    NiceMock<platform::MockClock> clock_;
    NiceMock<platform::MockClipboard> clipboard_;
    shape::CEditorTools editor_tools_{{.two_d = two_d_,
                                       .matrix = matrix_,
                                       .three_d = three_d_,
                                       .screen = screen_,
                                       .special = special_,
                                       .keys = keys_,
                                       .raw_input = raw_input_,
                                       .game_clock = game_clock_,
                                       .clock = clock_,
                                       .clipboard = clipboard_,
                                       .content = content_}};
    engine::CFontColors colors_;
    NiceMock<platform::MockOsFontFactory> os_fonts_;
    support::CNewMsg messages_{dosio_};
    CDFont fonts_{dosio_,    screen_,   two_d_,        three_d_, colors_,
                  os_fonts_, messages_, editor_tools_, content_};
    engine::SGameContent content_ = engine::getShippedGameContent();
    NiceMock<platform::MockDisplay> display_;
    CGame game_{{.clock = game_clock_,
                 .dosio = dosio_,
                 .screen = screen_,
                 .special = special_,
                 .two_d = two_d_,
                 .three_d = three_d_,
                 .menu_input = menu_input_,
                 .fonts = fonts_,
                 .sound_main = sound_,
                 .keys = keys_,
                 .raw_input = raw_input_,
                 .gamepad = gamepad_.input,
                 .content = content_,
                 .display = display_,
                 .local_time = [] { return std::tm{}; },
                 .messages = messages_}};
};

// The act's play time and body count go to the game's, and the act's time starts again.
TEST_F(CGameActTest, TheActsStatsAreAddedToTheGames) {
    givenStats("12.5,40.25,3,7\n");
    game_.displayActStats(messages_, layout());
    EXPECT_EQ(savedStats(), "Game stats\n0.000000,52.750000,3,10\n");
}

// The stats image fills the screen, the act's time and body count headed and a line apart down
// its column, each centred in it, with nothing drawn outside it; nothing is presented.
TEST_F(CGameActTest, TheStatsAreDrawnDownTheImagesColumn) {
    givenStatsImage(0, 0, 0);
    givenStats("3725.5,0,12,0\n");
    game_.displayActStats(messages_, layout());
    EXPECT_EQ(screen_.swaps, 0);
    const std::vector<std::uint32_t> drawn = shot();
    EXPECT_EQ(drawn, drawnLines({"Level time", "", "01:02:05.50", "", "Body count", "", "12"}));
}

// A layout's lines say which stats it shows, in their order.
TEST_F(CGameActTest, TheLayoutsLinesAreDrawnInTheirOrder) {
    givenStatsImage(0, 0, 0);
    givenStats("3725.5,0,12,0\n");
    engine::SActStats kills_first = layout();
    kills_first.lines = {engine::EActStat::Kills, engine::EActStat::Time};
    game_.displayActStats(messages_, kills_first);
    const std::vector<std::uint32_t> drawn = shot();
    EXPECT_EQ(drawn, drawnLines({"Body count", "", "12", "", "Level time", "", "01:02:05.50"}));
    kills_first.lines = {engine::EActStat::Kills};
    game_.displayActStats(messages_, kills_first);
    const std::vector<std::uint32_t> kills_only = shot();
    EXPECT_EQ(kills_only, drawnLines({"Body count", "", "12"}));
}

TEST_F(CGameActTest, TheStatsImageIsShown) {
    game_.displayActStats(messages_, layout());
    EXPECT_EQ(screen_.pixel(0, 0), 0x112233U);
    EXPECT_EQ(screen_.pixel(kWidth - 1, 0), 0x112233U);
    EXPECT_TRUE(anyText());
    EXPECT_FALSE(textOutside(kColumnLeft, kColumnTop, kColumnRight, kHeight - 1));
}

// Nocturne's: the prompt in the stats' bottom-right corner, presented, then a key waited for.
TEST_F(CGameActTest, AKeyIsWaitedForUnderThePrompt) {
    givenContinue(engine::EContinueWait::Key);
    screen_.fill(0);
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.waitToContinue(messages_, &layout());
    EXPECT_EQ(screen_.swaps, 1);
    EXPECT_TRUE(anyText());
    const engine::CBitFont &font = *fonts_.getThemeFont();
    const int left = kPromptRight + 1 - font.getTextWidth("Press any key to continue...");
    const int top = kPromptFoot - font.getCharHeight('X');
    EXPECT_FALSE(textOutside(left, top, kPromptRight, kPromptFoot));
}

// A key with no layout to place a prompt in is waited for without one.
TEST_F(CGameActTest, WithoutALayoutTheKeyIsWaitedForWithoutAPrompt) {
    givenContinue(engine::EContinueWait::Key);
    screen_.fill(0);
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.waitToContinue(messages_, nullptr);
    EXPECT_EQ(screen_.swaps, 1);
    EXPECT_FALSE(anyText());
}

// BW2's: the frame presented and the keys let go, no key waited for, and no prompt even with a
// layout to place one in.
TEST_F(CGameActTest, ReleaseWaitsOnlyForTheKeysToBeLetGo) {
    givenContinue(engine::EContinueWait::Release);
    screen_.fill(0);
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(0);
    game_.waitToContinue(messages_, &layout());
    EXPECT_EQ(screen_.swaps, 1);
    EXPECT_FALSE(anyText());
}

// BW1's and BW3's: nothing.
TEST_F(CGameActTest, NoneGoesStraightOn) {
    givenContinue(engine::EContinueWait::None);
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(0);
    game_.waitToContinue(messages_, &layout());
    EXPECT_EQ(screen_.swaps, 0);
}

// Packages that leave the next mission out wait as Nocturne does.
TEST_F(CGameActTest, WithoutTheTableAKeyIsWaitedFor) {
    content_.next_mission.reset();
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.waitToContinue(messages_, nullptr);
}

// Nocturne's finished act: the act's time and kills added to the game's, and the game's so far
// down the stats image's column, presented until a key; the game's time keeps its whole hours.
TEST_F(CGameActTest, AFinishedActShowsTheGamesStatsUntilAKey) {
    givenStatsImage(0, 0, 0);
    givenStats("10.5,3715,2,10\n");
    game_.act_end = EActEnd::Finished;
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.finishAct(messages_);
    EXPECT_EQ(screen_.swaps, 1);
    EXPECT_EQ(savedStats(), "Game stats\n0.000000,3725.500000,2,12\n");
    const std::vector<std::uint32_t> drawn = shot();
    EXPECT_EQ(drawn,
              drawnLines({"Mission time", "", "01:02:05.50", "", "Total body count", "", "12"}));
}

// Without a finished act, or with one naming a layout no package has, the stats are added and
// nothing shows.
TEST_F(CGameActTest, WithoutALayoutAFinishedActShowsNothing) {
    for (const bool table : {false, true}) {
        content_.finished_act.reset();
        if (table) {
            content_.finished_act = engine::SFinishedAct{
                .act_stats = "gone", .to_be_continued_seconds = {}, .stats_after_credits = false};
        }
        givenStats("1.5,2,3,4\n");
        game_.act_end = EActEnd::Finished;
        EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(0);
        game_.finishAct(messages_);
        EXPECT_EQ(screen_.swaps, 0) << table;
        EXPECT_EQ(savedStats(), "Game stats\n0.000000,3.500000,3,7\n") << table;
    }
}

// Nocturne's credits: "To be continued..." centred on the screen for five seconds of frames, a
// quarter second each here, then the credits, the stats left as they were.
TEST_F(CGameActTest, RolledCreditsFollowFiveSecondsOfToBeContinued) {
    constexpr int kQuarterSecond = 18 * 0x4000;
    int now = 0;
    ON_CALL(game_clock_, getTime()).WillByDefault([&now] { return now += kQuarterSecond; });
    content_.credits.reset();
    givenStats("1.5,2,3,4\n");
    game_.act_end = EActEnd::Credits;
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(0);
    game_.finishAct(messages_);
    EXPECT_EQ(screen_.swaps, 20);
    EXPECT_EQ(savedStats(), "Game stats\n1.500000,2.000000,3,4\n");
    const engine::CBitFont &font = *fonts_.getThemeFont();
    const int width = font.getTextWidth("To be continued...");
    const int height = font.getCharHeight('X');
    const int left = (kWidth - width) / 2;
    const int top = (kHeight - height) / 2;
    EXPECT_TRUE(anyText());
    EXPECT_FALSE(textOutside(left, top, left + width - 1, top + height - 1));
}

// BW1's credits come straight on and end it, as do those of a finished act without a layout for
// "To be continued..." or without the table.
TEST_F(CGameActTest, WithoutToBeContinuedTheCreditsComeStraightOn) {
    content_.credits.reset();
    givenStats("1.5,2,3,4\n");
    game_.act_end = EActEnd::Credits;
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(0);
    common::required(content_.finished_act).to_be_continued_seconds.reset();
    game_.finishAct(messages_);
    content_.finished_act = engine::SFinishedAct{
        .act_stats = "gone", .to_be_continued_seconds = 5.0, .stats_after_credits = false};
    game_.finishAct(messages_);
    content_.finished_act.reset();
    game_.finishAct(messages_);
    EXPECT_EQ(screen_.swaps, 0);
    EXPECT_EQ(savedStats(), "Game stats\n1.500000,2.000000,3,4\n");
}

// BW2's and BW3's: after the credits, the act added to the game and the game's stats shown until
// a key.
TEST_F(CGameActTest, StatsAfterCreditsShowTheGamesStatsOnceTheyEnd) {
    givenStatsImage(0, 0, 0);
    content_.credits.reset();
    content_.finished_act = engine::SFinishedAct{
        .act_stats = "total", .to_be_continued_seconds = {}, .stats_after_credits = true};
    givenStats("10.5,3715,2,10\n");
    game_.act_end = EActEnd::Credits;
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    game_.finishAct(messages_);
    EXPECT_EQ(screen_.swaps, 1);
    EXPECT_EQ(savedStats(), "Game stats\n0.000000,3725.500000,2,12\n");
    const std::vector<std::uint32_t> drawn = shot();
    EXPECT_EQ(drawn,
              drawnLines({"Mission time", "", "01:02:05.50", "", "Total body count", "", "12"}));
}

} // namespace
} // namespace nocturne::core
