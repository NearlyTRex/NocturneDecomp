#include "common/image/png.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfont/dfont.h"
#include "core/game/automap.h"
#include "core/game/automapnames.h"
#include "core/game/game.h"
#include "core/game/gameaction.h"
#include "core/hero/hero.h"
#include "core/inv/inventory.h"
#include "core/location.h"
#include "core/mission/demonmission.h"
#include "core/netgame/netgame.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/slew/slew.h"
#include "core/sound/sound.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/console/console.h"
#include "engine/dosio/dosio.h"
#include "engine/drender/demonrenderer.h"
#include "engine/gamepadinput.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "platform/display.h"
#include "platform/file.h"
#include "platform/filesystem.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"

#include <cstddef>
#include <cstdint>
#include <ctime>
#include <format>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

constexpr int kOpaque = 0xffff;
constexpr int kLeftMouseButton = 1;
// Palette index 0, black.
constexpr int kBorderColor = 0;
// The editor's memory line, up from the screen's bottom.
constexpr int kMemoryLineUp = 0x42;
// The world's 24.8 fixed point.
constexpr double kFixed8ToFloat = 1.0 / 256.0;
// A skipped cinematic's frames each take this long.
constexpr float kSkippedFrameSeconds = 0.25F;

[[nodiscard]] common::CVector3f fromFixed8(const common::CVector3i &point) {
    return {.x = static_cast<float>(static_cast<double>(point.x) * kFixed8ToFloat),
            .y = static_cast<float>(static_cast<double>(point.y) * kFixed8ToFloat),
            .z = static_cast<float>(static_cast<double>(point.z) * kFixed8ToFloat)};
}

// Where screenshots go, and how many in one second are told apart before one is refused.
constexpr std::string_view kScreenshotFolder = "screenshots";
constexpr int kMostScreenshotsInASecond = 99;
// How long whether one was saved shows: the gamma message's.
constexpr float kScreenshotMessageSeconds = 1.0F;
// std::tm counts years from this one and months from 0.
constexpr int kTmFirstYear = 1900;

// nocturne-<year><month><day>-<hour><minute><second>.png, the second and later in one second
// numbered from 2.
[[nodiscard]] std::string getScreenshotName(const std::tm &when, int number) {
    std::string name =
        std::format("nocturne-{:04}{:02}{:02}-{:02}{:02}{:02}", when.tm_year + kTmFirstYear,
                    when.tm_mon + 1, when.tm_mday, when.tm_hour, when.tm_min, when.tm_sec);
    if (number > 1) {
        name += std::format("-{}", number);
    }
    return name + ".png";
}

} // namespace

// The scene is drawn, the game and its sounds moved on unless paused, the clock and the network
// game served, and the 2D drawn over it. Paused, the hero is flown by the slew keys instead, and
// the pointer drawn.
// A cinematic's skipped frame is unpaused and not drawn: the client's frame, the game processed
// with its sounds left alone, the clock stepped a quarter second, then the server's frame.
// After the clock, the automap is shown what the hero sees, and takes its frame (the decomp's
// NOCTURNE_AUTHENTIC_AUTOMAP). While its screen is open the world holds still; the decomp also
// emptied the laser beams the scene had drawn, which nothing here keeps.
// As the enhanced game has it, F4's screenshot is a PNG of the frame on screen for any player,
// and the quick help is showCustomizableKeys' layout of every key (the decomp's
// NOCTURNE_AUTHENTIC_HOTKEYS); the death banner is placed in the HUD's frame by the package and
// scaled (the decomp's NOCTURNE_AUTHENTIC_HUD); text is drawn opaque (the decomp's
// NOCTURNE_AUTHENTIC_TEXT_RENDER_ALPHA); and the hardware renderer draws the 2D itself (the
// decomp's NOCTURNE_AUTHENTIC_MENU).
// dropped: drawTextXY, which only called drawText; renderSoundDebug draws with C2d::drawText
// deferred: 2D drawn during the scene, by the motion debug's names and the director view's
//   thumbnails, kept until the frame is locked, with those debug views (the decomp's
//   NOCTURNE_AUTHENTIC_HOTKEYS)
// deferred: the world going on under the automap's screen in a network game, which every machine
//   steps together, with CNetGame::initializeNetworkToHost and initializeNetworkToJoin
// deferred: a pending sim frame's frame run so, its clock stepped by updateDT, with CNetGame's
//   sim frames
// deferred: the screen paint time printed while profiling, with processCheatCodes' profile mode
// deferred: the screen cleared first while the light view is on or the session asks, with
//   processHotkeys' light view and runGameSession's clear
// deferred: the scene left undrawn while the goggles are on, and drawn again in a frame they went
//   off in (the decomp's NOCTURNE_AUTHENTIC_GOGGLES_OFF_FRAME), with the goggles
// deferred: BW1-3's scene and static lights left undrawn while the field notes show or a puzzle is
//   up, and the puzzle stepped before the client's frame, with CFieldNotes and CPuzzle
// deferred: retail's force feedback stepped after the sound, with CForceFeedback::processEvent
// The actors are drawn into the spotlights' maps for the next frame's scene.
// deferred: the static lights left undrawn while the goggles are on, with the goggles
// deferred: the frame not drawn while the cheat turns drawing off, with processCheatCodes
// deferred: the goggles' view, its frame locked as it is painted on the rows, with
//   CDemonSet::renderGogglesView
// deferred: BW1-3's field notes or puzzle drawn in the scene's place, or monster vision's view,
//   with CFieldNotes, CPuzzle and CDemonSet::renderMonsterVisionView
// deferred: BW2's blood timer's seconds centred above the scene, with CEventList's timers
// deferred: the inventory held to the screen's 4:3 while a modal dialog is up (the decomp's
//   NOCTURNE_AUTHENTIC_NETPLAY, by NOCTURNE_AUTHENTIC_HUD_SCALE's screen clip), with the network
//   dialogs
// deferred: the light view while it is on, in a window of its own (the decomp's
//   NOCTURNE_AUTHENTIC_DEBUG_WINDOW), with CDemonSet::renderLightDebugView
// The automap's screen is drawn after the border (the decomp's NOCTURNE_AUTHENTIC_AUTOMAP).
// deferred: the performance overlay (the decomp's CHEAT_MENU), with the cheat menu
// deferred: the camera debug's fudge target line, with processFudge
// deferred: the camera debug's hardware renderer textures counted by size, with a renderer report
//   of them
// deferred: the sound debug switched on and off, with processCheatCodes
// deferred: the event list, while event processing shows it, with CEventList::render
// deferred: the script editor below the light view in script debug, and the decomp's debug
//   window frame in its place (NOCTURNE_AUTHENTIC_DEBUG_WINDOW), with CScript::renderEditor
// deferred: the editor tools switched on and off, with processCheatCodes
// deferred: a client unplaced or dead told it waits for the host, at the top (the decomp's
//   NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame::initializeNetworkToJoin
// deferred: an open network dialog drawn over the frame, with runGameSession's host's and client's
//   dialogs
// deferred: BW1's and BW3's point-and-click cursor after the MouseControlMode commands, with the
//   point-and-click control mode
// deferred: BW1-3's screen cleared in the frame the goggles or monster vision go off, with
//   CDemonSet::renderMonsterVisionView
// deferred: the local hero's item panels left out of the scene in the editor, with the editor's
//   mission mode
// nocedit 0x004da100
void CGame::processFrame(const SGameSessionOwners &session) {
    owners_.special.setRenderedTriangleCount(0);
    if (skipping_cinematic) {
        is_paused = false;
        session.net_game.processClientFrame();
        process(session);
        slamDT(kSkippedFrameSeconds);
        session.net_game.processServerFrame();
        return;
    }
    const bool external = owners_.special.getUseExternalRenderer();
    if (external) {
        owners_.screen.openScreenDevice();
    }
    const SInventoryHud hud = getInventoryHud(session);
    const SSceneInventory local{.inventory = session.mission.getLocalHero()->getInventory(),
                                .hud = hud};
    trackView(session);
    session.set.renderScene(&local);
    session.net_game.processClientFrame();
    if (is_paused) {
        slewLocalHero(session);
    } else {
        if (!session.automap.isOpen()) {
            process(session);
        }
        session.sound.process(getSoundScene(session), delta_time_float_);
    }
    updateDT();
    processAutomap(session);
    session.net_game.processServerFrame();
    session.set.renderStaticLights();
    static_cast<void>(session.renderer.setRenderAlpha(kOpaque));
    renderFrame(session);
    if (external) {
        owners_.screen.closeScreenDevice();
    }
}

// The automap keeps what the hero sees whether or not its screen is on; the screen stays shut
// with the option off, while paused and once the hero is dead.
void CGame::processAutomap(const SGameSessionOwners &session) {
    const common::CVector3f &position = session.mission.getLocalHero()->getLocation().position;
    session.automap.reveal(position, session.set);
    const bool blocked = automap == 0 || is_paused || isLocalHeroDead(session);
    session.automap.process(getAutomapControls(), blocked, position, delta_time_float_, map_zoom);
}

SAutomapControls CGame::getAutomapControls() const {
    return SAutomapControls{.map = isActionHeld(EGameAction::Map),
                            .recentre = isActionHeld(EGameAction::Run),
                            .strafe_left = isActionHeld(EGameAction::StrafeLeft),
                            .strafe_right = isActionHeld(EGameAction::StrafeRight),
                            .turn_left = isActionHeldOnKeyboard(EGameAction::Left),
                            .turn_right = isActionHeldOnKeyboard(EGameAction::Right),
                            .walk = isActionHeld(EGameAction::Walk),
                            .backup = isActionHeld(EGameAction::Backup),
                            .zoom_in = isActionHeld(EGameAction::NextWeapon),
                            .zoom_out = isActionHeld(EGameAction::PrevWeapon),
                            .brighten = isActionHeld(EGameAction::Fire),
                            .darken = isActionHeld(EGameAction::Draw),
                            .legend = isActionHeld(EGameAction::ItemDesc),
                            .axes = owners_.gamepad.getAxes()};
}

// The way the local hero faces is its own forward, turned by its orientation.
SAutomapView CGame::getAutomapView(const SGameSessionOwners &session) const {
    CHero &hero = *session.mission.getLocalHero();
    common::CVector3f ahead{.x = 0.0F, .y = 0.0F, .z = 1.0F};
    common::CVector3f forward;
    hero.transformVector(&forward, &ahead);
    std::vector<CHero *> party;
    party.reserve(CDemonMission::kMaxHeroes);
    for (std::size_t i = 0; i < CDemonMission::kMaxHeroes; ++i) {
        party.push_back(session.mission.getHero(i));
    }
    return SAutomapView{.set = session.set,
                        .width = owners_.screen.getWindowWidth(),
                        .height = owners_.screen.getWindowHeight(),
                        .position = hero.getLocation().position,
                        .forward = forward,
                        .hero = &hero,
                        .actors = session.set.getActors(),
                        .party = std::move(party),
                        .text = getAutomapText({.content = owners_.content,
                                                .messages = session.messages,
                                                .gamepad = owners_.gamepad,
                                                .bindings = controls,
                                                .font = owners_.fonts.getThemeFont(),
                                                .mission = session.mission.getMissionName(),
                                                .legend = session.automap.getLegend()})};
}

// The click places the hero where the scene's depth puts the pointer, facing as it was.
void CGame::slewLocalHero(const SGameSessionOwners &session) {
    CHero &hero = *session.mission.getLocalHero();
    CSlew slew(hero.getLocation().position, hero.getOrientation());
    slew.processInput(owners_.keys, delta_time_float_);
    common::CVector3f position = slew.getPosition();
    common::CVector3f orientation = slew.getOrientation();
    hero.setPositionAndOrientation(&position, &orientation);
    engine::IRawInput &raw_input = owners_.raw_input;
    if ((raw_input.getMouseButtonFlags() & kLeftMouseButton) == 0) {
        return;
    }
    common::CVector3i screen_point;
    static_cast<void>(session.camera.screenToWorldCoord(raw_input.getMouseX(),
                                                        raw_input.getMouseY(), &screen_point));
    common::CVector3i world_point;
    session.camera.screenToWorldTransform(&screen_point, &world_point);
    common::CVector3f place = fromFixed8(world_point);
    common::CVector3f facing = hero.getOrientation();
    hero.setPositionAndOrientation(&place, &facing);
    raw_input.releaseLeftMouseButton();
}

// Text is drawn opaque whatever alpha the scene left (the decomp's TEXT_RENDER_ALPHA). A
// screenshot is the frame being drawn as the window shows it, saved the frame after, so whether
// it was saved isn't in it. The original saved the CPU's buffer, which held none of the hardware
// renderer's scene, and only for its developers. A frame the hardware renderer can draw the 2D on
// stays with it (the decomp's NOCTURNE_AUTHENTIC_MENU); any other is locked, as the original's
// always was.
void CGame::renderFrame(const SGameSessionOwners &session) {
    engine::CSpecial &special = owners_.special;
    const bool locked = owners_.screen.getSprites() == nullptr && special.lockFrame() != 0;
    saveCapturedScreenshot(session);
    if (takeAction(EGameAction::Screenshot)) {
        owners_.display.captureNextFrame();
    }
    session.mission.getLocalHero()->getInventory().renderAllItems(getInventoryHud(session));
    drawScreenBorder();
    if (session.automap.isOpen()) {
        session.automap.render(owners_.two_d, getAutomapView(session));
    }
    captureDebugMovieFrame();
    static_cast<void>(owners_.three_d.setRenderAlpha(kOpaque));
    session.script.renderSubtitles(getScriptScreen(session));
    renderOverlay(session);
    renderIrisFade(session);
    renderCameraDebug(session);
    if (sound_debug) {
        renderSoundDebug();
    }
    if (editor_tools_enabled) {
        owners_.two_d.drawText(shape::CEditorTools::displayMemoryDiagnostics(session.heap), 0,
                               owners_.screen.getWindowHeight() - kMemoryLineUp);
    }
    renderDeathBanner(session);
    if (show_customizable_keys) {
        showCustomizableKeys(session);
    }
    if (console_enabled) {
        renderConsole(session);
    }
    if (is_paused) {
        session.editor_tools.drawMousePointer(false);
    }
    if (locked) {
        static_cast<void>(special.unlockFrame());
    }
}

// nocedit 0x004d7e50
// bw1 0x004cc0c0
// bw2 0x004b30d0
// bw3 0x004b45e0
void CGame::drawScreenBorder() {
    engine::C2d &two_d = owners_.two_d;
    const int right = owners_.screen.getWindowWidth() - 1;
    const int bottom = owners_.screen.getWindowHeight() - 1;
    two_d.setActiveRenderColor(kBorderColor);
    two_d.drawLine(0, 0, right, 0);
    two_d.drawLine(1, 1, right - 1, 1);
    two_d.drawLine(0, bottom, right, bottom);
    two_d.drawLine(1, bottom - 1, right - 1, bottom - 1);
    two_d.drawLine(0, 1, 0, bottom - 1);
    two_d.drawLine(1, 2, 1, bottom - 2);
    two_d.drawLine(right, 1, right, bottom - 1);
    two_d.drawLine(right - 1, 2, right - 1, bottom - 2);
}

void CGame::saveCapturedScreenshot(const SGameSessionOwners &session) {
    const std::optional<platform::SWindowPicture> picture = owners_.display.takeCapturedFrame();
    if (!picture) {
        return;
    }
    displayMessage(session.messages.getLocalizedString(
                       writeScreenshot(*picture) ? "Screenshot saved" : "Screenshot not saved"),
                   kScreenshotMessageSeconds);
}

// An empty picture, of a window that couldn't be read, makes no PNG.
bool CGame::writeScreenshot(const platform::SWindowPicture &picture) const {
    const std::optional<std::vector<std::uint8_t>> png =
        common::encodePng(picture.width, picture.height, picture.rgb, common::kPngFastest);
    if (!png) {
        return false;
    }
    const std::tm when = owners_.local_time();
    for (int number = 1; number <= kMostScreenshotsInASecond; ++number) {
        const std::string name = getScreenshotName(when, number);
        if (owners_.dosio.getFileSize(kScreenshotFolder, name) >= 0) {
            continue;
        }
        const std::unique_ptr<platform::IFile> file =
            owners_.dosio.getFile(kScreenshotFolder, name, platform::EFileMode::Write);
        return file != nullptr && file->write(std::as_bytes(std::span(*png)));
    }
    return false;
}

// The console's scrolling is the decomp's console shim's, which read its keys as it drew.
void CGame::renderConsole(const SGameSessionOwners &session) {
    session.console.processInput(owners_.keys, owners_.raw_input.takeMouseWheelNotches());
    session.console.render(owners_.two_d, owners_.screen.getWindowWidth(),
                           owners_.screen.getWindowHeight());
}

} // namespace nocturne::core
