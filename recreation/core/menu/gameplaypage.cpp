#include "core/menu/gameplaypage.h"

#include "core/dfont/dfont.h"
#include "core/game/game.h"
#include "core/menu/menu.h"
#include "engine/package/gamecontent.h"
#include "engine/screendevice.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

enum class EGameplayLine : std::uint8_t {
    AlwaysRun,
    Aiming,
    AutoHealth,
    Autosave,
    Automap,
    Subtitles,
    TextFont,
    MenuText,
    Rating,
    PuzzleDifficulty,
    CombatDifficulty,
};

// BW1's lines, a mode each: 0 normal, 1 hard. The labels' ids.
constexpr std::array<std::string_view, 2> kPuzzleDifficultyLabels{"gameplay_puzzle_normal",
                                                                  "gameplay_puzzle_hard"};
constexpr std::array<std::string_view, 2> kCombatDifficultyLabels{"gameplay_combat_normal",
                                                                  "gameplay_combat_hard"};
constexpr int kHardMode = 1;

// By EAimMode.
constexpr std::array<std::string_view, 3> kAimingLabels{
    "gameplay_aiming_auto", "gameplay_aiming_kindof_auto", "gameplay_aiming_manual"};
// By EOsFontChoice and EMenuFontChoice.
constexpr std::array<std::string_view, 3> kTextFontNames{
    "gameplay_text_font_auto", "gameplay_text_font_bitmap", "gameplay_text_font_system"};
constexpr std::array<std::string_view, 2> kMenuFontNames{"gameplay_menu_text_large",
                                                         "gameplay_menu_text_small"};
// A window this short keeps the font its dialogs have.
constexpr int kTallestFixedFontWindow = 240;

int toggle(int flag) {
    return flag == 0 ? 1 : 0;
}

// Any mode but hard shows, and is kept, as normal, as BW1's page left it.
std::size_t keepMode(int &mode) {
    if (mode != kHardMode) {
        mode = 0;
    }
    return static_cast<std::size_t>(mode);
}

void add(std::vector<SMenuLine> &lines, EGameplayLine line, std::string text) {
    lines.push_back({.id = std::to_underlying(line), .text = std::move(text)});
}

} // namespace

CGameplayPage::CGameplayPage(CMenu &menu, const SMenuOwners &owners)
    : CMenuPage(menu), owners_(owners) {}

std::optional<std::string> CGameplayPage::title() {
    return label("gameplay_title");
}

std::string_view CGameplayPage::getLayoutId() const {
    return "gameplay";
}

void CGameplayPage::build(std::vector<SMenuLine> &lines) {
    const CGame &game = owners_.game;
    add(lines, EGameplayLine::AlwaysRun,
        label(game.always_run != 0 ? "gameplay_always_run_on" : "gameplay_always_run_off"));
    add(lines, EGameplayLine::Aiming, label(kAimingLabels.at(std::to_underlying(game.aim_mode))));
    add(lines, EGameplayLine::AutoHealth,
        label(game.auto_use_health != 0 ? "gameplay_auto_health_on" : "gameplay_auto_health_off"));
    add(lines, EGameplayLine::Autosave,
        label(game.autosave != 0 ? "gameplay_autosave_on" : "gameplay_autosave_off"));
    if (owners_.content.automap) {
        add(lines, EGameplayLine::Automap,
            label(game.automap != 0 ? "gameplay_automap_on" : "gameplay_automap_off"));
    }
    add(lines, EGameplayLine::Subtitles,
        label(game.subtitle_mode != 0 ? "gameplay_subtitles_on" : "gameplay_subtitles_off"));
    add(lines, EGameplayLine::TextFont,
        label("gameplay_text_font") +
            label(kTextFontNames.at(std::to_underlying(owners_.fonts.getOsFontChoice()))));
    add(lines, EGameplayLine::MenuText,
        label("gameplay_menu_text") +
            label(kMenuFontNames.at(std::to_underlying(owners_.fonts.getMenuFontChoice()))));
    if (game.quimby_flag == 0) {
        add(lines, EGameplayLine::Rating,
            label(game.nudity_flag != 0 ? "gameplay_rating_mature" : "gameplay_rating_teen"));
    }
    if (getMenu().hasDifficultyOptions()) {
        add(lines, EGameplayLine::PuzzleDifficulty,
            label(kPuzzleDifficultyLabels.at(keepMode(owners_.game.puzzle_difficulty_mode))));
        add(lines, EGameplayLine::CombatDifficulty,
            label(kCombatDifficultyLabels.at(keepMode(owners_.game.combat_difficulty_mode))));
    }
}

EMenuOutcome CGameplayPage::choose(int id, EMenuStep step) {
    CGame &game = owners_.game;
    switch (static_cast<EGameplayLine>(id)) {
    case EGameplayLine::AlwaysRun:
        game.always_run = toggle(game.always_run);
        break;
    case EGameplayLine::Aiming:
        game.aim_mode = game.aim_mode == EAimMode::AIM_MODE_AUTO ? EAimMode::AIM_MODE_MANUAL
                                                                 : EAimMode::AIM_MODE_AUTO;
        break;
    case EGameplayLine::AutoHealth:
        game.auto_use_health = toggle(game.auto_use_health);
        break;
    case EGameplayLine::Autosave:
        game.autosave = toggle(game.autosave);
        break;
    case EGameplayLine::Automap:
        game.automap = toggle(game.automap);
        break;
    case EGameplayLine::Subtitles:
        game.subtitle_mode = toggle(game.subtitle_mode);
        break;
    case EGameplayLine::TextFont:
        owners_.fonts.setOsFontChoice(stepChoice<EOsFontChoice, kTextFontNames.size()>(
            owners_.fonts.getOsFontChoice(), step));
        break;
    case EGameplayLine::MenuText:
        stepMenuFont(step);
        break;
    // Either way, between normal and hard.
    case EGameplayLine::PuzzleDifficulty:
        game.puzzle_difficulty_mode = game.puzzle_difficulty_mode == kHardMode ? 0 : kHardMode;
        break;
    case EGameplayLine::CombatDifficulty:
        game.combat_difficulty_mode = game.combat_difficulty_mode == kHardMode ? 0 : kHardMode;
        break;
    default:
        swapRating();
        break;
    }
    return EMenuOutcome::Stay;
}

std::string CGameplayPage::label(std::string_view id) const {
    return getLabel(owners_.content, owners_.messages, id);
}

void CGameplayPage::stepMenuFont(EMenuStep step) {
    owners_.fonts.setMenuFontChoice(stepChoice<EMenuFontChoice, kMenuFontNames.size()>(
        owners_.fonts.getMenuFontChoice(), step));
    if (owners_.screen.getWindowHeight() > kTallestFixedFontWindow) {
        owners_.editor_tools.setEditorFont(owners_.fonts.getMenuFont());
    }
}

void CGameplayPage::swapRating() {
    CGame &game = owners_.game;
    const int mature = game.nudity_flag == 0 ? 1 : 0;
    game.nudity_flag = mature;
    game.blood_flag = mature;
    game.foul_language_flag = mature;
}

} // namespace nocturne::core
