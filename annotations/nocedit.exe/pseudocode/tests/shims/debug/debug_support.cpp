// =============================================================================
// DEBUG SUPPORT — see debug_support.h
// =============================================================================

#include "debug_support.h"

#include "core/ini_setting.h"
#include "core/ui_scale.h"
#include "debug/dump.h"
#include "net/net_session.h"
#include "nocturne.h"
#include "renderer/trigl_gl.h"

#include <SDL.h>
#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <string>

namespace debug_support {

Stand stand;

namespace {

int g_micro_marker = 0;
int g_small_marker = 0;

CGame g_game = {};
CDemonMission g_mission = {};

int key_take(CKeys *, EInputCodeType code) {
    return stand.pressed.erase((int)code) != 0 ? 1 : 0;
}

CKeys_vtable g_keys_vtable = {nullptr, key_take, nullptr};
CKeys g_keys = {&g_keys_vtable};

} // namespace

CBitFont *micro_font() {
    return (CBitFont *)&g_micro_marker;
}
CBitFont *small_font() {
    return (CBitFont *)&g_small_marker;
}

void Stand::reset() {
    *this = Stand();
    frame.assign((size_t)kFrameWidth * (size_t)kFrameHeight, 0);
    for (int y = 0; y < kFrameHeight; y++)
        g_ScreenBufferArray[y] = frame_row(y);
    g_game.subtitle_system_enabled = 0;
    g_mission.is_in_editor = 0;
    g_CGamePtr = &g_game;
    g_CDemonMissionPtr = &g_mission;
    g_CKeysPtr = &g_keys;
    g_WindowWidth = kFrameWidth;
    g_WindowHeight = kFrameHeight;
    g_BitsPerPixel = 32;
    g_CurrentAlphaValue = 0xff;
    g_UseExternalRenderer = 0;
    g_ExternalFrameLocked = 0;
    g_FlipPending = 0;
    g_MicroFont = nullptr;
    g_SmallEditorFont = small_font();
}

} // namespace debug_support

using debug_support::stand;

// --- the game's globals ------------------------------------------------------

CSfxSlot g_SfxSlots[64] = {};
CSfxSample g_SfxSamples[64] = {};
IDirectSoundBuffer *g_DirectSoundHardwareSfxBuffers[31] = {};
CConsole *g_CConsolePtr = nullptr;
int g_WindowWidth = 640;
int g_WindowHeight = 480;
CBitFont *g_MicroFont = nullptr;
CBitFont *g_SmallEditorFont = nullptr;
int g_UseExternalRenderer = 0;
int g_ExternalFrameLocked = 0;
int g_FlipPending = 0;
int g_BitsPerPixel = 32;
int g_CurrentAlphaValue = 0xff;
void *g_ScreenBufferArray[GAME_SCREEN_MAX_HEIGHT] = {};
CKeys *g_CKeysPtr = nullptr;
CDemonMission *g_CDemonMissionPtr = nullptr;
CGame *g_CGamePtr = nullptr;
CNetGame *g_CNetGamePtr = nullptr;
int g_FocusRegained = 0;
NocturneTriglStats nocturne_trigl_stats = {};
CHero *g_HeroActors[4] = {};
int g_LocalHeroIndex = 0;
CScript *g_CScriptPtr = nullptr;
CDemonSet *g_CDemonSetPtr = nullptr;

// --- what the netplay view trace calls, where it is compiled in ---------------

CVector3f *__cdecl core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408ec0(CDemonActor *,
                                                                             CVector3f *out,
                                                                             CVector3f *in) {
    *out = *in;
    return out;
}

int __cdecl core_setdir_cpp_CDemonSet_findVdirBoxAtPosition_FUN_00576870(CDemonSet *, CVector3f *) {
    return stand.vdir_zone;
}

int nocturne_net_session_active(void) {
    return stand.session_active;
}
int nocturne_net_session_local_frame(void) {
    return stand.session_frame;
}

// --- the engine's console ----------------------------------------------------

void __cdecl engine_console_cpp_CConsole_printf_FUN_00441890(CConsole *, char *format, ...) {
    char line[512];
    va_list args;
    va_start(args, format);
    vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    stand.console.push_back(line);
}

// --- the shims they call -----------------------------------------------------

int nocturne_ini_get_int(const char *section, const char *key, int fallback) {
    const std::string name = std::string(section) + "/" + key;
    return name == "Debug/perfStats" ? stand.perf_stats : fallback;
}

void nocturne_ini_set_int(const char *section, const char *key, int value) {
    stand.saved.push_back(std::string(section) + "/" + key + "=" + std::to_string(value));
}

int nocturne_ui_scale(void) {
    return 1;
}

// Eight pixels a character, ten a line.
int nocturne_ui_text_width(CBitFont *, char *text, int scale) {
    return (int)std::string(text).size() * 8 * scale;
}

int nocturne_ui_char_height(CBitFont *, int, int scale) {
    return 10 * scale;
}

int nocturne_ui_draw_text(CBitFont *font, char *text, int x, int y, int, int, int scale) {
    stand.drawn_font = font;
    stand.drawn.push_back({text, x, y});
    stand.drawn_alpha = g_CurrentAlphaValue;
    stand.drawn_clips = stand.clips;
    for (int row = y; row < y + debug_support::kTextSize; row++)
        std::fill_n((uint *)g_ScreenBufferArray[row] + x, debug_support::kTextSize,
                    debug_support::kTextPixel);
    return nocturne_ui_text_width(font, text, scale);
}

void nocturne_ui_push_screen_clip(void) {
    ++stand.clips;
}

void nocturne_ui_pop_clip(void) {
    --stand.clips;
}

int __cdecl engine_3d_c_setRenderAlpha_FUN_00406d80(int value) {
    g_CurrentAlphaValue = value >> 8;
    return 0;
}

int nocturne_dump_frontbuffer(const char *path) {
    stand.dumps.push_back(path);
    return stand.dump_result;
}

extern "C" int nocturne_trigl_device_hold_rect(int left, int top, int width, int height) {
    stand.held.push_back(std::to_string(left) + " " + std::to_string(top) + " " +
                         std::to_string(width) + " " + std::to_string(height));
    return stand.holds;
}

extern "C" int nocturne_trigl_device_return_rect(void) {
    ++stand.returned;
    return 1;
}

// --- the clock perf_overlay.cpp reads ----------------------------------------

extern "C" Uint64 debug_support_SDL_GetPerformanceCounter(void) {
    return stand.counter;
}
extern "C" Uint64 debug_support_SDL_GetPerformanceFrequency(void) {
    return 1000;
}

extern "C" unsigned long long nocturne_gl_swap_ticks(void) {
    return stand.swap_ticks;
}
