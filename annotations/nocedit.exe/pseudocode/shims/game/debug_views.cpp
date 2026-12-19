// =============================================================================
// DEBUG VIEWS — implementation
// =============================================================================
//
// See debug_views.h.

#include "game/debug_views.h"

#include "game/cheats.h"
#include "nocturne.h"

namespace {

// The 3D view's height while the script view has the rows below it, as the
// SCRIPT code reinits the camera.
[[maybe_unused]] constexpr int kScriptViewHeight = 0xf0;

// The flag that switches the view, or null for a line that is not one.
int *flag_of(int view) {
    switch (view) {
    case NOCTURNE_CHEAT_GEOMETRY_DEBUG:
        return &g_CGamePtr->geometry_debug_enabled;
    case NOCTURNE_CHEAT_COLLISION_DEBUG:
        return &g_CGamePtr->collision_render_enabled;
    case NOCTURNE_CHEAT_EVENT_DEBUG:
        return &g_CGamePtr->event_processing_enabled;
    case NOCTURNE_CHEAT_SCRIPT_DEBUG:
        return &g_CGamePtr->subtitle_system_enabled;
    case NOCTURNE_CHEAT_CAMERA_DEBUG:
        return &g_CGamePtr->camera_debug_enabled;
    case NOCTURNE_CHEAT_MOTION_DEBUG:
        return &g_RenderMotionDebug;
    case NOCTURNE_CHEAT_DIRECTOR_DEBUG:
        return &g_CGamePtr->debug_toggle_flag;
    case NOCTURNE_CHEAT_MEMORY_DEBUG:
        return &g_CGamePtr->editor_tools_enabled;
    case NOCTURNE_CHEAT_SOUND_DEBUG:
        return &g_SoundDebugEnabled;
    default:
        return nullptr;
    }
}

} // namespace

extern "C" int nocturne_debug_view_on(int view) {
    const int *flag = flag_of(view);
    return (flag != nullptr && *flag != 0) ? 1 : 0;
}

extern "C" void nocturne_debug_view_set(int view, int on) {
    int *flag = flag_of(view);
    if (flag == nullptr) {
        return;
    }
    *flag = on;
    if (view != NOCTURNE_CHEAT_SCRIPT_DEBUG) {
        return;
    }
    // SCRIPT does three things at once: the flag, the framebuffer clear it
    // needs, and a camera reinit that shrinks the 3D view to 240 lines so the
    // debug text has somewhere to go. The debug window (debug/debug_window.h)
    // gives the text a window of its own instead.
    g_CGamePtr->screen_clear_enabled = on;
#if NOCTURNE_AUTHENTIC_DEBUG_WINDOW
    if (g_CDemonSetPtr != (CDemonSet *)0) {
        core_set_cpp_CDemonSet_reinitCamera_FUN_0056b7e0(
            g_CDemonSetPtr, 0, 0, on != 0 ? kScriptViewHeight : g_WindowHeight);
    }
#endif
}

extern "C" void nocturne_debug_view_toggle(int view) {
    const int on = nocturne_debug_view_on(view) == 0 ? 1 : 0;
    nocturne_debug_view_set(view, on);
    nocturne_cheat_set_local(view, on);
}
