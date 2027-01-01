#include "common/math/extendedfloat.h"
#include "core/dcamera/demoncamera.h"
#include "core/game/game.h"
#include "core/game/gameaction.h"
#include "core/game/keychord.h"
#include "core/game/letterbox.h"
#include "core/game/savefile.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "core/sound/sound.h"
#include "engine/dosio/dosio.h"
#include "engine/keys/keys.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "shape/edittool/editortools.h"
#include "sound/sndmain/sndmain.h"
#include "support/newmsg/newmsg.h"

#include <algorithm>
#include <cstddef>
#include <ctime>
#include <format>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using common::CExtendedFloat;

constexpr int kGammaStep = 0x400;
// 16.16 fixed point's one.
constexpr double kGammaOne = 65536.0;
constexpr float kGammaMessageSeconds = 1.0F;
// The script view needs a screen this tall, whose top this many lines show the scene.
constexpr int kScriptViewLeastHeight = 480;
constexpr float kAmbientStep = 0.02F;
// The camera's blend factor's units, 0xffff full.
constexpr double kBlendUnit = 1.0 / 65535.0;
// The quick save's file, without its extension, and how long its message shows.
constexpr std::string_view kQuickSaveStem = "quicksavedgame";
constexpr float kQuickSaveMessageSeconds = 2.0F;
// How long edit mode's message shows: the gamma message's.
constexpr float kEditModeMessageSeconds = kGammaMessageSeconds;

// The quick save written last, the game's own or an original game's; none without one.
std::optional<std::string> findQuickSave(const engine::CDosIo &dosio) {
    std::optional<std::string> newest;
    std::time_t newest_time = 0;
    for (const std::string_view extension : kSaveExtensions) {
        const std::string name = std::format("{}{}", kQuickSaveStem, extension);
        if (dosio.getFileSize(kSaveDirectory, name) < 0) {
            continue;
        }
        const std::time_t time = dosio.getFileTimestamp(kSaveDirectory, name);
        if (!newest || newest_time < time) {
            newest = name;
            newest_time = time;
        }
    }
    return newest;
}

// From where the camera's blend stands, for every camera, held between none and full.
void stepAmbientLight(const SGameSessionOwners &session, float step) {
    const CExtendedFloat sum =
        (CExtendedFloat(static_cast<double>(session.camera.getCoronaBlendFactor())) *
         CExtendedFloat(kBlendUnit)) +
        CExtendedFloat(static_cast<double>(step));
    float value = sum.toFloat();
    if (sum < CExtendedFloat(0.0)) {
        value = 0.0F;
    }
    value = std::min(value, 1.0F);
    const auto camera_count = static_cast<int>(session.set.getCameras().size());
    for (int index = 0; index < camera_count; ++index) {
        session.set.setCameraAmbientValue(index, value);
    }
}

} // namespace

// The original read fixed keys; each is now an action's. Muting goes as the main menu's does; the
// original shut the sound down and started it again. The light view leaves the camera the whole
// screen: the original shrank it to 240 lines for room beside it, laid out only for 640x480.
// deferred: the light view in a debug window of its own, the shadow maps in a grid, closing it
//   turning the view off (the decomp's debug_window, NOCTURNE_AUTHENTIC_DEBUG_WINDOW), with
//   CDemonSet::renderLightDebugView and a second platform window
// deferred: nothing while a modal dialog is up, with the pause menu's network dialogs
// Edit mode and its cameras are left alone while a cinematic skips. Edit mode says which way it
// went, and the camera debug and script view keys are a developer's, as in the enhanced game
// (the decomp's NOCTURNE_AUTHENTIC_HOTKEYS).
// F7's performance stats are taken as each frame is shown, by CPerfOverlay.
// deferred: F8's logging, kept in nocturne.ini, and a developer key
//   for each Debug page view (Alt+M motion, Ctrl+V director, Ctrl+P geometry, Ctrl+L collision,
//   Ctrl+N event, Ctrl+U memory, Ctrl+O sound) switching its line too, with the debug views and
//   the Debug page (the decomp's NOCTURNE_AUTHENTIC_HOTKEYS)
// deferred: the agreed skip polled (the decomp's net_skip.h nocturne_net_skip_poll,
//   NOCTURNE_AUTHENTIC_NETPLAY), with the host's and the client's skip votes
// deferred: the script's change of focus forgotten as edit mode ends, with the teleport
//   CDemonMission::process takes from setTeleportTarget
// deferred: the sound shut down as the game pauses and started again as it resumes, with
//   CSound::shutdown and CSound::init
// deferred: the motion debug drawing, with the renderOpaque of Biggs, the Succubus and the
//   Dracula brides
// deferred: F5 muting and quick load only outside script debug, with processCheatCodes' script
//   debug
// deferred: the debug display's virtual directors, its key left to a debug movie while one is
//   armed, with CDemonSet::renderVirtualDirectors
// Neither a save nor a quick save is offered under a letterbox, and the quick save's message shows
// whether it wrote or not. The original saved, or asked to load, on every frame F2, F3, F6 or F9
// was held. The quick save is in the recreation's format, and the quick load takes the newest one in
// either (the decomp's NOCTURNE_AUTHENTIC_SAVE_FORMAT).
// deferred: no load asked for in a network game (the decomp's NOCTURNE_AUTHENTIC_NETPLAY), with
//   CNetGame's sessions
// deferred: the script debug keys while not paused: running or stopping the script in the script
//   view, resuming it, and resetting its dialog, with CScript::resetDialogState
// nocedit 0x004dcee0
void CGame::processHotkeys(const SGameSessionOwners &session) {
    if (!skipping_cinematic) {
        processEditModeKeys(session);
    }
    if (developer_mode && takeAction(EGameAction::Pause)) {
        togglePause();
    }
    if (developer_mode && takeAction(EGameAction::Console)) {
        console_enabled = !console_enabled;
    }
    if (developer_mode && takeAction(EGameAction::CameraDebug)) {
        camera_debug = !camera_debug;
    }
    if (takeAction(EGameAction::Mute)) {
        owners_.sound_main.setSoundMuted(!owners_.sound_main.isSoundMuted());
        session.sound.configure();
    }
    if (takeAction(EGameAction::SaveGame) && letterbox_mode == ELetterbox::Off) {
        saveGame(session);
    }
    if (takeAction(EGameAction::LoadGame)) {
        promptLoadGame(session);
    }
    if (takeAction(EGameAction::QuickSave) && letterbox_mode == ELetterbox::Off &&
        saveGame(session, std::format("{}{}", kQuickSaveStem, kSaveExtension))) {
        displayMessage(session.messages.getLocalizedString("Quick Save"), kQuickSaveMessageSeconds);
    }
    if (takeAction(EGameAction::QuickLoad)) {
        askQuickLoad(session);
    }
    if (takeAction(EGameAction::KeysHelp)) {
        show_customizable_keys = !show_customizable_keys;
    }
    const int height = owners_.screen.getWindowHeight();
    if (developer_mode && takeAction(EGameAction::ScriptView) && height >= kScriptViewLeastHeight) {
        script_view = !script_view;
    }
    if (takeAction(EGameAction::GammaDown)) {
        stepGamma(session, -kGammaStep);
    }
    if (takeAction(EGameAction::GammaUp)) {
        stepGamma(session, kGammaStep);
    }
    if (developer_mode && takeAction(EGameAction::SetLights)) {
        session.set.toggleLights();
    }
    if (developer_mode && takeAction(EGameAction::AmbientDown)) {
        stepAmbientLight(session, -kAmbientStep);
    } else if (developer_mode && takeAction(EGameAction::AmbientUp)) {
        stepAmbientLight(session, kAmbientStep);
    }
}

// Leaving edit mode lets the director choose again. Which way it went is said, as the original
// showed nothing to say edit mode was on.
void CGame::processEditModeKeys(const SGameSessionOwners &session) {
    if (developer_mode && takeAction(EGameAction::EditMode)) {
        game_active = !game_active;
        displayMessage(
            session.messages.getLocalizedString(game_active ? "Edit mode off" : "Edit mode on"),
            kEditModeMessageSeconds);
        if (game_active) {
            static_cast<void>(
                session.set.evaluateVirtualDirector(session.script.getFocusActor(), 1));
        }
    }
    if (!game_active) {
        stepEditModeCamera(session);
    }
}

void CGame::askQuickLoad(const SGameSessionOwners &session) {
    const support::CNewMsg &messages = session.messages;
    const std::optional<std::string> quick_save = findQuickSave(owners_.dosio);
    if (!quick_save) {
        displayMessage(messages.getLocalizedString("No quicked saved game to load"),
                       kQuickSaveMessageSeconds);
        return;
    }
    if (shape::CEditorTools::showDestructiveActionConfirmDialog(
            session.pick_list, messages,
            messages.getLocalizedString("Restore quick saved game?"))) {
        chapter_reload_filename_ = quick_save;
    }
}

// Each way round the set's cameras.
void CGame::stepEditModeCamera(const SGameSessionOwners &session) {
    const auto camera_count = static_cast<int>(session.set.getCameras().size());
    if (takeAction(EGameAction::PrevCamera)) {
        camera_view_index = camera_view_index > 0 ? camera_view_index - 1 : camera_count - 1;
        session.set.setCameraView(camera_view_index);
    } else if (takeAction(EGameAction::NextCamera)) {
        camera_view_index = camera_view_index + 1 < camera_count ? camera_view_index + 1 : 0;
        session.set.setCameraView(camera_view_index);
    }
}

bool CGame::takeAction(EGameAction action) {
    const std::span<const SKeyChord> chords = controls.getBindings(action);
    const auto pressed = std::ranges::find_if(chords, [&](const SKeyChord &chord) {
        return isChordHeld(chord, owners_.keys) && !isOutranked(chord, action);
    });
    if (pressed == chords.end()) {
        return false;
    }
    static_cast<void>(owners_.keys.getAndClearKeyState(pressed->code));
    return true;
}

bool CGame::isOutranked(const SKeyChord &chord, EGameAction action) const {
    const EActionContext context = getGameActionInfo(action).context;
    for (std::size_t index = 0; index < kGameActionCount; ++index) {
        const auto other = static_cast<EGameAction>(index);
        if (other == action || getGameActionInfo(other).context != context) {
            continue;
        }
        const bool wider =
            std::ranges::any_of(controls.getBindings(other), [&](const SKeyChord &c) {
                return outranks(c, chord) && isChordHeld(c, owners_.keys);
            });
        if (wider) {
            return true;
        }
    }
    return false;
}

// Pausing lets go of the mouse's buttons.
void CGame::togglePause() {
    is_paused = !is_paused;
    if (is_paused) {
        owners_.raw_input.clearMouseClicks();
    }
}

// The new gamma is shown for a second.
void CGame::stepGamma(const SGameSessionOwners &session, int step) {
    gamma = std::clamp(gamma + step, kMinGamma, kMaxGamma);
    displayMessage(std::format("Gamma : {:f}", static_cast<double>(gamma) / kGammaOne),
                   kGammaMessageSeconds);
    session.set.setGamma(gamma);
}

} // namespace nocturne::core
