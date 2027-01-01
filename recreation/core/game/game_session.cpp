#include "common/error/error.h"
#include "common/video/presentation.h"
#include "core/charactr/deathstate.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfont/dfont.h"
#include "core/dlight/demonlight.h"
#include "core/fire/fireeffect.h"
#include "core/frontend.h"
#include "core/game/automap.h"
#include "core/game/game.h"
#include "core/game/saveslots.h"
#include "core/gore/gore.h"
#include "core/hero/hero.h"
#include "core/inv/inventoryassets.h"
#include "core/level/levelloader.h"
#include "core/mission/demonmission.h"
#include "core/netgame/netgame.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/sound/sound.h"
#include "core/water/water.h"
#include "engine/2d/2d.h"
#include "engine/console/console.h"
#include "engine/keys/inputcodetype.h"
#include "engine/keys/keys.h"
#include "engine/package/gamecontent.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/display.h"
#include "platform/environment.h"
#include "shape/edittool/editortools.h"
#include "shape/edittool/picklist.h"
#include "support/newmsg/newmsg.h"

#include <algorithm>
#include <array>
#include <format>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

// Either set turns developer mode on. The original's SPOOKHOUSE let only the console, camera debug
// and screenshot keys work, read at each press.
constexpr std::string_view kDeveloperVariable = "VELOCITY";
constexpr std::string_view kSpookHouseVariable = "SPOOKHOUSE";
constexpr int kFallbackWidth = 640;
constexpr int kFallbackHeight = 480;
// Below this many lines the editor's text is drawn in its small font.
constexpr int kSmallFontHeight = 384;
// Back from the pause menu's Options, the editor's text keeps its small font up to this many.
constexpr int kSmallestMenuFontHeight = 240;
// The sync stages a session waits on: every player loaded, then every player starting.
constexpr int kSyncLoaded = 3;
constexpr int kSyncStarting = 4;
// A dead hero's screen closes after this many seconds.
constexpr float kDeathFadeSeconds = 4.0F;
// The death wait once the screen is closing.
constexpr float kDeathFadeBegun = -1.0F;
// A menu opens with nothing under the cursor.
constexpr int kNoSelection = -1;
// How long "Autosaved" shows, as the quick save's message does.
constexpr float kAutosaveMessageSeconds = 2.0F;
// The seconds of frames an autosave waits, so the lines a script runs as its cutscene ends have
// run.
constexpr float kAutosaveDelaySeconds = 0.5F;
// The pause menu's lines, Return first; a full letterbox's skip comes after them.
constexpr std::array<std::string_view, 5> kPauseMenuItems = {"Return", "Options", "Load game",
                                                             "Save game", "Quit"};
constexpr int kOptionsItem = 1;
constexpr int kLoadGameItem = 2;
constexpr int kSaveGameItem = 3;
constexpr int kQuitItem = 4;
constexpr int kSkipCinematicItem = 5;
// The Game Over menu's lines.
constexpr int kGameOverLoadItem = 0;
constexpr int kGameOverQuitItem = 1;

} // namespace

int CGame::getFlashlightRange() const {
    return flashlight_range == EFlashlightRange::Long ? kLongFlashlightRange
                                                      : kOriginalFlashlightRange;
}

// Only the height and depth are compared, so a new width alone keeps the old mode.
// nocedit 0x004dade0
void CGame::setGameRes(const SGameSessionOwners &session) {
    engine::CSpecial &special = owners_.special;
    if (special.getCurrentGraphicsBoard() != 0) {
        static_cast<void>(special.selectCard(special.getCurrentGraphicsBoard()));
    }
    engine::IScreenDevice &screen = owners_.screen;
    if ((screen.getWindowHeight() != game_pixy || screen.getBitsPerPixel() != game_bpp) &&
        !screen.setScreenResolution(game_pixx, game_pixy, game_bpp)) {
        game_pixx = kFallbackWidth;
        game_pixy = kFallbackHeight;
        if (!screen.setScreenResolution(game_pixx, game_pixy, game_bpp)) {
            common::displayErrorAndQuit(
                std::format("CGame::setGameRes - Unable to set the video mode to {}x{}x{}",
                            game_pixx, game_pixy, game_bpp));
        }
    }
    owners_.two_d.resetGraphicsSystem();
    session.camera.init(screen.getWindowHeight());
    if (screen.getWindowHeight() < kSmallFontHeight) {
        session.editor_tools.setEditorFont(owners_.fonts.getSmallEditorFont());
    }
}

// The front end runs in its own mode (getFrontEndMode), where the original went back to
// 640x480, as the enhanced front end's width has it (the decomp's NOCTURNE_AUTHENTIC_MENU); the
// mode is set only when the screen isn't in it, or the game's depth isn't the front end's. The
// editor tools take the menu's font, the player's Large or Small pick (the decomp's
// NOCTURNE_AUTHENTIC_MENU_FONT), as the main menu does, where the original gave them the theme
// font outside the editor, and BW3 another of its own. The picture is the startup's, at its
// return alpha: Nocturne's fangs, BW2's test_logo. The hardware renderer draws the front end where
// it is on, so it is started again for the front end's mode.
// nocedit 0x004daed0
// nocturne 0x0049d960
// bw1 0x004cf530
// bw2 0x004b60c0
// bw3 0x004b7ee0
void CGame::setScreenResolutionAndDisplayFangs(const SGameSessionOwners &session) const {
    owners_.two_d.reinitializeGraphicsSystem();
    engine::IScreenDevice &screen = owners_.screen;
    const common::SExtent mode =
        getFrontEndMode(game_pixx, game_pixy, owners_.special.getUseDirect3D());
    if (screen.getWindowWidth() != mode.width || screen.getWindowHeight() != mode.height ||
        game_bpp != kFrontEndBits) {
        static_cast<void>(setFrontEndMode(screen, mode));
    }
    owners_.two_d.resetGraphicsSystem();
    session.editor_tools.setEditorFont(owners_.fonts.getMenuFont());
    const engine::SStartup &startup = requireStartup(owners_.content);
    showStartupPicture({.dosio = owners_.dosio,
                        .screen = screen,
                        .special = owners_.special,
                        .upscaler = owners_.display.getUpscaler()},
                       startup, startup.return_alpha);
    screen.swapBuffers();
}

// The console's build line is the enhanced game's version (the decomp's
// NOCTURNE_AUTHENTIC_BUILD_STAMP). The original also printed when game.cpp was built, and the
// stack's address.
// deferred: the console's system memory, swap file and heap lines, with a platform memory report
//   and CEditorTools::displayMemoryDiagnostics
// deferred: clearing the camera view, pause, debug, cheat, subtitle, console, render mode,
//   overlay bitmap, control block, goggles and flashlight flags, and the modal dialog, with
//   processHotkeys, processFrame and CScript::step's allowHeroControls
// A cinematic's skip is forgotten.
// deferred: forgetting each hero's own light, the Baron's state (the decomp's
//   NOCTURNE_AUTHENTIC_NETPLAY) and a helper's death (NOCTURNE_AUTHENTIC_HELPER_DEATH), and a
//   session a needed companion's death ended closing on the Game Over menu, with CHero, CBaron
//   and the helper's death hold
// The decomp's autosave (NOCTURNE_AUTHENTIC_AUTOSAVE): a session no save started, a chained
// mission's among them, is autosaved half a second into play, and each cutscene half a second
// after its letterbox drops, so the lines its script runs as it ends have run. The decomp watched
// the mission's name and CGame::is_loading, which stays up for the missions a loaded one chains
// to, so those were never autosaved. The autosave is the save list's autosave slot (the decomp's
// NOCTURNE_AUTHENTIC_SAVE_SLOTS, and NOCTURNE_AUTHENTIC_MENU's Continue, which loads it).
// Escape is not taken while the local hero is dead, and an open automap takes it first, in
// takePauseMenu (the decomp's NOCTURNE_AUTHENTIC_DEATH_FADE_SKIP and NOCTURNE_AUTHENTIC_AUTOMAP).
// Developer mode is on for a session with VELOCITY set, and off for any other.
// A loaded save's master lights are set once the scene is; the fire effects start over when none
// are waiting.
// The original also cleared its one pick list; here each dialog makes its own.
// The game is made active as a session starts, edit mode left, so the virtual director chooses the
// first camera for the script's focus; the camera view the game keeps is for when it isn't.
// deferred: the cheats the menu turned on (the decomp's nocturne_cheats_apply,
//   NOCTURNE_AUTHENTIC_CHEAT_MENU), with showCheatsMenu
// deferred: ending the session when a player gives up syncing, with CNetGame::syncPlayers' waits
//   and the session's end
// deferred: the network game's mode set to playing, with CNetGame::initializeNetworkToHost
// deferred: the local hero aiming as the options say, as play starts and as the pause menu
//   closes, with CStranger::processFrame, CGabriella::updateAimTracking and CScat::updateAiming
// The act is unended as play starts.
// deferred: BW1's and BW3's menu resolution put up while the field notes or a puzzle shows, and
//   the game's and its camera back once they go, with CFieldNotes and CPuzzle
// deferred: the input masked while a modal dialog is up, with the host's and the client's dialogs
// deferred: each frame's nudge of the fudge target, with processFudge and
//   CMansionPuzzleCircle::process
// deferred: BW3's music stepped after the controls, with CGame::updateMusic
// deferred: BW1-3's dead hero's goggles taken off and the field notes and puzzle put away after
//   the controls, with the goggles, CFieldNotes and CPuzzle
// The director is left alone while a cinematic skips.
// deferred: the director left alone while a sim frame is pending or the goggles are on, with
//   CNetGame's sim frames and the goggles
// deferred: BW1-3's director made to choose whenever no camera is shown, active or not, the
//   focus marked changed past the cooldown (the original's 2), with a manifest key for BW1-3's
//   director
// deferred: the camera held while the goggles are on (the decomp's goggles_camera_hold,
//   NOCTURNE_AUTHENTIC_GOGGLES_CAMERA_HOLD), with processHotkeys' goggles
// deferred: a client leaving a game whose host stopped answering or ended it (the decomp's
//   NETPLAY), with CNetGame::initializeNetworkToJoin
// The pause menu's Load game asks for a save, which the session ends for. Its Options goes back
// to the pause menu over the held scene, the editor font the menu's after it (the decomp's
// NOCTURNE_AUTHENTIC_OPTIONS_RESUMES_GAME and NOCTURNE_AUTHENTIC_MENU_FONT, in
// showPauseOptions).
// deferred: the pause menu's Warps, greyed out under a letterbox (the decomp's CHEAT_MENU), with
//   the warps menu
// The pause menu holds the sound where it is (the decomp's NOCTURNE_AUTHENTIC_PAUSE_SOUND), in
// place of the
// shipped shutdown and init, which lose a dialogue line and start the music again: Return, Save
// or Options let the held sounds go after stopping the menu's own; Load, Warps, Skip cinematic
// and Quit shut the sound down as they are picked, and it starts again as shipped. A held sound
// Options lost (an output opened again, muting, its channel turned off and on) starts again
// where it was, under the handle the game keeps.
// deferred: BW1-3's Escape putting the field notes or the puzzle away in place of the pause menu,
//   with CFieldNotes and CPuzzle
// deferred: an open network dialog read a frame at a time in place of Escape, closed on a pick,
//   its window put back and the cursor centred, its first item leaving the game, with the host's
//   and the client's dialogs
// deferred: the host's abort and the client's leave dialogs, with respawn and skip votes (the
//   decomp's NETPLAY), with CNetGame::initializeNetworkToHost and initializeNetworkToJoin
// deferred: BW1's and BW3's teleport skipping the rest of the frame from Escape on, with
//   CDemonMission::setTeleportTarget
// A cinematic's skipped frames aren't presented, only the window's messages handled.
// deferred: the frame left unpresented while a sim frame is pending, with CNetGame's sim frames
// deferred: BW1's and BW3's screen cleared before each of a camera's first three frames, with
//   the screen clear count's reset
// deferred: the frames counted, with processCheatCodes' frame rate
// F7's performance stats are taken off each frame once it is shown by swapBuffers (the decomp's
// NOCTURNE_AUTHENTIC_HOTKEYS).
// deferred: BW3's end timer counted down on the screen, closing it as a death does and ending on
//   the Game Over menu, with its script command
// deferred: a dead or unplaced client watching the host's hero, and the host's death menu (the
//   decomp's NETPLAY), with CNetGame::initializeNetworkToJoin
// deferred: the session ending when a network mission is pending (the decomp's NETPLAY), with
//   CNetGame's sessions
// deferred: the fullscreen bitmap and its wait for a key, which Escape cancels, with the
//   displayBitmap command and showFullscreenBitmap
// A save asked for ends the session, with no Game Over menu after.
// deferred: BW1's and BW3's NewSet event raised after a set change, with the set change's event
// deferred: the host disconnecting after a death (CNetGame::disconnect), and no Game Over menu in
//   a network game (the decomp's NOCTURNE_AUTHENTIC_NETPLAY), with
//   CNetGame::initializeNetworkToHost and initializeNetworkToJoin
// The enemies dead are counted as the session ends.
// deferred: retail's force feedback stepped after the sound starts and stops, with
//   CForceFeedback::processEvent
// deferred: BW1-3's puzzle pictures and BW1's and BW3's cursor bitmaps freed, with CPuzzle and the
//   point-and-click cursor
// The loading picture is drawn again in the game's mode, where the original left the moon alone on
// the blanked screen until the mission faded in, and a quick load's screen is held up for its
// least time (the decomp's NOCTURNE_AUTHENTIC_MENU).
// The session ends back in the front end's mode over its startup picture, with the set's lights
// and the inventory's pictures freed; the original also cleared its one pick list.
// BW1's developer Ctrl+P was read and dropped each frame.
// deferred: no autosave in a network game, one machine's world being no save of the session's
//   (the decomp's nocturne_net_session_active), with CNetGame's sessions
// nocedit 0x004daf80
// nocturne 0x0049da10
// bw1 0x004cf5e0
// bw2 0x004b6170
// bw3 0x004b7f90
int CGame::runGameSession(const SGameSessionOwners &session) {
    session.console.reset();
    session.console.printf("Nocturne is alive and kicking\n");
    session.console.printf(std::format("{}\n\n", session.build_version));
    is_processing = 0;
    time_scale_factor = 1.0F;
    skipping_cinematic = false;
    hero_controls_blocked = false;
    game_active = true;
    camera_debug = false;
    console_enabled = false;
    editor_tools_enabled = false;
    show_customizable_keys = false;
    setGameRes(session);
    session.level_loader.resume();
    developer_mode = session.environment.getVariable(kDeveloperVariable).has_value() ||
                     session.environment.getVariable(kSpookHouseVariable).has_value();
    session.flashlight.init();
    session.flashlight.setCameraName("Flashlight");
    session.flashlight.setLightEnabled(false);
    // Nocturne started it at 64 and Blair Witch at 32, but nothing shows it before a lit weapon
    // sets its own.
    session.flashlight.setMaxDistance(static_cast<float>(getFlashlightRange()));
    session.set.initScene();
    restoreSavedLightStates(session);
    gamma = std::clamp(gamma, kMinGamma, kMaxGamma);
    session.set.setGamma(gamma);
    clearOverlay();
    static_cast<void>(session.set.evaluateVirtualDirector(session.script.getFocusActor(), 1));
    if (getIrisContent().opens_session) {
        beginFadeIn(session.script.getFocusActor(), session.camera);
    } else {
        iris_fade_ = EIrisFade::Idle;
    }
    loadAssets(session);
    session.level_loader.hold();
    static_cast<void>(session.net_game.syncPlayers(kSyncLoaded));
    static_cast<void>(session.net_game.syncPlayers(kSyncStarting));
    saveClockTime();
    resetInputAndCenterCursor(session);
    session.net_game.processServerFrame();
    session.level_loader.cleanup();
    act_end = EActEnd::None;
    startAutosaves();
    const bool mission_ended = playSession(session);
    if (isLocalHeroDead(session) && !chapter_reload_filename_) {
        showGameOverMenu(session);
    }
    damageable_enemy_count_ = session.mission.countDamageableEnemies();
    session.keys.toggleInputMask(false);
    session.sound.shutdown();
    setScreenResolutionAndDisplayFangs(session);
    owners_.keys.clearKeypresses();
    session.set.clearLights();
    time_scale_factor = 1.0F;
    session.inventory_assets.freeAssets();
    return mission_ended ? 1 : 0;
}

// The loop of runGameSession: a frame each pass, until the script ends the mission, a save is
// asked for in its place, Enter is pressed or the screen has closed on a dead hero, Quit is
// confirmed, or the window closes. The original never ended its session on the window's closing,
// but went on with no window and the input off.
bool CGame::playSession(const SGameSessionOwners &session) {
    // The seconds the hero has been dead, until the screen closes on them; then negative.
    float death_wait = 0.0F;
    // The session's audio starts once its first frame has been played.
    bool audio_started = false;
    engine::IRawInput &raw_input = owners_.raw_input;
    while (true) {
        session.keys.toggleInputMask(!is_paused);
        processHotkeys(session);
        pollAutosave(session);
        updateStatusDisplays();
        playerControls(session);
        if (game_active && !skipping_cinematic) {
            directSession(session);
        }
        processFrame(session);
        const EPauseMenu pause = takePauseMenu(session);
        if (pause == EPauseMenu::Quit) {
            return false;
        }
        // The frame the menu closes on isn't presented, nor a skip's.
        if (pause == EPauseMenu::Closed || skipping_cinematic) {
            raw_input.processWindowMessages();
        } else {
            owners_.screen.swapBuffers();
        }
        // The best camera before it is kept, as the decomp's WINDOWS fix keeps it.
        if (raw_input.getFocusRegained()) {
            raw_input.setFocusRegained(false);
            session.set.setCameraView(session.set.getSelectedCameraIndex());
        }
        if (raw_input.getInputDisabled() || isDeathWaitOver(session, death_wait)) {
            return false;
        }
        if (session.script.isMissionEnded()) {
            return true;
        }
        if (chapter_reload_filename_) {
            return false;
        }
        // A skip picked in the first frame leaves the start to the skip's end, where the
        // original's sound started for the frames it skips.
        if (!audio_started) {
            if (!skipping_cinematic) {
                session.sound.init(getSoundScene(session));
            }
            audio_started = true;
        }
    }
}

// The virtual director chooses again when the script changed its focus; a new camera restarts
// the frame's clock.
void CGame::directSession(const SGameSessionOwners &session) {
    const int changed = session.script.takeFocusActorChanged() ? 1 : 0;
    if (session.set.evaluateVirtualDirector(session.script.getFocusActor(), changed) != 0) {
        saveClockTime();
    }
}

// A dead hero's session ends on Enter, or, where the game's death fades, once the screen has
// closed on them four seconds after.
bool CGame::isDeathWaitOver(const SGameSessionOwners &session, float &death_wait) {
    if (!isLocalHeroDead(session)) {
        return false;
    }
    if (owners_.keys.getAndClearKeyState(engine::EInputCodeType::DIK_RETURN) != 0) {
        return true;
    }
    if (!getContent().death.value_or(engine::SDeath{}).fades) {
        return false;
    }
    if (death_wait < 0.0F) {
        return fadeIn();
    }
    death_wait += delta_time_float_;
    if (death_wait > kDeathFadeSeconds) {
        beginFadeOut(session.script.getFocusActor(), session.camera);
        death_wait = kDeathFadeBegun;
    }
    return false;
}

SSoundScene CGame::getSoundScene(const SGameSessionOwners &session) {
    return {
        .camera = session.camera, .set = session.set, .water_area = session.water.getVisibleArea()};
}

bool CGame::isLocalHeroDead(const SGameSessionOwners &session) {
    return session.mission.getLocalHero()->getDeathState() == EDeathState::DEATH_STATE_DEAD;
}

void CGame::startAutosaves() {
    autosave_due_ = !std::exchange(started_from_save_, false);
    autosave_waited_ = 0.0F;
    autosave_letterboxed_ = false;
}

// The decomp saved a dead hero too, which Continue would then load.
void CGame::pollAutosave(const SGameSessionOwners &session) {
    if (letterbox_mode != ELetterbox::Off) {
        autosave_letterboxed_ = true;
        return;
    }
    if (std::exchange(autosave_letterboxed_, false)) {
        autosave_due_ = true;
        autosave_waited_ = 0.0F;
    }
    if (!autosave_due_) {
        return;
    }
    autosave_waited_ += delta_time_float_;
    if (autosave_waited_ < kAutosaveDelaySeconds) {
        return;
    }
    autosave_due_ = false;
    if (autosave == 0 || isLocalHeroDead(session)) {
        return;
    }
    if (saveGame(session, CSaveSlots::kAutosaveFile)) {
        displayMessage(session.messages.getLocalizedString("Autosaved"), kAutosaveMessageSeconds);
    }
}

// The original's Escape ended a dead hero's session there, skipping the screen's close; the
// enhanced game's leaves it to Enter and the close (the decomp's DEATH_FADE_SKIP). An open
// automap's screen takes Escape first, so the press closes it and nothing more (the decomp's
// AUTOMAP).
CGame::EPauseMenu CGame::takePauseMenu(const SGameSessionOwners &session) {
    if (owners_.keys.getAndClearKeyState(engine::EInputCodeType::DIK_ESCAPE) == 0 ||
        session.automap.closeOnCancel() || isLocalHeroDead(session)) {
        return EPauseMenu::None;
    }
    return showPauseMenu(session) ? EPauseMenu::Quit : EPauseMenu::Closed;
}

// The sound is held while it shows, and goes on as it closes, unless Quit ends the session.
// Save game is greyed out under a letterbox, and a full letterbox's cinematic can be skipped.
bool CGame::showPauseMenu(const SGameSessionOwners &session) {
    session.sound.holdSounds();
    const support::CNewMsg &messages = session.messages;
    shape::CPickList menu(session.pick_list);
    for (const std::string_view item : kPauseMenuItems) {
        menu.add(messages.getLocalizedString(item));
    }
    if (letterbox_mode == ELetterbox::On) {
        menu.add(messages.getLocalizedString("Skip cinematic."));
    }
    if (letterbox_mode != ELetterbox::Off) {
        menu.enableItem(kSaveGameItem, false);
    }
    int choice = kNoSelection;
    while (true) {
        choice =
            menu.displayChoicesAndWaitForInput(messages.getLocalizedString("Game paused"), choice);
        if (choice != kOptionsItem) {
            break;
        }
        showPauseOptions(session);
    }
    if (choice == kLoadGameItem || choice > kSaveGameItem) {
        session.sound.shutdown();
    }
    switch (choice) {
    case kLoadGameItem:
        promptLoadGame(session);
        break;
    case kSaveGameItem:
        saveGame(session);
        break;
    case kQuitItem:
        if (shape::CEditorTools::showDestructiveActionConfirmDialog(
                session.pick_list, messages, messages.getLocalizedString("Quit"))) {
            return true;
        }
        break;
    case kSkipCinematicItem:
        skipCinematic(session);
        break;
    default:
        break;
    }
    owners_.two_d.clearInputAndWait();
    if (!skipping_cinematic) {
        session.sound.resumeSounds(getSoundScene(session));
    }
    return false;
}

// The original resumed the game as Options closed; here the pause menu shows again over the
// scene as it was (the decomp's OPTIONS_RESUMES_GAME), drawn anew, since the modes the screen
// went through cleared it. Above 240 lines the editor tools take the menu's font, where the
// original gave them the theme font.
void CGame::showPauseOptions(const SGameSessionOwners &session) {
    session.keys.toggleInputMask(false);
    setScreenResolutionAndDisplayFangs(session);
    session.show_options();
    setGameRes(session);
    session.keys.toggleInputMask(!is_paused);
    session.set.setCameraView(session.set.getSelectedCameraIndex());
    session.editor_tools.setEditorFont(owners_.screen.getWindowHeight() > kSmallestMenuFontHeight
                                           ? owners_.fonts.getMenuFont()
                                           : owners_.fonts.getSmallEditorFont());
    trackView(session);
    session.set.renderScene();
    session.set.renderStaticLights();
}

// The iris is put away first, as BW1-3's resetIrisFade did; Nocturne left a fade going on through
// the skip. The sound, shut down as Skip was picked, starts again once the skip is over, where
// BW3's started at once.
void CGame::skipCinematic(const SGameSessionOwners &session) {
    iris_fade_ = EIrisFade::Idle;
    skipping_cinematic = !session.script.skipCinematic();
}

// Escape on it shows it again. It ends once the window closes, which the original's never did.
// Load game asks for a save and ends it, whether one is picked or not.
void CGame::showGameOverMenu(const SGameSessionOwners &session) {
    const support::CNewMsg &messages = session.messages;
    shape::CPickList menu(session.pick_list);
    menu.add(messages.getLocalizedString("Load game"));
    menu.add(messages.getLocalizedString("Quit"));
    int choice = kNoSelection;
    while (choice != kGameOverQuitItem && !owners_.raw_input.getInputDisabled()) {
        choice = menu.displayChoicesAndWaitForInput(messages.getLocalizedString("Game Over"),
                                                    kNoSelection);
        if (choice == kGameOverLoadItem) {
            promptLoadGame(session);
            return;
        }
    }
}

void CGame::restoreSavedLightStates(const SGameSessionOwners &session) {
    if (!saved_light_states_) {
        session.fire.init();
        return;
    }
    session.set.loadMasterLightStates(*saved_light_states_);
    saved_light_states_.reset();
}

// nocedit 0x004e07a0
void CGame::loadAssets(const SGameSessionOwners &session) {
    session.set.loadAssets();
    session.fire.loadAssets();
    session.gore.loadAssets();
    session.inventory_assets.loadAssets();
}

} // namespace nocturne::core
