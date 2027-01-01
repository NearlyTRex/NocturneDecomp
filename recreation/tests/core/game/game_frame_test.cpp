#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/deathstate.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfont/dfont.h"
#include "core/dtrace/demonraytrace.h"
#include "core/game/automap.h"
#include "core/game/game.h"
#include "core/game/gameaction.h"
#include "core/game/irisfade.h"
#include "core/game/keyshelplayout.h"
#include "core/game/letterbox.h"
#include "core/gore/gore.h"
#include "core/hero/hero.h"
#include "core/hero/heroplaceholder.h"
#include "core/location.h"
#include "core/mission/demonmission.h"
#include "core/rect.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "core/skeleton/deformablemodelmanager.h"
#include "core/terrain/terrain.h"
#include "core/weather/weather.h"
#include "engine/3d/3d.h"
#include "engine/console/console.h"
#include "engine/font/bitfont.h"
#include "engine/keys/inputcodetype.h"
#include "engine/package/gamecontent.h"
#include "engine/special/pixel16.h"
#include "engine/special/special.h"
#include "engine/texture/texture.h"
#include "platform/display.h"
#include "sound/sndmain/sampleinfo.h"
#include "sound/sndmain/sndmain.h"
#include "sound/sndmain/soundmemorystats.h"
#include "tests/mocks/common/pngimage.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/overlayscreen.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/engine/mockfont.h"
#include "tests/mocks/engine/twodfixture.h"
#include "tests/mocks/platform/memoryfile.h"
#include "tests/mocks/platform/memorysprites.h"
#include "tests/mocks/platform/mockdisplay.h"
#include "tests/mocks/platform/mockrenderer.h"
#include "tests/mocks/sound/wavfile.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <format>
#include <iterator>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using engine::EInputCodeType;
using ::testing::_;
using ::testing::Return;

// A paused frame of a session whose one hero stands at the origin, a quarter second since the
// last, in a set of one camera, shown, with the scene camera's transform taken from an open and
// closed scene. The scene's backdrop is black and unlit, its fog a sixteenth of the palette's
// level 0x40 everywhere, so it paints each row but the first and last kScene.
class CGameFrameTest : public CMissionFixture {
protected:
    static constexpr std::uint32_t kScene = 0x040404;
    static constexpr std::uint8_t kSceneFog = 16;
    static constexpr int kFogLevel = 0x40;

    CGameFrameTest() {
        givenSessionAssets();
        auto placeholder = std::make_unique<CHeroPlaceholder>();
        placeholder->setIndex(0);
        placeholder->setLocation({.position = {}, .area_id = 0});
        mission_.addActorToList(std::move(placeholder));
        EXPECT_TRUE(mission_.createHeros(std::make_unique<CTestHero>(actor_)));
        common::CVector3f start;
        common::CVector3f facing{.y = 0.5F};
        hero().setPositionAndOrientation(&start, &facing);
        showACamera();
        session_.camera.beginScene(1);
        session_.camera.endScene(1);
        SCameraTables &tables = set_parts_.tables;
        session_.camera.setEffectIntensity(0.0F);
        tables.fog_color_index = {.r = kFogLevel, .g = kFogLevel, .b = kFogLevel};
        tables.lightmap_palette.at(kFogLevel) = 0x40404040U;
        tables.fog_plane_count = 1;
        std::ranges::fill(std::span(tables.fog_planes).first(SCameraTables::kFogPlaneSize),
                          kSceneFog);
        std::ranges::fill(tables.fog_mix, kSceneFog);
        // As the session loads them, so a frame finds them at the screen's size.
        inventory_assets_.loadAssets();
        game_.slamDT(kQuarterSecond);
        game_.is_paused = true;
    }

    [[nodiscard]] CHero &hero() {
        return *mission_.getLocalHero();
    }

    void startHardwareRenderer() {
        engine::CSpecial &special = game_parts_.getSpecial();
        platform::MockRenderer &renderer = game_parts_.getRenderer();
        drawGameDrawingOnto(game_parts_.getScreen(), screen_);
        ON_CALL(renderer, init(_)).WillByDefault(Return(1));
        ON_CALL(renderer, setVideoMode2(_, _, _, _)).WillByDefault(Return(1));
        ON_CALL(renderer, lockFrame()).WillByDefault(Return(1));
        special.setUseDirect3D(true);
        ASSERT_EQ(special.setResolutionAndColorTable(0, 0, 32), 1);
        ASSERT_TRUE(special.getUseExternalRenderer());
    }

    // What the scene leaves on the row, the screen's fill on the first and last.
    [[nodiscard]] static std::uint32_t sceneAt(int y) {
        return y > 0 && y < kHeight - 1 ? kScene : kBackground;
    }

    void hold(EInputCodeType code) {
        game_parts_.hold(code, true);
    }

    static constexpr float kQuarterSecond = 0.25F;

    ::testing::NiceMock<engine::MockRawInput> &game_input_ = game_parts_.getRawInput();
};

// The game's frame runs a sim frame seeded from the CRT's next draw: it runs the script, scrolls
// the terrain a quarter second at Nocturne's speed, ends a spent lightning flash, processes the
// set's actors and lists them again, the sim frame over. The events raised before it hold, and a
// quarter second's timer runs out.
TEST_F(CGameFrameTest, AnUnpausedFrameProcessesTheGame) {
    events_.executeCommands("Open; setTimer(Wait, 0.25)");
    givenFile("world\\m1.scr", "letterbox(true)\nidle\n");
    ASSERT_TRUE(script_.loadScript("m1.scr", true));
    set_parts_.weather.createLightningStrike(-1.0F, false, session_.camera);
    ASSERT_TRUE(set_parts_.weather.isLightningActive());
    session_.fire.createDefaultSmoke({});
    session_.gore.createBloodPool({}, EBloodType::kRed);
    common::CWatcomRandom draws = crt_random_;
    const auto seed = static_cast<std::uint32_t>(draws.rand());
    // An actor of the set's that draws from the sim stream as it processes.
    CTestActor probe{kTestBaseType};
    float drawn = 0.0F;
    probe.onProcess([this, &drawn](float /*delta_time*/) {
        drawn = actor_.getRandomFloatFromRange(0.0F, 1.0F);
    });
    set_.setActors({&probe});
    // The set reads the frame's time from its own game.
    set_parts_.classes.getGame().slamDT(kQuarterSecond);
    game_.slamDT(kQuarterSecond);
    game_.is_paused = false;
    game_.processFrame(session_);
    EXPECT_GT(session_.fire.getSmoke().front().getAge(), 0.0F);
    EXPECT_EQ(session_.gore.getPools().front().getAge(), kQuarterSecond);
    EXPECT_TRUE(events_.evaluateCondition("open & !wait"));
    EXPECT_EQ(game_.is_processing, 0);
    EXPECT_THAT(set_.getActors(), ::testing::ElementsAre(&hero()));
    game_.is_processing = 1;
    EXPECT_EQ(set_parts_.terrain.getScroll(), STerrainSettings::kDefaultScrollPerSecond / 4);
    EXPECT_FALSE(set_parts_.weather.isLightningActive());
    // The frame's first sim draw is the one that seed gives.
    actor_.setRandomSeed(seed);
    EXPECT_EQ(drawn, actor_.getRandomFloatFromRange(0.0F, 1.0F));
    EXPECT_EQ(game_.letterbox_mode, ELetterbox::On);
}

// A script that takes the heroes' controls lets go of their input and centres the pointer once
// its run is over; one that doesn't leaves them.
TEST_F(CGameFrameTest, TheScriptTakingTheControlsLetsGoOfTheInput) {
    givenFile("world\\m1.scr", "idle\nletterbox(true)\nidle\n");
    ASSERT_TRUE(script_.loadScript("m1.scr", true));
    set_parts_.classes.getGame().slamDT(kQuarterSecond);
    game_.is_paused = false;
    hero().getPlayerInput().action_state.walk = true;
    EXPECT_CALL(game_input_, setCursorPosition(::testing::_, ::testing::_)).Times(0);
    game_.processFrame(session_);
    EXPECT_TRUE(hero().getPlayerInput().action_state.walk);
    ::testing::Mock::VerifyAndClearExpectations(&game_input_);
    EXPECT_CALL(game_input_, setCursorPosition(::testing::_, ::testing::_));
    game_.slamDT(kQuarterSecond);
    game_.processFrame(session_);
    EXPECT_FALSE(hero().getPlayerInput().action_state.walk);
    EXPECT_TRUE(game_.hero_controls_blocked);
}

// The decomp's AUTOMAP: while its screen is open, the world holds still.
TEST_F(CGameFrameTest, TheWorldHoldsStillWhileTheAutomapsScreenIsOpen) {
    openTheAutomap();
    CTestActor probe{kTestBaseType};
    int processed = 0;
    probe.onProcess([&processed](float /*delta_time*/) { ++processed; });
    set_.setActors({&probe});
    // The set reads the frame's time from its own game.
    set_parts_.classes.getGame().slamDT(kQuarterSecond);
    game_.is_paused = false;
    game_.processFrame(session_);
    EXPECT_EQ(processed, 0);
    EXPECT_TRUE(set_parts_.automap.closeOnCancel());
    set_.setActors({&probe});
    game_.processFrame(session_);
    EXPECT_EQ(processed, 1);
}

// The frame draws the scene, whose beginning forgets the rectangles marked before it.
TEST_F(CGameFrameTest, EachFrameDrawsTheScene) {
    session_.camera.pushRect({.x_min = 1, .x_max = 2, .y_min = 1, .y_max = 2});
    game_.processFrame(session_);
    EXPECT_TRUE(session_.camera.getDirtyRects().empty());
    EXPECT_FALSE(session_.camera.isSceneOpen());
}

// Q raises the hero 8 units a second, its time the last frame's; the frame then measures its own.
TEST_F(CGameFrameTest, APausedFrameFliesTheHeroWithTheSlewKeys) {
    hold(EInputCodeType::DIK_Q);
    hold(EInputCodeType::DIK_NUMPAD3);
    game_.processFrame(session_);
    EXPECT_EQ(hero().getLocation().position.y, 2.0F);
    EXPECT_EQ(hero().getOrientation().y, 0.5F + static_cast<float>(0.25 * 3.1415926535));
    EXPECT_EQ(game_.getDeltaTimeFloat(), 0.0F);
}

// The click puts the hero where the camera maps the pointer and its depth, still facing as the
// slew left it, and lets go of the button.
TEST_F(CGameFrameTest, APausedClickPlacesTheHeroUnderThePointer) {
    constexpr int kX = 40;
    constexpr int kY = 30;
    screen_.getZBufferRows()[kY][kX] = 0x1000;
    ON_CALL(game_input_, getMouseButtonFlags()).WillByDefault(Return(1));
    ON_CALL(game_input_, getMouseX()).WillByDefault(Return(kX));
    ON_CALL(game_input_, getMouseY()).WillByDefault(Return(kY));
    EXPECT_CALL(game_input_, releaseLeftMouseButton());
    game_.processFrame(session_);
    common::CVector3i screen_point;
    session_.camera.screenToWorldCoord(kX, kY, &screen_point);
    common::CVector3i world;
    session_.camera.screenToWorldTransform(&screen_point, &world);
    EXPECT_TRUE(common::isSameVector(hero().getLocation().position,
                                     {.x = static_cast<float>(world.x) / 256.0F,
                                      .y = static_cast<float>(world.y) / 256.0F,
                                      .z = static_cast<float>(world.z) / 256.0F}));
    EXPECT_EQ(hero().getOrientation().y, 0.5F);
}

// The right button alone places nothing.
TEST_F(CGameFrameTest, OnlyTheLeftButtonPlacesTheHero) {
    ON_CALL(game_input_, getMouseButtonFlags()).WillByDefault(Return(2));
    EXPECT_CALL(game_input_, releaseLeftMouseButton()).Times(0);
    game_.processFrame(session_);
    EXPECT_TRUE(common::isSameVector(hero().getLocation().position, {}));
}

// The scene's alpha and the text's are both opaque after a frame, whatever came before.
TEST_F(CGameFrameTest, TheFrameDrawsOpaque) {
    static_cast<void>(three_d_.setRenderAlpha(0x8000));
    static_cast<void>(game_parts_.getThreeD().setRenderAlpha(0x8000));
    game_.processFrame(session_);
    EXPECT_EQ(three_d_.getCurrentAlphaValue(), 0xff);
    EXPECT_EQ(game_parts_.getThreeD().getCurrentAlphaValue(), 0xff);
}

// The message line and the pointer go over the scene.
TEST_F(CGameFrameTest, ThePausedFrameDrawsTheOverlayAndThePointer) {
    drawGameOnto(game_parts_, screen_, [this](const std::string &name, const std::string &text) {
        givenFile(name, text);
    });
    const auto drawn = [this] {
        std::size_t count = 0;
        for (int y = 0; y < screen_.getWindowHeight(); ++y) {
            for (int x = 0; x < screen_.getWindowWidth(); ++x) {
                count += screen_.pixel(x, y) != sceneAt(y) ? 1U : 0U;
            }
        }
        return count;
    };
    ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth / 2));
    ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight / 4));
    screen_.fill(kBackground);
    game_.processFrame(session_);
    const std::size_t pointer = drawn();
    EXPECT_GT(pointer, 0U);
    EXPECT_NE(screen_.pixel(kWidth / 2, kHeight / 4), sceneAt(kHeight / 4));
    game_.displayMessage("Paused", 10.0F);
    screen_.fill(kBackground);
    game_.processFrame(session_);
    EXPECT_GT(drawn(), pointer);
    // Unpaused, the frame leaves the pointer out.
    game_.displayMessage("", 0.0F);
    game_.is_paused = false;
    set_.setActors({});
    screen_.fill(kBackground);
    game_.processFrame(session_);
    EXPECT_EQ(screen_.pixel(kWidth / 2, kHeight / 4), sceneAt(kHeight / 4));
}

// With the hardware renderer, the frame is drawn into its locked screen.
TEST_F(CGameFrameTest, TheHardwareRenderersScreenIsOpenedForTheFrame) {
    startHardwareRenderer();
    platform::MockRenderer &renderer = game_parts_.getRenderer();
    const ::testing::InSequence order;
    EXPECT_CALL(game_parts_.getScreen(), openScreenDevice());
    EXPECT_CALL(renderer, lockFrame());
    EXPECT_CALL(renderer, unlockFrame());
    EXPECT_CALL(game_parts_.getScreen(), closeScreenDevice());
    game_.processFrame(session_);
}

// A frame the renderer can draw the 2D on isn't locked, so nothing of it passes through the rows.
TEST_F(CGameFrameTest, AFrameTheRendererDrawsThe2DOnIsNotLocked) {
    startHardwareRenderer();
    platform::CMemorySprites sprites;
    screen_.sprites = &sprites;
    EXPECT_CALL(game_parts_.getRenderer(), lockFrame()).Times(0);
    EXPECT_CALL(game_parts_.getRenderer(), unlockFrame()).Times(0);
    game_.processFrame(session_);
    EXPECT_FALSE(sprites.drawn.empty());
}

TEST_F(CGameFrameTest, TheSoftwareFrameLeavesTheScreenDeviceAlone) {
    EXPECT_CALL(game_parts_.getScreen(), openScreenDevice()).Times(0);
    EXPECT_CALL(game_parts_.getScreen(), closeScreenDevice()).Times(0);
    game_.processFrame(session_);
}

// The game's frames drawn onto the screen, and what the screenshots write kept by name.
class CGameFrameDebugTest : public CGameFrameTest {
protected:
    CGameFrameDebugTest() {
        drawGameOnto(
            game_parts_, screen_,
            [this](const std::string &name, const std::string &text) { givenFile(name, text); });
        ON_CALL(file_system_, openFile(_, platform::EFileMode::Write))
            .WillByDefault([this](std::string_view name, platform::EFileMode) {
                return std::make_unique<engine::CRecordingFile>(written_[std::string(name)]);
            });
    }

    // A frame on a cleared screen.
    void frame() {
        screen_.fill(kBackground);
        game_.processFrame(session_);
    }

    // A frame with the key held through it.
    void frameWith(EInputCodeType code) {
        hold(code);
        frame();
        game_parts_.hold(code, false);
    }

    [[nodiscard]] std::vector<std::uint32_t> pixels() const {
        std::vector<std::uint32_t> all;
        for (int y = 0; y < kHeight; ++y) {
            for (int x = 0; x < kWidth; ++x) {
                all.push_back(screen_.pixel(x, y));
            }
        }
        return all;
    }

    [[nodiscard]] std::size_t countDrawn() const {
        std::size_t count = 0;
        for (int y = 0; y < screen_.getWindowHeight(); ++y) {
            for (int x = 0; x < screen_.getWindowWidth(); ++x) {
                count += screen_.pixel(x, y) != sceneAt(y) ? 1U : 0U;
            }
        }
        return count;
    }

    [[nodiscard]] std::optional<common::SPngImage> screenshot(const std::string &name) const {
        const auto found = written_.find(name);
        if (found == written_.end()) {
            return std::nullopt;
        }
        const std::vector<std::uint8_t> bytes(found->second.begin(), found->second.end());
        return common::readPng(bytes);
    }

    std::map<std::string, std::string> written_;
};

// A file that opens and takes nothing written to it.
class CRefusingFile final : public platform::CMemoryFile {
public:
    bool write(std::span<const std::byte> /*data*/) override {
        return false;
    }
};

// The screenshots' frames: the display keeps the frame asked for as the given picture, and the
// local time is the one the names are made from.
class CGameScreenshotTest : public CGameFrameDebugTest {
protected:
    CGameScreenshotTest() {
        game_parts_.setLocalTime(taken());
        ON_CALL(game_parts_.getDisplay(), captureNextFrame()).WillByDefault([this] {
            kept_ = picture_;
        });
        ON_CALL(game_parts_.getDisplay(), takeCapturedFrame()).WillByDefault([this] {
            return std::exchange(kept_, std::nullopt);
        });
        // The message line takes the theme font, or the small editor font on a narrow camera.
        game_parts_.getFonts().getThemeFont()->setWinFont(message_text_);
        game_parts_.getFonts().getSmallEditorFont()->setWinFont(message_text_);
    }

    // 3 by 2, each pixel's channels apart.
    static platform::SWindowPicture smallPicture() {
        platform::SWindowPicture picture{.width = 3, .height = 2, .rgb = {}};
        for (std::uint8_t value = 0; value < 18; ++value) {
            picture.rgb.push_back(value);
        }
        return picture;
    }

    // 2001-02-03 04:05:06: tm counts years from 1900 and months from 0.
    static std::tm taken() {
        std::tm when{};
        when.tm_year = 101;
        when.tm_mon = 1;
        when.tm_mday = 3;
        when.tm_hour = 4;
        when.tm_min = 5;
        when.tm_sec = 6;
        return when;
    }
    static constexpr std::string_view kName = "screenshots\\nocturne-20010203-040506.png";

    platform::SWindowPicture picture_ = smallPicture();
    std::optional<platform::SWindowPicture> kept_;
    ::testing::NiceMock<engine::MockFont> message_text_;
};

// F4 has the display keep the frame being drawn, as the window shows it with everything on it,
// and the next frame saves it named by when it was taken and says so, the message not in the
// picture. Any player can take one; the original saved the CPU's buffer, which held none of the
// hardware renderer's scene, and only in developer mode.
TEST_F(CGameScreenshotTest, F4SavesTheFrameShownAsAPngNamedByTheTime) {
    EXPECT_CALL(game_parts_.getDisplay(), captureNextFrame());
    frameWith(EInputCodeType::DIK_F4);
    EXPECT_TRUE(written_.empty());
    EXPECT_CALL(message_text_, drawText(std::string_view("Screenshot saved"), _, _, _, _));
    frame();
    const std::optional<common::SPngImage> saved = screenshot(std::string(kName));
    ASSERT_TRUE(saved.has_value());
    EXPECT_EQ(saved->width, 3);
    EXPECT_EQ(saved->height, 2);
    EXPECT_EQ(saved->rgb, picture_.rgb);
}

// Another in the same second is told apart by its number, the first's kept.
TEST_F(CGameScreenshotTest, AnotherInTheSameSecondIsNumbered) {
    givenFile(std::string(kName), "taken");
    frameWith(EInputCodeType::DIK_F4);
    frame();
    EXPECT_TRUE(screenshot("screenshots\\nocturne-20010203-040506-2.png").has_value());
    EXPECT_FALSE(written_.contains(std::string(kName)));
}

// Every name in a second taken, the frame isn't saved, and the player is told.
TEST_F(CGameScreenshotTest, ASecondWithNoNameLeftSavesNothing) {
    givenFile(std::string(kName), "taken");
    for (int number = 2; number <= 99; ++number) {
        givenFile(std::format("screenshots\\nocturne-20010203-040506-{}.png", number), "taken");
    }
    EXPECT_CALL(message_text_, drawText(std::string_view("Screenshot not saved"), _, _, _, _));
    frameWith(EInputCodeType::DIK_F4);
    frame();
    EXPECT_TRUE(written_.empty());
}

// A window that couldn't be read gives an empty picture: nothing is written, and the player is
// told.
TEST_F(CGameScreenshotTest, AnUnreadWindowSavesNothing) {
    picture_ = {};
    EXPECT_CALL(message_text_, drawText(std::string_view("Screenshot not saved"), _, _, _, _));
    frameWith(EInputCodeType::DIK_F4);
    frame();
    EXPECT_TRUE(written_.empty());
}

// A file that won't open or won't take the picture is no screenshot.
TEST_F(CGameScreenshotTest, AFileThatWontWriteSavesNothing) {
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write))
        .WillOnce([](std::string_view, platform::EFileMode) { return nullptr; })
        .WillOnce([](std::string_view, platform::EFileMode) {
            return std::make_unique<CRefusingFile>();
        });
    // The message shows for a second, over several frames.
    EXPECT_CALL(message_text_, drawText(std::string_view("Screenshot not saved"), _, _, _, _))
        .Times(::testing::AtLeast(1));
    EXPECT_CALL(message_text_, drawText(std::string_view("Screenshot saved"), _, _, _, _)).Times(0);
    frameWith(EInputCodeType::DIK_F4);
    frame();
    frameWith(EInputCodeType::DIK_F4);
    frame();
}

TEST_F(CGameScreenshotTest, AFrameWithoutF4SavesNothing) {
    EXPECT_CALL(game_parts_.getDisplay(), captureNextFrame()).Times(0);
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    frame();
    frame();
}

TEST_F(CGameFrameDebugTest, TheConsoleIsDrawnOverTheFrameWhileItIsOn) {
    console_.printf("Nocturne\n");
    frame();
    const std::size_t without = countDrawn();
    game_.console_enabled = true;
    frame();
    EXPECT_GT(countDrawn(), without);
    EXPECT_EQ(console_.getScale(), 1);
}

TEST_F(CGameFrameDebugTest, TheWheelScrollsTheConsoleBack) {
    game_.console_enabled = true;
    for (int line = 0; line < 100; ++line) {
        console_.printf("line\n");
    }
    frame();
    const int newest = console_.getViewTop();
    EXPECT_CALL(game_input_, takeMouseWheelNotches()).WillOnce(Return(1));
    frame();
    EXPECT_EQ(console_.getViewTop(), newest - engine::CConsole::kWheelLines);
}

// The camera debug's frames: the clock moves on by the delta units given each frame, and the
// pointer sits between the top lines and the bottom ones.
class CGameCameraDebugTest : public CGameFrameDebugTest {
protected:
    CGameCameraDebugTest() {
        ON_CALL(game_clock_, getTime()).WillByDefault([this] {
            ticks_ += step_ * kTicksPerDeltaUnit;
            return ticks_;
        });
        ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth / 2));
        ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kPointerY));
        game_.camera_debug = true;
    }

    // The screen a frame with the camera debug on left is the one a frame with it off leaves,
    // with these lines, at these heights, drawn over it.
    void expectLines(const std::vector<std::pair<std::string, int>> &lines) {
        frame();
        const std::vector<std::uint32_t> on = pixels();
        game_.camera_debug = false;
        frame();
        for (const auto &[text, y] : lines) {
            game_parts_.getTwoD().drawText(text, 0, y);
        }
        EXPECT_EQ(pixels(), on);
    }

    // The memory lines as the stats give them.
    [[nodiscard]] std::vector<std::pair<std::string, int>> memoryLines() {
        const sound::SSoundMemoryStats stats = game_parts_.getSoundMain().getSoundMemoryStats();
        return {{std::format("SFX: 0 Samples: Active: 0/0.0k Avail: 0/0.0k Total alloc: 0.0k "
                             "Free: {:.1f}k",
                             static_cast<double>(stats.available_memory) / 1024.0),
                 kHeight - 0x42},
                {textures_.getTextureCacheStats(), kHeight - 0x37},
                {deformable_models_.getMemoryStats(), kHeight - 0x2c}};
    }

    static constexpr int kTicksPerDeltaUnit = 18;
    // An eighth of a second's delta units.
    static constexpr int kEighthSecond = 0x2000;
    static constexpr int kPointerY = 40;

    int ticks_ = 0;
    int step_ = kEighthSecond;
};

// The hero stands at the origin turned half a radian about y; the camera shown is of group 0.
TEST_F(CGameCameraDebugTest, ItsLinesAreTheCameraFrameRateHeroSlewAndMemory) {
    std::vector<std::pair<std::string, int>> lines{
        {std::format("Camera: \"{}\" Group 0", session_.camera.getCameraName()), kHeight - 0x16},
        {"FR: 8.000000, AVG: 8.000000, PC: 0", kHeight - 0x0b},
        {"Hero : 0.00,0.00,0.00 xyz and 0.00,0.00,28.65 pbh", 0},
        {"Slew : On, Virtual Director : Off", 0x0b}};
    game_.game_active = false;
    std::ranges::copy(memoryLines(), std::back_inserter(lines));
    expectLines(lines);
}

// The average is over the frames since it was turned on; turning it off starts it again.
TEST_F(CGameCameraDebugTest, TheAverageFrameRateIsOverTheFramesSinceItWasOn) {
    frame();
    step_ = 2 * kEighthSecond;
    std::vector<std::pair<std::string, int>> lines{
        {std::format("Camera: \"{}\" Group 0", session_.camera.getCameraName()), kHeight - 0x16},
        {std::format("FR: 4.000000, AVG: {:f}, PC: 0", 2.0 / 0.375), kHeight - 0x0b},
        {"Hero : 0.00,0.00,0.00 xyz and 0.00,0.00,28.65 pbh", 0},
        {"Slew : On, Virtual Director : On", 0x0b}};
    std::ranges::copy(memoryLines(), std::back_inserter(lines));
    expectLines(lines);
    game_.camera_debug = true;
    lines[1].first = "FR: 4.000000, AVG: 4.000000, PC: 0";
    expectLines(lines);
}

// The set's selected camera names its group.
TEST_F(CGameCameraDebugTest, TheSelectedCamerasGroupIsShown) {
    set_.getCameras()[0].setCameraGroup(7);
    std::vector<std::pair<std::string, int>> lines{
        {std::format("Camera: \"{}\" Group 7", session_.camera.getCameraName()), kHeight - 0x16},
        {"FR: 8.000000, AVG: 8.000000, PC: 0", kHeight - 0x0b},
        {"Hero : 0.00,0.00,0.00 xyz and 0.00,0.00,28.65 pbh", 0},
        {"Slew : On, Virtual Director : On", 0x0b}};
    std::ranges::copy(memoryLines(), std::back_inserter(lines));
    expectLines(lines);
}

// The frame's count of triangles starts from none.
TEST_F(CGameFrameDebugTest, EachFramesTriangleCountStartsFromNone) {
    game_parts_.getSpecial().addRenderedTriangles(12);
    frame();
    EXPECT_EQ(game_parts_.getSpecial().getRenderedTriangleCount(), 0);
}

// Each playing effect's name, a line apart down from 0x37; nothing while none plays.
TEST_F(CGameFrameDebugTest, TheSoundDebugListsWhatIsPlaying) {
    ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth - 1));
    ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight - 1));
    game_.sound_debug = true;
    frame();
    const std::vector<std::uint32_t> silent = pixels();
    game_.sound_debug = false;
    frame();
    EXPECT_EQ(pixels(), silent);

    ON_CALL(game_parts_.getAudioDevice(), open).WillByDefault(Return(true));
    sound::CSndMain &sound_main = game_parts_.getSoundMain();
    sound_main.resetSoundSystemDefaults();
    sound_main.initializeSoundDevice();
    ASSERT_TRUE(sound_main.enableSoundSystem());
    const std::vector<std::byte> samples(4000, std::byte{0x40});
    givenFile("sound\\tone.wav", sound::makeWav(samples));
    givenFile("sound\\click.wav", sound::makeWav(samples));
    const std::uint32_t tone = sound_main.startSfx("tone.wav");
    const std::uint32_t click = sound_main.startSfx("click.wav");
    ASSERT_NE(tone, 0U);
    ASSERT_NE(click, 0U);
    game_.sound_debug = true;
    frame();
    const std::vector<std::uint32_t> playing = pixels();
    game_.sound_debug = false;
    frame();
    std::optional<sound::CSampleInfo> tone_info = sound_main.getSfxSampleInfo(tone);
    std::optional<sound::CSampleInfo> click_info = sound_main.getSfxSampleInfo(click);
    game_parts_.getTwoD().drawText(common::required(tone_info, "tone's info").name, 0, 0x37);
    game_parts_.getTwoD().drawText(common::required(click_info, "click's info").name, 0,
                                   0x37 + 0x0b);
    EXPECT_EQ(pixels(), playing);
}

TEST_F(CGameFrameDebugTest, TheEditorsMemoryLineIsTheHeapsAccount) {
    ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth - 1));
    ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight / 2));
    ON_CALL(heap_, describe()).WillByDefault(Return("Used: 1.0k Free: 2.0k Blocks: 3"));
    game_.editor_tools_enabled = true;
    frame();
    const std::vector<std::uint32_t> shown = pixels();
    game_.editor_tools_enabled = false;
    frame();
    game_parts_.getTwoD().drawText("Used: 1.0k Free: 2.0k Blocks: 3", 0, kHeight - 0x42);
    EXPECT_EQ(pixels(), shown);
}

// The decomp's AUTOMAP: the map key opens its screen, which covers the scene.
TEST_F(CGameFrameDebugTest, TheMapKeyOpensTheAutomapsScreenOverTheFrame) {
    givenTheAutomap();
    game_.is_paused = false;
    frameWith(game_.controls.getBindings(EGameAction::Map).front().code);
    EXPECT_TRUE(set_parts_.automap.isOpen());
    EXPECT_EQ(std::ranges::count(pixels(), kScene), 0);
}

// Paused, with the option off or with the hero dead the key leaves the screen shut, and the map
// still keeps what the hero sees: the one cube it stands in.
TEST_F(CGameFrameDebugTest, TheAutomapsScreenStaysShutWhenTheHeroHasNoSay) {
    givenTheAutomap();
    const EInputCodeType map = game_.controls.getBindings(EGameAction::Map).front().code;
    frameWith(map);
    EXPECT_FALSE(set_parts_.automap.isOpen());
    game_.is_paused = false;
    game_.automap = 0;
    frameWith(map);
    EXPECT_FALSE(set_parts_.automap.isOpen());
    game_.automap = 1;
    static_cast<CTestHero &>(hero()).death_state = EDeathState::DEATH_STATE_DEAD;
    frameWith(map);
    EXPECT_FALSE(set_parts_.automap.isOpen());
    EXPECT_THAT(common::required(set_parts_.automap.save(), "map").lines,
                ::testing::ElementsAre("map.geo", "1,1,1,0", "0 1"));
}

// The pointer is in the middle, inside the border's ring.
TEST_F(CGameFrameDebugTest, TheFrameHasABlackBorderTwoPixelsWide) {
    ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth / 2));
    ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight / 2));
    frame();
    std::size_t border = 0;
    std::size_t inside = 0;
    for (int y = 0; y < kHeight; ++y) {
        for (int x = 0; x < kWidth; ++x) {
            const int edge = std::min({x, y, kWidth - 1 - x, kHeight - 1 - y});
            border += edge < 2 && screen_.pixel(x, y) == 0U ? 1U : 0U;
            inside += edge == 2 && screen_.pixel(x, y) == sceneAt(y) ? 1U : 0U;
        }
    }
    EXPECT_EQ(border,
              static_cast<std::size_t>((kWidth * kHeight) - ((kWidth - 4) * (kHeight - 4))));
    EXPECT_EQ(inside, static_cast<std::size_t>(((kWidth - 4) * 2) + ((kHeight - 6) * 2)));
}

// The game's banner, centred across and 112 640x480 shares down, in the colour cube's red, while
// the local hero is dead and not before.
TEST_F(CGameFrameDebugTest, ADeadHeroShowsTheGamesBannerHighInTheFrame) {
    ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth - 1));
    ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight - 1));
    auto &test_hero = static_cast<CTestHero &>(hero());
    test_hero.death_state = EDeathState::DEATH_STATE_DEAD;
    frame();
    const std::vector<std::uint32_t> shown = pixels();
    test_hero.death_state = EDeathState::DEATH_STATE_DYING;
    frame();
    engine::CBitFont &font = *game_parts_.getFonts().getMediumFont();
    const std::string_view text = "You're dead.  Game over.";
    font.drawText(text, (kWidth - font.getTextWidth(text)) / 2, 112 * kHeight / 480,
                  game_parts_.getTwoD().getColorCubeLookup()[0x7c00], 0);
    EXPECT_EQ(pixels(), shown);
}

// A banner the game places goes there, its insets 640x480 shares of the frame.
TEST_F(CGameFrameDebugTest, AGamePlacesItsBanner) {
    ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth - 1));
    ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight - 1));
    common::required(game_parts_.getContent().death_banner).place =
        engine::SHudPlace{.anchor = engine::EHudAnchor::TopLeft, .x = 64, .y = 48};
    static_cast<CTestHero &>(hero()).death_state = EDeathState::DEATH_STATE_DEAD;
    frame();
    const std::vector<std::uint32_t> shown = pixels();
    static_cast<CTestHero &>(hero()).death_state = EDeathState::DEATH_STATE_DYING;
    frame();
    engine::CBitFont &font = *game_parts_.getFonts().getMediumFont();
    const std::string_view text = "You're dead.  Game over.";
    font.drawText(text, 64 * kWidth / 640, 48 * kHeight / 480,
                  game_parts_.getTwoD().getColorCubeLookup()[0x7c00], 0);
    EXPECT_EQ(pixels(), shown);
}

TEST_F(CGameFrameDebugTest, AGameWithoutABannerShowsNoneForTheDead) {
    game_parts_.getContent().death_banner.reset();
    frame();
    const std::vector<std::uint32_t> alive = pixels();
    static_cast<CTestHero &>(hero()).death_state = EDeathState::DEATH_STATE_DEAD;
    frame();
    EXPECT_EQ(pixels(), alive);
}

// The keys help's frames, with the pointer out of the way, and its lines as the decomp's shim lays
// them out: the title 4 lines down and the rest from 6 lines down, all 4 characters in, each a
// line below the last; a line that would end within 4 lines of the bottom goes to the top of the
// next column, a third of the way across, where a gap is dropped.
class CGameKeysHelpTest : public CGameFrameDebugTest {
protected:
    CGameKeysHelpTest() {
        ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth - 1));
        ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight - 1));
    }

    // The help on, then off with the lines drawn in its place; empty lines are gaps.
    [[nodiscard]] std::vector<std::uint32_t>
    drawnInsteadOfTheHelp(std::span<const std::string> lines) {
        game_.show_customizable_keys = false;
        frame();
        engine::CBitFont &font = *game_parts_.getFonts().getThemeFont();
        const int line = font.getCharHeight('X');
        int x = font.getCharWidth('X') * 4;
        font.drawText(lines.front(), x, line * 4, 7, engine::CBitFont::kNoShadow);
        int y = line * 6;
        for (const std::string &text : lines.subspan(1)) {
            if (y + line > kHeight - (line * 4)) {
                y = line * 6;
                x += kWidth / 3;
            }
            if (text.empty()) {
                if (y != line * 6) {
                    y += line;
                }
                continue;
            }
            font.drawText(text, x, y, 7, engine::CBitFont::kNoShadow);
            y += line;
        }
        return pixels();
    }

    [[nodiscard]] std::vector<std::uint32_t> helpShown() {
        game_.show_customizable_keys = true;
        frame();
        return pixels();
    }

    void givenRows(std::vector<engine::SBindingRowSpec> rows) {
        common::required(game_parts_.getContent().controls).bindings = std::move(rows);
    }

    // The title, the hotkeys each named by its bindings, and the controls' heading.
    static constexpr auto kHotkeyLines = std::to_array<std::string_view>({
        "Quick help",
        "",
        "Hotkeys",
        "F1 = Toggle help",
        "Ctrl+S, F2 = Save game",
        "F3 = Restore game",
        "F4 = Screenshot",
        "F5, Ctrl+M = Toggle mute",
        "F6 = Quick save",
        "F7 = Performance stats",
        "F9 = Quick load",
        "F11 = Gamma down",
        "F12 = Gamma up",
        "Esc = Pause game",
        "",
        "Controls",
    });
};

// In developer mode the developer's keys follow the rows, as the bindings page lists them.
TEST_F(CGameKeysHelpTest, DeveloperModeListsTheDevelopersKeysLast) {
    givenRows({{.action = "walk", .label = "Forward", .help = {}}});
    game_.developer_mode = true;
    const std::vector<std::uint32_t> shown = helpShown();
    std::vector<std::string> lines(kHotkeyLines.begin(), kHotkeyLines.end());
    lines.insert(lines.end(),
                 {"Up = Forward", "", "Developer mode", "Alt+M = Motion debug",
                  "Ctrl+E = Edit mode", "Ctrl+Y = Pause", "Ctrl+Z = Camera debug",
                  "Ctrl+W = Script view", "Ctrl+V = Debug display", "Tab = Console",
                  "Ctrl+H = Set lights on/off", "Alt+A = Ambient light up",
                  "Alt+Shift+A = Ambient light down", "C = Next camera (edit mode)",
                  "Shift+C = Previous camera (edit mode)", "F5 = Run or stop script (script debug)",
                  "F10 = Resume script (script debug)", "F9 = Reset dialog (script debug)"});
    EXPECT_EQ(drawnInsteadOfTheHelp(lines), shown);
}

// A row's help names it where the game gives one, and Run is Walk while the hero always runs.
TEST_F(CGameKeysHelpTest, ItListsTheHotkeysThenTheGamesRows) {
    givenRows({{.action = "walk", .label = "Forward", .help = {}},
               {.action = "run", .label = "Run", .help = {}},
               {.action = "weapon1", .label = "Select pistol weapons", .help = "Cycle pistols"}});
    game_.always_run = 1;
    const std::vector<std::uint32_t> shown = helpShown();
    std::vector<std::string> lines(kHotkeyLines.begin(), kHotkeyLines.end());
    lines.insert(lines.end(), {"Up = Forward", "LeftShift = Walk", "1 = Cycle pistols"});
    EXPECT_EQ(drawnInsteadOfTheHelp(lines), shown);
}

// The automap turned off leaves its Map row out.
TEST_F(CGameKeysHelpTest, TheAutomapTurnedOffLeavesTheMapOut) {
    game_.automap = 0;
    givenRows({{.action = "map", .label = "Map", .help = {}},
               {.action = "walk", .label = "Forward", .help = {}}});
    const std::vector<std::uint32_t> shown = helpShown();
    std::vector<std::string> lines(kHotkeyLines.begin(), kHotkeyLines.end());
    lines.emplace_back("Up = Forward");
    EXPECT_EQ(drawnInsteadOfTheHelp(lines), shown);
}

// Run is Run while the hero walks, and the rows go on in the next column.
TEST_F(CGameKeysHelpTest, ALongListGoesOnInTheNextColumn) {
    givenRows(std::vector<engine::SBindingRowSpec>(
        300, engine::SBindingRowSpec{.action = "run", .label = "Run", .help = {}}));
    const std::vector<std::uint32_t> shown = helpShown();
    std::vector<std::string> lines(kHotkeyLines.begin(), kHotkeyLines.end());
    lines.insert(lines.end(), 300, "LeftShift = Run");
    EXPECT_EQ(drawnInsteadOfTheHelp(lines), shown);
}

// On a 1080-line screen the help keeps the screen's text scale, 2.25, while its rows fit.
TEST_F(CGameKeysHelpTest, OnATallScreenTheHelpKeepsTheTextScaleWhileItFits) {
    const engine::CBitFont &font = *game_parts_.getFonts().getThemeFont();
    const SKeysHelpLayout layout = fitKeysHelp(font, {"", "F1 = Toggle help"}, 1920, 1080);
    EXPECT_EQ(layout.scale, 2.25F);
    const int line = font.getCharHeightScaled('X', 2.25F);
    EXPECT_EQ(layout.line, line);
    EXPECT_EQ(layout.title, line * 4);
    EXPECT_EQ(layout.top, line * 6);
    EXPECT_EQ(layout.bottom, 1080 - (line * 4));
    EXPECT_EQ(layout.column, 640);
}

// A row wider than its column takes the text down a half at a time until it fits.
TEST_F(CGameKeysHelpTest, ARowTooWideForItsColumnShrinksTheText) {
    const engine::CBitFont &font = *game_parts_.getFonts().getThemeFont();
    std::string row = "X";
    while (fitKeysHelp(font, {row}, 1920, 1080).scale == 2.25F) {
        row += 'X';
    }
    EXPECT_EQ(fitKeysHelp(font, {row}, 1920, 1080).scale, 2.0F);
}

// More rows than three columns hold even at 1 take it down through 2 and 1.5 to 1, below which it
// never goes.
TEST_F(CGameKeysHelpTest, MoreRowsThanThreeColumnsHoldShrinkTheTextToOne) {
    const engine::CBitFont &font = *game_parts_.getFonts().getThemeFont();
    EXPECT_EQ(fitKeysHelp(font, std::vector<std::string>(1000, "A"), 1920, 1080).scale, 1.0F);
}

// A movie of the screen, half its size, armed but not yet recording.
class CGameMovieTest : public CGameFrameDebugTest {
protected:
    CGameMovieTest() {
        ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth - 1));
        ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight - 1));
    }

    void arm(int max_frames = 0, float frames_per_second = 30.0F) {
        game_.armMovieRecording({.frames_per_second = frames_per_second,
                                 .max_frames = max_frames,
                                 .width = kWidth / 2,
                                 .height = kHeight / 2});
    }

    // A frame with Ctrl+V pressed through it.
    void frameWithCtrlV() {
        hold(EInputCodeType::DIK_LCONTROL);
        frameWith(EInputCodeType::DIK_V);
        game_parts_.hold(EInputCodeType::DIK_LCONTROL, false);
    }

    // Where the half-size movie's pixel second down and second across starts, clear of the
    // border.
    static constexpr std::size_t kSecondRowSecondPixel = std::size_t{(kWidth / 2) + 1} * 3;

    [[nodiscard]] bool wrote(int frame) const {
        return written_.contains(std::format("movie\\noc{:05d}.raw", frame));
    }
};

TEST_F(CGameMovieTest, CtrlVDoesNothingUntilAMovieIsArmed) {
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write)).Times(0);
    frameWithCtrlV();
    EXPECT_FALSE(game_.isMovieRecording());
}

// Each frame from the first, the screen averaged to the movie's size, then named at the top left.
TEST_F(CGameMovieTest, CtrlVStartsAndStopsTheMovieAFrameAFile) {
    arm();
    frame();
    EXPECT_FALSE(wrote(0));
    frameWithCtrlV();
    EXPECT_TRUE(game_.isMovieRecording());
    const std::string &first = written_["movie\\noc00000.raw"];
    ASSERT_EQ(first.size(), static_cast<std::size_t>((kWidth / 2) * (kHeight / 2) * 3));
    EXPECT_EQ(first.substr(kSecondRowSecondPixel, 3), "\x04\x04\x04");
    frame();
    EXPECT_TRUE(wrote(1));
    frameWithCtrlV();
    EXPECT_FALSE(game_.isMovieRecording());
    EXPECT_FALSE(wrote(2));
    // Started again, it begins at the first frame.
    frameWithCtrlV();
    EXPECT_EQ(written_.size(), 2U);
}

TEST_F(CGameMovieTest, TheFileItWroteIsNamedOverTheFrame) {
    arm();
    frameWithCtrlV();
    frame();
    const std::vector<std::uint32_t> recording = pixels();
    game_.armMovieRecording({.width = 1, .height = 1});
    frame();
    game_parts_.getTwoD().drawText("Movie recording active: movie\\noc00001.raw", 0, 0);
    EXPECT_EQ(pixels(), recording);
}

// Each of the movie's pixels is the mean of the block of the screen's it covers: the second
// pixel down and across, clear of the border, is the mean of the screen's 2x2 block at 2, 2,
// whose first pixel's thicker fog, from the still fog's plane scaled to the display, paints it
// 0x0c0c0c.
TEST_F(CGameMovieTest, APixelIsTheMeanOfItsBlock) {
    arm();
    const auto scaled = [](int at, int display, int plane) {
        return static_cast<std::size_t>(at * plane / display);
    };
    const CDemonCamera &camera = session_.camera;
    set_parts_.tables.fog_planes.at(
        (scaled(2, camera.getDisplayHeight(), 240) * SCameraTables::kFogPlaneWidth) +
        scaled(2, camera.getDisplayWidth(), 320)) = kSceneFog * 3;
    hold(EInputCodeType::DIK_LCONTROL);
    hold(EInputCodeType::DIK_V);
    game_.processFrame(session_);
    const std::string &frame = written_["movie\\noc00000.raw"];
    EXPECT_EQ(frame.substr(kSecondRowSecondPixel, 3), std::string(3, ((4 * 3) + 0x0c) / 4));
}

// Wider and taller than the screen, each pixel is the one its block starts on: the fifth down
// and across is the screen's at 2, 2, inside the border.
TEST_F(CGameMovieTest, AMovieLargerThanTheScreenRepeatsItsPixels) {
    game_.armMovieRecording({.width = kWidth * 2, .height = kHeight * 2});
    frameWithCtrlV();
    const std::string &frame = written_["movie\\noc00000.raw"];
    ASSERT_EQ(frame.size(), static_cast<std::size_t>(kWidth * kHeight * 12));
    EXPECT_EQ(frame.substr(static_cast<std::size_t>(((4 * kWidth * 2) + 4) * 3), 3),
              "\x04\x04\x04");
}

TEST_F(CGameMovieTest, TheMovieStopsAtItsFrameLimit) {
    arm(2);
    frameWithCtrlV();
    frame();
    EXPECT_TRUE(game_.isMovieRecording());
    frame();
    EXPECT_FALSE(game_.isMovieRecording());
    EXPECT_FALSE(wrote(2));
}

// A frame whose file won't open is skipped, its number kept for the next.
TEST_F(CGameMovieTest, AFrameThatCantBeWrittenIsTriedAgain) {
    arm();
    EXPECT_CALL(file_system_, openFile(_, platform::EFileMode::Write))
        .WillOnce([](std::string_view, platform::EFileMode) { return nullptr; })
        .WillRepeatedly([this](std::string_view name, platform::EFileMode) {
            return std::make_unique<engine::CRecordingFile>(written_[std::string(name)]);
        });
    frameWithCtrlV();
    EXPECT_TRUE(written_.empty());
    frame();
    EXPECT_TRUE(wrote(0));
}

// Each frame while recording is a frame of the movie's, the clock aside: 65536 / 24 scaled by
// a half, cut to 1365.
TEST_F(CGameMovieTest, EachFrameIsOneOfTheMoviesWhileItRecords) {
    arm(0, 24.0F);
    game_.time_scale_factor = 0.5F;
    frameWithCtrlV();
    frame();
    EXPECT_EQ(game_.getDeltaTimeInt(), 1365);
    frameWithCtrlV();
    frame();
    EXPECT_NE(game_.getDeltaTimeInt(), 1365);
}

TEST_F(CGameFrameDebugTest, TheWheelIsLeftAloneWhileTheConsoleIsOff) {
    EXPECT_CALL(game_input_, takeMouseWheelNotches()).Times(0);
    frame();
}

// The iris over paused frames, the hero the script's focus, the scene camera turned and placed
// so it sees the world, and the pointer in the corner.
class CGameIrisTest : public CGameFrameDebugTest {
protected:
    CGameIrisTest() {
        ON_CALL(raw_input_, getMouseX()).WillByDefault(Return(kWidth - 1));
        ON_CALL(raw_input_, getMouseY()).WillByDefault(Return(kHeight - 1));
        common::CMatrix3x3f turn;
        turn.buildRotationMatrix({.x = 0.3F, .y = 1.1F, .z = -0.4F});
        session_.camera.setRotationMatrix(turn);
        session_.camera.setPosition({.x = 1.0F, .y = 2.0F, .z = 3.0F});
        session_.camera.beginScene(1);
        session_.camera.endScene(1);
        script_.initRuntime();
    }

    // The middle the iris centres on: the hero's box's, taken to the world.
    [[nodiscard]] common::CVector3f heroMiddle() {
        CBoundingBox3D box;
        hero().getBoundingBox(&box);
        common::CVector3f middle{.x = (box.min.x + box.max.x) * 0.5F,
                                 .y = (box.min.y + box.max.y) * 0.5F,
                                 .z = (box.min.z + box.max.z) * 0.5F};
        common::CVector3f world;
        hero().localToWorldPoint(&world, &middle);
        return world;
    }

    void moveHeroTo(const common::CVector3f &position) {
        common::CVector3f moved = position;
        common::CVector3f facing = hero().getOrientation();
        hero().setPositionAndOrientation(&moved, &facing);
    }

    // The hero moved so its middle is where the scene camera shows the middle of that pixel.
    void placeHeroAt(int x, int y) {
        common::CVector3i screen_point{
            .x = (x << 16) + 0x8000, .y = (y << 16) + 0x8000, .z = 0x20000};
        common::CVector3i fixed;
        session_.camera.screenToWorldTransform(&screen_point, &fixed);
        moveHeroTo({});
        const common::CVector3f offset = heroMiddle();
        moveHeroTo({.x = (static_cast<float>(fixed.x) / 256.0F) - offset.x,
                    .y = (static_cast<float>(fixed.y) / 256.0F) - offset.y,
                    .z = (static_cast<float>(fixed.z) / 256.0F) - offset.z});
    }

    // The radius after a frame of delta units: a screen height every 3.2 seconds, its divisor a
    // float, the rest at full precision.
    [[nodiscard]] static float step(float radius, int delta, int sign) {
        const auto divisor = static_cast<float>(31457280.0 / kHeight);
        return static_cast<float>(
            static_cast<long double>(radius) +
            (sign * static_cast<long double>(delta) * 256.0L / static_cast<long double>(divisor)));
    }

    // An iris begun from the middle and opened for half a second.
    void openForHalfASecond() {
        game_.beginFadeIn(nullptr, session_.camera);
        game_.updateFadeTransition();
        game_.slamDT(0.5F);
        game_.updateFadeTransition();
    }

    static constexpr int kMiddleX = kWidth / 2;
    static constexpr int kMiddleY = kHeight / 2;
};

TEST_F(CGameIrisTest, AGameStartsWithNoIris) {
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Idle);
    EXPECT_TRUE(game_.fadeIn());
    game_.updateFadeTransition();
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Idle);
    frame();
    EXPECT_EQ(screen_.pixel(kMiddleX, kMiddleY), sceneAt(kMiddleY));
}

// Black for its one frame, then widening from nothing until it is wider than the screen.
TEST_F(CGameIrisTest, AnIrisOpensFromBlackAcrossTheScreen) {
    game_.beginFadeIn(nullptr, session_.camera);
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Starting);
    frame();
    EXPECT_EQ(screen_.pixel(kMiddleX, kMiddleY), 0U);
    game_.updateFadeTransition();
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Opening);
    frame();
    EXPECT_EQ(screen_.pixel(kMiddleX, kMiddleY), 0U);
    game_.slamDT(kQuarterSecond);
    float radius = 0.0F;
    int frames = 0;
    while (game_.getIrisFade() == EIrisFade::Opening && frames < 100) {
        game_.updateFadeTransition();
        radius = step(radius, game_.getDeltaTimeInt(), 1);
        ++frames;
    }
    EXPECT_GT(radius, static_cast<float>(kWidth));
    EXPECT_LE(step(radius, game_.getDeltaTimeInt(), -1), static_cast<float>(kWidth));
    EXPECT_GT(frames, 1);
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Idle);
}

// BW1's and BW3's hold the screen black for three frames.
TEST_F(CGameIrisTest, TheGameSaysHowManyFramesTheIrisStartsBlack) {
    game_parts_.getContent().iris = engine::SIris{.opens_session = true, .black_frames = 3};
    game_.beginFadeIn(nullptr, session_.camera);
    game_.updateFadeTransition();
    game_.updateFadeTransition();
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Starting);
    game_.updateFadeTransition();
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Opening);
}

// Outside the disc is black, inside left as it was.
TEST_F(CGameIrisTest, AnOpeningIrisBlacksOutsideItsDisc) {
    openForHalfASecond();
    const float radius = step(0.0F, game_.getDeltaTimeInt(), 1);
    ASSERT_GT(radius, 4.0F);
    ASSERT_LT(radius, static_cast<float>(kMiddleY - 4));
    frame();
    const int reach = static_cast<int>(radius);
    EXPECT_EQ(screen_.pixel(kMiddleX, kMiddleY), sceneAt(kMiddleY));
    EXPECT_EQ(screen_.pixel(kMiddleX + reach - 1, kMiddleY), sceneAt(kMiddleY));
    EXPECT_EQ(screen_.pixel(kMiddleX + reach + 1, kMiddleY), 0U);
    EXPECT_EQ(screen_.pixel(kMiddleX, kMiddleY - reach - 1), 0U);
    EXPECT_EQ(screen_.pixel(4, 4), 0U);
}

// It began on the focus where the camera shows it, and keeps that centre as the hero moves.
TEST_F(CGameIrisTest, AnOpeningIrisKeepsTheCentreItBeganWith) {
    placeHeroAt(30, 20);
    game_.beginFadeIn(&hero(), session_.camera);
    game_.updateFadeTransition();
    game_.slamDT(1.0F);
    game_.updateFadeTransition();
    placeHeroAt(150, 100);
    frame();
    EXPECT_EQ(screen_.pixel(30, 20), sceneAt(20));
    EXPECT_EQ(screen_.pixel(150, 100), 0U);
}

// From the screen's width down to nothing, black for a frame, then black until another fade.
TEST_F(CGameIrisTest, AClosingIrisNarrowsToBlack) {
    game_.beginFadeOut(nullptr, session_.camera);
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Closing);
    EXPECT_FALSE(game_.fadeIn());
    frame();
    EXPECT_EQ(screen_.pixel(4, 4), sceneAt(4));
    game_.slamDT(kQuarterSecond);
    auto radius = static_cast<float>(kWidth);
    int frames = 0;
    while (game_.getIrisFade() == EIrisFade::Closing && frames < 100) {
        game_.updateFadeTransition();
        radius = step(radius, game_.getDeltaTimeInt(), -1);
        ++frames;
    }
    EXPECT_LT(radius, 0.0F);
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Closed);
    frame();
    EXPECT_EQ(screen_.pixel(kMiddleX, kMiddleY), 0U);
    game_.updateFadeTransition();
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Black);
    game_.updateFadeTransition();
    EXPECT_EQ(game_.getIrisFade(), EIrisFade::Black);
    frame();
    EXPECT_EQ(screen_.pixel(kMiddleX, kMiddleY), 0U);
}

// A closing iris follows the script's focus each frame.
TEST_F(CGameIrisTest, AClosingIrisFollowsTheFocus) {
    placeHeroAt(30, 20);
    game_.beginFadeOut(&hero(), session_.camera);
    game_.slamDT(2.0F);
    game_.updateFadeTransition();
    ASSERT_EQ(game_.getIrisFade(), EIrisFade::Closing);
    placeHeroAt(150, 100);
    frame();
    EXPECT_EQ(screen_.pixel(150, 100), sceneAt(100));
    EXPECT_EQ(screen_.pixel(30, 20), 0U);
}

// A focus the camera doesn't show leaves the iris on the screen's middle.
TEST_F(CGameIrisTest, AFocusOffTheScreenLeavesTheMiddle) {
    placeHeroAt(30, 20);
    const common::CVector3f position = hero().getLocation().position;
    common::CVector3f behind{
        .x = -position.x * 50.0F, .y = -position.y * 50.0F, .z = -position.z * 50.0F};
    common::CVector3f facing = hero().getOrientation();
    hero().setPositionAndOrientation(&behind, &facing);
    game_.beginFadeOut(&hero(), session_.camera);
    game_.slamDT(2.0F);
    game_.updateFadeTransition();
    frame();
    EXPECT_EQ(screen_.pixel(kMiddleX, kMiddleY), sceneAt(kMiddleY));
}

// A screen no wider than 4:3 has no crop. 1600x500 shows 200 of the scene's rows, so the hero on
// row 130 puts the crop's top at 30.
TEST_F(CGameIrisTest, TheCropFollowsTheFocus) {
    std::optional<float> top;
    ON_CALL(game_parts_.getDisplay(), setSceneCropTop)
        .WillByDefault([&top](std::optional<float> row) { top = row; });
    placeHeroAt(30, 130);
    frame();
    EXPECT_EQ(top, std::nullopt);
    ON_CALL(game_parts_.getScreen(), getWindowWidth()).WillByDefault(Return(1600));
    ON_CALL(game_parts_.getScreen(), getWindowHeight()).WillByDefault(Return(500));
    game_.trackView(session_);
    EXPECT_NEAR(common::required(top), 30.5F, 1.0F);
}

// The renderer blacks the rows past the disc whole and the rest to each side of it: together every
// pixel outside, and none inside.
TEST_F(CGameIrisTest, TheRendererBlacksOutsideTheDisc) {
    openForHalfASecond();
    const float radius = step(0.0F, game_.getDeltaTimeInt(), 1);
    const auto threshold = static_cast<int>(std::lround(radius * radius));
    platform::CMemorySprites sprites;
    screen_.sprites = &sprites;
    frame();
    std::vector<bool> black(static_cast<std::size_t>(kWidth * kHeight));
    const auto at = [](int x, int y) {
        return (static_cast<std::size_t>(y) * static_cast<std::size_t>(kWidth)) +
               static_cast<std::size_t>(x);
    };
    for (const platform::CMemorySprites::SDrawn &drawn : sprites.drawn) {
        if (drawn.image || drawn.sprite.color != 0xff000000) {
            continue;
        }
        const platform::SSprite &sprite = drawn.sprite;
        const auto left = static_cast<int>(sprite.x);
        const auto top = static_cast<int>(sprite.y);
        for (int y = top; y < top + static_cast<int>(sprite.height); ++y) {
            for (int x = left; x < left + static_cast<int>(sprite.width); ++x) {
                black[at(x, y)] = true;
            }
        }
    }
    for (int y = 0; y < kHeight; ++y) {
        for (int x = 0; x < kWidth; ++x) {
            const int dx = x - kMiddleX;
            const int dy = y - kMiddleY;
            ASSERT_EQ(black[at(x, y)], (dx * dx) + (dy * dy) > threshold) << x << ',' << y;
        }
    }
}

// At 16 bits the disc's outside goes black too, where the original left it.
TEST_F(CGameIrisTest, SixteenBitPixelsAreBlackedToo) {
    openForHalfASecond();
    screen_.fill(kBackground);
    screen_.setBitsPerPixel(16);
    game_.processFrame(session_);
    const auto row = [this](int y) {
        return std::span<const std::uint16_t>(
            static_cast<const std::uint16_t *>(
                screen_.getScreenRows()[static_cast<std::size_t>(y)]),
            static_cast<std::size_t>(kWidth));
    };
    EXPECT_EQ(row(4)[4], 0U);
    EXPECT_EQ(row(kMiddleY)[kMiddleX], engine::packPixel16(kScene, screen_.getColorMasks()));
}

} // namespace
} // namespace nocturne::core
