// =============================================================================
// OPTIONS MENU — implementation
// =============================================================================
//
// See options_menu.h, and NOCTURNE_AUTHENTIC_MENU in
// config/shim_config_authentic.h. What each line does is the shipped screen's,
// with every addition its keep carries; the keeps are the reference, and the
// shipped screens are those keeps.

#include "game/options_menu.h"

#include "core/front_end_layout.h"
#include "core/menu_page.h"
#include "gl/display_settings.h"
#include "nocturne.h"

#include <cstring>

#if !NOCTURNE_AUTHENTIC_MENU

namespace {

using nocturne_menu::Lines;
using nocturne_menu::Outcome;
using nocturne_menu::Page;
using nocturne_menu::STAY;

char *localized(const char *key) {
    return support_newmsg_cpp_getLocalizedString_FUN_005441f0((char *)key);
}

// --- Card Options --------------------------------------------------------

// The cards the shipped screen pins to one mode. 3dfx parts before the
// Banshee only run through tri3dfx.dll's blit emulation.
const int kVendor3dfx = 0x121a;
const int k3dfxFirstFullDevice = 6;
const int kVendorIntel = 0x8086;
const int kDeviceI740 = 0x7800;
const int kVendorNvidiaSgs = 0x12d2;
const int kDeviceRiva128 = 0x18;
const int kDeviceRiva128zx = 0x19;

// Above this height a mode needs acceleration through a renderer other than
// trid3d.dll.
const int kSoftwareMaxHeight = 480;

void pin_to_vga16() {
    g_CGamePtr->game_bpp = 16;
    g_CGamePtr->game_pixx = 640;
    g_CGamePtr->game_pixy = kSoftwareMaxHeight;
}

void list_cards() {
    engine_special_cpp_buildCardList_FUN_005b7db0(&g_GraphicsCardCount, g_GraphicsCardDriverNames,
                                                  g_GraphicsCardNames, g_GraphicsCardVendorIDs,
                                                  g_GraphicsCardDeviceIDs);
}

// Loads the renderer again, as `dll` when one is named, and lists its cards:
// none when it would not load, since acceleration went with it.
void reload_renderer(const char *dll) {
    if (dll != nullptr)
        snprintf(g_RendererDllPath, sizeof(g_RendererDllPath), "%s", dll);
    engine_special_cpp_kill_FUN_005b71e0();
    engine_special_cpp_loadExternalRenderer_FUN_005b6750(0);
    if (g_UseDirect3D != 0)
        list_cards();
    else
        g_GraphicsCardCount = 0;
}

int renderer_is(const char *dll) {
    return _stricmp(g_RendererDllPath, (char *)dll) == 0;
}

// Checked every frame, as the shipped screen did, so a card picked on the
// line below takes its mode at once.
void apply_card_rules() {
    if (g_GraphicsCardCount <= 0 || g_UseDirect3D == 0)
        return;
    const int board = g_CurrentGraphicsBoard;
    if (g_GraphicsCardVendorIDs[board] == kVendor3dfx &&
        g_GraphicsCardDeviceIDs[board] < k3dfxFirstFullDevice) {
        pin_to_vga16();
        if (!renderer_is("tri3dfx.dll"))
            reload_renderer("tri3dfx.dll");
    } else if (renderer_is("tri3dfx.dll")) {
        reload_renderer("tridx6.dll");
    }
    // The list may have been built again above.
    const int vendor = g_GraphicsCardVendorIDs[board];
    const int device = g_GraphicsCardDeviceIDs[board];
    if ((vendor == kVendorIntel && device == kDeviceI740) ||
        (vendor == kVendorNvidiaSgs && (device == kDeviceRiva128 || device == kDeviceRiva128zx)))
        pin_to_vga16();
}

int hires_allowed() {
    return g_UseDirect3D != 0 && !renderer_is("trid3d.dll");
}

const char *api_label() {
    if (g_RendererDllPath[0] == '\0')
        return "3D API : None";
    if (renderer_is("trid3d.dll"))
        return "3D API : DirectX 5";
    if (renderer_is("tridx6.dll"))
        return "3D API : DirectX 6";
    if (renderer_is("tridx7.dll"))
        return "3D API : DirectX 7";
    if (renderer_is("tri3dfx.dll"))
        return "3D API : Voodoo Blit Emulation";
    if (renderer_is("trigl.dll"))
        return "3D API : OpenGL";
    return "3D API : Custom";
}

const char *halo_label(int mode) {
    if (mode == 0)
        return "Flashlight halo : Off";
    return mode == 1 ? "Flashlight halo : Simple" : "Flashlight halo : Complex";
}

const int kHaloModes = 3;

// One mode on or back, wrapping; a mode past Complex is taken as Complex.
void step_halo(int step) {
    const int mode = g_CGamePtr->halo_mode;
    const int from = mode < kHaloModes ? mode : kHaloModes - 1;
    g_CGamePtr->halo_mode = (from + kHaloModes + step) % kHaloModes;
}

// The rates offered are the fullscreen size's, so the size is read first.
void step_refresh_rate(int step) {
    int w = 0, h = 0;
    nocturne_window_fullscreen_size(&w, &h);
    nocturne_refresh_rate_cycle(step, w, h);
    nocturne_window_mode_reapply();
}

// Set while Options runs from a mission's pause menu: the mission sets its own
// mode as it loads, so only the window follows a pick there.
bool s_in_mission = false;

// The mode the front end now calls for: a new resolution, or acceleration
// turned on or off. The layout, the text's scale and the widescreen framing all
// follow the screen's size, so they change with it. A mode the screen refuses
// leaves the one it has; the renderer is made again at the new size.
void apply_front_end_mode() {
    int width = 0;
    int height = 0;
    nocturne_front_end_mode(&width, &height);
    if (width == g_WindowWidth && height == g_WindowHeight)
        return;
    if (nocturne_front_end_set_mode() != 0 && g_UseExternalRenderer != 0)
        engine_2d_c_resetGraphicsSystem_FUN_00402a70();
}

// --- Graphic Options ------------------------------------------------------------

// The card rules and the software ceiling decide the mode on either page: the
// Display page picks it, and the Graphic page's acceleration and card bound it.
// A mode either changes is applied to the window at once, and outside a
// mission to the screen as well.
class ModePage : public Page {
public:
    void build(Lines &) override {
        apply_card_rules();
        width_ = g_CGamePtr->game_pixx;
        height_ = g_CGamePtr->game_pixy;
    }

    // Where the shipped screen held a mode the renderer cannot reach.
    void before_swap() override {
        if (!hires_allowed() && g_CGamePtr->game_pixy > kSoftwareMaxHeight) {
            g_CGamePtr->game_pixy = kSoftwareMaxHeight;
            g_CGamePtr->game_pixx = 640;
        }
    }

    Outcome end_frame() override {
        if (g_CGamePtr->game_pixx != width_ || g_CGamePtr->game_pixy != height_)
            nocturne_window_set_size(g_CGamePtr->game_pixx, g_CGamePtr->game_pixy);
        if (!s_in_mission)
            apply_front_end_mode();
        return Page::end_frame();
    }

protected:
    int width_ = 0;
    int height_ = 0;
};

// --- Display Options ------------------------------------------------------------

enum DisplayLine {
    DISPLAY_MONITOR,
    DISPLAY_RESOLUTION,
    DISPLAY_WINDOW,
    DISPLAY_FULLSCREEN_SIZE,
    DISPLAY_REFRESH_RATE,
    DISPLAY_VSYNC,
    DISPLAY_FRAME_LIMIT,
    DISPLAY_WIDESCREEN,
    DISPLAY_CALIBRATION
};

class DisplayOptions : public ModePage {
public:
    const char *title() override {
        return localized("Display Options");
    }

    void build(Lines &lines) override {
        ModePage::build(lines);
        // Not where the system owns the display.
        const bool own_window = g_nocturne_fixed_display == 0;
        if (own_window)
            lines.add(DISPLAY_MONITOR, "%s%s", localized("Display : "),
                      nocturne_display_label(nocturne_display_index()));
        lines.add_localized(DISPLAY_RESOLUTION, nocturne_resolution_label(width_, height_));
        if (own_window) {
            const int mode = nocturne_window_mode_get();
            lines.add(DISPLAY_WINDOW, "%s%s", localized("Window : "),
                      localized(nocturne_window_mode_name(mode)));
            // What Fullscreen asks the display for; nothing else changes its mode.
            if (mode == NOCTURNE_WINDOW_MODE_FULLSCREEN) {
                lines.add(DISPLAY_FULLSCREEN_SIZE, "%s%s", localized("Fullscreen size : "),
                          localized(nocturne_fullscreen_size_name(nocturne_fullscreen_size_get())));
                const int hz = nocturne_refresh_rate_get();
                if (hz > 0)
                    lines.add(DISPLAY_REFRESH_RATE, "%s%d%s", localized("Refresh rate : "), hz,
                              localized(" Hz"));
                else
                    lines.add_localized(DISPLAY_REFRESH_RATE, "Refresh rate : Auto");
            }
        }
        lines.add_localized(DISPLAY_VSYNC, nocturne_vsync_get() != 0 ? "Vertical sync : On"
                                                                     : "Vertical sync : Off");
        const int limit = nocturne_frame_limit_get();
        if (limit > 0)
            lines.add(DISPLAY_FRAME_LIMIT, "%s%d%s", localized("Frame limit : "), limit,
                      localized(" fps"));
        else
            lines.add_localized(DISPLAY_FRAME_LIMIT, "Frame limit : Off");
        lines.add(DISPLAY_WIDESCREEN, "%s%s", localized("Widescreen : "),
                  localized(nocturne_widescreen_name(nocturne_widescreen_get())));
        lines.add_localized(DISPLAY_CALIBRATION, "Monitor calibration");
    }

    Outcome choose(int id, int step) override {
        CGame *game = g_CGamePtr;
        switch (id) {
        case DISPLAY_RESOLUTION:
            nocturne_resolution_step_where(
                game->game_pixx, game->game_pixy, step, hires_allowed() ? 0 : kSoftwareMaxHeight,
                nocturne_display_offers, &game->game_pixx, &game->game_pixy);
            break;
        case DISPLAY_WINDOW:
            nocturne_window_mode_cycle(step);
            break;
        case DISPLAY_MONITOR:
            nocturne_display_index_cycle(step);
            nocturne_window_mode_reapply();
            break;
        case DISPLAY_FULLSCREEN_SIZE:
            nocturne_fullscreen_size_cycle(step);
            nocturne_window_mode_reapply();
            break;
        case DISPLAY_REFRESH_RATE:
            step_refresh_rate(step);
            break;
        case DISPLAY_VSYNC:
            nocturne_vsync_cycle(step);
            break;
        case DISPLAY_FRAME_LIMIT:
            nocturne_frame_limit_cycle(step);
            break;
        case DISPLAY_WIDESCREEN:
            nocturne_widescreen_cycle(step);
            break;
        default: // DISPLAY_CALIBRATION
            core_menu_cpp_showCalibrationTest_FUN_00510ba0();
            break;
        }
        return STAY;
    }
};

// --- Graphic Options ------------------------------------------------------------

enum GraphicLine {
    GRAPHIC_ACCELERATION,
    GRAPHIC_API,
    GRAPHIC_CARD,
    GRAPHIC_BITS,
    GRAPHIC_UPSCALER,
    GRAPHIC_SHARPNESS,
    GRAPHIC_ANTIALIAS,
    GRAPHIC_HALO
};

class GraphicOptions : public ModePage {
public:
    const char *title() override {
        return localized("Graphic Options");
    }

    void build(Lines &lines) override {
        ModePage::build(lines);
        lines.add_localized(GRAPHIC_ACCELERATION,
                            g_UseDirect3D != 0 ? "Acceleration : On" : "Acceleration : Off");
        if (renderer_is("trigl.dll") && nocturne_gl_version_short()[0] != '\0')
            lines.add(GRAPHIC_API, "%s %s", localized("3D API : OpenGL"),
                      nocturne_gl_version_short());
        else
            lines.add_localized(GRAPHIC_API, api_label());
        if (g_GraphicsCardCount == 0)
            lines.add_localized(GRAPHIC_CARD, "No 3D Hardware detected");
        else
            lines.add(GRAPHIC_CARD, "%s%s (%d)", localized("3D Card : "),
                      g_GraphicsCardNames[g_CurrentGraphicsBoard], g_CurrentGraphicsBoard);
        lines.add(GRAPHIC_BITS, "%s%d", localized("Bits per pixel : "), g_CGamePtr->game_bpp);
        lines.add(GRAPHIC_UPSCALER, "%s%s", localized("Upscaler : "),
                  localized(nocturne_upscaler_name(nocturne_upscaler_get())));
        if (nocturne_upscaler_sharpens(nocturne_upscaler_get()))
            lines.add(GRAPHIC_SHARPNESS, "%s%d%%", localized("Sharpness : "),
                      nocturne_upscaler_sharpness_get());
        // The pass runs over the renderer's scene, which software has none of.
        if (g_UseDirect3D != 0)
            lines.add(GRAPHIC_ANTIALIAS, "%s%s", localized("Anti-aliasing : "),
                      localized(nocturne_antialias_name(nocturne_antialias_get())));
        lines.add_localized(GRAPHIC_HALO, halo_label(g_CGamePtr->halo_mode));
    }

    Outcome choose(int id, int step) override {
        CGame *game = g_CGamePtr;
        switch (id) {
        case GRAPHIC_ACCELERATION:
            if (g_UseDirect3D == 0) {
                nocturne_builtin_dll_snap(g_RendererDllPath);
                g_UseDirect3D = 1;
                reload_renderer(nullptr);
            } else {
                g_UseDirect3D = 0;
                engine_special_cpp_kill_FUN_005b71e0();
                g_GraphicsCardCount = 0;
            }
            break;
        case GRAPHIC_API:
            if (g_GraphicsCardVendorIDs[g_CurrentGraphicsBoard] != kVendor3dfx) {
                nocturne_builtin_dll_step(g_RendererDllPath);
                reload_renderer(nullptr);
            }
            break;
        case GRAPHIC_CARD:
            if (g_GraphicsCardCount == 0) {
                g_CurrentGraphicsBoard = 0;
            } else {
                g_CurrentGraphicsBoard = (g_CurrentGraphicsBoard + 1) % g_GraphicsCardCount;
                engine_special_cpp_selectCard_FUN_005b7d90(g_CurrentGraphicsBoard);
            }
            break;
        case GRAPHIC_BITS:
            game->game_bpp = game->game_bpp == 16 ? 32 : 16;
            break;
        case GRAPHIC_UPSCALER:
            nocturne_upscaler_cycle(step);
            break;
        case GRAPHIC_SHARPNESS:
            nocturne_upscaler_sharpness_cycle(step);
            break;
        case GRAPHIC_ANTIALIAS:
            nocturne_antialias_cycle(step);
            break;
        default: // GRAPHIC_HALO
            step_halo(step);
            break;
        }
        return STAY;
    }
};

// --- Gameplay Options ------------------------------------------------------------------

enum GameplayLine {
    GAMEPLAY_ALWAYS_RUN,
    GAMEPLAY_AIMING,
    GAMEPLAY_AUTO_HEALTH,
    GAMEPLAY_SUBTITLES,
    GAMEPLAY_FONT,
    GAMEPLAY_MENU_FONT,
    GAMEPLAY_RATING
};

const char *aiming_label(CGame *game) {
    switch (game->aim_mode) {
    case AIM_MODE_AUTO:
        return "Aiming : Auto";
    case AIM_MODE_SEMI_AUTO:
        return "Aiming : Kindof auto";
    case AIM_MODE_MANUAL:
        return "Aiming : Manual";
    default: // read from a bad INI, taken as Auto
        game->aim_mode = AIM_MODE_AUTO;
        return "Aiming : Auto";
    }
}

// Teen and Mature: the three flags move together.
void swap_rating() {
    CGame *game = g_CGamePtr;
    const int mature = (int)(game->nudity_flag == 0);
    game->nudity_flag = mature;
    game->blood_flag = mature;
    game->foul_language_flag = mature;
}

// How the game plays and reads, from the shipped Graphics and Control Options
// screens: the assists, the subtitles, the two fonts and the rating.
class Gameplay : public Page {
public:
    const char *title() override {
        return localized("Gameplay");
    }

    void build(Lines &lines) override {
        CGame *game = g_CGamePtr;
        lines.add_localized(GAMEPLAY_ALWAYS_RUN,
                            game->always_run != 0 ? "Always run : ON" : "Always run : OFF");
        lines.add_localized(GAMEPLAY_AIMING, aiming_label(game));
        lines.add_localized(GAMEPLAY_AUTO_HEALTH, game->auto_use_health != 0
                                                      ? "Auto use health : On"
                                                      : "Auto use health : Off");
        lines.add_localized(GAMEPLAY_SUBTITLES,
                            game->subtitle_mode != 0 ? "Subtitles : On" : "Subtitles : Off");
        lines.add(GAMEPLAY_FONT, "%s%s", localized("Text font : "),
                  localized(nocturne_os_font_name(nocturne_os_font_get())));
        lines.add(GAMEPLAY_MENU_FONT, "%s%s", localized("Menu text : "),
                  localized(nocturne_menu_font_name(nocturne_menu_font_get())));
        // A build that can never show more has no rating to pick.
        if (game->quimby_flag == 0)
            lines.add_localized(GAMEPLAY_RATING,
                                game->nudity_flag != 0 ? "Rating: Mature" : "Rating: Teen");
    }

    Outcome choose(int id, int step) override {
        CGame *game = g_CGamePtr;
        switch (id) {
        case GAMEPLAY_ALWAYS_RUN:
            game->always_run = (int)(game->always_run == 0);
            break;
        case GAMEPLAY_AIMING:
            game->aim_mode = game->aim_mode == AIM_MODE_AUTO ? AIM_MODE_MANUAL : AIM_MODE_AUTO;
            break;
        case GAMEPLAY_AUTO_HEALTH:
            game->auto_use_health = (int)(game->auto_use_health == 0);
            break;
        case GAMEPLAY_SUBTITLES:
            game->subtitle_mode = (int)(game->subtitle_mode == 0);
            break;
        case GAMEPLAY_FONT:
            nocturne_os_font_cycle(step);
            break;
        case GAMEPLAY_MENU_FONT:
            nocturne_menu_font_cycle(step);
            // The editor and a short window keep the font they have.
            if (g_WindowHeight > 240 &&
                (g_CDemonMissionPtr == nullptr || g_CDemonMissionPtr->is_in_editor == 0))
                g_EditorFont = nocturne_menu_font();
            break;
        default: // GAMEPLAY_RATING
            swap_rating();
            break;
        }
        return STAY;
    }
};

void gameplay_menu() {
    core_game_cpp_CGame_saveClockTime_FUN_004d7d80(g_CGamePtr);
    Gameplay page;
    nocturne_menu::run(page);
}

// --- Control Options ------------------------------------------------------------------

// Control Options, and a mode left changed goes on to that mode's bindings.
void control_options() {
    const EControlMode before = g_CGamePtr->game_control;
    nocturne_control_options_menu();
    if (before != g_CGamePtr->game_control)
        nocturne_key_bindings_menu();
}

// --- Options ---------------------------------------------------------------------

enum OptionsLine {
    OPTIONS_GAMEPLAY,
    OPTIONS_GRAPHIC,
    OPTIONS_DISPLAY,
    OPTIONS_SOUND,
    OPTIONS_CONTROL,
    OPTIONS_CHEATS,
    OPTIONS_DEVELOPER,
    OPTIONS_CREDITS
};

class Options : public Page {
public:
    explicit Options(int initialize_systems) : initialize_systems_(initialize_systems) {}

    const char *title() override {
        return localized("Option Menu");
    }

    void build(Lines &lines) override {
        // The shipped screen's, every frame: whoever is playing, Options
        // shows the Stranger's controls.
        g_CGamePtr->hero_number = HERO_TYPE_STRANGER;
        lines.add_localized(OPTIONS_GAMEPLAY, "Gameplay options");
        lines.add_localized(OPTIONS_GRAPHIC, "Graphic options");
        lines.add_localized(OPTIONS_DISPLAY, "Display options");
        lines.add_localized(OPTIONS_SOUND, "Sound options");
        lines.add_localized(OPTIONS_CONTROL, "Control options");
        lines.add_localized(OPTIONS_CHEATS, "Cheats");
#if NOCTURNE_EDITOR_BUILD
        // Not from a mission's pause menu, which has the editor's own.
        if (initialize_systems_ == 0)
            lines.add_localized(OPTIONS_DEVELOPER, "Developer tools");
#endif
        lines.add_localized(OPTIONS_CREDITS, "Credits");
    }

    Outcome choose(int id, int) override {
        switch (id) {
        case OPTIONS_GRAPHIC:
            nocturne_graphics_options_menu();
            break;
        case OPTIONS_DISPLAY:
            nocturne_display_options_menu();
            break;
        case OPTIONS_GAMEPLAY:
            gameplay_menu();
            break;
        case OPTIONS_SOUND:
            nocturne_sound_options_menu();
            break;
        case OPTIONS_CONTROL:
            control_options();
            break;
        case OPTIONS_CHEATS:
            nocturne_cheats_menu();
            engine_2d_c_clearInputAndWait_FUN_00403260();
            break;
#if NOCTURNE_EDITOR_BUILD
        case OPTIONS_DEVELOPER:
            core_sound_cpp_CSound_reset_FUN_005b39a0(g_CSoundPtr);
            core_main_c_showDeveloperToolsMenu_FUN_005073a0();
            core_sound_cpp_CSound_configure_FUN_005b3830(g_CSoundPtr);
            engine_2d_c_clearInputAndWait_FUN_00403260();
            break;
#endif
        default: // OPTIONS_CREDITS
            core_game_cpp_CGame_rollCredits_FUN_004e4010(g_CGamePtr);
            core_sound_cpp_CSound_configure_FUN_005b3830(g_CSoundPtr);
            break;
        }
        return STAY;
    }

private:
    int initialize_systems_;
};

} // namespace

// The menu's music, and the reset after it. Over the game's sound the pause
// menu holds, which a reset would cost, the music starts without one and only
// the menu's own sounds stop after (game/pause_sound.h).
extern "C" void nocturne_options_menu(int initialize_systems) {
    if (initialize_systems != 0) {
        if (nocturne_pause_sound_held() != 0)
            nocturne_pause_sound_menu_music();
        else
            core_sound_cpp_CSound_configure_FUN_005b3830(g_CSoundPtr);
        core_moon_cpp_CMoon_init_FUN_00529ae0(&g_CMoonInstance);
    }
    core_game_cpp_CGame_saveClockTime_FUN_004d7d80(g_CGamePtr);
    s_in_mission = initialize_systems != 0;
    Options page(initialize_systems);
    nocturne_menu::run(page);
    s_in_mission = false;
    if (initialize_systems != 0) {
        core_moon_cpp_CMoon_free_FUN_00529ce0(&g_CMoonInstance);
        if (nocturne_pause_sound_held() != 0)
            nocturne_pause_sound_quiet();
        else
            core_sound_cpp_CSound_reset_FUN_005b39a0(g_CSoundPtr);
    }
    core_inivar_cpp_writeIniData_FUN_004fc510();
}

namespace {

// Either page reads the cards afresh, as the shipped screen did, since the
// card rules decide the mode on both.
void run_mode_page(ModePage &page) {
    core_game_cpp_CGame_saveClockTime_FUN_004d7d80(g_CGamePtr);
    list_cards();
    if (g_GraphicsCardCount <= g_CurrentGraphicsBoard)
        g_CurrentGraphicsBoard = 0;
    nocturne_menu::run(page);
}

} // namespace

extern "C" void nocturne_graphics_options_menu(void) {
    GraphicOptions page;
    run_mode_page(page);
}

extern "C" void nocturne_display_options_menu(void) {
    DisplayOptions page;
    run_mode_page(page);
}

#endif // !NOCTURNE_AUTHENTIC_MENU
