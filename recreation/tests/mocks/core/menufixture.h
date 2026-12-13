#pragma once

#include "core/dfont/dfont.h"
#include "core/game/chapterselectmode.h"
#include "core/game/saveslots.h"
#include "core/inivar/inivar.h"
#include "core/menu/attractmovies.h"
#include "core/menu/menu.h"
#include "core/sound/sound.h"
#include "engine/console/console.h"
#include "engine/font/font.h"
#include "engine/ini/ini.h"
#include "engine/keys/inputcodetype.h"
#include "engine/keys/keys.h"
#include "engine/menuinput.h"
#include "engine/pod/pod.h"
#include "engine/rawinput.h"
#include "shape/edittool/edcontrols.h"
#include "shape/edittool/editortools.h"
#include "shape/edittool/picklist.h"
#include "shape/edittool/strlist.h"
#include "sound/sndmain/sndmain.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/core/menufontfiles.h"
#include "tests/mocks/core/moonfixture.h"
#include "tests/mocks/engine/shippedgamecontent.h"
#include "tests/mocks/platform/mockaudiodevice.h"
#include "tests/mocks/platform/mockclipboard.h"
#include "tests/mocks/platform/mockclock.h"
#include "tests/mocks/platform/mockdisplay.h"
#include "tests/mocks/platform/mockosfontfactory.h"
#include "tests/mocks/platform/mockwindow.h"
#include "tests/mocks/runawayguard.h"
#include "tests/mocks/sound/wavfile.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <format>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// The menus over the moon fixture, the main menu's music on disk and the sound output running.
// Each test presses keys as a frame is shown, for the next to read; past a limit of frames the
// test's process ends.
class CMenuFixture : public CMoonFixture {
protected:
    static constexpr int kFrameLimit = 20;
    static constexpr std::string_view kIniFile = ".\\system\\nocturne.ini";

    CMenuFixture() {
        using ::testing::Return;
        givenMenuFontFiles(given_file_);
        givenFile("msglist.txt", "; version\n0\n; use OS fonts\n0\n; font\n\"Arial\"\n");
        messages_.readMessageFile("msglist.txt");
        fonts_.initFonts();
        givenFile("sound\\splash-music-22.wav", sound::makeConstantWav(1000, 0));
        ON_CALL(raw_input_, getKeyboardState()).WillByDefault([this] {
            return std::span<std::uint8_t, engine::IRawInput::kInputCodeCount>(keyboard_);
        });
        ON_CALL(screen_, swapBuffers()).WillByDefault([this] {
            runaway_.countFrame();
            ++frames_;
            if (on_frame_) {
                on_frame_(frames_);
            }
        });
        ON_CALL(screen_, getColorTable32())
            .WillByDefault(Return(std::span<const std::uint32_t, 256>(color_table_)));
        ON_CALL(audio_device_, open).WillByDefault(Return(true));
        ON_CALL(attract_clock_, getCounterFrequency()).WillByDefault(Return(1000U));
        ON_CALL(attract_clock_, getCounter()).WillByDefault([this] { return now_ms_; });
        sound_.setMusicHandler(
            [this](float seconds) { attract_movies_.setMusicDuration(seconds); });
        sound_main_.initializeSoundDevice();
        ON_CALL(file_system_, readFile(kIniFile)).WillByDefault([this](std::string_view) {
            return std::optional(ini_text_);
        });
        ON_CALL(file_system_, writeFile(kIniFile, ::testing::_))
            .WillByDefault([this](std::string_view, std::string_view text) {
                ini_text_ = text;
                return true;
            });
    }

    void press(engine::EInputCodeType code) {
        keyboard_[static_cast<std::size_t>(code)] = 1;
    }

    bool recordMovie(std::string_view directory, std::string_view filename) {
        movies_.push_back(std::format("{}\\{}", directory, filename));
        return true;
    }

    // Whether anything is drawn anywhere on the screen.
    [[nodiscard]] bool anythingDrawn() const {
        return std::ranges::any_of(pixels_, [](std::uint32_t pixel) { return pixel != 0; });
    }

    std::array<std::uint8_t, engine::IRawInput::kInputCodeCount> keyboard_{};
    // Every colour white, so text shows wherever it is drawn.
    std::array<std::uint32_t, 256> color_table_ = [] {
        std::array<std::uint32_t, 256> table{};
        table.fill(0xffffffU);
        return table;
    }();
    int frames_ = 0;
    CRunawayGuard runaway_{kFrameLimit, "the menu didn't leave"};
    std::function<void(int)> on_frame_;
    engine::CKeys keys_{raw_input_, screen_};
    ::testing::NiceMock<platform::MockClock> wall_clock_;
    ::testing::NiceMock<platform::MockClipboard> clipboard_;
    ::testing::NiceMock<platform::MockDisplay> display_;
    ::testing::NiceMock<platform::MockWindow> window_;
    shape::CEditorTools editor_tools_{{.two_d = two_d_,
                                       .matrix = matrix_,
                                       .three_d = three_d_,
                                       .screen = screen_,
                                       .special = special_,
                                       .keys = keys_,
                                       .raw_input = raw_input_,
                                       .game_clock = clock_,
                                       .clock = wall_clock_,
                                       .clipboard = clipboard_,
                                       .content = engine::getShippedGameContent()}};
    engine::CFontColors colors_;
    ::testing::NiceMock<platform::MockOsFontFactory> os_fonts_;
    support::CNewMsg messages_{dosio_};
    CDFont fonts_{dosio_,    screen_,       two_d_,
                  three_d_,  colors_,       os_fonts_,
                  messages_, editor_tools_, engine::getShippedGameContent()};
    engine::CMenuInput menu_input_{keys_, game_parts_.getGamepad().input};
    ::testing::NiceMock<platform::MockAudioDevice> audio_device_;
    engine::CConsole console_{file_system_, 80, 50, 0, 0};
    sound::CSndMain sound_main_{dosio_, file_system_, audio_device_, console_,
                                [] { return std::tm{}; }};
    engine::CPod pod_{file_system_, dosio_};
    CSound sound_{{.sound_main = sound_main_,
                   .pod = pod_,
                   .file_system = file_system_,
                   .content = game_parts_.getContent(),
                   .crt_random = crt_random_,
                   .console = console_,
                   .room_size_at = [this](const common::CVector3f &position) {
                       return set_.getReverbPresetAtPosition(position);
                   }}};
    // What nocturne.ini holds, and what Options writes to it.
    std::string ini_text_ = "[Graphics]\r\n[Sound]\r\n[Control]\r\n[Debug]\r\n";
    engine::CIni ini_{file_system_};
    SIniDataOwners ini_owners_{.game = game_,
                               .sound_main = sound_main_,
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
                                  .clock = clock_,
                                  .editor_tools = editor_tools_}};
    // The attract movies' wall clock, in milliseconds; it stands still unless a test moves it.
    std::uint64_t now_ms_ = 0;
    ::testing::NiceMock<platform::MockClock> attract_clock_;
    CAttractMovies attract_movies_{attract_clock_};
    // Each movie the menu played, as directory\filename.
    std::vector<std::string> movies_;
    // Each chapter select START opened, and what a test does while one is open.
    std::vector<EChapterSelectMode> chapter_selects_;
    std::function<void()> on_chapter_select_;
    // Each load LOAD and CONTINUE asked for: the save named, or none for one asked for.
    std::vector<std::optional<std::string>> loads_;
    shape::CStrList::LocalTime local_time_ = [](std::time_t) { return std::tm{}; };
    CSaveSlots save_slots_{{.file_system = file_system_,
                            .dosio = dosio_,
                            .local_time = local_time_,
                            .messages = messages_,
                            .content = game_parts_.getContent()}};
    shape::SPickListOwners pick_list_owners_{.controls = controls_,
                                             .keys = keys_,
                                             .menu_input = menu_input_,
                                             .three_d = three_d_,
                                             .screen = screen_};
    SMenuOwners menu_owners_{.dosio = dosio_,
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
                             .textures = textures_,
                             .sound = sound_,
                             .sound_main = sound_main_,
                             .display = display_,
                             .editor_tools = editor_tools_,
                             .ini = ini_,
                             .ini_owners = ini_owners_,
                             .pick_list = pick_list_owners_,
                             .build_version = "X",
                             .attract_movies = attract_movies_,
                             .play_movie = std::bind_front(&CMenuFixture::recordMovie, this),
                             .show_chapter_select =
                                 [this](EChapterSelectMode mode) {
                                     chapter_selects_.push_back(mode);
                                     if (on_chapter_select_) {
                                         on_chapter_select_();
                                     }
                                 },
                             .save_slots = save_slots_,
                             .load_game =
                                 [this](std::optional<std::string_view> save_filename) {
                                     loads_.emplace_back(save_filename);
                                     if (on_chapter_select_) {
                                         on_chapter_select_();
                                     }
                                 }};
    CMenu menu_{menu_owners_};
};

} // namespace nocturne::core
