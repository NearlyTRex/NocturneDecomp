#include "core/main/main.h"

#include "buildversion.h"
#include "common/error/fatalerror.h"
#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfilter/demonfilter.h"
#include "core/dfilter/filtercache.h"
#include "core/dfont/dfont.h"
#include "core/dlight/demonlight.h"
#include "core/dlight/lightglow.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelmanager.h"
#include "core/dskybox/dskybox.h"
#include "core/dtrace/demonraytrace.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/automap.h"
#include "core/game/chapterselectmode.h"
#include "core/game/game.h"
#include "core/game/perfoverlay.h"
#include "core/game/saveexport.h"
#include "core/game/saveslots.h"
#include "core/gore/gore.h"
#include "core/ground/ground.h"
#include "core/inivar/inivar.h"
#include "core/inv/inventoryassets.h"
#include "core/level/levelloader.h"
#include "core/menu/attractmovies.h"
#include "core/menu/menu.h"
#include "core/mission/demonmission.h"
#include "core/netgame/netgame.h"
#include "core/podmain/demonpod.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/skeleton/deformablemodelmanager.h"
#include "core/sound/sound.h"
#include "core/terrain/terrain.h"
#include "core/water/water.h"
#include "core/weather/weather.h"
#include "core/xform/xform.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/console/console.h"
#include "engine/dosio/dosio.h"
#include "engine/dosio/gamefolders.h"
#include "engine/drender/demonrenderer.h"
#include "engine/font/font.h"
#include "engine/gamepadinput.h"
#include "engine/ini/ini.h"
#include "engine/keys/keys.h"
#include "engine/light/light.h"
#include "engine/matrix/matrix.h"
#include "engine/menuinput.h"
#include "engine/ncursfx/mouse.h"
#include "engine/package/packagedata.h"
#include "engine/prim/prim.h"
#include "engine/special/special.h"
#include "engine/texture/currenttexture.h"
#include "engine/texture/texture.h"
#include "engine/zraster/zraster.h"
#include "platform/filelog.h"
#include "platform/gl/glrenderer.h"
#include "platform/layeredfilesystem.h"
#include "platform/pathroots.h"
#include "platform/processheap.h"
#include "platform/rendervertex.h"
#include "platform/sdl/sdlaudiodevice.h"
#include "platform/sdl/sdlclipboard.h"
#include "platform/sdl/sdlclock.h"
#include "platform/sdl/sdlcontext.h"
#include "platform/sdl/sdldisplay.h"
#include "platform/sdl/sdlenvironment.h"
#include "platform/sdl/sdlfilesystem.h"
#include "platform/sdl/sdlgamepad.h"
#include "platform/sdl/sdlmovieplayer.h"
#include "platform/sdl/sdlnetwork.h"
#include "platform/sdl/sdlosfontfactory.h"
#include "platform/sdl/sdlpathroots.h"
#include "platform/sdl/sdlwindow.h"
#include "shape/edittool/edcontrols.h"
#include "shape/edittool/editortools.h"
#include "shape/edittool/fileselection.h"
#include "shape/edittool/picklist.h"
#include "shape/edittool/strlist.h"
#include "sound/sndmain/sndmain.h"
#include "support/newmsg/newmsg.h"
#include "wincore/wddvmem/wddvmem.h"
#include "wincore/winrun/winrun.h"
#include "wincore/winvideo/winvideo.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <ctime>
#include <exception>
#include <format>
#include <new>
#include <optional>
#include <print>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

namespace core = nocturne::core;
namespace engine = nocturne::engine;
namespace sdl = nocturne::platform::sdl;
namespace wincore = nocturne::wincore;

constexpr int kWidth = 640;
constexpr int kHeight = 480;
// The size of the original's g_RenderVertexBuffer.
constexpr std::size_t kRenderVertexCount = 20000;
// The original's one ground grid, as ground.cpp's static initialiser made it.
constexpr int kGroundSize = 0x100;
// The flashlight's shadow map, as game.cpp's static initialiser made it.
constexpr int kFlashlightSize = 0x100;

std::tm toLocalTime(std::time_t time) {
    std::tm local_time{};
    localtime_r(&time, &local_time);
    return local_time;
}

std::tm getLocalTime() {
    return toLocalTime(std::time(nullptr));
}

// Every system the game runs on, made once and handed to what needs it. Several refer to ones
// declared after them, so they live as members, in an order that lets each be built.
class CGameSystems {
public:
    CGameSystems(sdl::CSdlWindow &window, nocturne::platform::IFileSystem &file_system,
                 sdl::CSdlClock &clock, wincore::CWinRun &winrun, engine::CGamepadInput &gamepad)
        : window_(window), file_system_(file_system), clock_(clock), winrun_(winrun),
          gamepad_(gamepad) {
        sound_.setMusicHandler(
            [this](float seconds) { attract_movies_.setMusicDuration(seconds); });
        screen_.setFrameOverlay(perf_overlay_);
    }

    void initializeGameSystems() {
        core::initializeGameSystems(
            {.ini = ini_,
             .file_system = game_files_,
             .game_folders = game_files_,
             .ini_owners = ini_owners_,
             .dosio = dosio_,
             .pod = pod_,
             .content = pod_.getGameContent(),
             .messages = messages_,
             .texture = texture_,
             .two_d = two_d_,
             .screen = screen_,
             .special = special_,
             .raw_input = winrun_,
             .clock = clock_,
             .play_movie =
                 [this](std::string_view directory, std::string_view filename) {
                     return wincore::playMovie(movie_owners_, directory, filename);
                 },
             .set_title = [this](std::string_view title) { winrun_.setTitle(title); },
             .sound = sound_,
             .save_slots = save_slots_,
             .mission = mission_,
             .global_filters = global_filters_,
             .player_filters = player_filters_,
             .mouse = mouse_,
             .net_game = net_game_,
             .menu = menu_,
             .attract_movies = attract_movies_});
    }

    // The main menu, until it quits or the window closes.
    void run() {
        core::enterMainGameMenu(menu_);
    }

private:
    sdl::CSdlWindow &window_;
    // The install's under the path roots, which the packages are found and mounted from and the
    // logs are written to.
    nocturne::platform::IFileSystem &file_system_;
    // The running game's own files, from its folders.
    engine::CGameFolders game_files_{file_system_};
    sdl::CSdlClock &clock_;
    wincore::CWinRun &winrun_;
    engine::CGamepadInput &gamepad_;
    nocturne::platform::CFileLog log_{file_system_};
    sdl::CSdlDisplay display_{window_, log_, clock_};
    // Declared after the display, so it is gone before the context it draws in. The engine calls
    // init, with its bridge, only when the INI turns acceleration on.
    nocturne::platform::gl::CGlRenderer renderer_{display_.getGlApi(), display_, log_};
    sdl::CSdlClipboard clipboard_;
    sdl::CSdlNetwork network_;
    sdl::CSdlAudioDevice audio_;
    sdl::CSdlOsFontFactory os_fonts_;
    sdl::CSdlMoviePlayer movies_{display_, log_};
    sdl::CSdlEnvironment environment_;
    nocturne::platform::CProcessHeap heap_;
    engine::CDosIo dosio_{game_files_};
    std::vector<engine::SRelease> releases_ =
        engine::loadReleaseCatalog(engine::getReleaseCatalogText(), engine::getEmbeddedGames());
    core::CDemonPod pod_{file_system_, dosio_, releases_, log_};
    wincore::CWddVMem screen_{display_, renderer_, winrun_, special_, two_d_, clock_, log_};
    engine::C2d two_d_{dosio_, screen_, winrun_};
    engine::CLight light_;
    engine::CMatrix matrix_{two_d_, light_};
    engine::C3d three_d_{matrix_};
    engine::SCurrentTexture current_texture_;
    engine::CSpecial special_{renderer_, screen_, two_d_, matrix_, three_d_, current_texture_};
    engine::CKeys keys_{winrun_, screen_};
    nocturne::shape::CEditorTools editor_tools_{{.two_d = two_d_,
                                                 .matrix = matrix_,
                                                 .three_d = three_d_,
                                                 .screen = screen_,
                                                 .special = special_,
                                                 .keys = keys_,
                                                 .raw_input = winrun_,
                                                 .game_clock = winrun_,
                                                 .clock = clock_,
                                                 .clipboard = clipboard_,
                                                 .content = pod_.getGameContent()}};
    engine::CFontColors colors_;
    nocturne::support::CNewMsg messages_{dosio_};
    core::CDFont fonts_{dosio_,    screen_,       two_d_,
                        three_d_,  colors_,       os_fonts_,
                        messages_, editor_tools_, pod_.getGameContent()};
    // It follows the screen, fitted to its mode before each line is written (the decomp's
    // NOCTURNE_AUTHENTIC_CONSOLE).
    // nocedit 0x004417e0
    engine::CConsole console_{game_files_, screen_, 1, 1};
    nocturne::sound::CSndMain sound_main_{dosio_, game_files_, audio_, console_, &getLocalTime};
    engine::CMenuInput menu_input_{keys_, gamepad_};
    // deferred: the defaults the original's CGame::ctor sets, which game_'s member defaults
    //   stand for unchecked, with CGame's constructor's own port
    // nocedit 0x004d76d0
    core::CGame game_{{.clock = winrun_,
                       .dosio = dosio_,
                       .screen = screen_,
                       .special = special_,
                       .two_d = two_d_,
                       .three_d = three_d_,
                       .menu_input = menu_input_,
                       .fonts = fonts_,
                       .sound_main = sound_main_,
                       .keys = keys_,
                       .raw_input = winrun_,
                       .gamepad = gamepad_,
                       .content = pod_.getGameContent(),
                       .display = display_,
                       .local_time = &getLocalTime,
                       .messages = messages_}};
    engine::CIni ini_{game_files_};
    core::SIniDataOwners ini_owners_{.game = game_,
                                     .sound_main = sound_main_,
                                     .console = console_,
                                     .special = special_,
                                     .display = display_,
                                     .window = window_,
                                     .fonts = fonts_,
                                     .gamepad = gamepad_,
                                     .messages = messages_,
                                     .pod = pod_};
    core::CPerfOverlay perf_overlay_{
        {.game = game_,
         .fonts = fonts_,
         .screen = screen_,
         .special = special_,
         .two_d = two_d_,
         .three_d = three_d_,
         .clock = clock_,
         .save_settings = [this] { core::writeIniData(ini_, ini_owners_); }}};
    engine::CTexture texture_{{.dosio = dosio_,
                               .two_d = two_d_,
                               .screen = screen_,
                               .special = special_,
                               .current_texture = current_texture_}};
    // deferred: the 10 train noises, with processTrainSounds
    // nocedit 0x005b1760
    core::CSound sound_{{.sound_main = sound_main_,
                         .pod = pod_,
                         .file_system = game_files_,
                         .content = pod_.getGameContent(),
                         .crt_random = crt_random_,
                         .console = console_,
                         .room_size_at = [this](const nocturne::common::CVector3f &position) {
                             return set_.getReverbPresetAtPosition(position);
                         }}};
    core::CAttractMovies attract_movies_{clock_};
    // deferred: the filter cache and filter effects, with CFilterCache's and CFilterFX's
    //   constructors (CFilterFX::ctor; the cache is filter_cache_, built further down)
    // nocedit 0x0046ff50
    std::array<core::CDemonFilter, 8> global_filters_;
    std::array<core::CDemonFilter, 4> player_filters_;
    // nocedit 0x00544360
    engine::CMouse mouse_{dosio_, screen_, special_};
    // deferred: the 400 chat history entries, with CNetGame::addChatHistory
    // deferred: the receive packet's header, size 0x405 and PACKET_NONE, with
    //   CNetGame::receivePackets
    // nocedit 0x0053f310
    core::CNetGame net_game_{{.file_system = game_files_,
                              .environment = environment_,
                              .clock = winrun_,
                              .two_d = two_d_,
                              .crt_random = crt_random_,
                              .actor = actor_,
                              .mission = mission_}};
    wincore::SMovieOwners movie_owners_{.file_system = game_files_,
                                        .movies = movies_,
                                        .window = window_,
                                        .clock = clock_,
                                        .winrun = winrun_,
                                        .special = special_,
                                        .screen = screen_,
                                        .two_d = two_d_,
                                        .sound_main = sound_main_};
    std::vector<nocturne::platform::SRenderVertex> vertex_buffer_ =
        std::vector<nocturne::platform::SRenderVertex>(kRenderVertexCount);
    engine::CPrim prim_{special_, two_d_, three_d_, current_texture_};
    engine::CZRaster zraster_{special_, two_d_, three_d_, current_texture_};
    // nocedit 0x0048a6b0
    engine::CDemonRenderer demon_renderer_{
        matrix_,          light_,   two_d_,  three_d_,
        vertex_buffer_,   special_, prim_,   zraster_,
        current_texture_, texture_, screen_, &core::transformAndClipGeometry};
    core::CDemonRaytrace raytrace_{dosio_};
    core::CAutomap automap_{raytrace_, pod_.getGameContent()};
    // nocedit 0x004eeb90
    core::CGround ground_{dosio_, kGroundSize, kGroundSize};
    core::CTerrain terrain_{ground_};
    // nocedit 0x005e9da0
    core::CWater water_;
    core::CKeyFramedModel enviro_model_{dosio_};
    nocturne::common::CWatcomRandom crt_random_;
    core::CDeformableModelManager deformable_models_{dosio_, demon_renderer_};
    core::CKeyFramedModelManager keyframed_models_{dosio_, demon_renderer_};
    core::CActor actor_{game_,
                        crt_random_,
                        deformable_models_,
                        keyframed_models_,
                        events_,
                        set_,
                        mission_,
                        sound_main_,
                        sound_,
                        fire_effect_,
                        gore_,
                        console_};
    core::SCameraTables camera_tables_;
    core::SLightGlowTextures light_glow_;
    core::SDemonLightOwners light_owners_{.camera = {.tables = camera_tables_,
                                                     .screen = screen_,
                                                     .special = special_,
                                                     .crt_random = crt_random_,
                                                     .renderer = demon_renderer_,
                                                     .dosio = dosio_,
                                                     .matrix = matrix_,
                                                     .two_d = two_d_},
                                          .global_filters = global_filters_,
                                          .player_filters = player_filters_,
                                          .glow = light_glow_};
    core::CDemonCamera camera_{light_owners_.camera};
    // Outlives the mission's actors, whose going it is told of.
    core::CFireEffect fire_effect_{{.renderer = demon_renderer_,
                                    .keyframed_models = keyframed_models_,
                                    .actor = actor_,
                                    .camera = camera_}};
    core::CGore gore_{{.renderer = demon_renderer_, .actor = actor_}};
    core::CDemonLight flashlight_{light_owners_, kFlashlightSize, kFlashlightSize};
    core::CFilterCache filter_cache_{dosio_};
    core::CWeather weather_{actor_};
    core::CSkyDome sky_dome_{demon_renderer_, special_, raytrace_};
    // deferred: the 4000 face normals, with lightVerticies' face lists
    // deferred: the state the original's CDemonSet::ctor sets, which set_'s constructor stands
    //   for unchecked, with CDemonSet's constructor's own port
    // nocedit 0x00569040
    core::CDemonSet set_{
        {.renderer = demon_renderer_,
         .three_d = three_d_,
         .matrix = matrix_,
         .special = special_,
         .dosio = dosio_,
         .messages = messages_,
         .loading_screen = level_loader_,
         .raytrace = raytrace_,
         .terrain = terrain_,
         .water = water_,
         .enviro_model = enviro_model_,
         .two_d = two_d_,
         .screen = screen_,
         .raw_input = winrun_,
         .camera = camera_,
         .flashlight = flashlight_,
         .filter_cache = filter_cache_,
         .light_owners = light_owners_,
         .weather = weather_,
         .fire = fire_effect_,
         .gore = gore_,
         .game = game_,
         .sky_dome = sky_dome_,
         .events = events_,
         .console = console_,
         .automap = automap_,
         .set_reverb_preset = [this](int index) { sound_.setReverbPreset(index); }}};
    nocturne::shape::CEdControls controls_{{.two_d = two_d_,
                                            .screen = screen_,
                                            .raw_input = winrun_,
                                            .clock = winrun_,
                                            .editor_tools = editor_tools_}};
    nocturne::shape::SPickListOwners pick_list_owners_{.controls = controls_,
                                                       .keys = keys_,
                                                       .menu_input = menu_input_,
                                                       .three_d = three_d_,
                                                       .screen = screen_};
    core::CMenu menu_{{.dosio = dosio_,
                       .screen = screen_,
                       .special = special_,
                       .two_d = two_d_,
                       .three_d = three_d_,
                       .raw_input = winrun_,
                       .menu_input = menu_input_,
                       .gamepad = gamepad_,
                       .fonts = fonts_,
                       .messages = messages_,
                       .content = pod_.getGameContent(),
                       .renderer = demon_renderer_,
                       .set = set_,
                       .game = game_,
                       .actor = actor_,
                       .crt_random = crt_random_,
                       .textures = texture_,
                       .sound = sound_,
                       .sound_main = sound_main_,
                       .display = display_,
                       .editor_tools = editor_tools_,
                       .ini = ini_,
                       .ini_owners = ini_owners_,
                       .pick_list = pick_list_owners_,
                       .build_version = nocturne::kBuildVersion,
                       .attract_movies = attract_movies_,
                       .play_movie =
                           [this](std::string_view directory, std::string_view filename) {
                               return wincore::playMovie(movie_owners_, directory, filename);
                           },
                       .show_chapter_select =
                           [this](core::EChapterSelectMode mode) {
                               game_.showChapterSelect(chapter_select_owners_, mode);
                           },
                       .save_slots = save_slots_,
                       .load_game =
                           [this](std::optional<std::string_view> save_filename) {
                               game_.loadGame(chapter_select_owners_, save_filename);
                           }}};
    core::CLevelLoader level_loader_{{.dosio = dosio_,
                                      .screen = screen_,
                                      .special = special_,
                                      .two_d = two_d_,
                                      .matrix = matrix_,
                                      .renderer = demon_renderer_,
                                      .set = set_,
                                      .fonts = fonts_,
                                      .crt_random = crt_random_,
                                      .console = console_,
                                      .content = pod_.getGameContent(),
                                      .display = display_,
                                      .clock = clock_,
                                      .raw_input = winrun_}};
    core::CDemonMission mission_{{.dosio = dosio_,
                                  .messages = messages_,
                                  .game = game_,
                                  .actor = actor_,
                                  .crt_random = crt_random_,
                                  .loading_screen = level_loader_,
                                  .set = set_,
                                  .textures = texture_,
                                  .editor_tools = editor_tools_,
                                  .pick_list = pick_list_owners_,
                                  .script = script_,
                                  .events = events_,
                                  .gore = gore_}};
    core::CEventList events_{
        {.mission = mission_, .actor = actor_, .set = set_, .dosio = dosio_, .console = console_}};
    core::CScript script_{{.dosio = dosio_,
                           .editor_tools = editor_tools_,
                           .mission = mission_,
                           .actor = actor_,
                           .events = events_,
                           .set = set_,
                           .sound = sound_,
                           .game = game_,
                           .camera = camera_}};
    nocturne::shape::CStrList::LocalTime local_time_ = &toLocalTime;
    nocturne::shape::SFileSelectionOwners file_selection_owners_{.pick_list = pick_list_owners_,
                                                                 .pod = &pod_,
                                                                 .file_system = game_files_,
                                                                 .local_time = local_time_,
                                                                 .messages = messages_};
    core::CSaveSlots save_slots_{{.file_system = game_files_,
                                  .dosio = dosio_,
                                  .local_time = local_time_,
                                  .messages = messages_,
                                  .content = pod_.getGameContent()}};
    core::CInventoryAssets inventory_assets_{
        {.dosio = dosio_, .screen = screen_, .special = special_, .game = game_}};
    core::SGameSessionOwners session_owners_{
        .console = console_,
        .camera = camera_,
        .flashlight = flashlight_,
        .set = set_,
        .script = script_,
        .events = events_,
        .save_slots = save_slots_,
        .file_selection = file_selection_owners_,
        .editor_tools = editor_tools_,
        .build_version = nocturne::kBuildVersion,
        .fire = fire_effect_,
        .gore = gore_,
        .inventory_assets = inventory_assets_,
        .net_game = net_game_,
        .level_loader = level_loader_,
        .keys = keys_,
        .mission = mission_,
        .environment = environment_,
        .sound = sound_,
        .display = display_,
        .renderer = demon_renderer_,
        .textures = texture_,
        .deformable_models = deformable_models_,
        .heap = heap_,
        .messages = messages_,
        .pick_list = pick_list_owners_,
        .crt_random = crt_random_,
        .actor = actor_,
        .water = water_,
        .terrain = terrain_,
        .weather = weather_,
        .automap = automap_,
        .show_options = [this] { menu_.showOptionsScreen(1); }};
    core::SChapterSelectOwners chapter_select_owners_{.messages = messages_,
                                                      .editor_tools = editor_tools_,
                                                      .pick_list = pick_list_owners_,
                                                      .file_selection = file_selection_owners_,
                                                      .ini = ini_,
                                                      .loading_screen = level_loader_,
                                                      .mission = mission_,
                                                      .session = session_owners_};
};

// Everything is gone by the time a fatal error is reported, as the original tore down its sound
// and graphics before showing the box. The original quit "Out of memory" wherever an allocation
// failed; a failed allocation here becomes that fatal error.
int runGame(sdl::CSdlWindow &window, nocturne::platform::IFileSystem &file_system,
            sdl::CSdlClock &clock, wincore::CWinRun &winrun, engine::CGamepadInput &gamepad) {
    try {
        CGameSystems systems(window, file_system, clock, winrun, gamepad);
        systems.initializeGameSystems();
        systems.run();
        return 0;
    } catch (const std::bad_alloc &) {
        core::displayErrorAndQuit("Out of memory");
    }
}

int run(std::span<const std::string_view> args) {
    // Declared first so it outlives every adapter.
    const sdl::CSdlContext context;
    // Before anything opens a file, the logs included.
    sdl::CSdlFileSystem host;
    sdl::CSdlEnvironment environment;
    const nocturne::platform::SPathRoots roots =
        nocturne::platform::choosePathRoots(args, environment, sdl::getPathRootDefaults(), host);
    if (const std::optional<std::string> where = nocturne::platform::describePathRoots(roots)) {
        std::println(stderr, "nocturne: {}", *where);
    }
    nocturne::platform::CLayeredFileSystem file_system(host, roots.getFolders());
    // An export needs none of the game's files.
    if (const std::optional<core::SExportRun> exported = core::runExportOption(args, file_system)) {
        std::println(stderr, "nocturne: {}", exported->message);
        return exported->succeeded ? 0 : 1;
    }
    // Without it the game would stop deep in its start-up with nothing on screen to say why.
    if (!nocturne::platform::hasGameData(host, roots)) {
        sdl::reportMissingGameData(roots, nocturne::platform::describeMissingGameData(host, roots));
        return 1;
    }
    sdl::CSdlClock clock;
    sdl::CSdlWindow window(wincore::CWinRun::kApplicationTitle, kWidth, kHeight, clock);
    sdl::CSdlGamepad gamepad;
    engine::CGamepadInput gamepad_input(gamepad, file_system, clock);
    wincore::CWinRun winrun(window, clock, gamepad_input);
    try {
        return runGame(window, file_system, clock, winrun, gamepad_input);
    } catch (const nocturne::common::CFatalError &error) {
        // Retail writes no gtfo.txt; nocedit's log is kept so a fatal error outlives its box, where
        // the logs are.
        file_system.appendFile("gtfo.txt", error.getLogEntry(getLocalTime()));
        winrun.displayMessageBoxAndQuit(error);
        return 1;
    }
}

} // namespace

int main(int argc, char *argv[]) {
    try {
        const std::vector<std::string_view> args(argv + std::min(argc, 1), argv + argc);
        return run(args);
    } catch (const std::exception &error) {
        // In pieces, so reporting the error can't throw another.
        std::fputs("nocturne: ", stderr);
        std::fputs(error.what(), stderr);
        std::fputs("\n", stderr);
        return 1;
    }
}
