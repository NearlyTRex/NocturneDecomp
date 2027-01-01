#include "common/error/fatalerror.h"
#include "core/dfont/dfont.h"
#include "core/game/game.h"
#include "core/game/viewlook.h"
#include "core/inivar/inivar.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/font.h"
#include "engine/gamepadinput.h"
#include "engine/ini/ini.h"
#include "engine/keys/keys.h"
#include "engine/light/light.h"
#include "engine/matrix/matrix.h"
#include "engine/pod/pod.h"
#include "engine/special/special.h"
#include "engine/texture/currenttexture.h"
#include "platform/display.h"
#include "platform/displaymodes.h"
#include "platform/upscaler.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/keychords.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/mockscreendevice.h"
#include "tests/mocks/engine/shippedgamecontent.h"
#include "tests/mocks/platform/mockclipboard.h"
#include "tests/mocks/platform/mockclock.h"
#include "tests/mocks/platform/mockdisplay.h"
#include "tests/mocks/platform/mockosfontfactory.h"
#include "tests/mocks/platform/mockrenderer.h"
#include "tests/mocks/platform/mockwindow.h"
#include "tests/mocks/sound/sndmainfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Not;
using ::testing::Return;

constexpr std::string_view kIni = ".\\system\\nocturne.ini";

TEST(Inivar, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&readIniData),
                       void (*)(engine::CIni &, platform::IFileSystem &, const SIniDataOwners &)>);
    static_assert(
        std::is_same_v<decltype(&writeIniData), void (*)(engine::CIni &, const SIniDataOwners &)>);
}

class CInivarTest : public sound::CSndMainFixture {
protected:
    CInivarTest() {
        ON_CALL(file_system_, readFile(kIni)).WillByDefault([this](std::string_view) {
            return std::optional(text_);
        });
        ON_CALL(file_system_, writeFile(kIni, _))
            .WillByDefault([this](std::string_view, std::string_view text) {
                text_ = text;
                return true;
            });
        ON_CALL(file_system_, setReadOnly(kIni, false)).WillByDefault(Return(true));
        ON_CALL(file_system_, getFileInfo(kIni))
            .WillByDefault(Return(platform::SFileInfo{.name = "nocturne.ini"}));
    }

    void read() {
        readIniData(ini_, file_system_, owners_);
        readIniControls(ini_, owners_);
    }

    std::string text_ = "[Graphics]\r\n[Sound]\r\n[Control]\r\n[Debug]\r\n";
    ::testing::NiceMock<platform::MockDisplay> display_;
    ::testing::NiceMock<platform::MockWindow> window_;
    ::testing::NiceMock<platform::MockRenderer> renderer_;
    ::testing::NiceMock<engine::MockScreenDevice> screen_;
    ::testing::NiceMock<engine::MockRawInput> raw_input_;
    engine::C2d two_d_{dosio_, screen_, raw_input_};
    engine::CLight light_;
    engine::CMatrix matrix_{two_d_, light_};
    engine::C3d three_d_{matrix_};
    engine::SCurrentTexture current_texture_;
    engine::CSpecial special_{renderer_, screen_, two_d_, matrix_, three_d_, current_texture_};
    engine::CKeys keys_{raw_input_, screen_};
    ::testing::NiceMock<platform::MockClock> clock_;
    ::testing::NiceMock<engine::MockGameClock> editor_clock_;
    ::testing::NiceMock<platform::MockClipboard> clipboard_;
    shape::CEditorTools editor_tools_{{.two_d = two_d_,
                                       .matrix = matrix_,
                                       .three_d = three_d_,
                                       .screen = screen_,
                                       .special = special_,
                                       .keys = keys_,
                                       .raw_input = raw_input_,
                                       .game_clock = editor_clock_,
                                       .clock = clock_,
                                       .clipboard = clipboard_,
                                       .content = engine::getShippedGameContent()}};
    engine::CFontColors colors_;
    ::testing::NiceMock<platform::MockOsFontFactory> os_fonts_;
    support::CNewMsg messages_{dosio_};
    CDFont fonts_{dosio_,    screen_,       two_d_,
                  three_d_,  colors_,       os_fonts_,
                  messages_, editor_tools_, engine::getShippedGameContent()};
    ::testing::StrictMock<engine::MockGameClock> game_clock_;
    CGameParts game_parts_{game_clock_};
    CGame &game_ = game_parts_.getGame();
    engine::CIni ini_{file_system_};
    engine::CPod pod_{file_system_, dosio_};
    SIniDataOwners owners_{.game = game_,
                           .sound_main = sound_,
                           .console = console_,
                           .special = special_,
                           .display = display_,
                           .window = window_,
                           .fonts = fonts_,
                           .gamepad = game_parts_.getGamepad().input,
                           .messages = messages_,
                           .pod = pod_};
};

TEST_F(CInivarTest, ReadsTheGraphicsSettings) {
    text_ = "[Graphics]\r\ngamePIXX=800\r\ngamePIXY=600\r\ngameBPP=16\r\nuseDirect3D=1\r\n"
            "gamma=70000\r\nheroNumber=2\r\nhaloMode=1\r\nfirstTimeFlag=1\r\nsubtitleMode=0\r\n"
            "bloodFlag=0\r\n"
            "nudityFlag=0\r\nfoulLanguageFlag=0\r\nshadowFlag=0\r\ncurrentBoard=1\r\n";
    EXPECT_CALL(display_, setWindowSize(800, 600));
    read();
    EXPECT_EQ(game_.game_pixx, 800);
    EXPECT_EQ(game_.game_pixy, 600);
    EXPECT_EQ(game_.game_bpp, 16);
    EXPECT_TRUE(special_.getUseDirect3D());
    EXPECT_EQ(game_.gamma, 70000);
    EXPECT_EQ(game_.hero_number, EHeroType::HERO_TYPE_STRANGER);
    EXPECT_EQ(game_.halo_mode, EHaloMode::Simple);
    EXPECT_EQ(game_.first_time_flag, 1);
    EXPECT_EQ(game_.subtitle_mode, 0);
    EXPECT_EQ(game_.blood_flag, 0);
    EXPECT_EQ(game_.nudity_flag, 0);
    EXPECT_EQ(game_.foul_language_flag, 0);
    EXPECT_EQ(game_.shadow_flag, 0);
    EXPECT_EQ(special_.getCurrentGraphicsBoard(), 1);
}

TEST_F(CInivarTest, TheOsFontChoiceIsReadUnlessItIsOutOfRange) {
    text_ = "[Graphics]\r\nosFont=2\r\n";
    read();
    EXPECT_EQ(fonts_.getOsFontChoice(), EOsFontChoice::System);
    text_ = "[Graphics]\r\nosFont=3\r\n";
    read();
    EXPECT_EQ(fonts_.getOsFontChoice(), EOsFontChoice::System);
}

TEST_F(CInivarTest, TheHaloModeIsReadUnlessItIsOutOfRange) {
    text_ = "[Graphics]\r\nhaloMode=2\r\n";
    read();
    EXPECT_EQ(game_.halo_mode, EHaloMode::Complex);
    text_ = "[Graphics]\r\nhaloMode=3\r\n";
    read();
    EXPECT_EQ(game_.halo_mode, EHaloMode::Complex);
}

TEST_F(CInivarTest, TheHaloModeIsWritten) {
    game_.halo_mode = EHaloMode::Complex;
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("haloMode=2\r\n"));
}

TEST_F(CInivarTest, TheFlashlightRangeIsReadUnlessItIsOutOfRange) {
    text_ = "[Graphics]\r\nflashlightRange=1\r\n";
    read();
    EXPECT_EQ(game_.flashlight_range, EFlashlightRange::Long);
    text_ = "[Graphics]\r\nflashlightRange=2\r\n";
    read();
    EXPECT_EQ(game_.flashlight_range, EFlashlightRange::Long);
}

TEST_F(CInivarTest, TheFlashlightRangeIsWritten) {
    game_.flashlight_range = EFlashlightRange::Long;
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("flashlightRange=1\r\n"));
}

TEST_F(CInivarTest, TheOsFontChoiceIsWritten) {
    fonts_.setOsFontChoice(EOsFontChoice::Bitmap);
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("osFont=1\r\n"));
}

TEST_F(CInivarTest, TheMenuFontChoiceIsReadUnlessItIsOutOfRange) {
    text_ = "[Graphics]\r\nmenuFont=1\r\n";
    read();
    EXPECT_EQ(fonts_.getMenuFontChoice(), EMenuFontChoice::Small);
    text_ = "[Graphics]\r\nmenuFont=2\r\n";
    read();
    EXPECT_EQ(fonts_.getMenuFontChoice(), EMenuFontChoice::Small);
}

TEST_F(CInivarTest, TheMenuFontChoiceIsWritten) {
    fonts_.setMenuFontChoice(EMenuFontChoice::Small);
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("menuFont=1\r\n"));
}

// The size first, so a window that stays windowed opens at it.
TEST_F(CInivarTest, TheWindowModeIsAppliedAfterTheSizeUnlessItIsOutOfRange) {
    text_ = "[Graphics]\r\ngamePIXX=800\r\ngamePIXY=600\r\nwindowMode=2\r\n";
    const ::testing::InSequence in_order;
    EXPECT_CALL(display_, setWindowSize(800, 600));
    EXPECT_CALL(display_, setWindowMode(platform::EWindowMode::Borderless));
    EXPECT_CALL(display_, setWindowSize(800, 600));
    EXPECT_CALL(display_, setWindowMode(platform::EWindowMode::Fullscreen));
    read();
    ON_CALL(display_, getWindowMode()).WillByDefault(Return(platform::EWindowMode::Fullscreen));
    text_ = "[Graphics]\r\ngamePIXX=800\r\ngamePIXY=600\r\nwindowMode=3\r\n";
    read();
}

// Before the mode, so full screen starts on the chosen display at the chosen mode.
TEST_F(CInivarTest, TheDisplaySettingsAreAppliedBeforeTheWindowMode) {
    text_ = "[Graphics]\r\ngamePIXX=800\r\ngamePIXY=600\r\nwindowMode=1\r\ndisplayIndex=1\r\n"
            "fullscreenSize=1\r\nrefreshRate=144\r\nvsync=0\r\nframeLimit=60\r\n";
    const ::testing::InSequence in_order;
    EXPECT_CALL(display_, setDisplayIndex(1));
    EXPECT_CALL(display_, setFullscreenSize(platform::EFullscreenSize::Desktop));
    EXPECT_CALL(display_, setRefreshRate(144));
    EXPECT_CALL(display_, setVsync(false));
    EXPECT_CALL(display_, setFrameLimit(60));
    EXPECT_CALL(display_, setWindowSize(800, 600));
    EXPECT_CALL(display_, setWindowMode(platform::EWindowMode::Fullscreen));
    read();
}

TEST_F(CInivarTest, MissingDisplaySettingsKeepTheirs) {
    ON_CALL(display_, getDisplayIndex()).WillByDefault(Return(2));
    ON_CALL(display_, getFullscreenSize())
        .WillByDefault(Return(platform::EFullscreenSize::Desktop));
    ON_CALL(display_, getRefreshRate()).WillByDefault(Return(60));
    ON_CALL(display_, getVsync()).WillByDefault(Return(true));
    ON_CALL(display_, getFrameLimit()).WillByDefault(Return(144));
    EXPECT_CALL(display_, setDisplayIndex(2));
    EXPECT_CALL(display_, setFullscreenSize(platform::EFullscreenSize::Desktop));
    EXPECT_CALL(display_, setRefreshRate(60));
    EXPECT_CALL(display_, setVsync(true));
    EXPECT_CALL(display_, setFrameLimit(144));
    read();
}

// As an INI edited by hand can leave them; any display index past the list is the primary's.
TEST_F(CInivarTest, DisplaySettingsOutOfRangeKeepTheirs) {
    ON_CALL(display_, getDisplayIndex()).WillByDefault(Return(1));
    ON_CALL(display_, getRefreshRate()).WillByDefault(Return(120));
    ON_CALL(display_, getFrameLimit()).WillByDefault(Return(90));
    text_ = "[Graphics]\r\ndisplayIndex=-1\r\nfullscreenSize=2\r\nrefreshRate=-60\r\nvsync=7\r\n"
            "frameLimit=-30\r\n";
    EXPECT_CALL(display_, setDisplayIndex(1));
    EXPECT_CALL(display_, setFullscreenSize(platform::EFullscreenSize::Game));
    EXPECT_CALL(display_, setRefreshRate(120));
    EXPECT_CALL(display_, setVsync(true));
    EXPECT_CALL(display_, setFrameLimit(90));
    read();
}

TEST_F(CInivarTest, TheDisplaySettingsAreWritten) {
    ON_CALL(display_, getDisplayIndex()).WillByDefault(Return(1));
    ON_CALL(display_, getFullscreenSize())
        .WillByDefault(Return(platform::EFullscreenSize::Desktop));
    ON_CALL(display_, getRefreshRate()).WillByDefault(Return(144));
    ON_CALL(display_, getVsync()).WillByDefault(Return(true));
    ON_CALL(display_, getFrameLimit()).WillByDefault(Return(120));
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("displayIndex=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("fullscreenSize=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("refreshRate=144\r\n"));
    EXPECT_THAT(text_, HasSubstr("vsync=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("frameLimit=120\r\n"));
    ON_CALL(display_, getVsync()).WillByDefault(Return(false));
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("vsync=0\r\n"));
}

TEST_F(CInivarTest, TheUpscalerIsReadUnlessItIsOutOfRange) {
    text_ = "[Graphics]\r\nupscaler=7\r\nupscalerSharpness=75\r\n";
    EXPECT_CALL(display_, setUpscaler(platform::EUpscaler::Xbr));
    EXPECT_CALL(display_, setUpscalerSharpness(75));
    read();
    ::testing::Mock::VerifyAndClearExpectations(&display_);
    ON_CALL(display_, getUpscaler()).WillByDefault(Return(platform::EUpscaler::Nis));
    text_ = "[Graphics]\r\nupscaler=8\r\n";
    EXPECT_CALL(display_, setUpscaler(platform::EUpscaler::Nis));
    read();
    ::testing::Mock::VerifyAndClearExpectations(&display_);
    text_ = "[Graphics]\r\nupscaler=2\r\n";
    EXPECT_CALL(display_, setUpscaler(platform::EUpscaler::Smooth));
    read();
}

// As an INI edited by hand can leave it.
TEST_F(CInivarTest, ASharpnessOutOfRangeIsTheDefault) {
    for (const std::string_view value : {"-1", "101"}) {
        text_ = std::format("[Graphics]\r\nupscalerSharpness={}\r\n", value);
        EXPECT_CALL(display_, setUpscalerSharpness(50));
        read();
    }
    text_ = "[Graphics]\r\nupscalerSharpness=100\r\n";
    EXPECT_CALL(display_, setUpscalerSharpness(100));
    read();
    text_ = "[Graphics]\r\nupscalerSharpness=0\r\n";
    EXPECT_CALL(display_, setUpscalerSharpness(0));
    read();
}

TEST_F(CInivarTest, TheUpscalerIsWritten) {
    ON_CALL(display_, getUpscaler()).WillByDefault(Return(platform::EUpscaler::Gsr));
    ON_CALL(display_, getUpscalerSharpness()).WillByDefault(Return(25));
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("upscaler=5\r\n"));
    EXPECT_THAT(text_, HasSubstr("upscalerSharpness=25\r\n"));
}

TEST_F(CInivarTest, TheAntialiasingIsReadUnlessItIsOutOfRange) {
    text_ = "[Graphics]\r\nantialias=1\r\n";
    EXPECT_CALL(display_, setAntialias(platform::EAntialias::Fxaa));
    read();
    ::testing::Mock::VerifyAndClearExpectations(&display_);
    ON_CALL(display_, getAntialias()).WillByDefault(Return(platform::EAntialias::Fxaa));
    text_ = "[Graphics]\r\nantialias=2\r\n";
    EXPECT_CALL(display_, setAntialias(platform::EAntialias::Fxaa));
    read();
}

TEST_F(CInivarTest, TheAntialiasingIsWritten) {
    ON_CALL(display_, getAntialias()).WillByDefault(Return(platform::EAntialias::Fxaa));
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("antialias=1\r\n"));
}

TEST_F(CInivarTest, TheWidescreenFramingIsReadUnlessItIsOutOfRange) {
    text_ = "[Graphics]\r\nwidescreen=1\r\n";
    EXPECT_CALL(display_, setWidescreen(common::EWidescreen::Pillarbox));
    read();
    ::testing::Mock::VerifyAndClearExpectations(&display_);
    ON_CALL(display_, getWidescreen()).WillByDefault(Return(common::EWidescreen::PanAndScan));
    text_ = "[Graphics]\r\nwidescreen=3\r\n";
    EXPECT_CALL(display_, setWidescreen(common::EWidescreen::PanAndScan));
    read();
}

TEST_F(CInivarTest, TheWidescreenFramingIsWritten) {
    ON_CALL(display_, getWidescreen()).WillByDefault(Return(common::EWidescreen::Stretch));
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("widescreen=0\r\n"));
}

TEST_F(CInivarTest, TheWindowModeIsWritten) {
    ON_CALL(display_, getWindowMode()).WillByDefault(Return(platform::EWindowMode::Fullscreen));
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("windowMode=1\r\n"));
}

TEST_F(CInivarTest, MissingKeysKeepTheirSettings) {
    special_.setUseDirect3D(true);
    special_.setCurrentGraphicsBoard(3);
    read();
    EXPECT_EQ(game_.game_pixx, 640);
    EXPECT_TRUE(special_.getUseDirect3D());
    EXPECT_EQ(special_.getCurrentGraphicsBoard(), 0);
    EXPECT_EQ(game_.blood_flag, 1);
}

TEST_F(CInivarTest, TheQuimbyFlagTurnsOffBloodNudityAndFoulLanguage) {
    text_ = "[Graphics]\r\nquimbyFlag=1\r\nbloodFlag=1\r\nnudityFlag=1\r\nfoulLanguageFlag=1\r\n";
    read();
    EXPECT_EQ(game_.quimby_flag, 1);
    EXPECT_EQ(game_.blood_flag, 0);
    EXPECT_EQ(game_.nudity_flag, 0);
    EXPECT_EQ(game_.foul_language_flag, 0);
}

TEST_F(CInivarTest, ReadsTheSoundSection) {
    text_ = "[Sound]\r\nHz=44100\r\nMute=1\r\n";
    read();
    EXPECT_EQ(sound_.getAudioSampleRate(), 44100);
    EXPECT_TRUE(sound_.isSoundMuted());
}

// A hotkey's chords are read and written as the play actions' codes are.
TEST_F(CInivarTest, HotkeysAreReadAndWrittenAsChords) {
    text_ = "[Control]\r\nkeyMute=29+56+50\r\n";
    read();
    EXPECT_EQ(game_.controls.formatBindings(EGameAction::Mute), "29+56+50");
    EXPECT_EQ(game_.controls.formatBindings(EGameAction::SaveGame), "29+31,60");
}

TEST_F(CInivarTest, TheControlModesDefaultsComeFirstThenTheFilesBindings) {
    text_ = "[Control]\r\ngameControl=1\r\nkeyFire=57,513\r\nmapZoom=200\r\ninvertMouseYAxis=1\r\n"
            "alwaysRun=1\r\nxMouseSensitivity=32768\r\nyMouseSensitivity=98304\r\nxCenter=1\r\n"
            "yCenter=2\r\nxStickMin=3\r\nxStickMax=4\r\nyStickMin=5\r\nyStickMax=6\r\n"
            "aimMode=1\r\nautoUseHealth=1\r\nautosave=0\r\nautomap=0\r\n";
    read();
    EXPECT_EQ(game_.game_control, EControlMode::CONTROL_MODE_MOUSE);
    EXPECT_EQ(game_.controls.formatBindings(EGameAction::Fire), "57,513");
    EXPECT_EQ(game_.controls.formatBindings(EGameAction::Walk),
              std::to_string(static_cast<int>(engine::EInputCodeType::DIK_W)));
    EXPECT_EQ(game_.map_zoom, 200);
    EXPECT_EQ(game_.invert_mouse_y_axis, 1);
    EXPECT_EQ(game_.always_run, 1);
    EXPECT_EQ(game_.x_mouse_sensitivity, 32768);
    EXPECT_EQ(game_.y_mouse_sensitivity, 98304);
    EXPECT_EQ(game_.x_center, 1);
    EXPECT_EQ(game_.y_center, 2);
    EXPECT_EQ(game_.x_stick_min, 3);
    EXPECT_EQ(game_.x_stick_max, 4);
    EXPECT_EQ(game_.y_stick_min, 5);
    EXPECT_EQ(game_.y_stick_max, 6);
    EXPECT_EQ(game_.aim_mode, EAimMode::AIM_MODE_SEMI_AUTO);
    EXPECT_EQ(game_.auto_use_health, 1);
    EXPECT_EQ(game_.autosave, 0);
    EXPECT_EQ(game_.automap, 0);
}

// The stick's choice has no line until the player picks, so the decomp, which shares the file,
// keeps its own default.
TEST_F(CInivarTest, TheViewsSettingsAreReadAndWritten) {
    read();
    EXPECT_EQ(game_.stick_up_down, std::nullopt);
    EXPECT_EQ(game_.moved_view, EMovedView::Returns);
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, ::testing::Not(HasSubstr("stickUpDown")));
    EXPECT_THAT(text_, HasSubstr("movedView=0\r\n"));
    text_ = "[Control]\r\nstickUpDown=1\r\nmovedView=1\r\nkeyViewUp=30\r\n";
    read();
    EXPECT_EQ(game_.stick_up_down, EStickUpDown::MovesView);
    EXPECT_EQ(game_.moved_view, EMovedView::Stays);
    EXPECT_EQ(game_.controls.formatBindings(EGameAction::ViewUp), "30");
    game_.stick_up_down = EStickUpDown::Aims;
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("stickUpDown=0\r\n"));
    EXPECT_THAT(text_, HasSubstr("movedView=1\r\n"));
}

// Without their lines the game autosaves and shows the automap.
TEST_F(CInivarTest, TheAutosaveAndTheAutomapAreOnWithoutTheirLines) {
    read();
    EXPECT_EQ(game_.autosave, 1);
    EXPECT_EQ(game_.automap, 1);
}

TEST_F(CInivarTest, ValuesOutsideTheirSettingsAreIgnored) {
    text_ = "[Graphics]\r\nheroNumber=12\r\n[Control]\r\ngameControl=-1\r\naimMode=3\r\n";
    read();
    EXPECT_EQ(game_.hero_number, EHeroType::HERO_TYPE_GABRIELLA);
    EXPECT_EQ(game_.game_control, EControlMode::CONTROL_MODE_KEYBOARD);
    EXPECT_EQ(game_.aim_mode, EAimMode::AIM_MODE_AUTO);
}

TEST_F(CInivarTest, ReadsTheDebugSection) {
    text_ = "[Debug]\r\nlogConsoleFlag=1\r\nheadOfHorrorCheat=1\r\nperfStats=1\r\n";
    read();
    EXPECT_EQ(console_.file_logging_enabled, 1);
    EXPECT_EQ(game_.head_of_horror_cheat, 1);
    EXPECT_EQ(game_.perf_stats, 1);
}

TEST_F(CInivarTest, ReadsThePodChecks) {
    text_ = "[Debug]\r\npodVerifyChecksums=1\r\npodAuditLog=1\r\n";
    read();
    EXPECT_TRUE(pod_.getSettings().verify_checksums);
    EXPECT_TRUE(pod_.getSettings().log_audit_trail);
}

TEST_F(CInivarTest, APodCheckWithoutItsLineKeepsItsSetting) {
    pod_.setSettings({.verify_checksums = true, .log_audit_trail = true});
    text_ = "[Debug]\r\npodVerifyChecksums=0\r\n";
    read();
    EXPECT_FALSE(pod_.getSettings().verify_checksums);
    EXPECT_TRUE(pod_.getSettings().log_audit_trail);
}

TEST_F(CInivarTest, ThePodChecksAreOffWithoutTheirLines) {
    read();
    EXPECT_FALSE(pod_.getSettings().verify_checksums);
    EXPECT_FALSE(pod_.getSettings().log_audit_trail);
}

TEST_F(CInivarTest, WritesThePodChecks) {
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("podVerifyChecksums=0\r\n"));
    EXPECT_THAT(text_, HasSubstr("podAuditLog=0\r\n"));
    pod_.setSettings({.verify_checksums = true, .log_audit_trail = true});
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("podVerifyChecksums=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("podAuditLog=1\r\n"));
}

TEST_F(CInivarTest, AnIniThatCantBeWrittenMeansTheGameIsOnTheCd) {
    ON_CALL(file_system_, setReadOnly(kIni, false)).WillByDefault(Return(false));
    EXPECT_THAT([this] { read(); }, ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                                        "Please copy Nocturne to your hard drive")));
}

// A game's folder that ships none, as Blair Witch's empty SYSTEM, writing the defaults makes it.
TEST_F(CInivarTest, AGameWithoutAnIniStartsFromTheDefaults) {
    std::optional<std::string> held;
    ON_CALL(file_system_, getFileInfo(kIni)).WillByDefault([&held](std::string_view) {
        return held ? std::optional(platform::SFileInfo{.name = "nocturne.ini"}) : std::nullopt;
    });
    ON_CALL(file_system_, readFile(kIni)).WillByDefault([&held](std::string_view) { return held; });
    EXPECT_CALL(file_system_, writeFile(kIni, std::string_view(""))).WillOnce([&held] {
        held = "";
        return true;
    });
    EXPECT_NO_THROW(read());
    EXPECT_EQ(game_.game_pixx, 640);
}

TEST_F(CInivarTest, WritesEverySettingBackToItsSection) {
    game_.game_pixx = 1024;
    game_.hero_number = EHeroType::HERO_TYPE_SVETLANA;
    special_.setUseDirect3D(true);
    special_.setCurrentGraphicsBoard(1);
    sound_.setAudioSampleRate(44100);
    game_.controls.setBindings(
        EGameAction::Map, chords({engine::EInputCodeType::DIK_M, engine::EInputCodeType::DIK_TAB}));
    game_.aim_mode = EAimMode::AIM_MODE_MANUAL;
    game_.first_time_flag = 1;
    console_.file_logging_enabled = 1;
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("firstTimeFlag=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("gamePIXX=1024\r\n"));
    EXPECT_THAT(text_, HasSubstr("heroNumber=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("useDirect3D=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("currentBoard=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("shadowFlag=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("Hz=44100\r\n"));
    EXPECT_THAT(text_, HasSubstr("keyMap=50,15\r\n"));
    EXPECT_THAT(text_, HasSubstr("aimMode=2\r\n"));
    EXPECT_THAT(text_, HasSubstr("autosave=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("automap=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("logConsoleFlag=1\r\n"));
    EXPECT_THAT(text_, HasSubstr("perfStats=0\r\n"));
}

TEST_F(CInivarTest, ACensoredGameLeavesItsCensoredSettingsUnwritten) {
    game_.quimby_flag = 1;
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("quimbyFlag=1\r\n"));
    EXPECT_THAT(text_, Not(HasSubstr("nudityFlag")));
    EXPECT_THAT(text_, Not(HasSubstr("foulLanguageFlag")));
    EXPECT_THAT(text_, Not(HasSubstr("shadowFlag")));
}

TEST_F(CInivarTest, WhatIsWrittenReadsBackTheSame) {
    game_.game_control = EControlMode::CONTROL_MODE_GAMEPAD;
    game_.restoreDefaultControls();
    game_.map_zoom = 150;
    game_.y_stick_max = 40000;
    game_parts_.getGamepad().input.tuning = {
        .deadzone = 30, .turn_rate = 60, .look_rate = 15, .invert_look = true};
    messages_.setLanguage("de");
    writeIniData(ini_, owners_);
    CGameParts copy_parts(game_clock_);
    CGame &copy = copy_parts.getGame();
    support::CNewMsg copy_messages(dosio_);
    engine::CPod copy_pod(file_system_, dosio_);
    const SIniDataOwners reread{.game = copy,
                                .sound_main = sound_,
                                .console = console_,
                                .special = special_,
                                .display = display_,
                                .window = window_,
                                .fonts = fonts_,
                                .gamepad = copy_parts.getGamepad().input,
                                .messages = copy_messages,
                                .pod = copy_pod};
    readIniData(ini_, file_system_, reread);
    readIniControls(ini_, reread);
    EXPECT_EQ(copy_messages.getLanguage(), "de");
    EXPECT_EQ(copy.game_control, EControlMode::CONTROL_MODE_GAMEPAD);
    EXPECT_EQ(copy.controls.formatBindings(EGameAction::Fire),
              game_.controls.formatBindings(EGameAction::Fire));
    EXPECT_EQ(copy.map_zoom, 150);
    EXPECT_EQ(copy.y_stick_max, 40000);
    const engine::SGamepadTuning &tuning = copy_parts.getGamepad().input.tuning;
    EXPECT_EQ(tuning.deadzone, 30);
    EXPECT_EQ(tuning.turn_rate, 60);
    EXPECT_EQ(tuning.look_rate, 15);
    EXPECT_TRUE(tuning.invert_look);
}

// The pad's tuning is beside the controls (the decomp's pad_tuning.h).
TEST_F(CInivarTest, ThePadsTuningIsReadFromTheControlSection) {
    text_ = "[Control]\r\npadDeadzone=10\r\npadTurnRate=40\r\npadLookRate=35\r\n"
            "invertPadYAxis=1\r\n";
    read();
    const engine::SGamepadTuning &tuning = game_parts_.getGamepad().input.tuning;
    EXPECT_EQ(tuning.deadzone, 10);
    EXPECT_EQ(tuning.turn_rate, 40);
    EXPECT_EQ(tuning.look_rate, 35);
    EXPECT_TRUE(tuning.invert_look);
}

// A hand-edited value out of range is held to it, so the pad can't be left unusable; a missing
// one is the default.
TEST_F(CInivarTest, ThePadsTuningIsHeldToItsRange) {
    text_ = "[Control]\r\npadDeadzone=90\r\npadTurnRate=0\r\n";
    read();
    const engine::SGamepadTuning &tuning = game_parts_.getGamepad().input.tuning;
    EXPECT_EQ(tuning.deadzone, 40);
    EXPECT_EQ(tuning.turn_rate, 5);
    EXPECT_EQ(tuning.look_rate, 25);
    EXPECT_FALSE(tuning.invert_look);
}

// The window's mouse capture is beside the controls (the decomp's mouse_capture.h); a value
// out of range keeps the setting.
TEST_F(CInivarTest, TheMouseCaptureIsReadAndWrittenInTheControlSection) {
    text_ = "[Control]\r\nmouseCapture=2\r\n";
    read();
    EXPECT_EQ(window_.getMouseCapture(), platform::EMouseCapture::Always);
    text_ = "[Control]\r\nmouseCapture=3\r\n";
    read();
    EXPECT_EQ(window_.getMouseCapture(), platform::EMouseCapture::Always);
    text_ = "[Control]\r\nmouseCapture=-1\r\n";
    read();
    EXPECT_EQ(window_.getMouseCapture(), platform::EMouseCapture::Always);
    window_.setMouseCapture(platform::EMouseCapture::Off);
    writeIniData(ini_, owners_);
    EXPECT_THAT(text_, HasSubstr("mouseCapture=0\r\n"));
}

} // namespace
} // namespace nocturne::core
