#pragma once

#include "common/fwd.h"
#include "core/frontend.h"
#include "core/fwd.h"
#include "core/game/keychord.h"
#include "core/game/keynames.h"
#include "core/moon/moon.h"
#include "engine/fwd.h"
#include "platform/fwd.h"
#include "platform/mrgltexturebasic.h"
#include "shape/fwd.h"
#include "sound/fwd.h"
#include "support/fwd.h"

#include <array>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace nocturne::core {

// What the menu screens draw with, read keys from and play their music through.
struct SMenuOwners {
    const engine::CDosIo &dosio;
    engine::IScreenDevice &screen;
    engine::CSpecial &special;
    engine::C2d &two_d;
    engine::C3d &three_d;
    engine::IRawInput &raw_input;
    engine::CMenuInput &menu_input;
    // For its buttons' labels and its tuning.
    engine::CGamepadInput &gamepad;
    CDFont &fonts;
    const support::CNewMsg &messages;
    // The packages' content: where the lists go, and the copyright.
    const engine::SGameContent &content;
    engine::CDemonRenderer &renderer;
    CDemonSet &set;
    CGame &game;
    CActor &actor;
    common::CWatcomRandom &crt_random;
    engine::CTexture &textures;
    CSound &sound;
    sound::CSndMain &sound_main;
    platform::IDisplay &display;
    shape::CEditorTools &editor_tools;
    // Where Options saves the settings as it closes.
    engine::CIni &ini;
    const SIniDataOwners &ini_owners;
    const shape::SPickListOwners &pick_list;
    // The line naming this build, drawn at the foot of every menu.
    std::string_view build_version;
    CAttractMovies &attract_movies;
    // Plays directory\filename to its end, as startup's play_movie does.
    std::function<bool(std::string_view, std::string_view)> play_movie;
    // START's chapter select, which plays the mission chosen.
    std::function<void(EChapterSelectMode)> show_chapter_select;
    // The saves CONTINUE resumes the newest of.
    const CSaveSlots &save_slots;
    // LOAD's and CONTINUE's load, which plays the save given, or with none asks for one.
    std::function<void(std::optional<std::string_view>)> load_game;
};

// The menu screens' state: the moon behind them, and what the last menu frame read from the keys.
class CMenu {
public:
    explicit CMenu(const SMenuOwners &owners);

    int calibrateGamepad();
    // Four steps for setting the monitor up over art/brightness, then a last screen, each shown
    // until a key is typed.
    void showCalibrationTest();
    // Options over the moon until Cancel, then the settings saved. From a mission's pause menu,
    // initialize_systems is set and the menu's music and moon run only while it is up; from the
    // main menu both are running already.
    void showOptionsScreen(int initialize_systems);
    // The main menu over the moon, with its music, until QUIT, Cancel or the window closing: 99.
    // A window under 480 rows shows nothing: 1.
    int showMainGameMenu();
    // The name a binding shows: the mouse's and the joystick's by what they are, the keys by
    // getKeyName.
    [[nodiscard]] std::string getKeyDisplayName(engine::EInputCodeType key_code) const;
    // Its modifiers, then its code's name: Ctrl+M.
    [[nodiscard]] std::string getChordDisplayName(const SKeyChord &chord) const;
    // Whether the game's control type has the device behind the code: the keyboard alone, or
    // with the mouse, or with the joystick.
    [[nodiscard]] bool isKeyCodeValidForMode(engine::EInputCodeType key_code) const;
    // Each action with what it is bound to, Restore defaults first and Hotkeys last. An action
    // opens a list of its codes and Add binding, where Delete removes one. Leaving puts the
    // defaults back if any code doesn't suit the control type.
    void configureCustomKeyBindings();
    // Draws the items down the left of the screen under the title, the selected one glowing,
    // with the copyright and the build's line, then moves the selection up and down. Confirm
    // chooses the selected item, and so do left and right on one whose text has a colon; the
    // result is the item chosen, or -1.
    int renderMenuAndGetChoice(std::span<const std::string> items, int &selected_index,
                               int y_position, std::optional<std::string_view> title);

    // Draws the page over the moon each frame and passes it the presses, until it leaves.
    void runPage(CMenuPage &page);
    // Whether Cancel was pressed, taking the press, or the window is closing.
    [[nodiscard]] bool takeMenuCancel();
    // Sound Options' backdrop: a bar of flame up from the foot of the screen for each band of
    // what plays, the left channel's on the left.
    void drawAudioSpectrum();
    // A bar from 0.25 to 4 across a window, set by the pointer's x or the left and right
    // actions; Confirm or a click keeps it, Cancel leaves the setting as it was.
    void adjustMouseSensitivity(int &sensitivity_value, std::string_view window_title);

    [[nodiscard]] CMoon &getMoon();
    // Whether the last menu frame moved the selection.
    [[nodiscard]] bool getMenuInputHappened() const;
    // Whether the last choice was left rather than right on an item with a colon.
    [[nodiscard]] bool getMenuLeftRightPressed() const;
    // Whether Options is up over a mission's pause, where the mission owns the screen's mode.
    [[nodiscard]] bool getInMission() const;
    // The packages' menus; without them, fatal.
    [[nodiscard]] const engine::SMenuLayout &getMenuLayout() const;
    // The game has the puzzle and combat difficulty, BW1's alone.
    [[nodiscard]] bool hasDifficultyOptions() const;
    // The game's text for a label id.
    [[nodiscard]] std::string label(std::string_view id) const;

private:
    class CMainMenuPage;
    class CSubmenuPage;
    class COptionsPage;

    // What the keys held make: nothing held, keys held that make no chord, or a chord.
    struct SHeldKeys {
        bool any = false;
        std::optional<SKeyChord> chord;
    };

    void showGameplayOptions();
    void configureGraphicsOptions();
    void configureDisplayOptions();
    void configureSoundOptions();
    void configureCustomKeys();
    // The hotkeys as Customize Keys lists the play actions, the developers' in developer mode.
    void configureHotkeyBindings();
    // The game's buttons under a bindings list, as BW's Select and Close; Nocturne's has none.
    void setBindingButtons(shape::CPickList &list) const;
    // An action's chords' names, or (none).
    [[nodiscard]] std::string getBindingNames(EGameAction action) const;
    [[nodiscard]] SKeyNameOwners getKeyNameOwners() const;
    // The codes of one action, as a list with Add binding after them, until Cancel.
    void editActionBindings(EGameAction action, std::string_view label);
    // The chord next pressed, taken as every key is let go, after any held are let go first;
    // nothing for Escape while they are, or for the window closing.
    [[nodiscard]] std::optional<SKeyChord> captureChord(std::string_view label);
    // One key that isn't a modifier makes a chord with the modifiers held with it; with none, a
    // modifier key held alone is a chord by itself. Two keys that aren't modifiers make none.
    [[nodiscard]] SHeldKeys readHeldKeys() const;
    // The defaults back, with an error, if any code doesn't suit the control type.
    void validateBindings();
    // Twice half_width wide on x_center, rising from y_top to twice height_half above it, in
    // flame frame `frame`.
    struct SAudioSpectrumBar {
        int x_center = 0;
        int half_width = 0;
        int height_half = 0;
        int frame = 0;
    };
    void renderAudioSpectrumBar(const SAudioSpectrumBar &bar, int y_top, int alpha);
    // The flame frame a bar at layout column `column` shows now.
    [[nodiscard]] int getAudioSpectrumFrame(int column) const;
    // PLAY's Continue, Start and Load.
    void showPlayMenu();
    // The game played away from the menu: the moon and the music stop, and start again once it
    // is back.
    void leaveMenuFor(const std::function<void()> &play);
    // CONTINUE's save, the newest; an error box when there is none.
    void continueGame();
    [[nodiscard]] EChapterSelectMode getChapterSelectMode() const;
    // MULTIPLAYER's Host and Join.
    void showMultiplayerMenu();
    // An untitled page of the localized items from the main menu's top: the item chosen, or
    // nothing for Cancel.
    [[nodiscard]] std::optional<int> showSubmenu(std::span<const std::string_view> items);
    // The title backdrop, moved on first when animate.
    void drawMenuBackdrop(bool animate);
    // `top`, raised where `rows` lines of the items' font would run off the layout's 480 rows,
    // and never above them.
    [[nodiscard]] int fitMenuTop(int top, int rows) const;
    void showCalibrationTestPattern(engine::CAlphaBitmap &bitmap, std::string_view message_text);
    // The selected item: five faint copies jittered about it, then the item over them.
    // The 640x480 layout as this screen shows it.
    [[nodiscard]] SFrontEndLayout getScreenLayout() const;
    void drawGlowingItem(engine::CBitFont &font, std::string_view item, int left, int y);
    [[nodiscard]] int getLineLeft(const engine::CBitFont &font, std::string_view text) const;
    void drawFooterLine(engine::CBitFont &font, std::string_view text,
                        const engine::SFooterPlace &place);
    void drawMenuLine(engine::CBitFont &font, std::string_view text, int left, int y, int colour,
                      int shadow, const std::optional<engine::SMenuDrop> &drop);
    [[nodiscard]] std::string_view getCopyright() const;
    void drawFooter();
    // The choice the menu actions make this frame, or -1.
    int readMenuActions(std::span<const std::string> items, int &selected_index);

    SMenuOwners owners_;
    CMoon moon_;
    bool menu_input_happened_ = false;
    bool menu_left_right_pressed_ = false;
    bool in_mission_ = false;
    // Which flame frame the bars show, in 16.16.
    int audio_visualization_counter_ = 0;
    // The menus' spectrum frames, made as the bars are first drawn.
    std::vector<platform::SMRGLTextureBasic> audio_spectrum_textures_;
};

} // namespace nocturne::core
