// =============================================================================
// HOTKEYS SUPPORT — implementation
// =============================================================================

#include "hotkeys_support.h"

#include <cstdio>
#include <cstring>
#include <memory>

CGame *g_CGamePtr = nullptr;
CKeys *g_CKeysPtr = nullptr;
CBitFont *g_ThemeFont = nullptr;
int g_WindowWidth = 640;
int g_WindowHeight = 480;

namespace hotkeys_support {

Stand stand;

namespace {

std::unique_ptr<CGame> s_game(new CGame());
CBitFont *const s_theme_font = (CBitFont *)0x10;

// The stand's text metrics at scale 1.
constexpr int kCharWidth = 6;
constexpr int kCharHeight = 10;

int key_state(CKeys *, EInputCodeType code) {
    return stand.held.count((int)code) != 0 ? 1 : 0;
}

int key_take(CKeys *, EInputCodeType code) {
    return stand.pressed.erase((int)code) != 0;
}

CKeys_vtable s_keys_vtable = {key_state, key_take, nullptr};
CKeys s_keys = {&s_keys_vtable};

} // namespace

CGame *game = s_game.get();

void Stand::reset() {
    *this = Stand();
    std::memset(game, 0, sizeof(*game));
    g_CGamePtr = game;
    g_CKeysPtr = &s_keys;
    g_ThemeFont = s_theme_font;
    g_WindowWidth = 640;
    g_WindowHeight = 480;
}

} // namespace hotkeys_support

using hotkeys_support::stand;

char *__cdecl support_newmsg_cpp_getLocalizedString_FUN_005441f0(char *key) {
    const auto found = stand.translations.find(key);
    return found == stand.translations.end() ? key : &found->second[0];
}

void __cdecl core_game_cpp_CGame_displayMessage_FUN_004d7f20(CGame *, char *message, float) {
    stand.messages.emplace_back(message);
}

char *__cdecl core_menu_cpp_getKeyDisplayName_FUN_005134e0(EInputCodeType key_code) {
    static char name[32];
    std::snprintf(name, sizeof(name), "key%d", (int)key_code);
    return name;
}

int __cdecl engine_3d_c_setRenderAlpha_FUN_00406d80(int alpha) {
    stand.alpha = alpha;
    return 0;
}

extern "C" {

int nocturne_ui_scale(void) {
    return stand.ui_scale;
}

int nocturne_ui_char_height(CBitFont *, int, int scale) {
    return hotkeys_support::kCharHeight * scale;
}

int nocturne_ui_text_width(CBitFont *, char *text, int scale) {
    return (int)std::strlen(text) * hotkeys_support::kCharWidth * scale;
}

int nocturne_ui_draw_text(CBitFont *, char *text, int x, int y, int, int, int scale) {
    stand.drawn.push_back({text, x, y, scale});
    return nocturne_ui_text_width(nullptr, text, scale);
}

char *nocturne_automap_key_label(void) {
    return &stand.map_label[0];
}

int *nocturne_automap_key_binding(void) {
    return &stand.map_key;
}

char *nocturne_view_key_label(int which) {
    static char up[] = "View up";
    static char down[] = "View down";
    return which == NOCTURNE_VIEW_KEY_UP ? up : down;
}

int *nocturne_view_key_binding(int which) {
    return &stand.view_keys[which];
}

void nocturne_screenshot_request(void) {
    ++stand.screenshots_asked;
}

int nocturne_screenshot_result(void) {
    const int result = stand.screenshot_result;
    stand.screenshot_result = 0;
    return result;
}

int nocturne_perf_overlay_toggle(void) {
    ++stand.perf_toggles;
    return 1;
}

void nocturne_debug_view_toggle(int view) {
    stand.views_on[view] = stand.views_on[view] == 0 ? 1 : 0;
    stand.views_toggled.push_back(view);
}

int nocturne_debug_view_on(int view) {
    return stand.views_on[view];
}

int nocturne_logging_toggle(void) {
    stand.logging = !stand.logging;
    return stand.logging ? 1 : 0;
}

} // extern "C"
