// =============================================================================
// OPTIONS MENU — Options, and the Graphic, Display and Gameplay pages under it
// =============================================================================
//
// The shipped Graphics Options screen's lines, split between the renderer's
// page and the display's, and a Gameplay page for what is neither display nor
// device: what each line reads, what a press on it changes, and the cards and
// renderers the shipped screen pinned to a mode, checked every frame on both.

#include "front_support.h"
#include "game/options_menu.h"
#include "nocturne_test.h"

#include <string>
#include <vector>

namespace {

using front_support::game;
using front_support::last;
using front_support::lines_of;
using front_support::Press;
using front_support::stand;

enum { OPT_GAMEPLAY, OPT_GRAPHIC, OPT_DISPLAY, OPT_SOUND, OPT_CONTROL, OPT_CHEATS, OPT_CREDITS };
// Software with the standard upscaler, where the halo follows it.
enum { G_ACCEL, G_API, G_CARD, G_BITS, G_UPSCALER, G_NEXT };
const int G_HALO = G_NEXT;
// Windowed, where Fullscreen's two lines are not listed.
enum { D_MONITOR, D_RESOLUTION, D_WINDOW, D_VSYNC, D_FRAME_LIMIT, D_WIDESCREEN, D_CALIBRATION };
enum { P_ALWAYS_RUN, P_AIMING, P_AUTO_HEALTH, P_SUBTITLES, P_FONT, P_MENU_FONT, P_RATING };

const char kGraphic[] = "Graphic Options";
const char kDisplay[] = "Display Options";
const char kGameplay[] = "Gameplay";

Press pick(int line, bool left = false) {
    Press press;
    press.line = line;
    press.left = left;
    return press;
}

// Runs Graphic Options over `presses`, then lets it go.
void graphics(std::initializer_list<Press> presses) {
    stand.presses = presses;
    nocturne_graphics_options_menu();
}

// Runs Display Options over `presses`, then lets it go.
void display(std::initializer_list<Press> presses) {
    stand.presses = presses;
    nocturne_display_options_menu();
}

// Runs Gameplay, from Options, over `presses`.
void gameplay(std::initializer_list<Press> presses) {
    stand.presses = presses;
    stand.presses.push_front(pick(OPT_GAMEPLAY));
    nocturne_options_menu(0);
}

// The Graphic Options line at `index` on its last frame.
std::string graphic_line(int index) {
    return lines_of(kGraphic).at((size_t)index);
}

// The Display Options line at `index` on its last frame.
std::string display_line(int index) {
    return lines_of(kDisplay).at((size_t)index);
}

void accelerate(const char *dll) {
    g_UseDirect3D = 1;
    snprintf(g_RendererDllPath, sizeof(g_RendererDllPath), "%s", dll);
}

void cards(std::vector<std::string> names, std::vector<int> vendors, std::vector<int> devices) {
    stand.cards = names;
    stand.vendors = vendors;
    stand.devices = devices;
}

} // namespace

// --- Options -------------------------------------------------------------------

// Over the game's sound the pause menu holds, the music starts without a reset
// and only the menu's own sounds stop after: the game carries on from where it
// was.
NOCTURNE_TEST(options_leaves_a_held_game_sound_alone) {
    stand.reset();
    stand.pause_held = 1;
    nocturne_options_menu(1);
    CHECK(stand.in_order({"pauseMenuMusic", "moonInit", "saveClockTime", "swap", "moonFree",
                          "pauseQuiet", "writeIni"}));
    CHECK_EQ(stand.count("soundConfigure") + stand.count("soundReset"), 0);
}

// From a mission's pause, the music and the moon start and stop with the
// screen; from the main menu they are already up. Either way the settings
// are written as it closes.
NOCTURNE_TEST(options_starts_what_it_needs_and_saves) {
    stand.reset();
    nocturne_options_menu(1);
    CHECK(stand.in_order({"soundConfigure", "moonInit", "saveClockTime", "swap", "moonFree",
                          "soundReset", "writeIni"}));

    stand.reset();
    game->hero_number = HERO_TYPE_GABRIELLA;
    nocturne_options_menu(0);
    CHECK_EQ(stand.count("moonInit") + stand.count("moonFree"), 0);
    CHECK_EQ(stand.count("writeIni"), 1);
    CHECK(game->hero_number == HERO_TYPE_STRANGER);
    CHECK_EQ(last().title, std::string("Option Menu"));
    const std::vector<std::string> lines = {
        "Gameplay options", "Graphic options", "Display options", "Sound options",
        "Control options",  "Cheats",          "Credits"};
    CHECK(last().lines == lines);
    CHECK_EQ(last().y, nocturne_menu_titled_y((int)lines.size()));
}

NOCTURNE_TEST(each_options_line_opens_its_screen) {
    const struct {
        int line;
        std::vector<std::string> calls;
    } cases[] = {
        {OPT_CREDITS, {"credits", "soundConfigure"}},
        {OPT_CHEATS, {"cheats", "clearInput"}},
    };
    for (const auto &c : cases) {
        stand.reset();
        stand.presses = {pick(c.line)};
        nocturne_options_menu(0);
        CHECK_AT(stand.in_order(c.calls), c.calls[0]);
    }

    stand.reset();
    stand.presses = {pick(OPT_GRAPHIC)};
    nocturne_options_menu(0);
    CHECK_EQ(stand.frames[1].title, std::string(kGraphic));

    stand.reset();
    stand.presses = {pick(OPT_DISPLAY)};
    nocturne_options_menu(0);
    CHECK_EQ(stand.frames[1].title, std::string(kDisplay));

    stand.reset();
    stand.presses = {pick(OPT_GAMEPLAY)};
    nocturne_options_menu(0);
    CHECK_EQ(stand.frames[1].title, std::string(kGameplay));
    CHECK_EQ(stand.count("saveClockTime"), 2);

    stand.reset();
    stand.presses = {pick(OPT_SOUND)};
    nocturne_options_menu(0);
    CHECK_EQ(stand.frames[1].title, std::string("Sound Options"));

    stand.reset();
    stand.presses = {pick(OPT_CONTROL)};
    nocturne_options_menu(0);
    CHECK_EQ(stand.frames[1].title, std::string("Control Options"));
}

// Leaving Control Options in another mode goes on to that mode's bindings.
NOCTURNE_TEST(a_new_control_mode_goes_on_to_its_keys) {
    Press escape;
    escape.escape = true;
    stand.reset();
    stand.presses = {pick(OPT_CONTROL), escape};
    nocturne_options_menu(0);
    CHECK_EQ(stand.count("list"), 0);

    // Keyboard to mouse, then out.
    stand.reset();
    stand.presses = {pick(OPT_CONTROL), pick(0), escape};
    nocturne_options_menu(0);
    CHECK_EQ(stand.count("list"), 1);
    CHECK_EQ(stand.list_title, std::string("Edit key settings"));
}

// --- Graphic Options ---------------------------------------------------------------

NOCTURNE_TEST(graphic_options_reads_the_renderer) {
    stand.reset();
    g_CurrentGraphicsBoard = 3;
    graphics({});
    CHECK_EQ(g_CurrentGraphicsBoard, 0); // past the cards listed
    CHECK(stand.in_order({"saveClockTime", "buildCardList", "swap"}));
    const std::vector<std::string> lines = {"Acceleration : Off",      "3D API : None",
                                            "No 3D Hardware detected", "Bits per pixel : 16",
                                            "Upscaler : Standard",     "Flashlight halo : Off"};
    CHECK(lines_of(kGraphic) == lines);
    CHECK_EQ(last().y, nocturne_menu_titled_y((int)lines.size()));

    // FSR has its sharpness, and the halo is still last.
    stand.reset();
    stand.upscaler = NOCTURNE_UPSCALER_FSR;
    game->halo_mode = 1;
    game->game_bpp = 32;
    cards({"Riva"}, {0x10de}, {0x20});
    graphics({});
    CHECK_EQ(graphic_line(G_CARD), std::string("3D Card : Riva (0)"));
    CHECK_EQ(graphic_line(G_BITS), std::string("Bits per pixel : 32"));
    CHECK_EQ(graphic_line(G_UPSCALER), std::string("Upscaler : FSR"));
    CHECK_EQ(graphic_line(G_NEXT), std::string("Sharpness : 50%"));
    CHECK_EQ(graphic_line(G_NEXT + 1), std::string("Flashlight halo : Simple"));
    CHECK_EQ(lines_of(kGraphic).size(), (size_t)7);

    stand.reset();
    game->halo_mode = 2;
    graphics({});
    CHECK_EQ(graphic_line(G_HALO), std::string("Flashlight halo : Complex"));
}

// --- Display Options ---------------------------------------------------------------

NOCTURNE_TEST(display_options_reads_the_display) {
    stand.reset();
    g_CurrentGraphicsBoard = 3;
    display({});
    CHECK_EQ(g_CurrentGraphicsBoard, 0); // the cards listed here too
    CHECK(stand.in_order({"saveClockTime", "buildCardList", "swap"}));
    const std::vector<std::string> lines = {"Display : 1 (Screen)", "Resolution : 640x480",
                                            "Window : Windowed",    "Vertical sync : On",
                                            "Frame limit : Off",    "Widescreen : Pan & scan",
                                            "Monitor calibration"};
    CHECK(lines_of(kDisplay) == lines);
    CHECK_EQ(last().y, nocturne_menu_titled_y((int)lines.size()));

    // A display the system owns has no Window or Display line.
    stand.reset();
    g_nocturne_fixed_display = 1;
    stand.vsync = 0;
    stand.frame_limit = 60;
    display({});
    const std::vector<std::string> owned = {"Resolution : 640x480", "Vertical sync : Off",
                                            "Frame limit : 60 fps", "Widescreen : Pan & scan",
                                            "Monitor calibration"};
    CHECK(lines_of(kDisplay) == owned);
    g_nocturne_fixed_display = 0;

    // Fullscreen has what it asks the display for.
    stand.reset();
    stand.window_mode = 1;
    display({});
    CHECK_EQ(display_line(D_WINDOW), std::string("Window : Fullscreen"));
    CHECK_EQ(display_line(3), std::string("Fullscreen size : Game"));
    CHECK_EQ(display_line(4), std::string("Refresh rate : Auto"));

    // A rate the player picked is shown in hertz.
    stand.reset();
    stand.window_mode = 1;
    stand.refresh_rate = 144;
    display({});
    CHECK_EQ(display_line(4), std::string("Refresh rate : 144 Hz"));
}

// Each line's label and its value are looked up apart, so a message list can
// translate both; a key it doesn't have stays English.
NOCTURNE_TEST(the_display_lines_translate_label_and_value) {
    stand.reset();
    stand.window_mode = 1;
    stand.refresh_rate = 60;
    stand.frame_limit = 144;
    stand.translations = {{"Window : ", "Tryb okna: "},         {"Fullscreen", "Pełny ekran"},
                          {"Fullscreen size : ", "Rozmiar: "},  {"Game", "Jak w grze"},
                          {"Refresh rate : ", "Odświeżanie: "}, {"Vertical sync : On", "VSync: Wł"},
                          {"Frame limit : ", "Limit klatek: "}, {" fps", " kl./s"},
                          {"Widescreen : ", "Panorama: "}};
    display({});
    CHECK_EQ(display_line(D_WINDOW), std::string("Tryb okna: Pełny ekran"));
    CHECK_EQ(display_line(3), std::string("Rozmiar: Jak w grze"));
    CHECK_EQ(display_line(4), std::string("Odświeżanie: 60 Hz"));
    CHECK_EQ(display_line(5), std::string("VSync: Wł"));
    CHECK_EQ(display_line(6), std::string("Limit klatek: 144 kl./s"));
    CHECK_EQ(display_line(7), std::string("Panorama: Pan & scan"));
}

// The halo cycles through its three modes either way; one past them is taken
// as the last.
NOCTURNE_TEST(the_halo_cycles) {
    const struct {
        int from;
        bool left;
        int to;
    } cases[] = {{0, false, 1}, {1, false, 2}, {2, false, 0}, {0, true, 2},
                 {1, true, 0},  {7, false, 0}, {7, true, 1}};
    for (const auto &c : cases) {
        stand.reset();
        game->halo_mode = c.from;
        graphics({pick(G_HALO, c.left)});
        CHECK_EQ_AT(game->halo_mode, c.to, std::to_string(c.from) + (c.left ? " back" : " on"));
    }
}

// Each renderer by name, OpenGL with its version when it has one.
NOCTURNE_TEST(the_api_line_names_the_renderer) {
    const struct {
        const char *dll;
        const char *version;
        const char *line;
    } cases[] = {
        {"trid3d.dll", "", "3D API : DirectX 5"},
        {"TRIDX6.DLL", "", "3D API : DirectX 6"},
        {"tridx7.dll", "", "3D API : DirectX 7"},
        {"tri3dfx.dll", "", "3D API : Voodoo Blit Emulation"},
        {"trigl.dll", "", "3D API : OpenGL"},
        {"trigl.dll", "3.3", "3D API : OpenGL 3.3"},
        {"mine.dll", "", "3D API : Custom"},
        {"mine.dll", "3.3", "3D API : Custom"},
    };
    for (const auto &c : cases) {
        stand.reset();
        snprintf(g_RendererDllPath, sizeof(g_RendererDllPath), "%s", c.dll);
        stand.gl_version = c.version;
        graphics({});
        CHECK_EQ_AT(graphic_line(G_API), std::string(c.line), c.dll);
    }
}

// The resolution steps through the table, held to 640x480 where the renderer
// cannot go higher; a size that changes applies at once.
NOCTURNE_TEST(the_resolution_steps_and_applies) {
    stand.reset();
    accelerate("trigl.dll");
    display({pick(D_RESOLUTION)});
    CHECK_EQ(game->game_pixx, 800);
    CHECK_EQ(stand.count("setSize 800x600"), 1);
    CHECK_EQ(stand.count("resolutionStep filtered"), 1); // what the display offers

    stand.reset();
    accelerate("trigl.dll");
    display({pick(D_RESOLUTION, true)});
    CHECK_EQ(game->game_pixx, 1024);

    // trid3d.dll, or no acceleration, stops at 640x480.
    stand.reset();
    accelerate("trid3d.dll");
    display({pick(D_RESOLUTION)});
    CHECK_EQ(game->game_pixx, 640);
    CHECK_EQ(stand.count("setSize 640x480"), 0);

    // And holds a larger mode there, the window following, on either page:
    // acceleration is turned off on the other one.
    stand.reset();
    game->game_pixx = 800;
    game->game_pixy = 600;
    display({});
    CHECK_EQ(game->game_pixy, 480);
    CHECK_EQ(stand.count("setSize 640x480"), 1);

    // A height alone is a change of size too.
    stand.reset();
    game->game_pixy = 600;
    graphics({});
    CHECK_EQ(game->game_pixy, 480);
    CHECK_EQ(stand.count("setSize 640x480"), 1);

    stand.reset();
    accelerate("trigl.dll");
    game->game_pixx = 800;
    game->game_pixy = 600;
    display({});
    CHECK_EQ(game->game_pixy, 600);
}

// A mode the front end now calls for is taken at once, from the main menu and
// from a mission's pause, and one the screen refuses is not asked for again.
NOCTURNE_TEST(a_new_front_end_mode_applies_at_once) {
    stand.reset();
    stand.front_end_width = 800;
    stand.front_end_height = 600;
    display({});
    CHECK_EQ(stand.count("frontEndSetMode"), 1); // the next frame finds it taken
    CHECK_EQ(g_WindowWidth, 800);
    CHECK_EQ(g_WindowHeight, 600);

    stand.reset();
    stand.front_end_width = 800;
    stand.front_end_height = 600;
    stand.front_end_takes = 0;
    display({});
    CHECK_EQ(stand.count("frontEndSetMode"), 1);
    CHECK_EQ(g_WindowWidth, 640);

    stand.reset();
    stand.front_end_width = 800;
    stand.front_end_height = 600;
    stand.presses = {pick(OPT_DISPLAY)};
    nocturne_options_menu(1);
    CHECK_EQ(stand.count("frontEndSetMode"), 1);
    CHECK_EQ(g_WindowWidth, 800);
    CHECK_EQ(g_WindowHeight, 600);
}

// The renderer may be drawing this screen, so before it is unloaded the screen
// goes to software, and after it is loaded the mode is set again. The same from
// a mission's pause.
NOCTURNE_TEST(a_renderer_drawing_the_screen_is_let_go_first) {
    stand.reset();
    accelerate("trigl.dll");
    graphics({pick(G_API)});
    CHECK(stand.in_order({"frontEndSoftware", "kill", "load tridx7.dll", "frontEndSetMode"}));

    stand.reset();
    accelerate("trigl.dll");
    graphics({pick(G_ACCEL)});
    CHECK(stand.in_order({"frontEndSoftware", "kill", "frontEndSetMode"}));

    stand.reset();
    accelerate("trigl.dll");
    stand.presses = {pick(OPT_GRAPHIC), pick(G_API)};
    nocturne_options_menu(1);
    CHECK(stand.in_order({"frontEndSoftware", "kill", "load tridx7.dll", "frontEndSetMode"}));
}

// Acceleration on loads the renderer, the built-in one where none is named,
// and lists its cards; off lets it go with them.
NOCTURNE_TEST(acceleration_loads_and_lets_go) {
    stand.reset();
    cards({"Card"}, {0x10de}, {0x20});
    graphics({pick(G_ACCEL)});
    CHECK_EQ(g_UseDirect3D, 1);
    CHECK(stand.in_order({"snap", "kill", "load trigl.dll", "buildCardList"}));
    CHECK_EQ(g_GraphicsCardCount, 1);
    CHECK_EQ(graphic_line(G_ACCEL), std::string("Acceleration : On"));

    // A renderer that will not load takes acceleration and the cards with it.
    stand.reset();
    stand.renderer_loads = 0;
    cards({"Card"}, {0x10de}, {0x20});
    graphics({pick(G_ACCEL)});
    CHECK_EQ(g_UseDirect3D, 0);
    CHECK_EQ(g_GraphicsCardCount, 0);

    stand.reset();
    accelerate("trigl.dll");
    cards({"Card"}, {0x10de}, {0x20});
    graphics({pick(G_ACCEL)});
    CHECK_EQ(g_UseDirect3D, 0);
    CHECK_EQ(g_GraphicsCardCount, 0);
    CHECK_EQ(stand.count("kill"), 1);
}

// The API line steps to the next built-in renderer and loads it, except on a
// card only tri3dfx.dll can drive.
NOCTURNE_TEST(the_api_steps_the_renderer) {
    stand.reset();
    accelerate("trigl.dll");
    graphics({pick(G_API)});
    CHECK(stand.in_order({"step", "kill", "load tridx7.dll"}));

    stand.reset();
    cards({"Voodoo"}, {0x121a}, {6});
    graphics({pick(G_API)});
    CHECK_EQ(stand.count("step"), 0);
}

// The card line moves to the next card and selects it, wrapping; with none
// there is no card but the first.
NOCTURNE_TEST(the_card_line_steps_the_card) {
    stand.reset();
    cards({"One", "Two"}, {0x10de, 0x10de}, {0x20, 0x20});
    graphics({pick(G_CARD), pick(G_CARD)});
    CHECK(stand.in_order({"selectCard 1", "selectCard 0"}));
    CHECK_EQ(g_CurrentGraphicsBoard, 0);

    stand.reset();
    g_CurrentGraphicsBoard = 2;
    g_GraphicsCardCount = 0;
    graphics({pick(G_CARD)});
    CHECK_EQ(g_CurrentGraphicsBoard, 0);
    CHECK_EQ(stand.count("selectCard 0"), 0);
}

NOCTURNE_TEST(the_other_graphic_lines) {
    stand.reset();
    graphics({pick(G_BITS), pick(G_UPSCALER)});
    CHECK_EQ(game->game_bpp, 32);
    CHECK_EQ(stand.count("upscalerCycle 1"), 1);

    stand.reset();
    game->game_bpp = 32;
    stand.upscaler = NOCTURNE_UPSCALER_FSR;
    graphics({pick(G_BITS), pick(G_NEXT, true)});
    CHECK_EQ(game->game_bpp, 16);
    CHECK_EQ(stand.count("sharpnessCycle -1"), 1);
}

// The display lines each step their setting, and those that change the window
// push it at once; Fullscreen's refresh rates are those of the size it shows.
NOCTURNE_TEST(the_display_lines_step_and_apply) {
    stand.reset();
    display({pick(D_WINDOW, true), pick(D_MONITOR), pick(D_VSYNC, true), pick(D_FRAME_LIMIT, true),
             pick(D_WIDESCREEN, true), pick(D_CALIBRATION)});
    CHECK_EQ(stand.count("windowCycle -1"), 1);
    CHECK(stand.in_order({"displayCycle 1", "reapply"}));
    CHECK_EQ(stand.count("vsyncCycle -1"), 1);
    CHECK_EQ(stand.count("frameLimitCycle -1"), 1);
    CHECK_EQ(stand.count("widescreenCycle -1"), 1);
    CHECK_EQ(stand.count("calibration"), 1);

    stand.reset();
    stand.window_mode = 1;
    display({pick(3), pick(4, true)}); // the size, then the rate
    CHECK(stand.in_order({"sizeCycle 1", "reapply", "refreshCycle -1 1920x1080", "reapply"}));
}

// Anti-aliasing is listed while the renderer is up, after the upscaler, and
// steps both ways; software, which it does nothing for, has no such line.
NOCTURNE_TEST(anti_aliasing_is_a_line_with_acceleration) {
    stand.reset();
    accelerate("trigl.dll");
    graphics({pick(G_NEXT), pick(G_NEXT, true)});
    CHECK_EQ(stand.count("antialiasCycle 1"), 1);
    CHECK_EQ(stand.count("antialiasCycle -1"), 1);
    CHECK_EQ(graphic_line(G_NEXT), std::string("Anti-aliasing : Off"));

    stand.reset();
    accelerate("trigl.dll");
    stand.antialias = NOCTURNE_ANTIALIAS_FXAA;
    graphics({});
    CHECK_EQ(graphic_line(G_NEXT), std::string("Anti-aliasing : FXAA"));
    CHECK_EQ(graphic_line(G_NEXT + 1), std::string("Flashlight halo : Off"));
}

// The cards the shipped screen pinned: early 3dfx parts to tri3dfx.dll at
// 640x480x16, any other card away from it, and the i740 and the Riva 128s to
// 640x480x16.
NOCTURNE_TEST(the_pinned_cards) {
    stand.reset();
    accelerate("trigl.dll");
    cards({"Voodoo2"}, {0x121a}, {2});
    game->game_pixx = 800;
    game->game_pixy = 600;
    game->game_bpp = 32;
    graphics({});
    CHECK_EQ(std::string(g_RendererDllPath), std::string("tri3dfx.dll"));
    CHECK(stand.in_order({"kill", "load tri3dfx.dll", "buildCardList"}));
    CHECK_EQ(game->game_bpp, 16);
    CHECK_EQ(game->game_pixy, 480);

    // Already there, it stays.
    stand.reset();
    accelerate("tri3dfx.dll");
    cards({"Voodoo2"}, {0x121a}, {2});
    graphics({});
    CHECK_EQ(stand.count("kill"), 0);

    // A Banshee, or any other card, is taken off it.
    stand.reset();
    accelerate("tri3dfx.dll");
    cards({"Banshee"}, {0x121a}, {6});
    graphics({});
    CHECK_EQ(std::string(g_RendererDllPath), std::string("tridx6.dll"));

    const struct {
        int vendor;
        int device;
        bool pinned;
    } others[] = {{0x8086, 0x7800, true}, {0x8086, 0x7801, false}, {0x12d2, 0x18, true},
                  {0x12d2, 0x19, true},   {0x12d2, 0x20, false},   {0x10de, 0x18, false}};
    for (const auto &c : others) {
        stand.reset();
        accelerate("trigl.dll");
        cards({"Card"}, {c.vendor}, {c.device});
        game->game_bpp = 32;
        graphics({});
        CHECK_EQ_AT(game->game_bpp == 16, c.pinned, std::to_string(c.vendor));
    }

    // Without acceleration, or a card, nothing is pinned.
    stand.reset();
    cards({"Voodoo2"}, {0x121a}, {2});
    game->game_bpp = 32;
    graphics({});
    CHECK_EQ(game->game_bpp, 32);

    // The Display page pins the mode as well, since it picks it.
    stand.reset();
    accelerate("trigl.dll");
    cards({"i740"}, {0x8086}, {0x7800});
    game->game_pixx = 800;
    game->game_pixy = 600;
    display({});
    CHECK_EQ(game->game_pixy, 480);
    CHECK_EQ(game->game_bpp, 16);
}

// --- Gameplay ------------------------------------------------------------------------

NOCTURNE_TEST(gameplay_reads_and_changes_its_settings) {
    stand.reset();
    gameplay({pick(P_ALWAYS_RUN), pick(P_AIMING), pick(P_AUTO_HEALTH), pick(P_SUBTITLES),
              pick(P_FONT, true), pick(P_RATING)});
    const std::vector<std::string> lines = {
        "Always run : ON",    "Aiming : Manual",    "Auto use health : On", "Subtitles : On",
        "Text font : Bitmap", "Menu text : Dialog", "Rating: Mature"};
    CHECK(lines_of(kGameplay) == lines);
    CHECK_EQ(last().title, std::string(kGameplay));
    CHECK_EQ(last().y, NOCTURNE_MENU_TITLE_Y);
    CHECK_EQ(game->always_run, 1);
    CHECK_EQ((int)game->aim_mode, (int)AIM_MODE_MANUAL);
    CHECK_EQ(game->auto_use_health, 1);
    CHECK_EQ(game->subtitle_mode, 1);
    CHECK_EQ(stand.count("osFontCycle -1"), 1);
    CHECK_EQ(game->nudity_flag, 1);
    CHECK_EQ(game->blood_flag, 1);
    CHECK_EQ(game->foul_language_flag, 1);

    // And back; a build that can show no more has no rating line.
    stand.reset();
    game->always_run = 1;
    game->aim_mode = AIM_MODE_MANUAL;
    game->auto_use_health = 1;
    game->quimby_flag = 1;
    game->subtitle_mode = 1;
    game->nudity_flag = 1;
    gameplay({pick(P_ALWAYS_RUN), pick(P_AIMING), pick(P_AUTO_HEALTH), pick(P_SUBTITLES),
              pick(P_RATING - 1)});
    CHECK_EQ(lines_of(kGameplay).size(), (size_t)6);
    CHECK_EQ(lines_of(kGameplay)[0], std::string("Always run : OFF"));
    CHECK_EQ(lines_of(kGameplay)[2], std::string("Auto use health : Off"));
    CHECK_EQ(game->always_run, 0);
    CHECK_EQ((int)game->aim_mode, (int)AIM_MODE_AUTO);
    CHECK_EQ(game->auto_use_health, 0);
    CHECK_EQ(game->subtitle_mode, 0);
    CHECK_EQ(game->nudity_flag, 1);
}

// Aiming reads its three modes and steps between Auto and Manual; Kindof auto,
// or a mode from a bad INI, goes to Auto.
NOCTURNE_TEST(aiming_reads_three_and_steps_two) {
    stand.reset();
    game->aim_mode = AIM_MODE_SEMI_AUTO;
    gameplay({});
    CHECK_EQ(lines_of(kGameplay)[P_AIMING], std::string("Aiming : Kindof auto"));
    gameplay({pick(P_AIMING)});
    CHECK_EQ((int)game->aim_mode, (int)AIM_MODE_AUTO);

    stand.reset();
    game->aim_mode = (EAimMode)7;
    gameplay({});
    CHECK_EQ((int)game->aim_mode, (int)AIM_MODE_AUTO);
    CHECK_EQ(lines_of(kGameplay)[P_AIMING], std::string("Aiming : Auto"));
}

// The menu font applies at once, but not to the editor or a short window.
NOCTURNE_TEST(the_menu_font_applies_where_it_can) {
    stand.reset();
    gameplay({pick(P_MENU_FONT)});
    CHECK_EQ(stand.count("menuFontCycle 1"), 1);
    CHECK(g_EditorFont != nullptr);

    stand.reset();
    g_CDemonMissionPtr = front_support::mission;
    front_support::mission->is_in_editor = 0;
    gameplay({pick(P_MENU_FONT)});
    CHECK(g_EditorFont != nullptr);

    stand.reset();
    g_CDemonMissionPtr = front_support::mission;
    front_support::mission->is_in_editor = 1;
    gameplay({pick(P_MENU_FONT)});
    CHECK(g_EditorFont == nullptr);

    stand.reset();
    g_WindowHeight = 240;
    gameplay({pick(P_MENU_FONT)});
    CHECK(g_EditorFont == nullptr);
}

NOCTURNE_TEST_MAIN()
