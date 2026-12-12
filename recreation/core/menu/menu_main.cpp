#include "core/actor/actor.h"
#include "core/actor/notported.h"
#include "core/dfont/dfont.h"
#include "core/game/chapterselectmode.h"
#include "core/game/game.h"
#include "core/game/saveslots.h"
#include "core/menu/attractmovies.h"
#include "core/menu/menu.h"
#include "core/menu/menupage.h"
#include "core/sound/sound.h"
#include "engine/2d/2d.h"
#include "engine/gamepadinput.h"
#include "engine/menuinput.h"
#include "engine/package/gamecontent.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "engine/texture/texture.h"
#include "platform/display.h"
#include "shape/edittool/editortools.h"
#include "sound/sndmain/sndmain.h"
#include "support/newmsg/newmsg.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <format>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

constexpr int kQuitResult = 99;
constexpr int kWindowTooSmallResult = 1;
constexpr int kSmallestWindowHeight = 480;
// The largest game resolution the software renderer takes.
constexpr int kSoftwareGameWidth = 640;
constexpr int kSoftwareGameHeight = 480;

enum class EMainLine : std::uint8_t {
    Play,
    Multiplayer,
    Options,
    Quit,
};

constexpr std::array<std::pair<EMainLine, std::string_view>, 4> kMainLines{{
    {EMainLine::Play, "main_play"},
    {EMainLine::Multiplayer, "main_multiplayer"},
    {EMainLine::Options, "main_options"},
    {EMainLine::Quit, "main_quit"},
}};

// The labels' ids: each game's own words, "S T A R T" in Nocturne's, "START" in BW3's.
constexpr std::array<std::string_view, 3> kPlayItems{"play_continue", "play_start", "play_load"};
constexpr int kContinueItem = 0;
constexpr int kStartItem = 1;
constexpr int kLoadItem = 2;

constexpr std::array<std::string_view, 2> kMultiplayerItems{"multiplayer_host", "multiplayer_join"};
constexpr int kHostItem = 0;

} // namespace

// The front end's first screen. The window takes the game's resolution each frame, so one picked
// under Options applies on the way back.
class CMenu::CMainMenuPage final : public CMenuPage {
public:
    CMainMenuPage(CMenu &menu, const SMenuOwners &owners) : CMenuPage(menu), owners_(owners) {}

    void beginFrame() override {
        owners_.display.setWindowSize(owners_.game.game_pixx, owners_.game.game_pixy);
    }

    void build(std::vector<SMenuLine> &lines) override {
        for (const auto &[line, word] : kMainLines) {
            lines.push_back({.id = std::to_underlying(line), .text = getMenu().label(word)});
        }
    }

    // The first frame is shown black.
    void beforeSwap() override {
        if (first_frame_) {
            owners_.special.clearScreen();
        }
    }

    // QUIT, the last line, leaves at the end of the frame, after the hotkeys.
    EMenuOutcome choose(int id, EMenuStep /*step*/) override {
        switch (static_cast<EMainLine>(id)) {
        case EMainLine::Play:
            getMenu().showPlayMenu();
            break;
        case EMainLine::Multiplayer:
            getMenu().showMultiplayerMenu();
            break;
        case EMainLine::Options:
            getMenu().showOptionsScreen(0);
            owners_.two_d.clearInputAndWait();
            break;
        default:
            quit_ = true;
            break;
        }
        return EMenuOutcome::Stay;
    }

    // The music starts once the first frame is up. The pad's cancel quits nothing here, as B or
    // Start would quit the game with no question asked.
    EMenuOutcome endFrame() override {
        owners_.gamepad.withdrawMenuAction(engine::EMenuAction::Cancel);
        if (getMenu().takeMenuCancel()) {
            quit_ = true;
        }
        if (owners_.menu_input.takeMenuAction(engine::EMenuAction::ToggleMute)) {
            owners_.sound_main.setSoundMuted(!owners_.sound_main.isSoundMuted());
            owners_.sound.configure();
        }
        if (first_frame_) {
            first_frame_ = false;
            owners_.sound.configure();
            owners_.two_d.clearInputAndWait();
        }
        if (owners_.attract_movies.tick()) {
            playAttractMovie();
        }
        return quit_ ? EMenuOutcome::Leave : EMenuOutcome::Stay;
    }

private:
    // One of the menus' movies at random; starting the music again sets the wait for the next.
    void playAttractMovie() {
        const std::optional<engine::SMenuAttract> &attract = getMenu().getMenuLayout().attract;
        if (!attract) {
            return;
        }
        const auto count = static_cast<int>(attract->movies.size());
        const std::string &movie =
            attract->movies[static_cast<std::size_t>(owners_.actor.getRandomInt(1, count) - 1)];
        owners_.two_d.clearInputAndWait();
        owners_.sound.reset();
        owners_.attract_movies.pauseBeforeMovie();
        owners_.play_movie(attract->directory, movie);
        owners_.sound.configure();
    }

    const SMenuOwners &owners_;
    bool first_frame_ = true;
    bool quit_ = false;
};

// Chosen with a press of its item.
class CMenu::CSubmenuPage final : public CMenuPage {
public:
    CSubmenuPage(CMenu &menu, std::span<const std::string_view> items)
        : CMenuPage(menu), items_(items) {}

    void build(std::vector<SMenuLine> &lines) override {
        for (std::size_t i = 0; i < items_.size(); ++i) {
            lines.push_back({.id = static_cast<int>(i), .text = getMenu().label(items_[i])});
        }
    }

    EMenuOutcome choose(int id, EMenuStep /*step*/) override {
        chosen_ = id;
        return EMenuOutcome::Leave;
    }

    [[nodiscard]] std::optional<int> getChosen() const {
        return chosen_;
    }

private:
    std::span<const std::string_view> items_;
    std::optional<int> chosen_;
};

// The enhanced game's: PLAY, MULTIPLAYER, OPTIONS and QUIT, the dialogs in the Menu text font.
// PLAY's CONTINUE resumes the newest save, LOAD asks for one, and START opens the stories, each
// with the moon and music stopped until it is back. MULTIPLAYER's items quit until the screens
// they lead to are ported. Closing the window quits the menu as Cancel does, which retail's never
// looked for.
// deferred: loading the flame and blur bitmaps, with their readers
// deferred: hosting or joining from MULTIPLAYER, or with Ctrl+H or Ctrl+J, the music reset
//   around the session, with hostNetworkGame and joinNetworkGame
// deferred: the developer tools on Ctrl+D or Ctrl+L, with showDeveloperToolsMenu
// deferred: dropping a press of F with a control key held, with the game's hotkeys
// deferred: no QUIT, and Cancel quitting nothing, where the platform ends the app itself (the
//   decomp's NOCTURNE_PLATFORM_NO_QUIT), with a platform that does
// An attract movie, one of NOC1 to NOC4.AVI that nothing in the original plays, follows a pass of
// the music ending with the menu on screen, and the music then starts again.
// nocedit 0x00512f40
int CMenu::showMainGameMenu() {
    if (owners_.screen.getWindowHeight() < kSmallestWindowHeight) {
        return kWindowTooSmallResult;
    }
    owners_.editor_tools.setEditorFont(owners_.fonts.getMenuFont());
    if (!owners_.special.getUseDirect3D() && owners_.game.game_pixy > kSoftwareGameHeight) {
        owners_.game.game_pixy = kSoftwareGameHeight;
        owners_.game.game_pixx = kSoftwareGameWidth;
    }
    owners_.two_d.clearInputAndWait();
    owners_.textures.clearTextureCache();
    moon_.init();
    owners_.game.saveClockTime();
    CMainMenuPage page(*this, owners_);
    runPage(page);
    owners_.sound.reset();
    moon_.free();
    return kQuitResult;
}

void CMenu::showPlayMenu() {
    switch (showSubmenu(kPlayItems).value_or(-1)) {
    case kContinueItem:
        leaveMenuFor([this] { continueGame(); });
        break;
    case kStartItem:
        leaveMenuFor([this] { owners_.show_chapter_select(getChapterSelectMode()); });
        break;
    case kLoadItem:
        leaveMenuFor([this] { owners_.load_game(std::nullopt); });
        break;
    default:
        break;
    }
}

void CMenu::continueGame() {
    const std::optional<std::string> newest = owners_.save_slots.findNewestSave();
    if (!newest) {
        owners_.editor_tools.showError(owners_.messages.getLocalizedString("No files found"));
        return;
    }
    owners_.load_game(*newest);
}

void CMenu::leaveMenuFor(const std::function<void()> &play) {
    moon_.free();
    owners_.sound.reset();
    play();
    owners_.two_d.clearInputAndWait();
    owners_.textures.clearTextureCache();
    moon_.init();
    owners_.sound.configure();
}

// Ctrl+Shift for every story's chapters, Ctrl for the mission browser.
EChapterSelectMode CMenu::getChapterSelectMode() const {
    if (!owners_.menu_input.isModifierHeld(engine::EMenuModifier::Control)) {
        return EChapterSelectMode::kStories;
    }
    return owners_.menu_input.isModifierHeld(engine::EMenuModifier::Shift)
               ? EChapterSelectMode::kChapters
               : EChapterSelectMode::kMissionBrowser;
}

void CMenu::showMultiplayerMenu() {
    const std::optional<int> chosen = showSubmenu(kMultiplayerItems);
    if (chosen) {
        quitNotPorted("core", *chosen == kHostItem ? "hostNetworkGame" : "joinNetworkGame");
    }
    owners_.two_d.clearInputAndWait();
}

// The press that opened it may still be down.
std::optional<int> CMenu::showSubmenu(std::span<const std::string_view> items) {
    owners_.two_d.clearInputAndWait();
    CSubmenuPage page(*this, items);
    runPage(page);
    return page.getChosen();
}

std::string CMenu::label(std::string_view id) const {
    return getLabel(owners_.content, owners_.messages, id);
}

} // namespace nocturne::core
