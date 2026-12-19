#include "core/dcamera/demoncamera.h"
#include "core/dtrace/demonraytrace.h"
#include "core/game/game.h"
#include "core/game/gameaction.h"
#include "core/game/letterbox.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/keys/inputcodetype.h"
#include "platform/filesystem.h"
#include "sound/sndmain/sndmain.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/overlayscreen.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/engine/mockfont.h"
#include "tests/mocks/engine/twodfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <initializer_list>
#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using engine::EInputCodeType;
using ::testing::_;
using ::testing::EndsWith;
using ::testing::StartsWith;

// A set of three cameras, the first shown, on a 640x480 screen, the keys at their keyboard
// defaults.
class CGameHotkeysTest : public CMissionFixture {
protected:
    CGameHotkeysTest() : CMissionFixture(kScreenWidth, kScreenHeight) {
        ON_CALL(game_parts_.getScreen(), getWindowHeight()).WillByDefault([this] {
            return height_;
        });
        givenFile("models\\three.set",
                  SSetFile{.cameras = "3\n" + cameraText("a") + cameraText("b") + cameraText("c"),
                           .pvs = "1\n\t0\n1\n\t0\n1\n\t0\n"}
                      .text());
        givenFile("data\\pier.geo", geoFile(CDemonRaytrace::kGeoFileFormatVersion,
                                            {.x = 1, .y = 1, .z = 1}, {SGeoCube{}}));
        set_.load("three.set");
        session_.camera.init(kScreenHeight);
        set_.setCameraView(0);
    }

    // The keys held for one call, then let go.
    void press(std::initializer_list<EInputCodeType> codes) {
        for (const EInputCodeType code : codes) {
            game_parts_.hold(code, true);
        }
        game_.processHotkeys(session_);
        for (const EInputCodeType code : codes) {
            game_parts_.hold(code, false);
        }
    }

    [[nodiscard]] float ambient(int index) {
        return set_.getCameras()[static_cast<std::size_t>(index)].getAmbientValue();
    }

    static constexpr int kScreenWidth = 640;
    static constexpr int kScreenHeight = 480;

    int height_ = kScreenHeight;
};

// F5 or Ctrl+M, each press once however long it is held.
TEST_F(CGameHotkeysTest, MuteTurnsTheSoundOffAndOn) {
    press({EInputCodeType::DIK_F5});
    EXPECT_TRUE(game_parts_.getSoundMain().isSoundMuted());
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_M});
    EXPECT_FALSE(game_parts_.getSoundMain().isSoundMuted());
    game_parts_.hold(EInputCodeType::DIK_F5, true);
    game_.processHotkeys(session_);
    game_.processHotkeys(session_);
    EXPECT_TRUE(game_parts_.getSoundMain().isSoundMuted());
}

// F6 writes the quick save, compressed, and says so.
TEST_F(CGameHotkeysTest, AQuickSaveWritesItsFileAndSaysSo) {
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    ::testing::NiceMock<engine::MockFont> theme_text;
    game_parts_.getFonts().getThemeFont()->setWinFont(theme_text);
    EXPECT_CALL(theme_text, drawText(std::string_view("Quick Save"), _, _, _, _));
    std::string written;
    std::string path;
    ON_CALL(file_system_, openFile(_, platform::EFileMode::Write))
        .WillByDefault([&](std::string_view name, platform::EFileMode) {
            path = name;
            return std::make_unique<engine::CRecordingFile>(written);
        });
    press({EInputCodeType::DIK_F6});
    game_.renderOverlay(session_);
    EXPECT_THAT(path, EndsWith("quicksavedgame.noc"));
    EXPECT_THAT(written, StartsWith(std::string("EFD\0", 4)));
    EXPECT_EQ(game_.getCurrentSaveFile(), "quicksavedgame.noc");
}

// A quick save that won't write shows its error box and no "Quick Save".
TEST_F(CGameHotkeysTest, AQuickSaveThatWontWriteSaysNothingOfIt) {
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    ::testing::NiceMock<engine::MockFont> theme_text;
    game_parts_.getFonts().getThemeFont()->setWinFont(theme_text);
    EXPECT_CALL(theme_text, drawText(std::string_view("Quick Save"), _, _, _, _)).Times(0);
    ON_CALL(file_system_, openFile(_, platform::EFileMode::Write))
        .WillByDefault([](std::string_view, platform::EFileMode) { return nullptr; });
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(::testing::Return('x'));
    press({EInputCodeType::DIK_F6});
    game_.renderOverlay(session_);
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

// F9 with no quick save says so for two seconds, and asks nothing.
TEST_F(CGameHotkeysTest, AQuickLoadWithoutAQuickSaveSaysSo) {
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    ::testing::NiceMock<engine::MockFont> theme_text;
    game_parts_.getFonts().getThemeFont()->setWinFont(theme_text);
    EXPECT_CALL(theme_text,
                drawText(std::string_view("No quicked saved game to load"), _, _, _, _));
    press({EInputCodeType::DIK_F9});
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
    game_.renderOverlay(session_);
}

// F9 with a quick save asks first; No plays on.
TEST_F(CGameHotkeysTest, AQuickLoadAsksFirst) {
    givenFile("save\\quicksavedgame.noc", "quick");
    pressInTurn({EInputCodeType::DIK_DOWN, EInputCodeType::DIK_RETURN});
    press({EInputCodeType::DIK_F9});
    EXPECT_TRUE(keys_in_turn_.empty());
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
}

// F3 asks for a save from the load list, which with no save says so.
TEST_F(CGameHotkeysTest, LoadAsksForASave) {
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(::testing::Return('x'));
    press({EInputCodeType::DIK_F3});
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
}

// Ctrl+S asks for the name, Escape there saving nothing.
TEST_F(CGameHotkeysTest, CtrlSAsksForASavesName) {
    type("\x1b");
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(1);
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_S});
}

TEST_F(CGameHotkeysTest, ThereIsNoSaveUnderALetterbox) {
    game_.letterbox_mode = ELetterbox::Bottom;
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(0);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_S});
}

TEST_F(CGameHotkeysTest, ThereIsNoQuickSaveUnderALetterbox) {
    game_.letterbox_mode = ELetterbox::Bottom;
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    press({EInputCodeType::DIK_F6});
    EXPECT_EQ(game_.getCurrentSaveFile(), "");
}

// By a 64th either way, held between a half and one.
// F1, for any player.
TEST_F(CGameHotkeysTest, TheKeysHelpTurnsOnAndOff) {
    press({EInputCodeType::DIK_F1});
    EXPECT_TRUE(game_.show_customizable_keys);
    press({EInputCodeType::DIK_F1});
    EXPECT_FALSE(game_.show_customizable_keys);
}

TEST_F(CGameHotkeysTest, GammaStepsAndIsHeldInRange) {
    game_.gamma = 0x8400;
    press({EInputCodeType::DIK_F11});
    EXPECT_EQ(game_.gamma, 0x8000);
    press({EInputCodeType::DIK_F11});
    EXPECT_EQ(game_.gamma, 0x8000);
    game_.gamma = 0xfc00;
    press({EInputCodeType::DIK_F12});
    EXPECT_EQ(game_.gamma, 0x10000);
    press({EInputCodeType::DIK_F12});
    EXPECT_EQ(game_.gamma, 0x10000);
}

// The new gamma is shown for a second, in the theme font as the camera is 640 columns.
TEST_F(CGameHotkeysTest, AGammaStepShowsTheNewGamma) {
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    ::testing::NiceMock<engine::MockFont> theme_text;
    game_parts_.getFonts().getThemeFont()->setWinFont(theme_text);
    EXPECT_CALL(theme_text, drawText(std::string_view("Gamma : 0.500000"), _, _, _, _));
    EXPECT_CALL(theme_text, drawText(std::string_view("Gamma : 0.515625"), _, _, _, _));
    game_.gamma = 0x8400;
    press({EInputCodeType::DIK_F11});
    game_.renderOverlay(session_);
    press({EInputCodeType::DIK_F12});
    game_.renderOverlay(session_);
    EXPECT_EQ(game_parts_.getThreeD().getCurrentAlphaValue(), 0xff);
}

// Outside developer mode the developers' keys do nothing.
TEST_F(CGameHotkeysTest, TheDevelopersKeysNeedDeveloperMode) {
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_E});
    EXPECT_TRUE(game_.game_active);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_W});
    EXPECT_FALSE(game_.script_view);
    const float before = ambient(0);
    press({EInputCodeType::DIK_LMENU, EInputCodeType::DIK_A});
    EXPECT_EQ(ambient(0), before);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_H});
    EXPECT_TRUE(set_.getLightsOn());
}

// The developer's Ctrl+H turns every spotlight off, and on again.
TEST_F(CGameHotkeysTest, CtrlHTurnsTheLightsOffAndOn) {
    game_.developer_mode = true;
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_H});
    EXPECT_FALSE(set_.getLightsOn());
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_H});
    EXPECT_TRUE(set_.getLightsOn());
}

// Edit mode's cameras step either way round the set; leaving it lets the director choose again.
TEST_F(CGameHotkeysTest, EditModeStepsThroughTheCameras) {
    game_.developer_mode = true;
    press({EInputCodeType::DIK_C});
    EXPECT_EQ(set_.getSelectedCameraIndex(), 0);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_E});
    EXPECT_FALSE(game_.game_active);
    press({EInputCodeType::DIK_C});
    EXPECT_EQ(set_.getSelectedCameraIndex(), 1);
    press({EInputCodeType::DIK_C});
    press({EInputCodeType::DIK_C});
    EXPECT_EQ(set_.getSelectedCameraIndex(), 0);
    press({EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_C});
    EXPECT_EQ(set_.getSelectedCameraIndex(), 2);
    press({EInputCodeType::DIK_RSHIFT, EInputCodeType::DIK_C});
    EXPECT_EQ(set_.getSelectedCameraIndex(), 1);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_E});
    EXPECT_TRUE(game_.game_active);
}

// Ctrl+E says which way edit mode went, as nothing else on screen does.
TEST_F(CGameHotkeysTest, EditModeSaysWhenItGoesOnAndOff) {
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    ::testing::NiceMock<engine::MockFont> theme_text;
    game_parts_.getFonts().getThemeFont()->setWinFont(theme_text);
    EXPECT_CALL(theme_text, drawText(std::string_view("Edit mode on"), _, _, _, _));
    EXPECT_CALL(theme_text, drawText(std::string_view("Edit mode off"), _, _, _, _));
    game_.developer_mode = true;
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_E});
    game_.renderOverlay(session_);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_E});
    game_.renderOverlay(session_);
}

// While a cinematic skips, edit mode doesn't toggle, nor do its cameras step.
TEST_F(CGameHotkeysTest, ACinematicsSkipLeavesEditModeAlone) {
    game_.developer_mode = true;
    game_.skipping_cinematic = true;
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_E});
    EXPECT_TRUE(game_.game_active);
    game_.game_active = false;
    press({EInputCodeType::DIK_C});
    EXPECT_EQ(set_.getSelectedCameraIndex(), 0);
}

// Ctrl+Y in developer mode; pausing lets go of the mouse's buttons, resuming leaves them.
TEST_F(CGameHotkeysTest, PauseTurnsOnAndOffInDeveloperMode) {
    ::testing::NiceMock<engine::MockRawInput> &raw_input = game_parts_.getRawInput();
    EXPECT_CALL(raw_input, clearMouseClicks()).Times(0);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_Y});
    EXPECT_FALSE(game_.is_paused);
    ::testing::Mock::VerifyAndClearExpectations(&raw_input);
    game_.developer_mode = true;
    EXPECT_CALL(raw_input, clearMouseClicks());
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_Y});
    EXPECT_TRUE(game_.is_paused);
    ::testing::Mock::VerifyAndClearExpectations(&raw_input);
    EXPECT_CALL(raw_input, clearMouseClicks()).Times(0);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_Y});
    EXPECT_FALSE(game_.is_paused);
}

TEST_F(CGameHotkeysTest, TheConsoleTurnsOnAndOffInDeveloperMode) {
    press({EInputCodeType::DIK_TAB});
    EXPECT_FALSE(game_.console_enabled);
    game_.developer_mode = true;
    press({EInputCodeType::DIK_TAB});
    EXPECT_TRUE(game_.console_enabled);
    press({EInputCodeType::DIK_TAB});
    EXPECT_FALSE(game_.console_enabled);
}

TEST_F(CGameHotkeysTest, TheCameraDebugTurnsOnAndOffInDeveloperMode) {
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_Z});
    EXPECT_FALSE(game_.camera_debug);
    game_.developer_mode = true;
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_Z});
    EXPECT_TRUE(game_.camera_debug);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_Z});
    EXPECT_FALSE(game_.camera_debug);
}

// On a screen of 480 lines or more. The original shrank the scene to the top 240 lines.
TEST_F(CGameHotkeysTest, TheScriptViewTurnsOnAndOffLeavingTheSceneWhole) {
    game_.developer_mode = true;
    const int height = session_.camera.getFramebufferHeight();
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_W});
    EXPECT_TRUE(game_.script_view);
    EXPECT_EQ(session_.camera.getFramebufferHeight(), height);
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_W});
    EXPECT_FALSE(game_.script_view);
    EXPECT_EQ(session_.camera.getFramebufferHeight(), height);
    height_ = 479;
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_W});
    EXPECT_FALSE(game_.script_view);
}

// Every camera's ambient light, from the shown camera's, a fiftieth either way, held between none
// and full; Alt+Shift+A lowers it and doesn't raise it as well.
TEST_F(CGameHotkeysTest, TheAmbientLightStepsForEveryCamera) {
    game_.developer_mode = true;
    session_.camera.setEffectIntensity(0.0F);
    press({EInputCodeType::DIK_LMENU, EInputCodeType::DIK_A});
    EXPECT_FLOAT_EQ(ambient(0), 0.02F);
    EXPECT_FLOAT_EQ(ambient(2), 0.02F);
    press({EInputCodeType::DIK_LMENU, EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_A});
    EXPECT_EQ(ambient(1), 0.0F);
    press({EInputCodeType::DIK_LMENU, EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_A});
    EXPECT_EQ(ambient(1), 0.0F);
    session_.camera.setEffectIntensity(1.0F);
    press({EInputCodeType::DIK_LMENU, EInputCodeType::DIK_A});
    EXPECT_EQ(ambient(0), 1.0F);
    EXPECT_EQ(session_.camera.getCoronaBlendFactor(), 0xffff);
}

// Rebound so Gamma down is F12 and Gamma up Ctrl+F12, Ctrl+F12 is Gamma up's alone, though
// Gamma down is tried first.
TEST_F(CGameHotkeysTest, TheChordWithMoreModifiersHeldWins) {
    game_.controls.setBindings(EGameAction::GammaDown, {{.code = EInputCodeType::DIK_F12}});
    game_.controls.setBindings(EGameAction::GammaUp,
                               {{.code = EInputCodeType::DIK_F12, .control = true}});
    game_.gamma = 0x8400;
    press({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_F12});
    EXPECT_EQ(game_.gamma, 0x8800);
    press({EInputCodeType::DIK_F12});
    EXPECT_EQ(game_.gamma, 0x8400);
}

// A key held with too few of a chord's modifiers is no press of it.
TEST_F(CGameHotkeysTest, AChordNeedsItsModifiers) {
    press({EInputCodeType::DIK_M});
    EXPECT_FALSE(game_parts_.getSoundMain().isSoundMuted());
}

} // namespace
} // namespace nocturne::core
