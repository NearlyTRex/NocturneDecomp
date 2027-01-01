// =============================================================================
// FRONT-END MENU SCREENS — implementation
// =============================================================================

#include "core/menu_screen.h"

#include "core/front_end_layout.h"
#include "core/screen_sprites.h"
#include "nocturne.h"

#ifndef NOCTURNE_PLATFORM_NO_QUIT
#define NOCTURNE_PLATFORM_NO_QUIT 0
#endif

int g_nocturne_no_quit = NOCTURNE_PLATFORM_NO_QUIT;

extern "C" void nocturne_menu_backdrop_frame(void) {
    core_game_cpp_CGame_updateDT_FUN_004d7d90(g_CGamePtr);
    core_moon_cpp_CMoon_update_FUN_00529d60(&g_CMoonInstance, g_CGamePtr->delta_time_float);
    core_moon_cpp_CMoon_render_FUN_00529ed0(&g_CMoonInstance);
}

namespace {

// `menu_y`, lifted where `rows` character heights below it would run off the
// window, and never above the top; all in the layout's rows.
int fit(int menu_y, int rows) {
    const NocturneLayout layout = nocturne_layout();
    const int menu_ch = engine_font_cpp_CBitFont_getCharHeight_FUN_004d01d0(g_ThemeFont, 0x58);
    const int height = (int)((float)(g_WindowHeight - layout.top) / layout.scale);

    if (height < menu_y + rows * menu_ch) {
        menu_y = height - rows * menu_ch;
    }
    if (menu_y < 0) {
        menu_y = 0;
    }
    return menu_y;
}

} // namespace

extern "C" int nocturne_menu_start_y(int rows) {
    return fit(NOCTURNE_MENU_START_Y, rows);
}

extern "C" int nocturne_menu_titled_y(int lines) {
#if NOCTURNE_AUTHENTIC_MENU
    return nocturne_menu_start_y(NOCTURNE_MENU_ROWS_TITLED(lines));
#else
    return fit(NOCTURNE_MENU_TITLE_Y, NOCTURNE_MENU_ROWS_TITLED(lines));
#endif
}

namespace {

// The layout every front-end screen is drawn for.
const int kLayoutWidth = NOCTURNE_LAYOUT_WIDTH;
const int kLayoutHeight = NOCTURNE_LAYOUT_HEIGHT;
// The fangs: half transparent, the layout's size.
const int kFangsAlpha = 0x8000;

} // namespace

#if !NOCTURNE_AUTHENTIC_MENU

extern "C" float nocturne_menu_scene_begin(float field_of_view) {
    nocturne_screen_scene_begin();
    const float layout_width = (float)kLayoutWidth * nocturne_layout().scale;
    return field_of_view * layout_width / (float)g_WindowWidth;
}

extern "C" void nocturne_menu_scene_end(void) {
    nocturne_screen_scene_end();
}

extern "C" void nocturne_front_end_fangs(struct CGame *) {
    CAlphaBitmap fangs;

    nocturne_front_end_set_mode();
    if (g_CDemonMissionPtr->is_in_editor == 0) {
#if NOCTURNE_AUTHENTIC_MENU_FONT
        g_EditorFont = g_ThemeFont;
#else
        g_EditorFont = nocturne_menu_font();
#endif
    }
    engine_special_cpp_clearScreen_FUN_005b3e70();
    engine_alphabit_cpp_CAlphaBitmap_ctor_FUN_00410520(&fangs);
    engine_alphabit_cpp_CAlphaBitmap_load_FUN_004105d0(&fangs, (char *)"fangs", kLayoutWidth,
                                                       kLayoutHeight);
    nocturne_layout_display(&fangs, 0, 0, kFangsAlpha);
    wincore_wddvmem_cpp_swapBuffers_FUN_005eda20();
    engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_00410540(&fangs, 0);
}

#else

extern "C" float nocturne_menu_scene_begin(float field_of_view) {
    (void)kLayoutWidth;
    (void)kLayoutHeight;
    (void)kFangsAlpha;
    return field_of_view;
}
extern "C" void nocturne_menu_scene_end(void) {}

#endif // !NOCTURNE_AUTHENTIC_MENU

extern "C" int nocturne_menu_cancelled(void) {
    if ((*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr, DIK_ESCAPE) != 0) {
        return 1;
    }
    return g_InputDisabled != 0;
}
