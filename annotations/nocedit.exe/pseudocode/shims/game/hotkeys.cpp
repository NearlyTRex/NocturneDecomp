// =============================================================================
// HOTKEYS — implementation
// =============================================================================
//
// See hotkeys.h, and NOCTURNE_AUTHENTIC_HOTKEYS in
// config/shim_config_authentic.h.

#include "game/hotkeys.h"

#include "core/logging_setting.h"
#include "debug/perf_overlay.h"
#include "game/cheats.h"
#include "game/debug_views.h"
#include "game/screenshot.h"
#include "nocturne.h"

#include <cstdio>

namespace {

// How long each message stays up, in seconds: the shipped gamma message's.
constexpr float kMessageSeconds = 1.0f;

// nocturne_screenshot_result's answers.
constexpr int kSaved = 1;
constexpr int kNotSaved = -1;

// The debug views with no shipped key, each on Ctrl and a letter the default
// bindings leave free, named as their Debug page lines are.
struct DebugKey {
    EInputCodeType key;
    int view;
    const char *label;
};
constexpr DebugKey kDebugKeys[] = {
    {DIK_P, NOCTURNE_CHEAT_GEOMETRY_DEBUG, "Geometry debug"},
    {DIK_L, NOCTURNE_CHEAT_COLLISION_DEBUG, "Collision render"},
    {DIK_N, NOCTURNE_CHEAT_EVENT_DEBUG, "Event debug"},
    {DIK_U, NOCTURNE_CHEAT_MEMORY_DEBUG, "Memory debug"},
    {DIK_O, NOCTURNE_CHEAT_SOUND_DEBUG, "Sound debug"},
};

bool held(EInputCodeType key) {
    return (*g_CKeysPtr->vtable->getKeyState)(g_CKeysPtr, key) != 0;
}

bool taken(EInputCodeType key) {
    return (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr, key) != 0;
}

char *localized(const char *text) {
    return support_newmsg_cpp_getLocalizedString_FUN_005441f0((char *)text);
}

void say(CGame *game, const char *message) {
    core_game_cpp_CGame_displayMessage_FUN_004d7f20(game, localized(message), kMessageSeconds);
}

// Switches a debug view and says which way it went, as its Debug page line
// reads: "Sound debug : On".
void switch_view(CGame *game, const DebugKey &key) {
    char line[256];
    nocturne_debug_view_toggle(key.view);
    std::snprintf(line, sizeof(line), "%s : %s", localized(key.label),
                  localized(g_OnOffLabels[nocturne_debug_view_on(key.view)]));
    core_game_cpp_CGame_displayMessage_FUN_004d7f20(game, line, kMessageSeconds);
}

} // namespace

extern "C" void nocturne_hotkeys_poll(CGame *game) {
    // Taken after the frame it was asked for was shown, so the message is not
    // in the picture.
    const int screenshot = nocturne_screenshot_result();
    if (screenshot == kSaved) {
        say(game, "Screenshot saved");
    } else if (screenshot == kNotSaved) {
        say(game, "Screenshot not saved");
    }
    if (game->subtitle_system_enabled != 0) {
        return;
    }
    if (taken(DIK_F4)) {
        nocturne_screenshot_request();
    }
    if (taken(DIK_F7)) {
        static_cast<void>(nocturne_perf_overlay_toggle());
    }
    if (taken(DIK_F8)) {
        say(game, (nocturne_logging_toggle() != 0) ? "Logging on" : "Logging off");
    }
    // Not in edit mode either, where the editors take Ctrl and these letters.
    if ((game->developer_mode_enabled == 0) || (game->is_game_active == 0) ||
        !held(DIK_LCONTROL)) {
        return;
    }
    for (const DebugKey &key : kDebugKeys) {
        if (taken(key.key)) {
            switch_view(game, key);
        }
    }
}

extern "C" void nocturne_hotkeys_edit_mode_changed(CGame *game) {
    say(game, (game->is_game_active == 0) ? "Edit mode on" : "Edit mode off");
}
