#pragma once

#include "core/fwd.h"
#include "engine/fwd.h"
#include "platform/fwd.h"
#include "sound/fwd.h"
#include "support/fwd.h"

#include <string_view>

namespace nocturne::core {

inline constexpr std::string_view kIniFilename = ".\\system\\nocturne.ini";

// What nocturne.ini's settings belong to.
struct SIniDataOwners {
    CGame &game;
    sound::CSndMain &sound_main;
    engine::CConsole &console;
    engine::CSpecial &special;
    platform::IDisplay &display;
    platform::IWindow &window;
    CDFont &fonts;
    engine::CGamepadInput &gamepad;
    support::CNewMsg &messages;
    engine::CPod &pod;
};

// A nocturne.ini that can't be made writable is fatal: the game was run from the CD. The control
// mode and bindings are left to readIniControls.
void readIniData(engine::CIni &ini, platform::IFileSystem &file_system,
                 const SIniDataOwners &owners);
// The control mode, its defaults and the bindings over them. The defaults are the packages', so
// this is read once they are loaded.
void readIniControls(engine::CIni &ini, const SIniDataOwners &owners);
void writeIniData(engine::CIni &ini, const SIniDataOwners &owners);

} // namespace nocturne::core
