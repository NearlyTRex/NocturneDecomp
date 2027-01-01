#include "common/error/fatalerror.h"
#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfont/dfont.h"
#include "core/dlight/demonlight.h"
#include "core/dlight/lightglow.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fire/fireeffect.h"
#include "core/game/automap.h"
#include "core/game/game.h"
#include "core/game/irisfade.h"
#include "core/game/letterbox.h"
#include "core/gore/gore.h"
#include "core/hero/heroplaceholder.h"
#include "core/inv/inventoryassets.h"
#include "core/level/levelloader.h"
#include "core/location.h"
#include "core/netgame/netgame.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/sound/sound.h"
#include "engine/console/console.h"
#include "engine/font/font.h"
#include "engine/keys/inputcodetype.h"
#include "engine/keys/keys.h"
#include "engine/package/gamecontent.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/filesystem.h"
#include "shape/edittool/editortools.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/moonfiles.h"
#include "tests/mocks/core/overlayscreen.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/platform/mockrenderer.h"
#include "tests/mocks/sound/wavfile.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

constexpr engine::EInputCodeType kReturn = engine::EInputCodeType::DIK_RETURN;
constexpr engine::EInputCodeType kDown = engine::EInputCodeType::DIK_DOWN;
constexpr engine::EInputCodeType kUp = engine::EInputCodeType::DIK_UP;
// The pause menu's Options picked, then, shown again on Options, Options again, then Return.
constexpr std::array kOptionsTwiceThenReturn = {kDown, kReturn, kReturn, kUp, kReturn};
constexpr engine::EInputCodeType kEscape = engine::EInputCodeType::DIK_ESCAPE;
// The pause menu's Skip cinematic, below its five other lines.
constexpr std::array kSkipCinematic = {kDown, kDown, kDown, kDown, kDown, kReturn};
// The Game Over menu's Quit, under its Load game.
constexpr std::array kGameOverQuit = {kDown, kReturn};

// A session on a screen already at 640x480x32 that takes any mode, with a hero for the script to
// focus on in a set with no cameras to switch to and no network game. Each frame presented moves
// the clock on a quarter second, and the window closes after as many frames as the test plays.
class CGameSessionTest : public CMissionFixture {
protected:
    // A frame's ticks: the longest frame the game's time takes, a quarter second.
    static constexpr int kFrameTicks = 0x4000 * 18;
    // Past this many frames a session that should have ended itself is stopped.
    static constexpr int kGuardFrames = 200;

    // The set draws on a screen as large as the game's, which the pause menu's Options sets it
    // back to.
    static constexpr int kSetWidth = 640;
    static constexpr int kSetHeight = 480;

    CGameSessionTest() : CMissionFixture(kSetWidth, kSetHeight) {
        ON_CALL(game_screen_, swapBuffers()).WillByDefault([this] {
            ++frames_;
            time_ += kFrameTicks;
        });
        ON_CALL(game_parts_.getRawInput(), getInputDisabled()).WillByDefault([this] {
            return window_closed_ || frames_ >= closes_after_;
        });
        ON_CALL(game_parts_.getRawInput(), getFocusRegained()).WillByDefault([this] {
            return focus_regained_;
        });
        ON_CALL(game_parts_.getRawInput(), setFocusRegained(_))
            .WillByDefault([this](bool regained) { focus_regained_ = regained; });
        ON_CALL(game_screen_, getWindowWidth()).WillByDefault([this] { return width_; });
        ON_CALL(game_screen_, getWindowHeight()).WillByDefault([this] { return height_; });
        ON_CALL(game_screen_, getBitsPerPixel()).WillByDefault([this] { return depth_; });
        ON_CALL(game_screen_, setScreenResolution(_, _, _))
            .WillByDefault([this](int width, int height, int depth) {
                width_ = width;
                height_ = height;
                depth_ = depth;
                return true;
            });
        givenSessionAssets();
        givenAFrontEnd();
        auto placeholder = std::make_unique<CHeroPlaceholder>();
        placeholder->setIndex(0);
        placeholder->setLocation({.position = {}, .area_id = 0});
        mission_.addActorToList(std::move(placeholder));
        EXPECT_TRUE(mission_.createHeros(std::make_unique<CTestHero>(actor_)));
        script_.initRuntime();
        showACamera();
    }

    // The session, its window closing after that many frames; what it returned. The startup
    // picture it ends on isn't one of its frames.
    int play(int closes_after = 1) {
        frames_ = 0;
        closes_after_ = closes_after;
        const int ended = game_.runGameSession(session_);
        --frames_;
        return ended;
    }

    // Whether the console has the line.
    [[nodiscard]] bool isReported(std::string_view line) const {
        for (int row = 0; row < engine::CConsole::kMaxRows; ++row) {
            if (console_.getRow(row) == line) {
                return true;
            }
        }
        return false;
    }

    // The script given, started again.
    void givenScript(const std::string &text) {
        givenFile("world\\m1.scr", text);
        ASSERT_TRUE(script_.loadScript("m1.scr", true));
        script_.initRuntime();
    }

    // An output that opens, taken up but not started.
    void givenAnOutput() {
        ON_CALL(audio_device_, open).WillByDefault(Return(true));
        sound_main_.initializeSoundDevice();
    }

    // Frames mixed to listen for a sound.
    static constexpr std::size_t kMixFrames = 64;

    // A long tone playing on an output that runs; its handle.
    std::uint32_t givenAToneOnAnOutput() {
        givenAnOutput();
        EXPECT_TRUE(sound_main_.enableSoundSystem());
        givenFile("sound\\tone.wav", sound::makeConstantWav(std::size_t{22050} * 10, 8192));
        const std::uint32_t tone = sound_main_.startSfx("tone.wav");
        EXPECT_NE(tone, 0U);
        return tone;
    }

    // A save in save\ for the load list to show.
    void givenAListedSave() {
        ON_CALL(file_system_, findFiles(std::string_view("save\\*.noc")))
            .WillByDefault(Return(std::vector<platform::SFileInfo>{
                {.name = "SLOT01.noc", .size = 1, .modified = 0}}));
    }

    // Escape pressed for the session's next frame to take.
    void escape() {
        game_parts_.hold(engine::EInputCodeType::DIK_ESCAPE, true);
    }

    // The local hero dead, with the game's fonts loaded for the banner it shows.
    void givenADeadHero() {
        drawGameOnto(game_parts_, screen_,
                     [this](const std::string &name, const std::string &contents) {
                         givenFile(name, contents);
                     });
        static_cast<CTestHero &>(*mission_.getLocalHero()).death_state =
            EDeathState::DEATH_STATE_DEAD;
    }

    ::testing::NiceMock<engine::MockScreenDevice> &game_screen_ = game_parts_.getScreen();
    int frames_ = 0;
    int closes_after_ = 1;
    // Closed in a menu, where the session's frames no longer count.
    bool window_closed_ = false;
    bool focus_regained_ = false;
    int width_ = 640;
    int height_ = 480;
    int depth_ = 32;
    engine::CBitFont marker_font_{dosio_, screen_, two_d_, three_d_, colors_};
};

TEST_F(CGameSessionTest, TheConsoleSaysTheGameIsAliveAndItsVersion) {
    play();
    EXPECT_EQ(console_.getRow(0), "Nocturne is alive and kicking");
    EXPECT_EQ(console_.getRow(1), "1.2.3 (test)");
}

// A screen already at the game's height and depth isn't set again, nor at its end, when it is
// already in the front end's mode.
TEST_F(CGameSessionTest, AScreenAtTheGamesModeIsLeftAsItIs) {
    EXPECT_CALL(game_screen_, setScreenResolution).Times(0);
    play();
}

// A new depth alone sets the mode again; on a screen at the game's height and depth, a new width
// alone doesn't. Each session ends back in the front end's 640x480.
TEST_F(CGameSessionTest, TheScreenIsSetToTheGamesResolution) {
    EXPECT_CALL(game_screen_, setScreenResolution(640, 480, 32)).Times(::testing::AnyNumber());
    game_.game_pixx = 800;
    game_.game_pixy = 600;
    EXPECT_CALL(game_screen_, setScreenResolution(800, 600, 32));
    play();
    game_.game_bpp = 16;
    EXPECT_CALL(game_screen_, setScreenResolution(800, 600, 16));
    play();
    game_.game_pixx = 1024;
    height_ = 600;
    depth_ = 16;
    EXPECT_CALL(game_screen_, setScreenResolution(1024, _, _)).Times(0);
    play();
}

// The session ends in the front end's mode, set when the screen's width, height or the game's
// depth isn't the front end's, over the startup picture shown, the editor tools in the menu's
// font, the scene camera's buffers and the inventory's pictures freed.
TEST_F(CGameSessionTest, TheSessionEndsInTheFrontEnd) {
    EXPECT_CALL(game_screen_, setScreenResolution).Times(0);
    play();
    EXPECT_EQ(editor_tools_.getEditorFont(), game_parts_.getFonts().getMenuFont());
    EXPECT_TRUE(set_parts_.camera->getFramebuffer().empty());
    for (std::size_t bitmap = 0; bitmap <= static_cast<std::size_t>(EInventoryBitmap::kHolyBullet);
         ++bitmap) {
        EXPECT_EQ(inventory_assets_.getBitmap(static_cast<EInventoryBitmap>(bitmap)).getWidth(), 0);
    }
    ::testing::Mock::VerifyAndClearExpectations(&game_screen_);
    // A screen and a game each already in the session's mode, the screen's width, its height or
    // the game's depth not the front end's.
    struct SModes {
        int screen_width;
        int game_height;
        int depth;
    };
    for (const SModes modes : {SModes{.screen_width = 800, .game_height = 480, .depth = 32},
                               SModes{.screen_width = 640, .game_height = 600, .depth = 32},
                               SModes{.screen_width = 640, .game_height = 480, .depth = 16}}) {
        width_ = modes.screen_width;
        height_ = modes.game_height;
        depth_ = modes.depth;
        game_.game_pixy = modes.game_height;
        game_.game_bpp = modes.depth;
        EXPECT_CALL(game_screen_, setScreenResolution(640, 480, 32));
        play();
        ::testing::Mock::VerifyAndClearExpectations(&game_screen_);
    }
}

// The mission starts the renderer in its own mode, and the front end again in the front end's,
// before its picture shows.
TEST_F(CGameSessionTest, TheHardwareRendererIsStartedAgainBeforeTheFrontEndsPicture) {
    int shown_before = 0;
    {
        const ::testing::InSequence in_order;
        EXPECT_CALL(game_screen_, resetGraphicsSystem());
        EXPECT_CALL(game_screen_, reinitializeGraphicsSystem());
        EXPECT_CALL(game_screen_, resetGraphicsSystem()).WillOnce([this, &shown_before] {
            shown_before = frames_;
        });
    }
    play();
    EXPECT_EQ(shown_before, frames_);
}

// A board the options picked is selected again; the first board needs no selecting.
TEST_F(CGameSessionTest, TheGraphicsBoardPickedIsSelected) {
    engine::CSpecial &special = game_parts_.getSpecial();
    platform::MockRenderer &renderer = game_parts_.getRenderer();
    engine::SColorChannels channels;
    ON_CALL(game_screen_, getColorChannels()).WillByDefault(::testing::ReturnRef(channels));
    ON_CALL(renderer, init(_)).WillByDefault(Return(1));
    special.setUseDirect3D(true);
    ASSERT_EQ(special.loadExternalRenderer(), 1);
    EXPECT_CALL(renderer, selectCard(_)).Times(0);
    play();
    ::testing::Mock::VerifyAndClearExpectations(&renderer);
    special.setCurrentGraphicsBoard(2);
    EXPECT_CALL(renderer, selectCard(2)).WillOnce(Return(1));
    play();
}

// A refused mode falls back to 640x480 at the game's depth.
TEST_F(CGameSessionTest, ARefusedModeFallsBackTo640x480) {
    game_.game_pixx = 1600;
    game_.game_pixy = 1200;
    EXPECT_CALL(game_screen_, setScreenResolution(1600, 1200, 32)).WillOnce(Return(false));
    EXPECT_CALL(game_screen_, setScreenResolution(640, 480, 32)).WillOnce(Return(true));
    play();
    EXPECT_EQ(game_.game_pixx, 640);
    EXPECT_EQ(game_.game_pixy, 480);
}

TEST_F(CGameSessionTest, AModeThatCantBeSetAtAllIsFatal) {
    game_.game_bpp = 16;
    ON_CALL(game_screen_, setScreenResolution(_, _, _)).WillByDefault(Return(false));
    EXPECT_THAT([this] { static_cast<void>(game_.runGameSession(session_)); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CGame::setGameRes - Unable to set the video mode to 640x480x16")));
}

// Below 384 lines the editor's text is drawn in its small font while the session plays.
TEST_F(CGameSessionTest, ALowResolutionTakesTheSmallEditorFont) {
    const engine::CBitFont *playing_font = nullptr;
    ON_CALL(game_parts_.getRawInput(), getInputDisabled()).WillByDefault([&] {
        playing_font = editor_tools_.getEditorFont();
        return true;
    });
    editor_tools_.setEditorFont(&marker_font_);
    play();
    EXPECT_EQ(playing_font, &marker_font_);
    editor_tools_.setEditorFont(&marker_font_);
    game_.game_pixx = 320;
    game_.game_pixy = 240;
    play();
    EXPECT_EQ(playing_font, game_parts_.getFonts().getSmallEditorFont());
}

// VELOCITY set at all turns developer mode on for the session; unset, a session turns it off.
TEST_F(CGameSessionTest, DeveloperModeFollowsVelocity) {
    ON_CALL(environment_, getVariable(std::string_view("VELOCITY")))
        .WillByDefault(Return(std::optional<std::string>("")));
    play();
    EXPECT_TRUE(game_.developer_mode);
    ON_CALL(environment_, getVariable(std::string_view("VELOCITY")))
        .WillByDefault(Return(std::nullopt));
    play();
    EXPECT_FALSE(game_.developer_mode);
}

// The original's other developers' variable is a second name for developer mode.
// The console, the camera debug and the editor tools start each session off.
TEST_F(CGameSessionTest, TheDebugDisplaysStartOff) {
    game_.console_enabled = true;
    game_.camera_debug = true;
    game_.editor_tools_enabled = true;
    game_.show_customizable_keys = true;
    play();
    EXPECT_FALSE(game_.console_enabled);
    EXPECT_FALSE(game_.camera_debug);
    EXPECT_FALSE(game_.editor_tools_enabled);
    EXPECT_FALSE(game_.show_customizable_keys);
}

// The heroes' controls start each session given back.
TEST_F(CGameSessionTest, TheHeroesControlsStartGivenBack) {
    game_.hero_controls_blocked = true;
    play();
    EXPECT_FALSE(game_.hero_controls_blocked);
}

TEST_F(CGameSessionTest, SpookHouseTurnsDeveloperModeOnToo) {
    ON_CALL(environment_, getVariable(std::string_view("SPOOKHOUSE")))
        .WillByDefault(Return(std::optional<std::string>("")));
    play();
    EXPECT_TRUE(game_.developer_mode);
    ON_CALL(environment_, getVariable(std::string_view("SPOOKHOUSE")))
        .WillByDefault(Return(std::nullopt));
    play();
    EXPECT_FALSE(game_.developer_mode);
}

// The frame's hotkeys come before its controls; Gamma up held raises the gamma the session began
// at, its message drawn over the frame in the game's fonts.
TEST_F(CGameSessionTest, EachFrameReadsTheHotkeys) {
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    game_.gamma = 0x8000;
    game_parts_.hold(engine::EInputCodeType::DIK_F12, true);
    play();
    EXPECT_EQ(game_.gamma, 0x8400);
}

// A message and a bar from before the session are gone once it starts.
TEST_F(CGameSessionTest, TheOverlayIsClearedAsTheSessionStarts) {
    game_.displayMessage("stale", 10.0F);
    game_.setStatusDisplay("Doc", 1.0F, 10.0F);
    play();
    drawGameOnto(game_parts_, screen_,
                 [this](const std::string &name, const std::string &contents) {
                     givenFile(name, contents);
                 });
    screen_.fill(kBackground);
    game_.renderOverlay(session_);
    for (int y = 0; y < screen_.getWindowHeight(); ++y) {
        for (int x = 0; x < screen_.getWindowWidth(); ++x) {
            ASSERT_EQ(screen_.pixel(x, y), kBackground) << x << "," << y;
        }
    }
}

// Nocturne's, BW1's and BW3's sessions open on the iris, which the first frame starts opening;
// BW2's puts any iris away.
TEST_F(CGameSessionTest, TheSessionOpensOnTheIrisAsTheGameSays) {
    play();
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Opening);
    game_parts_.getContent().iris = engine::SIris{.opens_session = false, .black_frames = 1};
    play();
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Idle);
}

TEST_F(CGameSessionTest, TheFlashlightReachesAsFarAsThePlayerChose) {
    game_.flashlight_range = EFlashlightRange::Long;
    play();
    EXPECT_EQ(set_parts_.flashlight->getMaxDistance(), 64.0F);
}

// The flashlight is set up off, as "Flashlight", reaching the originals' 32 units.
TEST_F(CGameSessionTest, TheFlashlightIsSetUpOffAndShort) {
    play();
    const CDemonLight &flashlight = *set_parts_.flashlight;
    EXPECT_EQ(flashlight.getCameraName(), "Flashlight");
    EXPECT_FALSE(flashlight.isLightEnabled());
    EXPECT_EQ(flashlight.getMaxDistance(), 32.0F);
    EXPECT_EQ(flashlight.getShadowDepthBuffer().size(), 256U * 256U);
}

// The scene is set up, and the gamma held between a half and one before the set takes it.
TEST_F(CGameSessionTest, TheSceneIsSetUpAtAGammaHeldInRange) {
    game_.gamma = 0x4000;
    game_.is_processing = 1;
    game_.time_scale_factor = 2.0F;
    play();
    EXPECT_EQ(game_.gamma, 0x8000);
    EXPECT_EQ(game_.is_processing, 0);
    EXPECT_EQ(game_.time_scale_factor, 1.0F);
    EXPECT_EQ(set_.getIntensityToValueLookupTable()[0x4000], 0x8000);
    EXPECT_EQ(set_.getActiveFog().color_index, set_.getSceneFog().color_index);
    game_.gamma = 0x20000;
    play();
    EXPECT_EQ(game_.gamma, 0x10000);
}

// The set's, the fire effects', the gore's and the inventory's, in that order.
TEST_F(CGameSessionTest, TheSessionsAssetsAreLoaded) {
    play();
    EXPECT_EQ(set_parts_.light_parts.glow.headlight.cache_index, 0);
    EXPECT_EQ(fire_.getBlackHoleTexture().cache_index, 24);
    EXPECT_EQ(fire_.getGunFlashModel().getModelName(), "gunflash.kfm");
    EXPECT_EQ(gore_.getBloodParticleTexture().cache_index, 53);
    EXPECT_EQ(inventory_assets_.getWidth(), CInventoryAssets::kDefaultWidth);
    EXPECT_EQ(inventory_assets_.getScreenHeight(), screen_.getWindowHeight());
}

// Serving the first frame moves the network clock on to now.
TEST_F(CGameSessionTest, TheNetworkClockIsBroughtUpToDateAsPlayBegins) {
    net_game_.init();
    time_ = 0x10000 * 18;
    play();
    EXPECT_EQ(net_game_.getCurrentGameTime(), 1U + 0x10000U);
}

TEST_F(CGameSessionTest, TheLoadingScreenIsPutAwayAndReportsItsUpdates) {
    play();
    EXPECT_TRUE(isReported("gLevelIndicator: Used 0 calls"));
}

// The mode set blanks the screen, so a moon in the corner of what was there takes no more steps.
TEST_F(CGameSessionTest, TheLoadingScreenIsResumedBeforeTheSceneIsSetUp) {
    givenMoonModel(
        [this](const std::string &path, const std::string &bytes) { givenFile(path, bytes); },
        "moon.kfm", 1);
    givenFile("art\\MOONGLOW.RAW", std::string(std::size_t{32} * 32, '\x01'));
    level_loader_.show(4, true, CLevelLoader::kNoImage);
    EXPECT_CALL(set_parts_.loading_screen, update(_, _))
        .WillOnce([this](std::string_view text, bool clear_screen) {
            level_loader_.update(text, clear_screen);
        });
    play();
    EXPECT_TRUE(isReported("gLevelIndicator: Used 0 calls"));
}

// The shipped game's least time, waited out before the first frame.
TEST_F(CGameSessionTest, AQuickLoadsScreenIsHeldBeforePlay) {
    givenMoonModel(
        [this](const std::string &path, const std::string &bytes) { givenFile(path, bytes); },
        "moon.kfm", 1);
    givenFile("art\\MOONGLOW.RAW", std::string(std::size_t{32} * 32, '\x01'));
    level_loader_.show(4, false, CLevelLoader::kNoImage);
    EXPECT_CALL(clock_, sleep(_)).Times(3).WillRepeatedly([this](std::chrono::duration<double>) {
        EXPECT_EQ(frames_, 0);
        ++clock_seconds_;
    });
    play();
}

// A paused frame is drawn without processing the game, and presented like any other.
TEST_F(CGameSessionTest, APausedSessionPlaysItsFrames) {
    game_.is_paused = true;
    EXPECT_EQ(play(3), 0);
    EXPECT_EQ(frames_, 3);
}

// Play reads the extended keys, which the menus fold away, and a paused frame folds them too;
// the session's end leaves them folded for the menus.
TEST_F(CGameSessionTest, PlayKeepsTheExtendedKeysUntilTheSessionEnds) {
    std::vector<int> masks;
    ON_CALL(raw_input_, setInputKeyMask(_)).WillByDefault([&](int value) {
        masks.push_back(value);
    });
    play();
    EXPECT_EQ(masks, (std::vector<int>{0x1ff, 0x7f}));
    masks.clear();
    game_.is_paused = true;
    play();
    EXPECT_EQ(masks, (std::vector<int>{0x7f, 0x7f}));
}

// The session's end lets go of the typed characters and puts the game's time back to normal.
TEST_F(CGameSessionTest, TheSessionsEndClearsTheKeyPressesAndTimeScale) {
    EXPECT_CALL(game_parts_.getRawInput(), clearKeypresses()).Times(::testing::AtLeast(1));
    ON_CALL(game_parts_.getRawInput(), getInputDisabled()).WillByDefault([this] {
        game_.time_scale_factor = 2.0F;
        return true;
    });
    EXPECT_EQ(game_.runGameSession(session_), 0);
    EXPECT_EQ(game_.time_scale_factor, 1.0F);
}

// The script's end ends the session once a frame with time has run it, returning 1.
TEST_F(CGameSessionTest, TheScriptEndingTheMissionEndsTheSession) {
    givenScript("end\n");
    EXPECT_EQ(play(kGuardFrames), 1);
    EXPECT_LT(frames_, kGuardFrames);
}

// The session goes on frame after frame until something ends it.
TEST_F(CGameSessionTest, PlayGoesOnUntilTheWindowCloses) {
    EXPECT_EQ(play(5), 0);
    EXPECT_EQ(frames_, 5);
}

// Back in focus, the camera shown is shown again, the flag taken.
TEST_F(CGameSessionTest, RegainingTheFocusShowsTheCameraAgain) {
    focus_regained_ = true;
    play();
    EXPECT_FALSE(focus_regained_);
    EXPECT_EQ(set_.getSelectedCameraIndex(), 0);
}

// In edit mode, which developer mode's key toggles, the director doesn't choose.
TEST_F(CGameSessionTest, EditModeLeavesTheDirectorAlone) {
    ON_CALL(environment_, getVariable(std::string_view("VELOCITY")))
        .WillByDefault(Return(std::optional<std::string>("")));
    game_parts_.hold(engine::EInputCodeType::DIK_LCONTROL, true);
    game_parts_.hold(engine::EInputCodeType::DIK_E, true);
    EXPECT_EQ(play(), 0);
    EXPECT_FALSE(game_.game_active);
}

// A dead hero's Enter ends the session there and then, on the Game Over menu.
TEST_F(CGameSessionTest, EnterEndsADeadHerosSession) {
    givenADeadHero();
    game_parts_.hold(engine::EInputCodeType::DIK_RETURN, true);
    pressInTurn(kGameOverQuit);
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_EQ(frames_, 1);
}

// Four seconds after the death the screen closes on the hero, and once it is black the session
// ends.
TEST_F(CGameSessionTest, ADeadHerosScreenClosesAndEndsTheSession) {
    givenADeadHero();
    pressInTurn(kGameOverQuit);
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_GT(frames_, 16);
    EXPECT_LT(frames_, kGuardFrames);
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Black);
}

// BW2's dead hero waits for Enter, the screen never closing.
TEST_F(CGameSessionTest, AGameWhoseDeathDoesntFadeWaitsForEnter) {
    game_parts_.getContent().death = engine::SDeath{.fades = false};
    givenADeadHero();
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_EQ(frames_, kGuardFrames);
    EXPECT_NE(game_.getIrisFade(), EIrisFade::Closing);
    EXPECT_NE(game_.getIrisFade(), EIrisFade::Black);
}

// A living hero's session isn't ended by Enter.
TEST_F(CGameSessionTest, EnterLeavesALivingHerosSessionAlone) {
    game_parts_.hold(engine::EInputCodeType::DIK_RETURN, true);
    EXPECT_EQ(play(3), 0);
    EXPECT_EQ(frames_, 3);
}

// Return goes back to play; the frame the menu closed on isn't presented, only the window's
// messages handled.
TEST_F(CGameSessionTest, EscapesPauseMenuReturnsToPlay) {
    escape();
    pressInTurn({kReturn});
    EXPECT_CALL(game_parts_.getRawInput(), processWindowMessages());
    EXPECT_EQ(play(2), 0);
    EXPECT_EQ(frames_, 2);
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
}

// The decomp's AUTOMAP: an open automap's screen takes Escape, and the pause menu doesn't show.
TEST_F(CGameSessionTest, EscapeShutsTheAutomapsScreenFirst) {
    openTheAutomap();
    escape();
    pressInTurn({kReturn});
    EXPECT_EQ(play(2), 0);
    EXPECT_EQ(frames_, 2);
    EXPECT_FALSE(set_parts_.automap.isOpen());
    EXPECT_FALSE(keys_in_turn_.empty());
}

// Quit, confirmed, ends the session as the menu closes; the Game Over menu is a dead hero's.
TEST_F(CGameSessionTest, AConfirmedQuitEndsTheSession) {
    escape();
    pressInTurn({kDown, kDown, kDown, kDown, kReturn, kReturn});
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_EQ(frames_, 0);
}

TEST_F(CGameSessionTest, AQuitNotConfirmedPlaysOn) {
    escape();
    pressInTurn({kDown, kDown, kDown, kDown, kReturn, kDown, kReturn});
    EXPECT_EQ(play(2), 0);
    EXPECT_EQ(frames_, 2);
}

// Load game's save, picked from the list, ends the session for it as the menu closes.
TEST_F(CGameSessionTest, LoadGameEndsTheSessionForTheSavePicked) {
    givenAListedSave();
    escape();
    pressInTurn({kDown, kDown, kReturn, kReturn});
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_EQ(frames_, 0);
    EXPECT_TRUE(keys_in_turn_.empty());
}

// Backing out of Load game's list plays on.
TEST_F(CGameSessionTest, LoadGameBackedOutOfPlaysOn) {
    givenAListedSave();
    escape();
    pressInTurn({kDown, kDown, kReturn, kEscape});
    EXPECT_EQ(play(2), 0);
    EXPECT_EQ(frames_, 2);
}

// Save game opens the save list, and backing out of it plays on.
TEST_F(CGameSessionTest, SaveGameOpensTheSaveList) {
    escape();
    pressInTurn({kDown, kDown, kDown, kReturn, kEscape});
    EXPECT_CALL(file_system_, openFile(_, _)).Times(::testing::AnyNumber());
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    EXPECT_EQ(play(2), 0);
    EXPECT_EQ(frames_, 2);
    EXPECT_TRUE(keys_in_turn_.empty());
}

// Options shows in the front end's mode, and the pause menu shows again after it, in the game's
// mode, on Options.
TEST_F(CGameSessionTest, OptionsShowsInTheFrontEndAndThenThePauseMenuAgain) {
    game_.game_pixx = 512;
    game_.game_pixy = 384;
    std::vector<int> options_heights;
    show_options_ = [&] { options_heights.push_back(height_); };
    int height_after = 0;
    ON_CALL(game_parts_.getRawInput(), processWindowMessages()).WillByDefault([&] {
        height_after = height_;
    });
    escape();
    pressInTurn(kOptionsTwiceThenReturn);
    EXPECT_EQ(play(2), 0);
    EXPECT_EQ(options_heights, (std::vector<int>{480, 480}));
    EXPECT_EQ(height_after, 384);
    EXPECT_TRUE(keys_in_turn_.empty());
}

// Back from Options, the editor tools take the menu's font above 240 lines, and the small font at
// 240 and below.
TEST_F(CGameSessionTest, BackFromOptionsTheEditorToolsTakeTheMenusFontAbove240Lines) {
    const auto font_after = [this](int width, int height) {
        game_.game_pixx = width;
        game_.game_pixy = height;
        const engine::CBitFont *font = nullptr;
        ON_CALL(game_parts_.getRawInput(), processWindowMessages()).WillByDefault([&] {
            font = editor_tools_.getEditorFont();
        });
        escape();
        pressInTurn({kDown, kReturn, kUp, kReturn});
        static_cast<void>(play(2));
        return font;
    };
    EXPECT_EQ(font_after(400, 300), game_parts_.getFonts().getMenuFont());
    EXPECT_EQ(font_after(320, 240), game_parts_.getFonts().getSmallEditorFont());
}

// A held sound that Options lost, its output opened again, starts again under its handle as the
// menu closes.
TEST_F(CGameSessionTest, AHeldSoundOptionsLostStartsAgain) {
    const std::uint32_t tone = givenAToneOnAnOutput();
    show_options_ = [this] {
        sound_main_.resetSoundDevice();
        ASSERT_TRUE(sound_main_.enableSoundSystem());
    };
    bool playing_after = false;
    ON_CALL(game_parts_.getRawInput(), processWindowMessages()).WillByDefault([&] {
        playing_after = sound_main_.isSfxPlaying(tone);
    });
    escape();
    pressInTurn({kDown, kReturn, kUp, kReturn});
    EXPECT_EQ(play(1), 0);
    EXPECT_TRUE(playing_after);
}

// A cinematic up from the script's initSection, idling until its end at done, which letterbox's
// down at; skip_label, when given, sets its skip label to done.
std::string cinematicScript(std::string_view skip_label) {
    return std::format(":wait\nidle\nidle\n:done\nletterbox(false)\n:loop\nidle\ngoto loop\n"
                       ":initSection\nletterbox(true)\n{}:initSectionEnd\n",
                       skip_label);
}

// Each frame's time counts toward the act's play time: the first two frames take none, the third
// a quarter second; no enemy is dead as the session ends.
TEST_F(CGameSessionTest, TheFramesTimeCountsTowardThePlayTime) {
    play(3);
    CSaveText save;
    game_.saveGameStats(save);
    EXPECT_EQ(save.getText(), "Game stats\n0.250000,0.000000,0,0\n");
}

TEST_F(CGameSessionTest, LoadedStatsAreTheOnesSaved) {
    common::CTextScanner scanner("Game stats\n12.5,40.25,3,7\n");
    game_.loadGameStats(scanner);
    CSaveText save;
    game_.saveGameStats(save);
    EXPECT_EQ(save.getText(), "Game stats\n12.500000,40.250000,3,7\n");
}

// A full letterbox's cinematic with a skip label runs to its end at once, and the sound, shut
// down as Skip is picked, starts again as the menu closes.
TEST_F(CGameSessionTest, ASkippedCinematicWithASkipLabelEndsAtOnce) {
    givenAnOutput();
    givenScript(cinematicScript("setSkipLabel(done)\n"));
    script_.executeInitSection();
    bool busy_after = false;
    ELetterbox letterbox_after = ELetterbox::On;
    ON_CALL(game_parts_.getRawInput(), processWindowMessages()).WillByDefault([&] {
        busy_after = sound_main_.isSoundBusy();
        letterbox_after = game_.letterbox_mode;
    });
    escape();
    pressInTurn(kSkipCinematic);
    EXPECT_EQ(play(1), 0);
    EXPECT_EQ(letterbox_after, ELetterbox::Off);
    EXPECT_TRUE(busy_after);
    EXPECT_FALSE(game_.skipping_cinematic);
}

// Without a skip label the cinematic's frames run a quarter second each, undrawn and unheard,
// until the script puts the letterbox down; the frame it does is drawn, the sound started again.
TEST_F(CGameSessionTest, ASkippedCinematicWithoutALabelRunsItsFramesUndrawn) {
    givenAnOutput();
    givenScript(cinematicScript(""));
    script_.executeInitSection();
    std::vector<bool> busy_while_skipping;
    ON_CALL(game_parts_.getRawInput(), processWindowMessages()).WillByDefault([&] {
        if (game_.skipping_cinematic) {
            busy_while_skipping.push_back(sound_main_.isSoundBusy());
        }
        // A skip that never ends presents nothing to close the window on.
        window_closed_ = busy_while_skipping.size() > static_cast<std::size_t>(kGuardFrames);
    });
    // Each frame presented: the letterbox, and whether the sound runs; the session's last is its
    // startup picture.
    std::vector<ELetterbox> letterbox_presented;
    std::vector<bool> busy_presented;
    ON_CALL(game_screen_, swapBuffers()).WillByDefault([&] {
        ++frames_;
        letterbox_presented.push_back(game_.letterbox_mode);
        busy_presented.push_back(sound_main_.isSoundBusy());
    });
    escape();
    pressInTurn(kSkipCinematic);
    EXPECT_EQ(play(1), 0);
    // The menu's frame, one taking the menu's frame's time of none, then the script's two idles.
    EXPECT_EQ(busy_while_skipping, (std::vector<bool>{false, false, false, false}));
    EXPECT_EQ(letterbox_presented, (std::vector<ELetterbox>{ELetterbox::Off, ELetterbox::Off}));
    EXPECT_EQ(busy_presented, (std::vector<bool>{true, false}));
    EXPECT_FALSE(game_.skipping_cinematic);
}

// The session's opening iris is put away as the cinematic is skipped.
TEST_F(CGameSessionTest, ASkipPutsTheIrisAway) {
    givenScript(cinematicScript("setSkipLabel(done)\n"));
    script_.executeInitSection();
    escape();
    pressInTurn(kSkipCinematic);
    play(1);
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Idle);
}

// Under the bottom bar alone, there is no skip, and Save game can't be picked; the menu's next
// line, Quit, still can.
TEST_F(CGameSessionTest, SaveGameIsGreyedOutUnderALetterbox) {
    game_.letterbox_mode = ELetterbox::Bottom;
    escape();
    pressInTurn({kDown, kDown, kDown, kReturn, kDown, kDown, kReturn, kReturn});
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_EQ(frames_, 0);
}

// A dead hero's Escape is left to the death's own end, where the original's ended the session.
TEST_F(CGameSessionTest, ADeadHerosEscapeOpensNoMenu) {
    game_parts_.getContent().death = engine::SDeath{.fades = false};
    givenADeadHero();
    escape();
    EXPECT_CALL(game_parts_.getRawInput(), processWindowMessages()).Times(0);
    EXPECT_EQ(play(3), 0);
    EXPECT_EQ(frames_, 3);
}

// The quick save confirmed ends the session as the frame does, and a dead hero's with no Game
// Over menu.
TEST_F(CGameSessionTest, AQuickLoadEndsTheSessionWithNoGameOver) {
    givenADeadHero();
    givenFile("save\\quicksavedgame.noc", "quick");
    game_parts_.hold(engine::EInputCodeType::DIK_F9, true);
    pressInTurn({kReturn});
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_EQ(frames_, 1);
    EXPECT_TRUE(keys_in_turn_.empty());
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
}

// Escape on it shows it again, and Quit ends it.
TEST_F(CGameSessionTest, TheGameOverMenuWaitsForQuit) {
    givenADeadHero();
    game_parts_.hold(engine::EInputCodeType::DIK_RETURN, true);
    pressInTurn({kEscape, kDown, kReturn});
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_TRUE(keys_in_turn_.empty());
}

// Load game asks for a save and closes the menu, whether one is picked or not.
TEST_F(CGameSessionTest, TheGameOverMenusLoadGameClosesIt) {
    givenAListedSave();
    givenADeadHero();
    game_parts_.hold(engine::EInputCodeType::DIK_RETURN, true);
    pressInTurn({kReturn, kEscape});
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_EQ(frames_, 1);
    EXPECT_TRUE(keys_in_turn_.empty());
    EXPECT_EQ(editor_tools_.getWindowCount(), 0U);
}

// The output starts once the first frame is shown, and stops as the session ends, before the
// startup picture it ends on.
TEST_F(CGameSessionTest, TheAudioStartsAfterTheFirstFrameAndStopsAtTheEnd) {
    givenAnOutput();
    std::vector<bool> running;
    ON_CALL(game_screen_, swapBuffers()).WillByDefault([&] {
        ++frames_;
        time_ += kFrameTicks;
        running.push_back(sound_main_.isSoundBusy());
    });
    EXPECT_EQ(play(3), 0);
    EXPECT_EQ(running, (std::vector<bool>{false, true, true, false}));
    EXPECT_FALSE(sound_main_.isSoundBusy());
}

// While the pause menu shows, a sound playing is held, silent, and Return lets it go on.
TEST_F(CGameSessionTest, ThePauseMenuHoldsTheSoundWhileItShows) {
    const std::uint32_t tone = givenAToneOnAnOutput();
    escape();
    pressInTurn({kReturn});
    float loudest = 0.0F;
    const auto press_keys = screen_.on_swap;
    screen_.on_swap = [&] {
        std::array<float, kMixFrames * 2> frames{};
        sound_main_.readFrames(frames);
        for (const float frame : frames) {
            loudest = std::max(loudest, std::abs(frame));
        }
        press_keys();
    };
    bool playing_after = false;
    ON_CALL(game_parts_.getRawInput(), processWindowMessages()).WillByDefault([&] {
        playing_after = sound_main_.isSfxPlaying(tone);
    });
    EXPECT_EQ(play(1), 0);
    EXPECT_EQ(loudest, 0.0F);
    EXPECT_TRUE(playing_after);
}

// Quit shuts the sound down as it is picked, as shipped; not confirmed, the sound starts again
// as shipped, the held sound gone.
TEST_F(CGameSessionTest, QuitShutsTheSoundDown) {
    const std::uint32_t tone = givenAToneOnAnOutput();
    escape();
    pressInTurn({kDown, kDown, kDown, kDown, kReturn, kDown, kReturn});
    EXPECT_EQ(play(1), 0);
    EXPECT_FALSE(sound_main_.isSfxPlaying(tone));
}

// An unpaused frame moves the sounds on, the ambient channel following the effects'; a paused
// one leaves them.
TEST_F(CGameSessionTest, AnUnpausedFrameMovesTheSoundsOn) {
    sound_main_.setSfxChannelVol(CSound::kEffectsChannel, 0.5F);
    game_.is_paused = true;
    play();
    EXPECT_EQ(sound_main_.getSfxChannelVol(CSound::kAmbientChannel), 1.0F);
    game_.is_paused = false;
    play();
    EXPECT_EQ(sound_main_.getSfxChannelVol(CSound::kAmbientChannel), 0.5F);
}

// A window closed while it shows ends it, as nothing could answer it again.
TEST_F(CGameSessionTest, TheGameOverMenuEndsAsTheWindowCloses) {
    givenADeadHero();
    game_parts_.hold(engine::EInputCodeType::DIK_RETURN, true);
    pressInTurn({});
    ON_CALL(raw_input_, getInputDisabled()).WillByDefault([this] {
        window_closed_ = true;
        return true;
    });
    EXPECT_EQ(play(kGuardFrames), 0);
    EXPECT_TRUE(window_closed_);
}

} // namespace
} // namespace nocturne::core
