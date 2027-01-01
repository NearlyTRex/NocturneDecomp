// =============================================================================
// NOCTURNE CUSTOM ENTRY POINT
// =============================================================================
//
// Replaces the decompiled entry.c / ProcessInitTermHandlers /
// InitializeWinAppRuntime stack-probe scaffolding. Those functions only
// exist to set up the Watcom runtime — we don't need any of it when linking
// against a modern C/C++ runtime.
//
// Responsibilities:
//   0. On Windows, catch an unhandled fault and leave a crash report
//      (core/crash_report.h) rather than vanishing.
//   1. Choose the data and user directories (core/path_roots.h), export a save
//      and stop if --export-save asks for one (game/save_format.h), stop with a
//      message if the game's files are not there, then initialize the
//      cross-platform Win32 shim function pointers.
//   2. Synthesize the HINSTANCE/cmdline arguments the decompiled winMain
//      expects.
//   3. Hand control to the decompiled winMain and propagate its exit code.
//

#include "nocturne.h"
#include "win32/shim_init.h"
#include "core/path_roots.h"
#include "core/crash_report.h"

#include <cstdio>
#include <cstring>

// Where SDL runs the app from an entry point of its own (WinRT, and SDL's ports
// that do the same), it calls SDL_main, and its header names main below so.
// NOCTURNE_PLATFORM_SDL_MAIN in the platform file asks for it
// (cmake/game_modules.cmake).
#if defined(NOCTURNE_SDL_MAIN)
#include <SDL_main.h>
#endif

// Entries 0..155 are game static initializers (actor registration, vtable
// setup, etc.); entry 0 registers CDemonActor. Entries 156..166 are Watcom CRT
// init handlers that we skip since we link against a modern C/C++ runtime.
static void runStaticInitializers(void)
{
    for (int i = 0; i < 156; i++) {
        if (g_InitHandlers[i].func != (RUNTIME_HANDLER_FUNC *)0) {
            g_InitHandlers[i].func();
            g_InitHandlers[i].status = 0x02;
        }
    }
}

// --version answers before anything is initialized: a bug report should be able
// to get the build's identity out of a binary that cannot open a window, load a
// POD or reach a GL context.
static int wantsVersion(int argc, char** argv)
{
    for (int i = 1; i < argc; i++) {
        if (argv[i] == nullptr) continue;
        if (strcmp(argv[i], "--version") == 0 || strcmp(argv[i], "-v") == 0) return 1;
    }
    return 0;
}

int main(int argc, char** argv)
{
    if (wantsVersion(argc, argv)) {
        printf("%s\n", nocturne_version_line());
        return 0;
    }

    nocturne_install_crash_handler(nocturne_version_line());
    nocturne_init_path_roots(argc, argv);
    const int exported = nocturne_save_format_export_option(argc, argv);
    if (exported >= 0) {
        return exported;
    }
    if (nocturne_check_game_data() == 0) {
        return 1;
    }
    shims_init_all();
    shims_set_command_line(argc, argv);
    runStaticInitializers();

    HINSTANCE hInstance     = (*g_GetModuleHandleAFunc)((LPCSTR)0);
    HINSTANCE hPrevInstance = (HINSTANCE)0;
    LPSTR     lpCmdLine     = (LPSTR)(argc > 1 ? argv[1] : "");
    const int nCmdShow      = 10;  // SW_SHOWDEFAULT, mirroring entry.c

    return wincore_winrun_cpp_winMain_FUN_005f3680(
        hInstance, hPrevInstance, lpCmdLine, nCmdShow);
}
