#include "core/main/main.h"

#include "core/dfilter/demonfilter.h"
#include "core/dfont/dfont.h"
#include "core/frontend.h"
#include "core/game/game.h"
#include "core/game/saveslots.h"
#include "core/inivar/inivar.h"
#include "core/menu/attractmovies.h"
#include "core/menu/menu.h"
#include "core/mission/demonmission.h"
#include "core/netgame/netgame.h"
#include "core/sound/sound.h"
#include "engine/2d/2d.h"
#include "engine/dosio/dosio.h"
#include "engine/dosio/foundfileinfo.h"
#include "engine/dosio/gamefolders.h"
#include "engine/font/bitfont.h"
#include "engine/ncursfx/mouse.h"
#include "engine/package/gamecontent.h"
#include "engine/pod/pod.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "engine/special/special.h"
#include "engine/texture/texture.h"
#include "platform/clock.h"
#include "platform/display.h"
#include "support/newmsg/newmsg.h"
#include "support/newmsg/newmsg_functions.h"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr int kWidth = 640;
constexpr int kHeight = 480;
constexpr int kBitsPerPixel = 32;
constexpr int kPlayerFilterSize = 0x100;
// "Loading..." in every game.
constexpr std::string_view kLoadingLabel = "loading";
// The original measured the text's height by this character's.
constexpr int kLoadingHeightChar = 'X';
// A held loading screen handles the window's messages this often: a 60th of a second.
constexpr double kHoldStepSeconds = 1.0 / 60.0;

const engine::SStartup &getStartup(const SGameSystemOwners &owners) {
    return requireStartup(owners.content);
}

common::SExtent getStartingFrontEndMode(const SGameSystemOwners &owners) {
    const CGame &game = owners.ini_owners.game;
    return getFrontEndMode(game.game_pixx, game.game_pixy, owners.special.getUseDirect3D());
}

bool setStartingFrontEndMode(const SGameSystemOwners &owners) {
    return setFrontEndMode(owners.screen, getStartingFrontEndMode(owners));
}

SFrontEndLayout getScreenLayout(const SGameSystemOwners &owners) {
    return getFrontEndLayout(owners.screen.getWindowWidth(), owners.screen.getWindowHeight());
}

// The first run starts in 640x480 without acceleration and shows the calibration screens once,
// in the small editor font initFonts has just loaded.
void showFirstRunCalibration(const SGameSystemOwners &owners) {
    CGame &game = owners.ini_owners.game;
    if (game.first_time_flag == 0) {
        return;
    }
    game.game_pixx = kWidth;
    game.first_time_flag = 0;
    game.game_pixy = kHeight;
    owners.special.setUseDirect3D(false);
    game.game_bpp = kBitsPerPixel;
    owners.menu.showCalibrationTest();
}

SStartupPlacement showFangs(const SGameSystemOwners &owners) {
    const engine::SStartup &startup = getStartup(owners);
    return showStartupPicture({.dosio = owners.dosio,
                               .screen = owners.screen,
                               .special = owners.special,
                               .upscaler = owners.ini_owners.display.getUpscaler()},
                              startup, startup.picture_alpha);
}

// The original measured its "Loading..." to centre it, then never drew it; every game draws it,
// at the label's centre on the picture's version shown.
void showLoadingScreen(const SGameSystemOwners &owners) {
    const SStartupPlacement placed = showFangs(owners);
    const engine::SStartup &startup = getStartup(owners);
    const std::string text = getLabel(owners.content, owners.messages, kLoadingLabel);
    engine::CBitFont &font = owners.ini_owners.fonts.findFont(startup.label_font);
    const engine::SStartupPicture &version = *placed.version;
    const float scale = placed.area.getScale(version.height);
    font.drawTextScaled(
        text, placed.area.getX(version.label_x) - (font.getTextWidthScaled(text, scale) / 2),
        placed.area.getY(version.label_y) -
            (font.getCharHeightScaled(kLoadingHeightChar, scale) / 2),
        startup.label_colour, engine::CBitFont::kNoShadow, scale);
    owners.screen.swapBuffers();
}

// The loading screen shown at the clock's shown stays up until min_seconds have passed since, the
// window's messages handled a frame at a time meanwhile; closing the window ends it.
void holdLoadingScreen(const SGameSystemOwners &owners, std::uint64_t shown, double min_seconds) {
    if (min_seconds <= 0.0) {
        return;
    }
    const auto frequency = static_cast<double>(owners.clock.getCounterFrequency());
    while (!owners.raw_input.getInputDisabled()) {
        const double left =
            min_seconds - (static_cast<double>(owners.clock.getCounter() - shown) / frequency);
        if (left <= 0.0) {
            return;
        }
        owners.raw_input.processWindowMessages();
        owners.clock.sleep(std::chrono::duration<double>(std::min(left, kHoldStepSeconds)));
    }
}

// Unpacking a large archive takes a while, so the fangs are up first, drawn from the packages
// already unpacked; without them among those, the screen is left black. The words wait: the
// palette and fonts they need are read from the packages once all are unpacked. A refused mode
// is found fatal when startup sets it again.
void unpackArchives(const SGameSystemOwners &owners) {
    if (!owners.pod.hasArchivesToUnpack()) {
        return;
    }
    if (setStartingFrontEndMode(owners) &&
        owners.dosio.readFile(
            "art", std::format("{}.raw", pickPictureVersion(getStartup(owners).pictures,
                                                            owners.screen.getWindowWidth(),
                                                            owners.screen.getWindowHeight())
                                             .picture))) {
        showFangs(owners);
        owners.screen.swapBuffers();
    }
    owners.pod.unpackArchives();
}

// Eight spots growing an eighth brighter each, and a larger one per player growing a quarter.
void initFilters(const SGameSystemOwners &owners) {
    for (std::size_t i = 0; i < owners.global_filters.size(); ++i) {
        owners.global_filters[i].init((static_cast<float>(i) * 0.125F) + 0.125F, 0);
    }
    for (std::size_t i = 0; i < owners.player_filters.size(); ++i) {
        owners.player_filters[i] = CDemonFilter(kPlayerFilterSize, kPlayerFilterSize);
        owners.player_filters[i].init((static_cast<float>(i) * 0.25F) + 0.25F, 0);
    }
}

} // namespace

// The trig tables are built with CMatrix; flattn's doNothing and retail's
// CForceFeedback::processEvent are empty and aren't called. The full-screen quad depth and the
// initialised flag are CSpecial's constants. The original also redirected stderr to stderr.txt,
// which nothing writes, quitting with "Please copy Nocturne to your hard drive" when it was
// read-only; set g_SoftwareRenderingForced when PROCESSOR_LEVEL is set, which nothing reads; set
// g_AGPTextureMode to 2 for writeIniData's useAGPFlag, whose line is left as it is; checked for
// MMX, which every host has; warned below 64MB of RAM and 200MB of swap, which no host the
// enhanced game runs on is short of; and set a Matrox driver's registry value.
// The save folder and each save's mission are read beside the sound files (the decomp's
// save_slots.h nocturne_save_slots_prewarm, NOCTURNE_AUTHENTIC_SAVE_SLOTS), so the save list opens
// with nothing left to read. The front end starts in its own mode and the loading picture is
// placed in its layout (the decomp's NOCTURNE_AUTHENTIC_MENU), and the opening movie's having
// played is noted for the attract movies (the decomp's NOCTURNE_AUTHENTIC_ATTRACT_MOVIES).
// dropped: initTextureCache, 3d.c's forwarder to the texture cache's, which CTexture's is
// dropped: calibrateCPUSpeed, the Win32 timer's calibration, which the platform clock's counter
//   and frequency replace
// dropped: initJoystick, winmm's joystick, which the input pump's gamepad replaces
// nocedit 0x00507a60
void initializeGameSystems(const SGameSystemOwners &owners) {
    // The ini is the game's, read before its pods mount, since it sets the checks they mount with.
    owners.pod.setGameChosenHandler([&owners](const engine::SChosenGame &game) {
        owners.game_folders.useGame(game.folder);
        readIniData(owners.ini, owners.file_system, owners.ini_owners);
    });
    owners.pod.init();
    owners.dosio.addGetFileInfoHook(
        [&pod = owners.pod](engine::SFoundFileInfo &info) { return pod.findFile(info); });
    owners.dosio.addGetFileInfoHook([&dosio = owners.dosio](engine::SFoundFileInfo &info) {
        return dosio.findFileNormally(info);
    });
    unpackArchives(owners);
    owners.pod.setGameChosenHandler({});
    // Every package is loaded now, so the control defaults the ini binds over are there.
    readIniControls(owners.ini, owners.ini_owners);
    // The menus are drawn over the title backdrop, so without it nothing can start.
    requireFrontEndStyle("title backdrop", owners.content.front_end.title_backdrop,
                         {kSkySceneBackdrop, kFigureSceneBackdrop, kTiledScrollBackdrop});
    if (owners.content.title) {
        owners.set_title(*owners.content.title);
    }
    owners.messages.readMessageFile("msglist.txt");
    owners.messages.mergeMessageLists(support::getMessageLists());
    if (const auto translations = owners.content.translations.find(owners.messages.getLanguage());
        translations != owners.content.translations.end()) {
        owners.messages.addTranslations(translations->second);
    }
    owners.texture.initTextureCache();
    // The retail build's dismount cleared the texture cache.
    owners.pod.setDismountHandler([&texture = owners.texture] { texture.clearTextureCache(); });
    owners.two_d.initGraphicsSystem();
    if (!setStartingFrontEndMode(owners)) {
        displayErrorAndQuit("Unable to set 640x480x32bpp.  Please make sure that you have a video "
                            "card with a minimum of 2MB of RAM, and the latest DirectDraw video "
                            "drivers.");
    }
    owners.ini_owners.fonts.initFonts();
    owners.ini_owners.fonts.setOsFontScale(getScreenLayout(owners).scale);
    showFirstRunCalibration(owners);
    const engine::SStartup &startup = getStartup(owners);
    owners.attract_movies.setOpeningPlayed(
        owners.play_movie(startup.movie_directory, startup.movie));
    const std::uint64_t shown = owners.clock.getCounter();
    showLoadingScreen(owners);
    owners.sound.findAllSoundFiles();
    owners.save_slots.refresh();
    owners.mission.reset();
    initFilters(owners);
    owners.mouse.load();
    owners.net_game.init();
    holdLoadingScreen(owners, shown, startup.min_seconds);
}

// A jump to showMainGameMenu in the original; showMainGameMenu is the enhanced game's main menu
// (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x00507a50
int enterMainGameMenu(CMenu &menu) {
    return menu.showMainGameMenu();
}

} // namespace nocturne::core
