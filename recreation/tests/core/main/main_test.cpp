#include "common/error/fatalerror.h"
#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/dfilter/demonfilter.h"
#include "core/dfont/dfont.h"
#include "core/dmodel/keyframedmodelmanager.h"
#include "core/event/eventlist.h"
#include "core/game/game.h"
#include "core/game/saveslots.h"
#include "core/inivar/inivar.h"
#include "core/level/levelloader.h"
#include "core/main/main.h"
#include "core/menu/attractmovies.h"
#include "core/menu/menu.h"
#include "core/mission/demonmission.h"
#include "core/netgame/netgame.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/skeleton/deformablemodelmanager.h"
#include "core/sound/sound.h"
#include "core/xform/xform.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/dosio/foundfileinfo.h"
#include "engine/dosio/gamefolders.h"
#include "engine/drender/demonrenderer.h"
#include "engine/font/bitfont.h"
#include "engine/font/font.h"
#include "engine/ini/ini.h"
#include "engine/keys/keys.h"
#include "engine/light/light.h"
#include "engine/matrix/matrix.h"
#include "engine/menuinput.h"
#include "engine/ncursfx/mouse.h"
#include "engine/pod/pod.h"
#include "engine/prim/prim.h"
#include "engine/special/special.h"
#include "engine/texture/currenttexture.h"
#include "engine/texture/texture.h"
#include "engine/zraster/zraster.h"
#include "platform/rendervertex.h"
#include "shape/edittool/edcontrols.h"
#include "shape/edittool/editortools.h"
#include "shape/edittool/picklist.h"
#include "shape/edittool/strlist.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/menufontfiles.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockgoreeffects.h"
#include "tests/mocks/core/setparts.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/engine/gamepadinputparts.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/podimage.h"
#include "tests/mocks/engine/shippedgamecontent.h"
#include "tests/mocks/platform/mockclipboard.h"
#include "tests/mocks/platform/mockclock.h"
#include "tests/mocks/platform/mockdisplay.h"
#include "tests/mocks/platform/mockenvironment.h"
#include "tests/mocks/platform/mockosfontfactory.h"
#include "tests/mocks/platform/mockrenderer.h"
#include "tests/mocks/platform/mockwindow.h"
#include "tests/mocks/sound/sndmainfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <format>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

TEST(CoreMainFunctions, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&initializeGameSystems), void (*)(const SGameSystemOwners &)>);
    static_assert(std::is_same_v<decltype(&showDeveloperToolsMenu), void (*)()>);
}

TEST(CoreMainFunctions, DisplayErrorAndQuitIsTheCommonOne) {
    EXPECT_THAT([] { displayErrorAndQuit("Out of memory"); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq("Out of memory")));
}

constexpr std::string_view kIni = ".\\system\\nocturne.ini";
constexpr int kWidth = 640;
constexpr int kHeight = 480;

// An image of one palette index whose palette makes that index the given grey.
std::pair<std::string, std::string> greyImage(int width, int height, std::uint8_t index,
                                              std::uint8_t grey) {
    std::vector<std::uint8_t> levels(static_cast<std::size_t>(index + 1) * 3, 0);
    levels[static_cast<std::size_t>(index) * 3] = grey;
    levels[(static_cast<std::size_t>(index) * 3) + 1] = grey;
    levels[(static_cast<std::size_t>(index) * 3) + 2] = grey;
    return {std::string(static_cast<std::size_t>(width) * static_cast<std::size_t>(height),
                        static_cast<char>(index)),
            engine::makePalette(levels)};
}

// Archives left to unpack when a test says so; unpacking them runs the test's step.
class CArchivesPod : public engine::CPod {
public:
    using CPod::CPod;
    [[nodiscard]] bool hasArchivesToUnpack() const override {
        return archives_left;
    }
    void unpackArchives() override {
        archives_left = false;
        ++unpackings;
        on_unpack();
    }
    bool archives_left = false;
    int unpackings = 0;
    std::function<void()> on_unpack = [] {};
};

// Startup over a disk holding every file it reads, on a memory screen 480 lines tall.
template <int ScreenWidth>
class CInitializeGameSystemsFixture : public sound::CSndMainFixture {
protected:
    CInitializeGameSystemsFixture() {
        ON_CALL(file_system_, readFile(kIni)).WillByDefault([this](std::string_view) {
            return std::optional(ini_text_);
        });
        ON_CALL(file_system_, setReadOnly(kIni, false)).WillByDefault(Return(true));
        ON_CALL(attract_clock_, getCounterFrequency()).WillByDefault(Return(1000U));
        givenFile("art\\vga.act", engine::makePalette({}));
        givenFile("fog\\vga.lte", std::string(engine::C2d::kLightLevels * 256, '\0'));
        givenFile("fog\\vga.map", std::string(engine::C2d::kColorCubeSize, '\0'));
        givenFile("art\\nocfont.raw", engine::makeSheetOfSize(0x136, 0x1ae, '\0'));
        givenFile("art\\nocsmall.raw", engine::makeSheetOfSize(0xf8, 0x158, '\0'));
        givenFile("art\\menufont.raw", engine::makeSheetOfSize(0xfa, 0x23f, '\0'));
        givenFile("art\\fnte_pfd.RAW", engine::makeSheetOfSize(0x94, 0xec, '\0'));
        givenFile("art\\fnte_f.RAW", engine::makeSheetOfSize(0x94, 0xec, '\xff'));
        givenFile("art\\micro.raw", engine::makeSheetOfSize(0x94, 0xec, '\0'));
        givenImage("fangs", greyImage(kWidth, kHeight, 1, 200));
        givenImage("brightness", greyImage(kWidth, kHeight, 1, 100));
        for (int i = 1; i <= 8; ++i) {
            givenImage(std::format("crsr{}", i), greyImage(0x36, 0x37, 2, 50));
        }
        for (int i = 1; i <= 7; ++i) {
            givenImage(std::format("flame{}", i), greyImage(0x36, 0x37, 2, 50));
            givenImage(std::format("crsrskll{}", i), greyImage(0x36, 0x37, 2, 50));
        }
        givenFile("msglist.txt", "; version\n0\n; use OS fonts\n0\n; font\n\"Arial\"\n"
                                 "\"Loading...\", \"Chargement...\"\n");
    }

    void givenImage(const std::string &name, const std::pair<std::string, std::string> &image) {
        givenFile("art\\" + name + ".raw", image.first);
        givenFile("art\\" + name + ".act", image.second);
    }

    void start() {
        initializeGameSystems(owners_);
    }

    // A filter's level at its centre.
    static int centre(const CDemonFilter &filter) {
        const auto row = static_cast<std::size_t>(filter.getSize());
        return filter.getData()[((row / 2) * row) + (row / 2)];
    }

    std::string ini_text_ = "[Graphics]\r\ngamePIXX=800\r\ngamePIXY=600\r\nuseDirect3D=1\r\n"
                            "[Sound]\r\n[Control]\r\n[Debug]\r\n";
    engine::CMemoryScreen screen_{ScreenWidth, kHeight, 32};
    NiceMock<engine::MockRawInput> raw_input_;
    NiceMock<platform::MockDisplay> display_;
    NiceMock<platform::MockWindow> window_;
    NiceMock<platform::MockRenderer> renderer_;
    NiceMock<platform::MockClock> clock_;
    NiceMock<platform::MockOsFontFactory> os_fonts_;
    NiceMock<platform::MockEnvironment> environment_;
    NiceMock<engine::MockGameClock> game_clock_;
    engine::C2d two_d_{dosio_, screen_, raw_input_};
    engine::CLight light_;
    engine::CMatrix matrix_{two_d_, light_};
    engine::C3d three_d_{matrix_};
    engine::SCurrentTexture current_texture_;
    engine::CSpecial special_{renderer_, screen_, two_d_, matrix_, three_d_, current_texture_};
    engine::CKeys keys_{raw_input_, screen_};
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
    support::CNewMsg messages_{dosio_};
    CDFont fonts_{dosio_,    screen_,   two_d_,        three_d_, colors_,
                  os_fonts_, messages_, editor_tools_, content_};
    engine::SGamepadInputParts gamepad_;
    engine::CMenuInput menu_input_{keys_, gamepad_.input};
    // What the packages give, the shipped game's until a test changes it.
    engine::SGameContent content_ = engine::getShippedGameContent();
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
    engine::CIni ini_{file_system_};
    SIniDataOwners ini_owners_{.game = game_,
                               .sound_main = sound_,
                               .console = console_,
                               .special = special_,
                               .display = display_,
                               .window = window_,
                               .fonts = fonts_,
                               .gamepad = gamepad_.input,
                               .messages = messages_,
                               .pod = pod_};
    CArchivesPod pod_{file_system_, dosio_};
    engine::CTexture texture_{{.dosio = dosio_,
                               .two_d = two_d_,
                               .screen = screen_,
                               .special = special_,
                               .current_texture = current_texture_}};
    CSound game_sound_{{.sound_main = sound_,
                        .pod = pod_,
                        .file_system = file_system_,
                        .content = content_,
                        .crt_random = crt_random_,
                        .console = console_,
                        .room_size_at = [this](const common::CVector3f &position) {
                            return set_.getReverbPresetAtPosition(position);
                        }}};
    shape::CStrList::LocalTime local_time_ = [](std::time_t) { return std::tm{}; };
    CSaveSlots save_slots_{{.file_system = file_system_,
                            .dosio = dosio_,
                            .local_time = local_time_,
                            .messages = messages_,
                            .content = content_}};
    std::array<CDemonFilter, 8> global_filters_;
    std::array<CDemonFilter, 4> player_filters_;
    engine::CMouse mouse_{dosio_, screen_, special_};
    CNetGame net_game_{{.file_system = file_system_,
                        .environment = environment_,
                        .clock = game_clock_,
                        .two_d = two_d_,
                        .crt_random = crt_random_,
                        .actor = actor_,
                        .mission = mission_}};
    std::vector<platform::SRenderVertex> vertex_buffer_ = std::vector<platform::SRenderVertex>(8);
    engine::CPrim prim_{special_, two_d_, three_d_, current_texture_};
    engine::CZRaster zraster_{special_, two_d_, three_d_, current_texture_};
    engine::CDemonRenderer demon_renderer_{
        matrix_, light_,   two_d_,           three_d_, vertex_buffer_, special_,
        prim_,   zraster_, current_texture_, texture_, screen_,        &transformAndClipGeometry};
    CSetParts set_parts_{dosio_};
    CDemonSet set_{set_parts_.owners(demon_renderer_, three_d_, matrix_, special_, two_d_, screen_,
                                     raw_input_)};
    common::CWatcomRandom crt_random_;
    CDeformableModelManager deformable_models_{dosio_, demon_renderer_};
    CKeyFramedModelManager keyframed_models_{dosio_, demon_renderer_};
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    ::testing::NiceMock<MockGoreEffects> gore_effects_;
    CActor actor_{game_,       crt_random_,   deformable_models_, keyframed_models_,
                  events_,     set_,          mission_,           sound_,
                  game_sound_, fire_effects_, gore_effects_,      console_};
    shape::CEdControls controls_{{.two_d = two_d_,
                                  .screen = screen_,
                                  .raw_input = raw_input_,
                                  .clock = game_clock_,
                                  .editor_tools = editor_tools_}};
    shape::SPickListOwners pick_list_owners_{.controls = controls_,
                                             .keys = keys_,
                                             .menu_input = menu_input_,
                                             .three_d = three_d_,
                                             .screen = screen_};
    // Its clock stands still, so music shorter than the lead is a pass ending at once.
    NiceMock<platform::MockClock> attract_clock_;
    CAttractMovies attract_movies_{attract_clock_};
    CMenu menu_{{.dosio = dosio_,
                 .screen = screen_,
                 .special = special_,
                 .two_d = two_d_,
                 .three_d = three_d_,
                 .raw_input = raw_input_,
                 .menu_input = menu_input_,
                 .gamepad = gamepad_.input,
                 .fonts = fonts_,
                 .messages = messages_,
                 .content = content_,
                 .renderer = demon_renderer_,
                 .set = set_,
                 .game = game_,
                 .actor = actor_,
                 .crt_random = crt_random_,
                 .textures = texture_,
                 .sound = game_sound_,
                 .sound_main = sound_,
                 .display = display_,
                 .editor_tools = editor_tools_,
                 .ini = ini_,
                 .ini_owners = ini_owners_,
                 .pick_list = pick_list_owners_,
                 .build_version = "0.1.0",
                 .attract_movies = attract_movies_,
                 .play_movie = {},
                 .show_chapter_select = {},
                 .save_slots = save_slots_,
                 .load_game = {}}};
    CLevelLoader level_loader_{{.dosio = dosio_,
                                .screen = screen_,
                                .special = special_,
                                .two_d = two_d_,
                                .matrix = matrix_,
                                .renderer = demon_renderer_,
                                .set = set_,
                                .fonts = fonts_,
                                .crt_random = crt_random_,
                                .console = console_,
                                .content = content_,
                                .display = display_,
                                .clock = clock_,
                                .raw_input = raw_input_}};
    CDemonMission mission_{{.dosio = dosio_,
                            .messages = messages_,
                            .game = game_,
                            .actor = actor_,
                            .crt_random = crt_random_,
                            .loading_screen = level_loader_,
                            .set = set_,
                            .textures = texture_,
                            .editor_tools = editor_tools_,
                            .pick_list = pick_list_owners_,
                            .script = script_,
                            .events = events_,
                            .gore = *set_parts_.gore}};
    CEventList events_{
        {.mission = mission_, .actor = actor_, .set = set_, .dosio = dosio_, .console = console_}};
    CScript script_{{.dosio = dosio_,
                     .editor_tools = editor_tools_,
                     .mission = mission_,
                     .actor = actor_,
                     .events = events_,
                     .set = set_,
                     .sound = game_sound_,
                     .game = game_,
                     .camera = *set_parts_.camera}};
    std::vector<std::string> movies_;
    std::vector<std::string> titles_;
    void addTitle(std::string_view title) {
        titles_.emplace_back(title);
    }
    // The test's game is the install's, so its files are the disk's as given.
    engine::CGameFolders game_folders_{file_system_};
    SGameSystemOwners owners_{.ini = ini_,
                              .file_system = file_system_,
                              .game_folders = game_folders_,
                              .ini_owners = ini_owners_,
                              .dosio = dosio_,
                              .pod = pod_,
                              .content = content_,
                              .messages = messages_,
                              .texture = texture_,
                              .two_d = two_d_,
                              .screen = screen_,
                              .special = special_,
                              .raw_input = raw_input_,
                              .clock = clock_,
                              .play_movie =
                                  [this](std::string_view directory, std::string_view filename) {
                                      movies_.push_back(std::format("{}\\{}", directory, filename));
                                      return true;
                                  },
                              .set_title = [this](std::string_view title) { addTitle(title); },
                              .sound = game_sound_,
                              .save_slots = save_slots_,
                              .mission = mission_,
                              .global_filters = global_filters_,
                              .player_filters = player_filters_,
                              .mouse = mouse_,
                              .net_game = net_game_,
                              .menu = menu_,
                              .attract_movies = attract_movies_};
};

using CInitializeGameSystemsTest = CInitializeGameSystemsFixture<kWidth>;
// The front end at 16:9.
constexpr int kWideWidth = 848;
using CWideInitializeGameSystemsTest = CInitializeGameSystemsFixture<kWideWidth>;

// The ini's 800x600, accelerated: the front end runs where the missions will.
TEST_F(CInitializeGameSystemsTest, TheFrontEndStartsAtThePickedResolution) {
    start();
    EXPECT_EQ(screen_.requested_width, 800);
    EXPECT_EQ(screen_.requested_height, 600);
}

// So the loading screen is the renderer's already.
TEST_F(CInitializeGameSystemsTest, TheRendererIsStartedBeforeTheLoadingScreen) {
    start();
    EXPECT_LT(common::required(screen_.swaps_at_reset), screen_.swaps);
}

TEST_F(CInitializeGameSystemsTest, AWidePickStartsTheFrontEndAtIt) {
    ini_text_ = "[Graphics]\r\ngamePIXX=1920\r\ngamePIXY=1080\r\nuseDirect3D=1\r\n";
    start();
    EXPECT_EQ(screen_.requested_width, 1920);
    EXPECT_EQ(screen_.requested_height, 1080);
}

// Only the hardware renderer widens the menu's moon.
TEST_F(CInitializeGameSystemsTest, AWidePickWithoutAccelerationStartsTheFrontEndAt640) {
    ini_text_ = "[Graphics]\r\ngamePIXX=1920\r\ngamePIXY=1080\r\nuseDirect3D=0\r\n";
    start();
    EXPECT_EQ(screen_.requested_width, kWidth);
}

// The fangs centred, black either side.
TEST_F(CWideInitializeGameSystemsTest, TheLoadingScreenIsCentred) {
    start();
    EXPECT_EQ(screen_.pixel(103, kHeight - 1), 0U);
    EXPECT_EQ(screen_.pixel(104, kHeight - 1), 0x636363U);
    EXPECT_EQ(screen_.pixel(743, kHeight - 1), 0x636363U);
    EXPECT_EQ(screen_.pixel(744, kHeight - 1), 0U);
}

TEST_F(CInitializeGameSystemsTest, ReadsTheIniAndKeepsItsModeAfterTheFirstRun) {
    EXPECT_CALL(display_, setWindowSize(800, 600));
    EXPECT_CALL(raw_input_, getNextKeypress).Times(0);
    start();
    EXPECT_EQ(game_.game_pixx, 800);
    EXPECT_TRUE(special_.getUseDirect3D());
}

TEST_F(CInitializeGameSystemsTest, TheFirstRunDropsTo640x480UnacceleratedAndCalibrates) {
    ini_text_ = "[Graphics]\r\ngamePIXX=800\r\nuseDirect3D=1\r\nfirstTimeFlag=1\r\n";
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(5);
    start();
    EXPECT_EQ(game_.first_time_flag, 0);
    EXPECT_EQ(game_.game_pixx, kWidth);
    EXPECT_EQ(game_.game_pixy, kHeight);
    EXPECT_EQ(game_.game_bpp, 32);
    EXPECT_FALSE(special_.getUseDirect3D());
}

TEST_F(CInitializeGameSystemsTest, MessagesAndFontsAreReadyAfterward) {
    start();
    EXPECT_EQ(messages_.getLocalizedString("Loading..."), "Chargement...");
    EXPECT_NE(fonts_.getSmallEditorFont(), nullptr);
}

TEST_F(CInitializeGameSystemsTest, MountedPodsAreSearchedBeforeTheDisk) {
    givenFile("ACT1.POD", engine::makePod2("", {{.name = "door.wav", .data = "D"}}));
    pod_.mount("ACT1.POD");
    start();
    engine::SFoundFileInfo info("door.wav");
    ASSERT_TRUE(dosio_.findFile(info));
    EXPECT_EQ(info.target_path, "/game/ACT1.POD");
}

// As the retail build's dismount did, so no texture outlives the pod it came from.
TEST_F(CInitializeGameSystemsTest, DismountingAPodClearsTheTextureCache) {
    givenFile("ACT1.POD", engine::makePod2("", {{.name = "door.wav", .data = "D"}}));
    givenFile("art\\a.raw", std::string(std::size_t{32} * 32, '\0'));
    pod_.mount("ACT1.POD");
    start();
    platform::SMRGLTextureBasic texture{.texture_name = "a.raw", .cache_index = 0};
    texture_.ensureTextureLoaded(texture);
    pod_.dismount("ACT1.POD");
    EXPECT_CALL(file_system_, openFile).Times(::testing::AtLeast(1));
    texture_.ensureTextureLoaded(texture);
}

TEST_F(CInitializeGameSystemsTest, PlaysTheOpeningMovieThenShowsTheLoadingScreen) {
    start();
    EXPECT_EQ(movies_, std::vector<std::string>{"video\\opening.avi"});
    // The fangs' grey of 200 at half opacity over black.
    EXPECT_EQ(screen_.pixel(kWidth - 1, kHeight - 1), 0x636363U);
    EXPECT_EQ(screen_.swaps, 1);
}

// In the theme font, centred in a band an X tall; this sheet's characters are solid.
TEST_F(CInitializeGameSystemsTest, TheOpeningMovieIsTheGamesOwn) {
    engine::SStartup &startup = common::required(content_.startup);
    startup.movie_directory = "films";
    startup.movie = "intro.avi";
    start();
    EXPECT_EQ(movies_, std::vector<std::string>{"films\\intro.avi"});
}

// A clock of milliseconds that a sleep moves on, and the seconds each sleep was.
class CHeldLoadingScreenTest : public CInitializeGameSystemsTest {
protected:
    CHeldLoadingScreenTest() {
        ON_CALL(clock_, getCounterFrequency()).WillByDefault(Return(1000U));
        ON_CALL(clock_, getCounter()).WillByDefault([this] { return now_; });
        ON_CALL(clock_, sleep(_)).WillByDefault([this](std::chrono::duration<double> duration) {
            slept_.push_back(duration.count());
            now_ += static_cast<std::uint64_t>(std::lround(duration.count() * 1000.0));
        });
    }

    std::uint64_t now_ = 0;
    std::vector<double> slept_;
};

// Without a least time it is up only as long as loading takes.
TEST_F(CHeldLoadingScreenTest, WithoutALeastTimeTheLoadingScreenIsntHeld) {
    EXPECT_CALL(clock_, sleep(_)).Times(0);
    start();
}

// With one, it is held until that long after it was shown, a 60th of a second at a time, the
// window's messages handled each time.
TEST_F(CHeldLoadingScreenTest, ALeastTimeHoldsTheLoadingScreen) {
    common::required(content_.startup).min_seconds = 0.05;
    EXPECT_CALL(raw_input_, processWindowMessages()).Times(::testing::AtLeast(3));
    start();
    EXPECT_GE(now_, 50U);
    ASSERT_EQ(slept_.size(), 3U);
    EXPECT_DOUBLE_EQ(slept_.front(), 1.0 / 60.0);
}

// Closing the window lets it go.
TEST_F(CHeldLoadingScreenTest, ClosingTheWindowEndsTheHold) {
    common::required(content_.startup).min_seconds = 30.0;
    ON_CALL(raw_input_, getInputDisabled()).WillByDefault(Return(true));
    start();
    EXPECT_TRUE(slept_.empty());
}

TEST_F(CInitializeGameSystemsTest, WithoutAStartupScreenStartingIsFatal) {
    content_.startup.reset();
    EXPECT_THAT([this] { start(); }, ::testing::ThrowsMessage<common::CFatalError>(
                                         ::testing::StrEq("No package gives the startup screen")));
}

TEST_F(CInitializeGameSystemsTest, TheLoadingScreenSaysLoadingInTheMiddle) {
    givenMenuFontFiles([this](const std::string &name, const std::string &contents) {
        givenFile(name, contents);
    });
    // As a real screen's mode sets it.
    two_d_.setupViewportAndClipping(0, 0, kWidth - 1, kHeight - 1);
    start();
    // Where the screen isn't the fangs' grey.
    int left = kWidth;
    int right = -1;
    int top = kHeight;
    int bottom = -1;
    for (int y = 0; y < kHeight; ++y) {
        for (int x = 0; x < kWidth; ++x) {
            if (screen_.pixel(x, y) != 0x636363U) {
                left = std::min(left, x);
                right = std::max(right, x);
                top = std::min(top, y);
                bottom = std::max(bottom, y);
            }
        }
    }
    const engine::CBitFont &font = *fonts_.getThemeFont();
    const int width = font.getTextWidth("Chargement...");
    const int height = font.getCharHeight('X');
    // Half its size each way back from the layout's middle.
    EXPECT_EQ(left, (kWidth / 2) - (width / 2));
    EXPECT_EQ(right, left + width - 1);
    EXPECT_GE(top, (kHeight / 2) - (height / 2));
    EXPECT_LT(bottom, (kHeight / 2) - (height / 2) + height);
}

TEST_F(CInitializeGameSystemsTest, WithNoArchiveLeftNothingIsUnpacked) {
    start();
    EXPECT_EQ(pod_.unpackings, 0);
}

// Before the packages' content is read, which the archives may change.
TEST_F(CInitializeGameSystemsTest, ArchivesLeftAreUnpackedWithTheFangsUp) {
    pod_.archives_left = true;
    std::optional<std::uint32_t> shown;
    pod_.on_unpack = [this, &shown] {
        shown = screen_.pixel(kWidth - 1, kHeight - 1);
        EXPECT_EQ(screen_.requested_width, 800);
        content_.translations["en"] = {{"Loading...", "Unpacked..."}};
    };
    start();
    EXPECT_EQ(pod_.unpackings, 1);
    EXPECT_EQ(shown, 0x636363U);
    EXPECT_EQ(messages_.getLocalizedString("Loading..."), "Unpacked...");
}

// The fangs may be in an archive left to unpack.
TEST_F(CInitializeGameSystemsTest, WithoutTheFangsArchivesAreUnpackedOnABlackScreen) {
    pod_.archives_left = true;
    ON_CALL(file_system_, getFileInfo(std::string_view("/game/art\\fangs.raw")))
        .WillByDefault(Return(std::nullopt));
    std::optional<std::uint32_t> shown;
    pod_.on_unpack = [this, &shown] {
        shown = screen_.pixel(kWidth - 1, kHeight - 1);
        givenImage("fangs", greyImage(kWidth, kHeight, 1, 200));
    };
    start();
    EXPECT_EQ(shown, 0U);
    EXPECT_EQ(screen_.pixel(kWidth - 1, kHeight - 1), 0x636363U);
}

// Setting it again finds the refusal fatal.
TEST_F(CInitializeGameSystemsTest, ARefusedModeLeavesTheArchivesUnpackedWithoutTheFangs) {
    pod_.archives_left = true;
    screen_.refuse_modes = true;
    EXPECT_THROW(start(), common::CFatalError);
    EXPECT_EQ(pod_.unpackings, 1);
    EXPECT_EQ(screen_.swaps, 0);
}

TEST_F(CInitializeGameSystemsTest, TheOpeningPlayingLetsTheAttractMoviesFollow) {
    start();
    attract_movies_.setMusicDuration(0.1F);
    EXPECT_TRUE(attract_movies_.tick());
}

TEST_F(CInitializeGameSystemsTest, WithoutTheOpeningNoAttractMovieFollows) {
    owners_.play_movie = [](std::string_view, std::string_view) { return false; };
    start();
    attract_movies_.setMusicDuration(0.1F);
    EXPECT_FALSE(attract_movies_.tick());
}

TEST_F(CInitializeGameSystemsTest, TakesUpTheSoundDevice) {
    start();
    EXPECT_TRUE(sound_.isSoundSystemActive());
}

TEST_F(CInitializeGameSystemsTest, ClearsAnyMissionAskedFor) {
    mission_.setMissionName("chap1");
    start();
    EXPECT_EQ(mission_.getPendingMissionName(), "");
}

TEST_F(CInitializeGameSystemsTest, LightsTheFiltersBrighterOneByOne) {
    start();
    EXPECT_EQ(global_filters_[0].getSize(), 64);
    EXPECT_EQ(centre(global_filters_[0]), 8);
    EXPECT_EQ(centre(global_filters_[7]), 63);
    EXPECT_EQ(player_filters_[0].getSize(), 256);
    EXPECT_EQ(player_filters_[0].getCount(), 256);
    EXPECT_EQ(centre(player_filters_[0]), 16);
    EXPECT_EQ(centre(player_filters_[3]), 63);
}

TEST_F(CInitializeGameSystemsTest, LoadsTheMouseAndStartsTheNetwork) {
    start();
    screen_.fill(0);
    mouse_.getCursor(0).display(0, 0, 0xffff);
    EXPECT_EQ(screen_.pixel(0, 0), 0x323232U);
    EXPECT_EQ(net_game_.getCurrentGameTime(), 1U);
}

// As setGameRes falls back.
TEST_F(CInitializeGameSystemsTest, APickedModeTheScreenRefusesFallsBackTo640x480) {
    ini_text_ = "[Graphics]\r\ngamePIXX=1920\r\ngamePIXY=1080\r\nuseDirect3D=1\r\n";
    screen_.largest_width = kWidth;
    start();
    EXPECT_EQ(screen_.requested_width, kWidth);
    EXPECT_EQ(screen_.requested_height, kHeight);
}

TEST_F(CInitializeGameSystemsTest, AScreenThatRefusesTheModeIsFatal) {
    screen_.refuse_modes = true;
    EXPECT_THROW(start(), common::CFatalError);
    EXPECT_TRUE(movies_.empty());
}

// The packages' translations for nocturne.ini's language go over msglist.txt's.
TEST_F(CInitializeGameSystemsTest, TheLanguagesTranslationsAreAdded) {
    ini_text_ = "[Graphics]\r\nlanguage=de\r\n[Sound]\r\n[Control]\r\n[Debug]\r\n";
    content_.translations["de"] = {{"Loading...", "Laden..."}};
    content_.translations["fr"] = {{"Yes", "Oui"}};
    start();
    EXPECT_EQ(messages_.getLocalizedString("Loading..."), "Laden...");
    EXPECT_EQ(messages_.getLocalizedString("Yes"), "Yes");
}

// The loading screen's words are the game's loading label; one the message file hasn't is drawn
// as it is.
TEST_F(CInitializeGameSystemsTest, TheLoadingScreenSaysTheGamesLoadingLabel) {
    givenMenuFontFiles([this](const std::string &name, const std::string &contents) {
        givenFile(name, contents);
    });
    two_d_.setupViewportAndClipping(0, 0, kWidth - 1, kHeight - 1);
    content_.labels.at("loading") = "Wait";
    start();
    int left = kWidth;
    int right = -1;
    for (int y = 0; y < kHeight; ++y) {
        for (int x = 0; x < kWidth; ++x) {
            if (screen_.pixel(x, y) != 0x636363U) {
                left = std::min(left, x);
                right = std::max(right, x);
            }
        }
    }
    const int width = fonts_.getThemeFont()->getTextWidth("Wait");
    EXPECT_EQ(left, (kWidth / 2) - (width / 2));
    EXPECT_EQ(right, left + width - 1);
}

// translations/ names each release its lists are for by its message file's hash; this one is
// none of them, so the enhanced game's own text stays English.
TEST_F(CInitializeGameSystemsTest, AMessageFileNoTranslationNamesKeepsTheEnglish) {
    start();
    EXPECT_EQ(messages_.getLocalizedString("Loading..."), "Chargement...");
    EXPECT_EQ(messages_.getLocalizedString("P L A Y"), "P L A Y");
}

TEST_F(CInitializeGameSystemsTest, ALanguageNoPackageTranslatesKeepsTheMessageFile) {
    content_.translations["de"] = {{"Loading...", "Laden..."}};
    start();
    EXPECT_EQ(messages_.getLocalizedString("Loading..."), "Chargement...");
}

struct SFrontEndCase {
    void (*change)(engine::SGameContent &content);
    std::string_view error;
};

class CFrontEndCheckTest : public CInitializeGameSystemsTest,
                           public ::testing::WithParamInterface<SFrontEndCase> {};

TEST_P(CFrontEndCheckTest, WhatTheBuildCantRunIsFatalBeforeTheScreenIsSet) {
    GetParam().change(content_);
    EXPECT_THAT([this] { start(); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(GetParam().error)));
    EXPECT_EQ(screen_.requested_width, 0);
}

INSTANTIATE_TEST_SUITE_P(
    Content, CFrontEndCheckTest,
    ::testing::Values(
        SFrontEndCase{[](engine::SGameContent &c) { c.front_end.title_backdrop.reset(); },
                      "No package names the title backdrop"},
        SFrontEndCase{[](engine::SGameContent &c) { c.front_end.title_backdrop = "no_such_style"; },
                      "The title backdrop no_such_style isn't in this build"}));

TEST_F(CInitializeGameSystemsTest, AFigureSceneBackdropStarts) {
    content_.front_end.title_backdrop = "figure_scene";
    start();
    EXPECT_NE(screen_.requested_width, 0);
}

// The other parts are checked as they are used, so a game whose credits or loading look aren't
// built yet still reaches its menu.
TEST_F(CInitializeGameSystemsTest, ThePartsAfterTheMenuDontStopStartup) {
    content_.front_end.loading_indicator = "progress_bar";
    content_.front_end.credits.reset();
    content_.front_end.story_select = "direct_start";
    start();
    EXPECT_NE(screen_.requested_width, 0);
}

TEST_F(CInitializeGameSystemsTest, TheWindowTakesTheGamesTitle) {
    content_.title = "Blair Witch Volume I";
    start();
    EXPECT_THAT(titles_, ::testing::ElementsAre("Blair Witch Volume I"));
}

TEST_F(CInitializeGameSystemsTest, WithoutATitleTheWindowKeepsItsOwn) {
    content_.title.reset();
    start();
    EXPECT_THAT(titles_, ::testing::IsEmpty());
}

} // namespace
} // namespace nocturne::core
