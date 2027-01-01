#include "common/error/fatalerror.h"
#include "core/game/game.h"
#include "core/game/herotype.h"
#include "core/menu/menu.h"
#include "engine/keys/inputcodetype.h"
#include "tests/mocks/core/menufixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using engine::EInputCodeType;
using ::testing::HasSubstr;
using ::testing::Return;

constexpr EInputCodeType kDown = EInputCodeType::DIK_DOWN;
constexpr EInputCodeType kReturn = EInputCodeType::DIK_RETURN;
constexpr EInputCodeType kEscape = EInputCodeType::DIK_ESCAPE;

// Options from the main menu, where the moon is already up; one press a frame.
class COptionsScreenTest : public CMenuFixture {
protected:
    COptionsScreenTest() {
        menu_.getMoon().init();
    }

    void pressEachFrame(std::vector<EInputCodeType> presses) {
        on_frame_ = [this, presses = std::move(presses)](int frame) {
            if (std::cmp_less_equal(frame, presses.size())) {
                press(presses[static_cast<std::size_t>(frame) - 1]);
            }
        };
    }
};

TEST_F(COptionsScreenTest, CancelLeavesAndTheSettingsAreSaved) {
    game_.always_run = 1;
    pressEachFrame({kEscape});
    menu_.showOptionsScreen(0);
    EXPECT_EQ(frames_, 1);
    EXPECT_THAT(ini_text_, HasSubstr("alwaysRun=1\r\n"));
}

TEST_F(COptionsScreenTest, ClosingTheWindowLeavesToo) {
    on_frame_ = [&](int /*frame*/) {
        ON_CALL(raw_input_, getInputDisabled()).WillByDefault(Return(true));
    };
    menu_.showOptionsScreen(0);
    EXPECT_EQ(frames_, 1);
}

TEST_F(COptionsScreenTest, WhoeverIsPlayingOptionsShowsTheStrangersControls) {
    game_.hero_number = EHeroType::HERO_TYPE_GABRIELLA;
    pressEachFrame({kEscape});
    menu_.showOptionsScreen(0);
    EXPECT_EQ(game_.hero_number, EHeroType::HERO_TYPE_STRANGER);
}

// BW's options show the controls of its hero types 9, Moloch and Svetlana's flags.
TEST_F(COptionsScreenTest, TheHeroShownIsTheGamesOwn) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->options_hero = 9;
    pressEachFrame({kEscape});
    menu_.showOptionsScreen(0);
    EXPECT_EQ(std::to_underlying(game_.hero_number), 9);
}

// From the main menu the music is the menu's to start and stop.
TEST_F(COptionsScreenTest, FromTheMainMenuTheMusicIsLeftAlone) {
    std::vector<int> playing;
    on_frame_ = [&](int /*frame*/) {
        playing.push_back(sound_main_.countActiveSfx());
        press(kEscape);
    };
    menu_.showOptionsScreen(0);
    EXPECT_EQ(playing, std::vector<int>{0});
}

TEST_F(COptionsScreenTest, FromAMissionTheMenuMusicPlaysOnlyWhileOptionsIsUp) {
    std::vector<int> playing;
    on_frame_ = [&](int /*frame*/) {
        playing.push_back(sound_main_.countActiveSfx());
        press(kEscape);
    };
    menu_.showOptionsScreen(1);
    EXPECT_EQ(playing, std::vector<int>{1});
    EXPECT_EQ(sound_main_.countActiveSfx(), 0);
}

// Credits come back to Options with the menu music started again; with no credits.txt they end
// as soon as the image is loaded.
// Credits is the seventh line, six below Gameplay, whatever the game; its difficulties are the
// Gameplay page's.
TEST_F(COptionsScreenTest, CreditsRollThenTheMusicStartsAgain) {
    givenFile("art\\stats.raw", std::string(std::size_t{kWidth} * kHeight, '\x01'));
    givenFile("art\\stats.act", std::string(768, '\0'));
    std::vector<int> playing;
    on_frame_ = [&](int frame) {
        playing.push_back(sound_main_.countActiveSfx());
        if (frame <= 6) {
            press(kDown);
        } else if (frame == 7) {
            press(kReturn);
        } else if (frame == 9) {
            press(kEscape);
        }
    };
    menu_.showOptionsScreen(0);
    EXPECT_EQ(playing.back(), 1);
    EXPECT_EQ(playing.front(), 0);
}

// The mute is Sound Options' first line; Cancel there goes back to Options.
TEST_F(COptionsScreenTest, SoundOptionsOpensItsPage) {
    pressEachFrame({kDown, kDown, kDown, kReturn, kReturn, kEscape, kEscape});
    menu_.showOptionsScreen(0);
    EXPECT_TRUE(sound_main_.isSoundMuted());
    EXPECT_EQ(frames_, 7);
}

// Always run is the Gameplay page's first line; Cancel there goes back to Options.
TEST_F(COptionsScreenTest, GameplayOpensItsPage) {
    pressEachFrame({kReturn, kReturn, kEscape, kEscape});
    menu_.showOptionsScreen(0);
    EXPECT_EQ(game_.always_run, 1);
    EXPECT_EQ(frames_, 4);
}

// The halo is five lines below the Graphic page's first without acceleration.
TEST_F(COptionsScreenTest, GraphicOpensItsPage) {
    pressEachFrame({kDown, kReturn, kDown, kDown, kDown, kDown, kDown, kReturn, kEscape, kEscape});
    menu_.showOptionsScreen(0);
    EXPECT_EQ(game_.halo_mode, EHaloMode::Simple);
    EXPECT_EQ(frames_, 10);
}

// The resolution is the Display page's second line, after the display.
TEST_F(COptionsScreenTest, DisplayOpensItsPage) {
    pressEachFrame({kDown, kDown, kReturn, kDown, kReturn, kEscape, kEscape});
    menu_.showOptionsScreen(0);
    EXPECT_EQ(game_.game_pixx, 320);
    EXPECT_EQ(frames_, 7);
}

// The picture has to change with it where the window doesn't, as in a borderless one.
TEST_F(COptionsScreenTest, ANewResolutionChangesTheModeAtOnceFromTheMainMenuAndFromAMission) {
    for (const int from_mission : {0, 1}) {
        SCOPED_TRACE(from_mission);
        startRenderer();
        game_.game_pixx = 640;
        game_.game_pixy = 480;
        frames_ = 0;
        int changed_on = 0;
        EXPECT_CALL(screen_, setScreenResolution(800, 600, ::testing::_))
            .WillRepeatedly([&](int /*width*/, int /*height*/, int /*bits_per_pixel*/) {
                changed_on = changed_on == 0 ? frames_ : changed_on;
                return false;
            });
        pressEachFrame({kDown, kDown, kReturn, kDown, kReturn, kEscape, kEscape});
        menu_.showOptionsScreen(from_mission);
        // The frame after the press that picks it, with Options still up.
        EXPECT_EQ(changed_on, 6);
        ::testing::Mock::VerifyAndClearExpectations(&screen_);
    }
}

TEST_F(COptionsScreenTest, TheCheatsQuitUntilTheyArePorted) {
    on_frame_ = [&](int frame) { press(frame <= 5 ? kDown : kReturn); };
    EXPECT_THAT([this] { menu_.showOptionsScreen(0); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CMenu::showCheatsMenu is not ported yet")));
}

} // namespace
} // namespace nocturne::core
