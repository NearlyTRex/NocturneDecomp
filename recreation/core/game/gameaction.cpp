#include "core/game/gameaction.h"

#include "common/error/error.h"

#include <array>
#include <cctype>
#include <cstddef>
#include <format>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using engine::EInputCodeType;

// The table's alone, made as it is compiled.
consteval SKeyChord key(EInputCodeType code) {
    return {.code = code};
}

consteval SKeyChord ctrl(EInputCodeType code) {
    return {.code = code, .control = true};
}

consteval SKeyChord alt(EInputCodeType code) {
    return {.code = code, .alt = true};
}

// The play actions' defaults are each game's, by control mode. The hotkeys' are processHotkeys',
// the same in every control mode; motion debug, which the original left to anyone, is a
// developer's. Rows are in EGameAction order.
constexpr std::array<SGameActionInfo, kGameActionCount> kGameActions = {{
    {.ini_key = "keyWalk"},
    {.ini_key = "keyBackup"},
    {.ini_key = "keyRun"},
    {.ini_key = "keyStrafe"},
    {.ini_key = "keyStrafeLeft"},
    {.ini_key = "keyStrafeRight"},
    {.ini_key = "keyRight"},
    {.ini_key = "keyLeft"},
    {.ini_key = "keyFire"},
    {.ini_key = "keyUseItem"},
    {.ini_key = "keyLight"},
    {.ini_key = "keyInfrared"},
    {.ini_key = "keyDraw"},
    {.ini_key = "keyJump"},
    {.ini_key = "keyPointUp"},
    {.ini_key = "keyPointDown"},
    {.ini_key = "keyWeapon1"},
    {.ini_key = "keyWeapon2"},
    {.ini_key = "keyWeapon3"},
    {.ini_key = "keyWeapon4"},
    {.ini_key = "keyWeapon5"},
    {.ini_key = "keyNextWeapon"},
    {.ini_key = "keyPrevWeapon"},
    {.ini_key = "keyNextItem"},
    {.ini_key = "keyPrevItem"},
    {.ini_key = "keyItemDesc"},
    {.ini_key = "keyNextAmmo"},
    {.ini_key = "keyMap"},
    {.ini_key = "keyCompass"},
    {.ini_key = "keyFieldNotes"},
    {.ini_key = "keyQuickTurn"},
    {.ini_key = "keySPS"},
    {.ini_key = "keyDrop"},
    {.ini_key = "keyAction"},
    {.ini_key = "keyVoodooDoll"},
    {.ini_key = "keyViewUp"},
    {.ini_key = "keyViewDown"},
    {.ini_key = "keyMute",
     .keyboard = key(EInputCodeType::DIK_F5),
     .also = ctrl(EInputCodeType::DIK_M)},
    {.ini_key = "keySaveGame",
     .keyboard = ctrl(EInputCodeType::DIK_S),
     .also = key(EInputCodeType::DIK_F2)},
    {.ini_key = "keyLoadGame", .keyboard = key(EInputCodeType::DIK_F3)},
    {.ini_key = "keyQuickSave", .keyboard = key(EInputCodeType::DIK_F6)},
    {.ini_key = "keyQuickLoad", .keyboard = key(EInputCodeType::DIK_F9)},
    {.ini_key = "keyKeysHelp", .keyboard = key(EInputCodeType::DIK_F1)},
    {.ini_key = "keyGammaDown", .keyboard = key(EInputCodeType::DIK_F11)},
    {.ini_key = "keyGammaUp", .keyboard = key(EInputCodeType::DIK_F12)},
    {.ini_key = "keyMotionDebug", .keyboard = alt(EInputCodeType::DIK_M), .developer = true},
    {.ini_key = "keyEditMode", .keyboard = ctrl(EInputCodeType::DIK_E), .developer = true},
    {.ini_key = "keyPause", .keyboard = ctrl(EInputCodeType::DIK_Y), .developer = true},
    {.ini_key = "keyCameraDebug", .keyboard = ctrl(EInputCodeType::DIK_Z), .developer = true},
    {.ini_key = "keyScriptView", .keyboard = ctrl(EInputCodeType::DIK_W), .developer = true},
    {.ini_key = "keyDebugDisplay", .keyboard = ctrl(EInputCodeType::DIK_V), .developer = true},
    {.ini_key = "keyConsole", .keyboard = key(EInputCodeType::DIK_TAB), .developer = true},
    // processFrame's own key, which the original read there and only for its developers.
    {.ini_key = "keyScreenshot", .keyboard = key(EInputCodeType::DIK_F4)},
    // CPerfOverlay's own key.
    {.ini_key = "keyPerfStats", .keyboard = key(EInputCodeType::DIK_F7)},
    // Its saved key keeps the name it was first given, so the binding players have kept still
    // loads.
    {.ini_key = "keyCameraToggle", .keyboard = ctrl(EInputCodeType::DIK_H), .developer = true},
    {.ini_key = "keyAmbientUp", .keyboard = alt(EInputCodeType::DIK_A), .developer = true},
    {.ini_key = "keyAmbientDown",
     .keyboard = {.code = EInputCodeType::DIK_A, .alt = true, .shift = true},
     .developer = true},
    {.ini_key = "keyNextCamera",
     .keyboard = key(EInputCodeType::DIK_C),
     .context = EActionContext::EditMode,
     .developer = true},
    {.ini_key = "keyPrevCamera",
     .keyboard = {.code = EInputCodeType::DIK_C, .shift = true},
     .context = EActionContext::EditMode,
     .developer = true},
    {.ini_key = "keyScriptRun",
     .keyboard = key(EInputCodeType::DIK_F5),
     .context = EActionContext::ScriptDebug,
     .developer = true},
    {.ini_key = "keyScriptResume",
     .keyboard = key(EInputCodeType::DIK_F10),
     .context = EActionContext::ScriptDebug,
     .developer = true},
    {.ini_key = "keyScriptResetDialog",
     .keyboard = key(EInputCodeType::DIK_F9),
     .context = EActionContext::ScriptDebug,
     .developer = true},
}};

constexpr std::string_view kIniKeyPrefix = "key";

constexpr auto kHotkeyLabels = std::to_array<SActionLabel>({
    {.action = EGameAction::Mute, .label = "hotkey_mute"},
    {.action = EGameAction::SaveGame, .label = "hotkey_save_game"},
    {.action = EGameAction::LoadGame, .label = "hotkey_load_game"},
    {.action = EGameAction::QuickSave, .label = "hotkey_quick_save"},
    {.action = EGameAction::QuickLoad, .label = "hotkey_quick_load"},
    {.action = EGameAction::KeysHelp, .label = "hotkey_keys_help"},
    {.action = EGameAction::GammaDown, .label = "hotkey_gamma_down"},
    {.action = EGameAction::GammaUp, .label = "hotkey_gamma_up"},
    {.action = EGameAction::Screenshot, .label = "hotkey_screenshot"},
    {.action = EGameAction::PerfStats, .label = "hotkey_perf_stats"},
    {.action = EGameAction::MotionDebug, .label = "hotkey_motion_debug"},
    {.action = EGameAction::EditMode, .label = "hotkey_edit_mode"},
    {.action = EGameAction::Pause, .label = "hotkey_pause"},
    {.action = EGameAction::CameraDebug, .label = "hotkey_camera_debug"},
    {.action = EGameAction::ScriptView, .label = "hotkey_script_view"},
    {.action = EGameAction::DebugDisplay, .label = "hotkey_debug_display"},
    {.action = EGameAction::Console, .label = "hotkey_console"},
    {.action = EGameAction::SetLights, .label = "hotkey_set_lights"},
    {.action = EGameAction::AmbientUp, .label = "hotkey_ambient_up"},
    {.action = EGameAction::AmbientDown, .label = "hotkey_ambient_down"},
    {.action = EGameAction::NextCamera, .label = "hotkey_next_camera"},
    {.action = EGameAction::PrevCamera, .label = "hotkey_prev_camera"},
    {.action = EGameAction::ScriptRun, .label = "hotkey_script_run"},
    {.action = EGameAction::ScriptResume, .label = "hotkey_script_resume"},
    {.action = EGameAction::ScriptResetDialog, .label = "hotkey_script_reset_dialog"},
});
static_assert(kHotkeyLabels.size() == kGameActionCount - static_cast<std::size_t>(kFirstHotkey));

} // namespace

const SGameActionInfo &getGameActionInfo(EGameAction action) {
    return kGameActions.at(static_cast<std::size_t>(action));
}

std::span<const SActionLabel> getHotkeyLabels() {
    return kHotkeyLabels;
}

bool isHotkeyAction(EGameAction action) {
    return action >= kFirstHotkey;
}

std::string getGameActionId(EGameAction action) {
    const std::string_view name = getGameActionInfo(action).ini_key.substr(kIniKeyPrefix.size());
    // A run of capitals is one word: keySPS is sps.
    std::string id;
    bool after_capital = false;
    for (const char letter : name) {
        const bool capital = std::isupper(static_cast<unsigned char>(letter)) != 0;
        if (capital) {
            if (!id.empty() && !after_capital) {
                id += '_';
            }
            id += static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
        } else {
            id += letter;
        }
        after_capital = capital;
    }
    return id;
}

std::optional<EGameAction> findGameAction(std::string_view id) {
    for (std::size_t index = 0; index < kGameActionCount; ++index) {
        const auto action = static_cast<EGameAction>(index);
        if (getGameActionId(action) == id) {
            return action;
        }
    }
    return std::nullopt;
}

EGameAction requirePlayAction(std::string_view id, std::string_view where) {
    const std::optional<EGameAction> action = findGameAction(id);
    if (!action) {
        common::displayErrorAndQuit(std::format("{}: {} isn't an action", where, id));
    }
    if (isHotkeyAction(*action)) {
        common::displayErrorAndQuit(
            std::format("{}: {} is a hotkey, the same in every game", where, id));
    }
    return *action;
}

} // namespace nocturne::core
