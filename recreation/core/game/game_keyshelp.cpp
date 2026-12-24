#include "core/dfont/dfont.h"
#include "core/frontend.h"
#include "core/game/controlbindings.h"
#include "core/game/game.h"
#include "core/game/gameaction.h"
#include "core/game/keynames.h"
#include "core/game/keyshelplayout.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/keys/inputcodetype.h"
#include "engine/package/gamecontent.h"
#include "engine/screendevice.h"
#include "support/newmsg/newmsg.h"

#include <array>
#include <format>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

constexpr int kFullAlpha = 0xffff;
// Palette index 7, with no shadow.
constexpr int kHelpColor = 7;

struct SHelpHotkey {
    EGameAction action;
    std::string_view label;
};

// The original's F1, F2, F3, F5, F6 and F9, and the F4, F11 and F12 it left out; Escape after
// them is the pause menu's own.
constexpr auto kHelpHotkeys = std::to_array<SHelpHotkey>({
    {.action = EGameAction::KeysHelp, .label = "keys_help_toggle"},
    {.action = EGameAction::SaveGame, .label = "keys_help_save"},
    {.action = EGameAction::LoadGame, .label = "keys_help_restore"},
    {.action = EGameAction::Screenshot, .label = "hotkey_screenshot"},
    {.action = EGameAction::Mute, .label = "keys_help_mute"},
    {.action = EGameAction::QuickSave, .label = "keys_help_quick_save"},
    {.action = EGameAction::QuickLoad, .label = "keys_help_quick_load"},
    {.action = EGameAction::GammaDown, .label = "hotkey_gamma_down"},
    {.action = EGameAction::GammaUp, .label = "hotkey_gamma_up"},
});

} // namespace

// The game's hotkeys, then its bindings rows, each "keys = what it does", down from the top left
// in columns a third of the screen apart, and in developer mode the developer's keys. The
// original named fixed keys and each action's one code, and left out F4, F11, F12 and every
// developer key; each line now names the action's chords as the bindings page does, under a
// heading for its kind, and the rows and their names are the game's. As the decomp's keys_help
// shim lays them out (NOCTURNE_AUTHENTIC_HOTKEYS), the title stands above the columns, a gap at a
// column's top is dropped, and the text is drawn at the screen's text scale, or the largest half
// below it at which every row fits inside its column, three columns at most. BW1's and BW3's help
// listed the rows in an order of its own.
// deferred: F7's frame rate overlay row, with the overlay and its key (NOCTURNE_AUTHENTIC_HOTKEYS)
// deferred: F8's logging row, with the logging switch and its key (NOCTURNE_AUTHENTIC_HOTKEYS)
// deferred: F10's cheat code row, with the cheat code entry (NOCTURNE_AUTHENTIC_HOTKEYS)
// deferred: the main menu's section, Ctrl+F's file manager and Ctrl+H's and Ctrl+J's network
//   games, with the front end's shortcuts (NOCTURNE_AUTHENTIC_HOTKEYS)
// deferred: the developer's debug view rows, Ctrl+P, Ctrl+L, Ctrl+N, Ctrl+U and Ctrl+O, and
//   Ctrl+R's raised event, with the debug view keys (NOCTURNE_AUTHENTIC_HOTKEYS)
// nocedit 0x004d89d0
// bw1 0x004ccc40
// bw2 0x004b3c50
// bw3 0x004b51e0
void CGame::showCustomizableKeys(const SGameSessionOwners &session) {
    owners_.three_d.setRenderAlpha(kFullAlpha);
    engine::CBitFont &font = *owners_.fonts.getThemeFont();
    const auto label = [&](std::string_view id) {
        return getLabel(owners_.content, session.messages, id);
    };
    const SKeyNameOwners names{.gamepad = owners_.gamepad, .messages = session.messages};
    std::vector<std::string> rows;
    const auto addBinding = [&](EGameAction action, std::string_view name) {
        rows.push_back(
            std::format("{} = {}", getBindingNames(names, controls.getBindings(action)), name));
    };
    rows.emplace_back();
    rows.push_back(label("keys_help_hotkeys"));
    for (const SHelpHotkey &hotkey : kHelpHotkeys) {
        addBinding(hotkey.action, label(hotkey.label));
    }
    rows.push_back(std::format("{} = {}",
                               getKeyDisplayName(names, engine::EInputCodeType::DIK_ESCAPE),
                               label("keys_help_pause")));
    rows.emplace_back();
    rows.push_back(label("keys_help_controls"));
    for (const engine::SBindingRowSpec &row : getControls().bindings) {
        const EGameAction action = requirePlayAction(row.action, "A keys help row");
        if (!isBindingRowShown(action)) {
            continue;
        }
        if (action == EGameAction::Run && always_run != 0) {
            addBinding(action, label("bindings_walk"));
        } else {
            addBinding(action, session.messages.getLocalizedString(row.help.value_or(row.label)));
        }
    }
    if (developer_mode) {
        rows.emplace_back();
        rows.push_back(label("keys_help_developer"));
        for (const SActionLabel &hotkey : getHotkeyLabels()) {
            if (getGameActionInfo(hotkey.action).developer) {
                addBinding(hotkey.action, label(hotkey.label));
            }
        }
    }
    const SKeysHelpLayout layout =
        fitKeysHelp(font, rows, owners_.screen.getWindowWidth(), owners_.screen.getWindowHeight());
    font.drawTextScaled(label("keys_help_title"), layout.left, layout.title, kHelpColor,
                        engine::CBitFont::kNoShadow, layout.scale);
    layOutKeysHelp(rows, layout, [&](const std::string &row, int x, int y) {
        font.drawTextScaled(row, x, y, kHelpColor, engine::CBitFont::kNoShadow, layout.scale);
    });
}

} // namespace nocturne::core
