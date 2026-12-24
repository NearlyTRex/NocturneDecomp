#include "common/error/fatalerror.h"
#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/dfont/dfont.h"
#include "core/game/game.h"
#include "core/game/saveslots.h"
#include "core/inivar/inivar.h"
#include "core/menu/attractmovies.h"
#include "core/menu/menu.h"
#include "core/set/demonset.h"
#include "core/sound/sound.h"
#include "core/xform/xform.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/font/bitfont.h"
#include "engine/font/font.h"
#include "engine/ini/ini.h"
#include "engine/keys/inputcodetype.h"
#include "engine/keys/keys.h"
#include "engine/light/light.h"
#include "engine/matrix/matrix.h"
#include "engine/menuinput.h"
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
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/menufontfiles.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockgoreeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/core/setparts.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/shippedgamecontent.h"
#include "tests/mocks/platform/mockclipboard.h"
#include "tests/mocks/platform/mockclock.h"
#include "tests/mocks/platform/mockdisplay.h"
#include "tests/mocks/platform/mockosfont.h"
#include "tests/mocks/platform/mockosfontfactory.h"
#include "tests/mocks/platform/mockrenderer.h"
#include "tests/mocks/platform/mockwindow.h"
#include "tests/mocks/sound/sndmainfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using engine::EInputCodeType;
using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

TEST(CMenu, PublicInterface) {
    static_assert(std::is_constructible_v<CMenu, const SMenuOwners &>);
    static_assert(std::is_same_v<decltype(&CMenu::calibrateGamepad), int (CMenu::*)()>);
    static_assert(std::is_same_v<decltype(&CMenu::showCalibrationTest), void (CMenu::*)()>);
    static_assert(std::is_same_v<decltype(&CMenu::showOptionsScreen), void (CMenu::*)(int)>);
    static_assert(std::is_same_v<decltype(&CMenu::showMainGameMenu), int (CMenu::*)()>);
    static_assert(std::is_same_v<decltype(&CMenu::getKeyDisplayName),
                                 std::string (CMenu::*)(engine::EInputCodeType) const>);
    static_assert(std::is_same_v<decltype(&CMenu::isKeyCodeValidForMode),
                                 bool (CMenu::*)(engine::EInputCodeType) const>);
    static_assert(std::is_same_v<decltype(&CMenu::configureCustomKeyBindings), void (CMenu::*)()>);
    static_assert(std::is_same_v<decltype(&CMenu::renderMenuAndGetChoice),
                                 int (CMenu::*)(std::span<const std::string>, int &, int,
                                                std::optional<std::string_view>)>);
    static_assert(std::is_same_v<decltype(&CMenu::runPage), void (CMenu::*)(CMenuPage &)>);
    static_assert(std::is_same_v<decltype(&CMenu::takeMenuCancel), bool (CMenu::*)()>);
    static_assert(std::is_same_v<decltype(&CMenu::getMoon), CMoon &(CMenu::*)()>);
    static_assert(std::is_same_v<decltype(&CMenu::getMenuInputHappened), bool (CMenu::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CMenu::getMenuLeftRightPressed), bool (CMenu::*)() const>);
}

constexpr int kWidth = 640;
constexpr int kHeight = 480;
// Palette entry 1 of the brightness image.
constexpr std::uint32_t kImage = 0x112233;

// The menus on a screen 480 lines tall unless given another height, their fonts from sheets of
// block glyphs '!' to 0x99, with every message translated to a run of X's: calibration step n to
// n of them, the prompt to one and the title to seven.
template <int ScreenWidth, int ScreenHeight = kHeight>
class CMenuFixture : public sound::CSndMainFixture {
protected:
    // Where the 640-wide layout starts.
    static constexpr int kLeft = (ScreenWidth - kWidth) / 2;

    CMenuFixture() {
        givenMenuFontFiles([this](const std::string &name, const std::string &contents) {
            givenFile(name, contents);
        });
        two_d_.setupViewportAndClipping(0, 0, ScreenWidth - 1, ScreenHeight - 1);
        givenFile("art\\brightness.raw", std::string(std::size_t{kWidth} * kHeight, '\x01'));
        givenFile("art\\brightness.act", engine::makePalette({0, 0, 0, 0x11, 0x22, 0x33}));
        givenFile("msglist.txt", "; version\n0\n; use OS fonts\n0\n; font\n\"Arial\"\n"
                                 "\"  Press any key to continue.\", \"X\"\n"
                                 "\"1. Turn off all the lights in your room.\", \"X\"\n"
                                 "\"2. Turn your brightness up, so that you see 3 bars on the "
                                 "left side of the screen.\", \"XX\"\n"
                                 "\"3. Turn down the brightness, so that the left 2 bars become "
                                 "the same color.\", \"XXX\"\n"
                                 "\"4. Turn your contrast all the way up.\", \"XXXX\"\n"
                                 "\"You're done with calibration.\", \"XXXXX\"\n"
                                 "\"Monitor calibration\", \"XXXXXXX\"\n");
        messages_.readMessageFile("msglist.txt");
        fonts_.initFonts();
        ON_CALL(raw_input_, getKeyboardState())
            .WillByDefault(
                Return(std::span<std::uint8_t, engine::IRawInput::kInputCodeCount>(keyboard_)));
    }

    [[nodiscard]] engine::CBitFont &smallFont() const {
        return *fonts_.getSmallEditorFont();
    }

    // The row a line of letters drawn at y shows on: initFonts drops printable characters a few
    // rows, the same in both fonts.
    [[nodiscard]] int letterRow(int y) const {
        return y + smallFont().getCharYOffset('X');
    }

    // The spacing of lines, which counts the drop; the same in both fonts.
    [[nodiscard]] int lineHeight() const {
        return smallFont().getCharHeight('X');
    }

    // Where text of that many X's starts, centred on the image.
    [[nodiscard]] int centredLeft(int count) const {
        return kLeft + (kWidth / 2) - (smallFont().getTextWidth(std::string(count, 'X')) / 2);
    }

    // The first pixel along row y that the text covers rather than the image.
    [[nodiscard]] int firstTextPixel(int y) const {
        for (int x = kLeft; x < kLeft + kWidth; ++x) {
            if (screen_.pixel(x, y) != kImage) {
                return x;
            }
        }
        return -1;
    }

    // Whether anything is drawn at the pixel.
    [[nodiscard]] bool lit(int x, int y) const {
        return screen_.pixel(x, y) != 0;
    }

    // The first pixel drawn along row y, or -1.
    [[nodiscard]] int firstLit(int y) const {
        for (int x = 0; x < ScreenWidth; ++x) {
            if (lit(x, y)) {
                return x;
            }
        }
        return -1;
    }

    // The last pixel drawn along row y, or -1.
    [[nodiscard]] int lastLit(int y) const {
        for (int x = ScreenWidth - 1; x >= 0; --x) {
            if (lit(x, y)) {
                return x;
            }
        }
        return -1;
    }

    void press(EInputCodeType code) {
        keyboard_[static_cast<std::size_t>(code)] = 1;
    }

    int choose(const std::vector<std::string> &items, int &selected,
               std::optional<std::string_view> title = std::nullopt) {
        return menu_.renderMenuAndGetChoice(items, selected, 100, title);
    }

    std::array<std::uint8_t, engine::IRawInput::kInputCodeCount> keyboard_{};
    engine::CMemoryScreen screen_{ScreenWidth, ScreenHeight, 32};
    NiceMock<engine::MockRawInput> raw_input_;
    engine::C2d two_d_{dosio_, screen_, raw_input_};
    engine::CLight light_;
    engine::CMatrix matrix_{two_d_, light_};
    engine::C3d three_d_{matrix_};
    NiceMock<platform::MockRenderer> renderer_;
    engine::SCurrentTexture current_texture_;
    engine::CSpecial special_{renderer_, screen_, two_d_, matrix_, three_d_, current_texture_};
    engine::CKeys keys_{raw_input_, screen_};
    NiceMock<platform::MockClock> clock_;
    NiceMock<platform::MockClipboard> clipboard_;
    NiceMock<platform::MockDisplay> display_;
    NiceMock<platform::MockWindow> window_;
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
                                       .content = engine::getShippedGameContent()}};
    engine::CFontColors colors_;
    NiceMock<platform::MockOsFontFactory> os_fonts_;
    support::CNewMsg messages_{dosio_};
    CDFont fonts_{dosio_,    screen_,       two_d_,
                  three_d_,  colors_,       os_fonts_,
                  messages_, editor_tools_, engine::getShippedGameContent()};
    NiceMock<engine::MockGameClock> game_clock_;
    CGameParts game_parts_{game_clock_};
    CGame &game_ = game_parts_.getGame();
    engine::CTexture texture_{{.dosio = dosio_,
                               .two_d = two_d_,
                               .screen = screen_,
                               .special = special_,
                               .current_texture = current_texture_}};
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
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    ::testing::NiceMock<MockGoreEffects> gore_effects_;
    CActor actor_{game_,         crt_random_,   models_,        keyframed_models_,
                  actor_events_, set_,          actor_mission_, sound_,
                  actor_sounds_, fire_effects_, gore_effects_,  console_};
    engine::CMenuInput menu_input_{keys_, game_parts_.getGamepad().input};
    engine::CPod pod_{file_system_, dosio_};
    CSound game_sound_{{.sound_main = sound_,
                        .pod = pod_,
                        .file_system = file_system_,
                        .content = game_parts_.getContent(),
                        .crt_random = crt_random_,
                        .console = console_,
                        .room_size_at = [](const common::CVector3f &) { return 0; }}};
    engine::CIni ini_{file_system_};
    SIniDataOwners ini_owners_{.game = game_,
                               .sound_main = sound_,
                               .console = console_,
                               .special = special_,
                               .display = display_,
                               .window = window_,
                               .fonts = fonts_,
                               .gamepad = game_parts_.getGamepad().input,
                               .messages = messages_,
                               .pod = pod_};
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
    CAttractMovies attract_movies_{clock_};
    shape::CStrList::LocalTime local_time_ = [](std::time_t) { return std::tm{}; };
    CSaveSlots save_slots_{{.file_system = file_system_,
                            .dosio = dosio_,
                            .local_time = local_time_,
                            .messages = messages_,
                            .content = engine::getShippedGameContent()}};
    CMenu menu_{{.dosio = dosio_,
                 .screen = screen_,
                 .special = special_,
                 .two_d = two_d_,
                 .three_d = three_d_,
                 .raw_input = raw_input_,
                 .menu_input = menu_input_,
                 .gamepad = game_parts_.getGamepad().input,
                 .fonts = fonts_,
                 .messages = messages_,
                 .content = game_parts_.getContent(),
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
                 .build_version = "X",
                 .attract_movies = attract_movies_,
                 .play_movie = {},
                 .show_chapter_select = {},
                 .save_slots = save_slots_,
                 .load_game = {}}};
};

using CMenuTest = CMenuFixture<kWidth>;
// The front end at 16:9.
constexpr int kWideWidth = 848;
using CWideMenuTest = CMenuFixture<kWideWidth>;
// The front end at 1280x720: twice as wide as the layout, one and a half times as tall.
constexpr int kTallWidth = 1280;
constexpr int kTallHeight = 720;
using CTallMenuTest = CMenuFixture<kTallWidth, kTallHeight>;

TEST_F(CMenuTest, CalibrationShowsEachStepWithThePromptOverTheImageUntilAKey) {
    std::vector<int> prompt_lefts;
    EXPECT_CALL(raw_input_, getNextKeypress(_))
        .Times(5)
        .WillRepeatedly([&](engine::IScreenDevice &) {
            EXPECT_EQ(screen_.pixel(kWidth - 1, kHeight / 2), kImage);
            EXPECT_EQ(firstTextPixel(letterRow(2 * lineHeight())), centredLeft(7));
            prompt_lefts.push_back(firstTextPixel(letterRow(kHeight - (3 * lineHeight()))));
            return 'a';
        });
    menu_.showCalibrationTest();
    EXPECT_EQ(prompt_lefts, (std::vector<int>{centredLeft(2), centredLeft(3), centredLeft(4),
                                              centredLeft(5), centredLeft(6)}));
    EXPECT_EQ(screen_.swaps, 5);
}

TEST_F(CMenuTest, CalibrationClearsInputBeforeEachKeyAndAtTheEnd) {
    EXPECT_CALL(raw_input_, clearInput()).Times(6);
    menu_.showCalibrationTest();
}

TEST_F(CMenuTest, WithoutAnActionNothingIsChosen) {
    int selected = 1;
    EXPECT_EQ(choose({"A", "B", "C"}, selected), -1);
    EXPECT_EQ(selected, 1);
    EXPECT_FALSE(menu_.getMenuInputHappened());
}

TEST_F(CMenuTest, ConfirmChoosesTheSelectedItem) {
    int selected = 1;
    press(EInputCodeType::DIK_RETURN);
    EXPECT_EQ(choose({"A", "B", "C"}, selected), 1);
    EXPECT_EQ(keyboard_[static_cast<std::size_t>(EInputCodeType::DIK_RETURN)], 0);
}

TEST_F(CMenuTest, UpMovesTheSelectionAndWrapsAtTheTop) {
    int selected = 1;
    press(EInputCodeType::DIK_NUMPAD8);
    EXPECT_EQ(choose({"A", "B", "C"}, selected), -1);
    EXPECT_EQ(selected, 0);
    EXPECT_TRUE(menu_.getMenuInputHappened());
    press(EInputCodeType::DIK_UP);
    choose({"A", "B", "C"}, selected);
    EXPECT_EQ(selected, 2);
}

TEST_F(CMenuTest, DownMovesTheSelectionAndWrapsAtTheBottom) {
    int selected = 1;
    press(EInputCodeType::DIK_NUMPAD2);
    choose({"A", "B", "C"}, selected);
    EXPECT_EQ(selected, 2);
    press(EInputCodeType::DIK_NUMPAD2);
    choose({"A", "B", "C"}, selected);
    EXPECT_EQ(selected, 0);
    EXPECT_TRUE(menu_.getMenuInputHappened());
}

TEST_F(CMenuTest, LeftOnASettingChoosesItAndSaysSo) {
    int selected = 0;
    press(EInputCodeType::DIK_NUMPAD4);
    EXPECT_EQ(choose({"Sound: on", "Back"}, selected), 0);
    EXPECT_TRUE(menu_.getMenuLeftRightPressed());
}

TEST_F(CMenuTest, RightOnASettingChoosesItAsRight) {
    int selected = 0;
    press(EInputCodeType::DIK_NUMPAD4);
    choose({"Sound: on", "Back"}, selected);
    press(EInputCodeType::DIK_NUMPAD6);
    EXPECT_EQ(choose({"Sound: on", "Back"}, selected), 0);
    EXPECT_FALSE(menu_.getMenuLeftRightPressed());
}

TEST_F(CMenuTest, ConfirmChoosesASettingTooAndClearsTheLeftFlag) {
    int selected = 0;
    press(EInputCodeType::DIK_NUMPAD4);
    choose({"Sound: on", "Back"}, selected);
    press(EInputCodeType::DIK_RETURN);
    EXPECT_EQ(choose({"Sound: on", "Back"}, selected), 0);
    EXPECT_FALSE(menu_.getMenuLeftRightPressed());
}

// Left and right are left for whatever reads them next, and the flag keeps its last value.
TEST_F(CMenuTest, LeftAndRightPassOverAnItemThatIsNoSetting) {
    int selected = 0;
    press(EInputCodeType::DIK_NUMPAD4);
    choose({"Sound: on", "Back"}, selected);
    selected = 1;
    press(EInputCodeType::DIK_NUMPAD4);
    EXPECT_EQ(choose({"Sound: on", "Back"}, selected), -1);
    EXPECT_EQ(keyboard_[static_cast<std::size_t>(EInputCodeType::DIK_NUMPAD4)], 1);
    EXPECT_TRUE(menu_.getMenuLeftRightPressed());
}

TEST_F(CMenuTest, TheSettingIsTheItemSelectedBeforeTheSelectionMoves) {
    int selected = 0;
    press(EInputCodeType::DIK_NUMPAD2);
    press(EInputCodeType::DIK_NUMPAD6);
    EXPECT_EQ(choose({"Back", "Sound: on"}, selected), -1);
    EXPECT_EQ(selected, 1);
}

// The selected item is the last, below the rows checked, so its glow doesn't shift them.
TEST_F(CMenuTest, ATitleIsDrawnWithTheItemsSingleSpacedTwoLinesUnder) {
    int selected = 2;
    choose({"XX", "XX", "XX"}, selected, "XXX");
    EXPECT_EQ(firstLit(letterRow(100)), 160);
    EXPECT_EQ(firstLit(letterRow(100 + lineHeight())), -1);
    EXPECT_EQ(firstLit(letterRow(100 + (2 * lineHeight()))), 160);
    EXPECT_EQ(firstLit(letterRow(100 + (3 * lineHeight()))), 160);
}

TEST_F(CMenuTest, WithoutATitleTheItemsAreDoubleSpaced) {
    int selected = 2;
    choose({"XX", "XX", "XX"}, selected);
    EXPECT_EQ(firstLit(letterRow(100)), 160);
    EXPECT_EQ(firstLit(letterRow(100 + lineHeight())), -1);
    EXPECT_EQ(firstLit(letterRow(100 + (2 * lineHeight()))), 160);
}

// With the CRT stream from its seed, the fifth faint copy lands two pixels up and two left.
TEST_F(CMenuTest, TheSelectedItemGlowsInTheTitleAnimationsFirstHalf) {
    int selected = 0;
    choose({"XX"}, selected);
    EXPECT_TRUE(lit(158, letterRow(98)));
}

// A game whose glow doesn't flicker draws the selected item steady throughout.
TEST_F(CMenuTest, WithoutFlickerTheSelectedItemIsSteadyInTheFirstHalfToo) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->item.glow.flicker = false;
    int selected = 0;
    choose({"XX"}, selected);
    EXPECT_FALSE(lit(158, letterRow(98)));
}

TEST_F(CMenuTest, AFontNoneLoadsIsFatal) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->item.font = "gothic";
    int selected = 0;
    EXPECT_THAT([&] { static_cast<void>(choose({"XX"}, selected)); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("No font gothic is loaded")));
}

TEST_F(CMenuTest, InTheSecondHalfTheSelectedItemIsSteadyAndBrighter) {
    menu_.getMoon().update(2.5F);
    int selected = 0;
    choose({"XX", "XX"}, selected);
    EXPECT_FALSE(lit(158, letterRow(98)));
    EXPECT_GT(screen_.pixel(160, letterRow(100)) & 0xffU,
              screen_.pixel(160, letterRow(100 + (2 * lineHeight()))) & 0xffU);
}

// The trademark sign is past the printable range the fonts drop.
TEST_F(CMenuTest, TheFooterCarriesTheCopyrightTheTrademarkAndTheBuild) {
    int selected = 0;
    choose({"XX"}, selected);
    constexpr std::string_view copyright = "Nocturne 1999 Terminal Reality Inc.  Patent Pending.";
    const int bottom = kHeight - 1 - smallFont().getTextHeight(copyright);
    EXPECT_EQ(firstLit(letterRow(bottom)), 4);
    EXPECT_TRUE(lit(518, 99));
    EXPECT_TRUE(lit(kWidth - 1 - smallFont().getTextWidth(copyright), letterRow(bottom)));
}

// The image stretched over the whole of a wide screen, its text centred on it.
TEST_F(CWideMenuTest, CalibrationFillsAWideFrontEnd) {
    // Across the middle row at the screen's edges, and where the title starts, at each step.
    std::vector<std::vector<std::uint32_t>> edges;
    std::vector<int> title_lefts;
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(5).WillRepeatedly([&](auto &) {
        const int row = kHeight / 2;
        edges.push_back({screen_.pixel(0, row), screen_.pixel(kWideWidth - 1, row)});
        title_lefts.push_back(firstTextPixel(letterRow(2 * lineHeight())));
        return 'a';
    });
    menu_.showCalibrationTest();
    EXPECT_THAT(edges, ::testing::Each(std::vector<std::uint32_t>{kImage, kImage}));
    EXPECT_THAT(title_lefts, ::testing::Each(centredLeft(7)));
}

// A stretch whole one way and not the other, mixed, still reaches every corner.
TEST_F(CTallMenuTest, CalibrationFillsAScreenStretchedUnevenly) {
    std::vector<std::vector<std::uint32_t>> corners;
    EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(5).WillRepeatedly([&](auto &) {
        corners.push_back({screen_.pixel(0, 0), screen_.pixel(kTallWidth - 1, 0),
                           screen_.pixel(0, kTallHeight - 1),
                           screen_.pixel(kTallWidth - 1, kTallHeight - 1)});
        return 'a';
    });
    menu_.showCalibrationTest();
    EXPECT_THAT(corners, ::testing::Each(std::vector<std::uint32_t>(4, kImage)));
}

TEST_F(CWideMenuTest, TheItemsAndTheTrademarkMoveWithTheLayout) {
    int selected = 2;
    choose({"XX", "XX", "XX"}, selected, "XXX");
    EXPECT_EQ(firstLit(letterRow(100)), kLeft + 160);
    EXPECT_EQ(firstLit(letterRow(100 + (2 * lineHeight()))), kLeft + 160);
    EXPECT_TRUE(lit(kLeft + 518, 99));
    EXPECT_FALSE(lit(518, 99));
}

// The copyright keeps to the screen's corner and the build's line to the left edge.
TEST_F(CWideMenuTest, TheFooterKeepsToTheScreensCorners) {
    int selected = 0;
    choose({"XX"}, selected);
    constexpr std::string_view copyright = "Nocturne 1999 Terminal Reality Inc.  Patent Pending.";
    const int bottom = kHeight - 1 - smallFont().getTextHeight(copyright);
    EXPECT_EQ(firstLit(letterRow(bottom)), 4);
    EXPECT_TRUE(lit(kWideWidth - 1 - smallFont().getTextWidth(copyright), letterRow(bottom)));
}

// The title backdrop's corner: the sky has no still picture, so it is the screen's.
TEST_F(CWideMenuTest, TheBuildsLineCanKeepToTheBackdropsCorner) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->footer.version.edge = engine::EFooterEdge::Backdrop;
    int selected = 0;
    choose({"XX"}, selected);
    const int bottom = kHeight - 1 - smallFont().getTextHeight("X");
    EXPECT_EQ(firstLit(letterRow(bottom)), 4);
}

// The layout's corner is the 4:3 picture's.
TEST_F(CWideMenuTest, TheBuildsLineCanKeepToTheLayoutsCorner) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->footer.version.edge = engine::EFooterEdge::Layout;
    int selected = 0;
    choose({"XX"}, selected);
    const int bottom = kHeight - 1 - smallFont().getTextHeight("X");
    EXPECT_EQ(firstLit(letterRow(bottom)), kLeft + 4);
}

TEST_F(CWideMenuTest, TheGlowMovesWithTheItem) {
    int selected = 0;
    choose({"XX"}, selected);
    EXPECT_TRUE(lit(kLeft + 158, letterRow(98)));
}

// The OS fonts measure any text as 30 by 9 here; they draw the copyright's OS font line, which
// alone carries the (c).
TEST_F(CMenuTest, WithOsTextTheCopyrightCarriesTheCopyrightSign) {
    std::vector<std::string> drawn;
    ON_CALL(os_fonts_, createOsFont(_, _)).WillByDefault([&drawn](std::string_view, int) {
        auto font = std::make_unique<NiceMock<platform::MockOsFont>>();
        ON_CALL(*font, measureText)
            .WillByDefault(Return(common::SExtent{.width = 30, .height = 9}));
        ON_CALL(*font, renderText).WillByDefault([&drawn](std::string_view text) {
            drawn.emplace_back(text);
            return platform::STextMask{};
        });
        return font;
    });
    fonts_.setOsFontChoice(EOsFontChoice::System);
    fonts_.initFonts();
    int selected = 0;
    choose({"XX"}, selected);
    EXPECT_THAT(drawn, ::testing::Contains(std::string(
                           "Nocturne (c) 1999 Terminal Reality Inc.  Patent Pending.")));
}

TEST_F(CMenuTest, MenusWithoutAPackagesLayoutAreFatal) {
    game_parts_.getContent().menu.reset();
    int selected = 0;
    EXPECT_THAT([&] { static_cast<void>(choose({"XX"}, selected)); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("No package gives the menus' layout")));
}

// A game's menus put their items where its packages say.
TEST_F(CMenuTest, TheItemsStartAtThePackagesLeftEdge) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->left = 300;
    int selected = 1;
    choose({"XX", "XX"}, selected);
    EXPECT_EQ(firstLit(letterRow(100)), 300);
}

// As a long device name makes one beside a menu on the right: it ends in "..." short of the edge,
// where whole it would run off.
TEST_F(CMenuTest, AnItemTooWideForTheRoomToTheRightIsShortened) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->left = 560;
    int selected = 1;
    choose({std::string(200, 'X'), "XX"}, selected);
    const int row = letterRow(100);
    EXPECT_EQ(firstLit(row), 560);
    EXPECT_LT(lastLit(row), kWidth - 1);
    EXPECT_GT(lastLit(row), 600);
}

// Words and spaces, shortened where a space falls before the dots.
[[nodiscard]] std::string spacedItem() {
    std::string spaced;
    for (int i = 0; i < 100; ++i) {
        spaced += "X ";
    }
    return spaced;
}

// Shortened at a space, the space goes before the dots, so it still ends short of the edge.
TEST_F(CMenuTest, AShortenedItemDropsTheSpaceBeforeItsDots) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->left = 560;
    int selected = 1;
    choose({spacedItem(), "XX"}, selected);
    EXPECT_LT(lastLit(letterRow(100)), kWidth - 1);
}

// With no room even for the dots, the dots alone are drawn.
TEST_F(CMenuTest, NoRoomLeavesTheDotsAlone) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->left = 638;
    int selected = 1;
    choose({spacedItem(), "XX"}, selected);
    EXPECT_EQ(firstLit(letterRow(100)), 638);
}

TEST_F(CMenuTest, AnItemThatFitsIsDrawnWhole) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->left = 560;
    int whole = 1;
    choose({"XX", "XX"}, whole);
    const int fitting = lastLit(letterRow(100));
    EXPECT_GT(fitting, 560);
    EXPECT_LT(fitting, 600);
}

// BW2's: each line about the layout's middle, the title too.
TEST_F(CMenuTest, CentredMenusCentreEachLine) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->align = engine::EMenuAlign::Centre;
    menu->item.glow.flicker = false;
    int selected = 1;
    choose({"XX", "XXXXXX"}, selected, "XXXX");
    EXPECT_EQ(firstLit(letterRow(100)), (kWidth - smallFont().getTextWidth("XXXX")) / 2);
    const int first_item = 100 + (menu->title.gap_lines * lineHeight());
    EXPECT_EQ(firstLit(letterRow(first_item)), (kWidth - smallFont().getTextWidth("XX")) / 2);
    EXPECT_EQ(firstLit(letterRow(first_item + lineHeight())),
              (kWidth - smallFont().getTextWidth("XXXXXX")) / 2);
}

// BW3's main menu: each line at its own point; one past the last follows it; a titled list keeps
// to the layout's left.
TEST_F(CMenuTest, AListWithoutATitlePutsEachLineAtItsPoint) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->item.glow.flicker = false;
    menu->item.untitled_positions = {{.x = 300, .y = 120}, {.x = 200, .y = 200}};
    int selected = 0;
    choose({"XX", "XX", "XX"}, selected);
    EXPECT_EQ(firstLit(letterRow(120)), 300);
    EXPECT_EQ(firstLit(letterRow(200)), 200);
    EXPECT_EQ(firstLit(letterRow(200 + (menu->item.spacing_untitled * lineHeight()))), 160);
}

// BW3's: each line's middle on the point.
TEST_F(CMenuTest, ACentredPointCentresItsLine) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->item.glow.flicker = false;
    menu->item.untitled_positions = {{.x = 320, .y = 120, .centred = true},
                                     {.x = 320, .y = 200, .centred = true}};
    int selected = 0;
    choose({"XX", "XXXXXX"}, selected);
    EXPECT_EQ(firstLit(letterRow(120)), 320 - (smallFont().getTextWidth("XX") / 2));
    EXPECT_EQ(firstLit(letterRow(200)), 320 - (smallFont().getTextWidth("XXXXXX") / 2));
}

TEST_F(CMenuTest, ATitledListTakesNoPoints) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->item.glow.flicker = false;
    menu->item.untitled_positions = {{.x = 300, .y = 120}};
    int selected = 0;
    choose({"XX"}, selected, "XXX");
    EXPECT_EQ(firstLit(letterRow(100)), 160);
    EXPECT_EQ(firstLit(letterRow(100 + (menu->title.gap_lines * lineHeight()))), 160);
}

// BW3's: a list without a title takes a font of its own, a titled one the items' font, and a
// title can have its own too; each is looked for as the list draws.
TEST_F(CMenuTest, TheUntitledListAndTheTitleCanTakeFontsOfTheirOwn) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->item.untitled_font = "gothic";
    int selected = 0;
    EXPECT_THAT([&] { static_cast<void>(choose({"XX"}, selected)); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("No font gothic is loaded")));
    EXPECT_NO_THROW(static_cast<void>(choose({"XX"}, selected, "XX")));
    menu->title.font = "script";
    EXPECT_THAT([&] { static_cast<void>(choose({"XX"}, selected, "XX")); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("No font script is loaded")));
}

// A copy one row down makes every line reach a row further.
TEST_F(CMenuTest, ALinesDropCopyIsDrawnUnderIt) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->item.glow.flicker = false;
    const auto lowest = [this] {
        for (int y = 100 + lineHeight(); y >= 100; --y) {
            if (firstLit(y) >= 0) {
                return y;
            }
        }
        return -1;
    };
    int selected = 1;
    choose({"XX", "XX"}, selected);
    const int without = lowest();
    menu->item.drop = engine::SMenuDrop{.x = 0, .y = 1, .colour = 4};
    choose({"XX", "XX"}, selected);
    EXPECT_EQ(lowest(), without + 1);
}

// BW2 drew its "1.2" there.
TEST_F(CMenuTest, TheBuildsLineCanBeInTheTopRight) {
    std::optional<engine::SMenuLayout> &menu = game_parts_.getContent().menu;
    ASSERT_TRUE(menu.has_value());
    menu->footer.version = {.corner = engine::EFooterCorner::TopRight,
                            .edge = engine::EFooterEdge::Layout,
                            .x = 0,
                            .y = 0};
    int selected = 0;
    choose({"XX"}, selected);
    EXPECT_EQ(firstLit(letterRow(0)), kWidth - smallFont().getTextWidth("X"));
    const int bottom = kHeight - 1 - smallFont().getTextHeight("X");
    EXPECT_NE(firstLit(letterRow(bottom)), 4);
}

// BW1's and BW3's end at 619 on the layout.
TEST_F(CMenuTest, TheCopyrightIsPlacedFromItsCorner) {
    engine::SGameContent &content = game_parts_.getContent();
    content.copyright = engine::SCopyright{.bitmap_font = "XX", .os_font = "XX"};
    ASSERT_TRUE(content.menu.has_value());
    content.menu->footer.copyright = {.corner = engine::EFooterCorner::BottomRight,
                                      .edge = engine::EFooterEdge::Layout,
                                      .x = 21,
                                      .y = 1};
    int selected = 0;
    choose({"XX"}, selected);
    const int bottom = kHeight - 1 - smallFont().getTextHeight("XX");
    EXPECT_EQ(firstLit(letterRow(bottom)), 4);
    EXPECT_EQ(lastLit(letterRow(bottom)) < 619, true);
    EXPECT_GT(lastLit(letterRow(bottom)), 600);
}

TEST_F(CMenuTest, WithoutACopyrightOrTrademarkOnlyTheBuildIsInTheFooter) {
    engine::SGameContent &content = game_parts_.getContent();
    content.copyright.reset();
    ASSERT_TRUE(content.menu.has_value());
    content.menu->trademark.reset();
    int selected = 0;
    choose({"XX"}, selected);
    EXPECT_FALSE(lit(518, 99));
    // The build's line, "X", on its own row.
    const int bottom = kHeight - 1 - smallFont().getTextHeight("X");
    EXPECT_EQ(firstLit(letterRow(bottom)), 4);
    EXPECT_FALSE(lit(kWidth - 2, letterRow(bottom)));
}

} // namespace
} // namespace nocturne::core
