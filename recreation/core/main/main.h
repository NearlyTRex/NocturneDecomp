#pragma once

#include "common/error/error.h"
#include "core/fwd.h"
#include "engine/fwd.h"
#include "platform/fwd.h"
#include "support/fwd.h"

#include <functional>
#include <span>
#include <string_view>

namespace nocturne::core {

// Everything startup brings up. play_movie plays directory\filename to its end, false when there
// is no such file; it and set_title, which names the window, reach wincore, which this module may
// not name.
struct SGameSystemOwners {
    engine::CIni &ini;
    // The game's own files, which the ini is read through once the pod's load chooses the game.
    platform::IFileSystem &file_system;
    engine::CGameFolders &game_folders;
    const SIniDataOwners &ini_owners;
    engine::CDosIo &dosio;
    engine::CPod &pod;
    // The packages' merged content, which the pod's init fills.
    const engine::SGameContent &content;
    support::CNewMsg &messages;
    engine::CTexture &texture;
    engine::C2d &two_d;
    engine::IScreenDevice &screen;
    engine::CSpecial &special;
    engine::IRawInput &raw_input;
    // What the loading screen's least time is kept by.
    platform::IClock &clock;
    std::function<bool(std::string_view, std::string_view)> play_movie;
    std::function<void(std::string_view)> set_title;
    CSound &sound;
    // Read through behind the loading screen, so the save list has nothing left to read.
    CSaveSlots &save_slots;
    CDemonMission &mission;
    std::span<CDemonFilter> global_filters;
    std::span<CDemonFilter> player_filters;
    engine::CMouse &mouse;
    CNetGame &net_game;
    CMenu &menu;
    CAttractMovies &attract_movies;
};

using common::displayErrorAndQuit;
// Chooses the game, reads its INI from its folders, mounts the pods, unpacking archives behind the
// fangs where any are left (a game they hold has its INI read again from its own), and
// brings up graphics at 640x480x32, then fonts, the first run's calibration, the opening movie, a
// loading screen, sound, the light filters, the mouse and the network, the loading screen kept up
// for at least the startup's least seconds. The attract movies wait for the opening to have played. A front-end part in a style this build doesn't draw is fatal; the
// window takes the game's title once the packages give one.
void initializeGameSystems(const SGameSystemOwners &owners);
// The main menu, until it quits; showMainGameMenu's result.
int enterMainGameMenu(CMenu &menu);
void showDeveloperToolsMenu();

} // namespace nocturne::core
