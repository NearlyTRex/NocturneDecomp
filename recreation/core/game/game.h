#pragma once

#include "common/fwd.h"
#include "common/video/panandscan.h"
#include "common/video/presentation.h"
#include "core/fwd.h"
#include "core/game/actend.h"
#include "core/game/aimmode.h"
#include "core/game/controlbindings.h"
#include "core/game/controlmode.h"
#include "core/game/flashlightrange.h"
#include "core/game/halomode.h"
#include "core/game/herotype.h"
#include "core/game/irisfade.h"
#include "core/game/letterbox.h"
#include "core/game/viewlook.h"
#include "engine/fwd.h"
#include "platform/fwd.h"
#include "shape/fwd.h"
#include "sound/fwd.h"
#include "support/fwd.h"

#include <array>
#include <cstdint>
#include <ctime>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// What the game times its frames by, draws and plays its own screens with, and reads the player's
// keys, mouse and pad from.
struct SGameOwners {
    engine::IGameClock &clock;
    const engine::CDosIo &dosio;
    engine::IScreenDevice &screen;
    engine::CSpecial &special;
    engine::C2d &two_d;
    engine::C3d &three_d;
    engine::CMenuInput &menu_input;
    const CDFont &fonts;
    sound::CSndMain &sound_main;
    engine::CKeys &keys;
    engine::IRawInput &raw_input;
    engine::CGamepadInput &gamepad;
    // The packages' content: the credits, and the stories to choose from.
    const engine::SGameContent &content;
    // Its Upscaler, which the credits' image is enlarged as, and the frames it keeps for
    // screenshots.
    platform::IDisplay &display;
    // The player's clock, which a screenshot is named by.
    std::function<std::tm()> local_time;
    // What the actors' messages are translated by.
    const support::CNewMsg &messages;
};

// What a session plays with besides the game's own: the console it reports to, the scene camera,
// the flashlight, the set it shows, the script and events a save holds, the editor tools whose
// font follows the screen's size, the version the console names, the fire effects, gore and inventory whose assets it loads, the
// script whose focus the first camera shows, the network game it syncs and serves frames through,
// the loading screen it puts away, the keys it masks, the mission whose local hero it plays, and
// the display whose framing the HUD keeps to.
struct SGameSessionOwners {
    engine::CConsole &console;
    CDemonCamera &camera;
    CDemonLight &flashlight;
    CDemonSet &set;
    CScript &script;
    CEventList &events;
    // The save list a save not given a name picks from, and the file dialog Ctrl opens for a load.
    CSaveSlots &save_slots;
    const shape::SFileSelectionOwners &file_selection;
    shape::CEditorTools &editor_tools;
    std::string_view build_version;
    CFireEffect &fire;
    CGore &gore;
    CInventoryAssets &inventory_assets;
    CNetGame &net_game;
    CLevelLoader &level_loader;
    engine::CKeys &keys;
    CDemonMission &mission;
    // Where developer mode is asked for.
    platform::IEnvironment &environment;
    // What the mute hotkey stops and starts.
    CSound &sound;
    // Whose widescreen framing the HUD keeps to.
    const platform::IDisplay &display;
    // What each frame's 3D is drawn through.
    engine::CDemonRenderer &renderer;
    // What the camera debug reports on: the textures and the skinned models loaded.
    const engine::CTexture &textures;
    const CDeformableModelManager &deformable_models;
    // What the editor's memory line asks.
    platform::IHeap &heap;
    // What the keys help's, the death banner's, the inventory's and the menus' text is translated
    // by.
    const support::CNewMsg &messages;
    // What the pause and Game Over menus are built from.
    const shape::SPickListOwners &pick_list;
    // What each sim frame's seed is drawn from, and what it seeds.
    common::CWatcomRandom &crt_random;
    CActor &actor;
    // What each sim frame moves on besides the set.
    CWater &water;
    CTerrain &terrain;
    CWeather &weather;
    // What each frame shows more of the set to, and what a save keeps of it.
    CAutomap &automap;
    // The Options screen the pause menu opens, in the front end's mode.
    std::function<void()> show_options;
};

// What chapter select reads the stories' unlock codes from, offers its lists with, and loads the
// chosen mission or a save with, and the session it plays it in.
struct SChapterSelectOwners {
    const support::CNewMsg &messages;
    shape::CEditorTools &editor_tools;
    const shape::SPickListOwners &pick_list;
    const shape::SFileSelectionOwners &file_selection;
    engine::CIni &ini;
    ILoadingScreen &loading_screen;
    CDemonMission &mission;
    const SGameSessionOwners &session;
};

// What a debug movie records: its frames a second, how many before it stops (0 for no limit),
// and each frame's size, which the screen is averaged down to.
struct SMovieSettings {
    float frames_per_second = 30.0F;
    int max_frames = 0;
    int width = 0;
    int height = 0;
};

class CGame {
public:
    explicit CGame(const SGameOwners &owners);

    void saveClockTime();
    // The time since the last saveClockTime or updateDT, scaled, at most a quarter second.
    void updateDT();
    // updateDT's time, in 16.16 seconds and in seconds.
    [[nodiscard]] int getDeltaTimeInt() const;
    // The packages' content.
    [[nodiscard]] const engine::SGameContent &getContent() const;
    [[nodiscard]] float getDeltaTimeFloat() const;
    // A line centred above the bottom of the screen for duration seconds, fading in its last;
    // empty text takes the line down.
    void displayMessage(std::string_view message, float duration);
    // displayMessage of the key's text in the player's language.
    void displayLocalizedMessage(std::string_view key, float duration);
    // The line up now; empty for none.
    [[nodiscard]] std::string_view getMessage() const;
    void setFudgeTarget(common::CVector3f *fudge_target, float fudge_step);
    // Brings the game up for play at its resolution, with the scene and its lights set up, then
    // plays until the session ends: 1 when the script ended the mission, otherwise 0.
    int runGameSession(const SGameSessionOwners &session);
    // The packages' control modes and bindings rows; without them, or with a mode, action or row
    // this build lacks, fatal.
    [[nodiscard]] const engine::SControls &getControls() const;
    // Whether the bindings page and the keys help list the action's row: all but the automap's
    // Map, while the Gameplay options turn the automap off. A game without one keeps its row.
    [[nodiscard]] bool isBindingRowShown(EGameAction action) const;
    // The game's entry for game_control; one it doesn't offer is fatal.
    [[nodiscard]] const engine::SControlMode &getControlMode() const;
    void restoreDefaultControls();
    // The pad's calibration seeded if it has none; the pad itself is read once a frame by the
    // input pump.
    void resetKeyState();
    // The local player's controls and the keys' last state forgotten, and the cursor back at the
    // screen's centre, which mouse look measures from.
    void resetInputAndCenterCursor(const SGameSessionOwners &session);
    // The local player's controls for the frame, from the keyboard and the mouse. The play loop is
    // its one caller in the game; it is public so a frame can follow a frame.
    void playerControls(const SGameSessionOwners &session);
    // The frame's hotkeys, the developers' in developer mode alone. Public as playerControls is.
    void processHotkeys(const SGameSessionOwners &session);
    // An iris opening from black on the focus actor, or the middle of the screen while it is off
    // it, and one closing from the screen's width onto it.
    void beginFadeIn(CDemonActor *focus, CDemonCamera &camera);
    void beginFadeOut(CDemonActor *focus, CDemonCamera &camera);
    // A frame of the iris: widening or narrowing by a screen height every three seconds and a
    // bit, opened when it is wider than the screen, closed at nothing.
    void updateFadeTransition();
    [[nodiscard]] EIrisFade getIrisFade() const;
    // Whether the iris is done: put away, or closed to black.
    [[nodiscard]] bool fadeIn() const;
    void resetWeaponSwitchTimers();
    void resetInventoryDisplayTimer();
    // A bar filled to value, 0 to 1, named and shown for duration seconds, or the bar of that name,
    // in any case, refilled and its time restarted. Five at most.
    void setStatusDisplay(std::string_view name, float value, float duration);
    struct SStatusLine {
        std::string name;
        float value = 0.0F;
        // Seconds left.
        float timer = 0.0F;
    };
    // The bar of that name, in any case, or null.
    [[nodiscard]] const SStatusLine *findStatusDisplay(std::string_view name) const;
    // The message, chapter title and status bars counted down by the frame's time; a bar whose
    // time is up goes. Public as playerControls is.
    void updateStatusDisplays();
    // The message, chapter title and status bars, in the scene's picture. Public as
    // playerControls is.
    void renderOverlay(const SGameSessionOwners &session);
    // One frame of play, drawn. Public as playerControls is.
    void processFrame(const SGameSessionOwners &session);
    // The pan-and-scan crop moved for the scene about to be drawn: after the script's focus, and
    // by the player's look. Public as playerControls is.
    void trackView(const SGameSessionOwners &session);
    // A press of the action taken, unless another action of its context binds the same key with
    // more of the modifiers held, as Alt+Shift+A is ambient light down's and not up's too.
    [[nodiscard]] bool takeAction(EGameAction action);
    // The automap screen's controls as the bindings and the pad hold them. Public as
    // playerControls is.
    [[nodiscard]] SAutomapControls getAutomapControls() const;
    // A session starting: autosaved once under way unless a save started it, the missions a loaded
    // one chains to included. Public as playerControls is.
    void startAutosaves();
    // The frame's autosave to save\AUTO.NSAV, saying so: half a second of frames after a session
    // startAutosaves armed is under way, and after a cutscene's letterbox drops; never while the
    // letterbox is up or with the hero dead, nor with the option off. Public as playerControls is.
    void pollAutosave(const SGameSessionOwners &session);
    // save\save_filename's mission loaded in the menu's font and played, then each save a session
    // asks for in its place, as a game is loaded. With no name the save is asked for, and asked
    // for again after one too old to load.
    void loadGame(const SChapterSelectOwners &owners,
                  std::optional<std::string_view> save_filename);
    // A story to play, or a chapter of one, then the mission it starts with is loaded and its
    // heroes made.
    void showChapterSelect(const SChapterSelectOwners &owners, EChapterSelectMode select_mode);
    // The mission file last started, or the save last written; starting it again keeps its loaded
    // models and textures.
    [[nodiscard]] const std::string &getCurrentSaveFile() const;
    // In world units, as the player chose it.
    [[nodiscard]] int getFlashlightRange() const;
    // Where the game reads its files from.
    [[nodiscard]] const engine::CDosIo &getDosIo() const;
    void displayBitmap(char *filename, int width, int height);
    void slamDT(float delta_time);
    // What setupMovieRecording leaves once its prompts are answered: the movie armed, not yet
    // recording, for the debug display's key to start and stop. The frame rate is above zero.
    void armMovieRecording(const SMovieSettings &settings);
    [[nodiscard]] bool isMovieRecording() const;
    // The act's play time and body count as the layout lays them over its image, both then added
    // to the game's and the play time started again from nothing.
    void displayActStats(const support::CNewMsg &messages, const engine::SActStats &layout);
    // What the packages' next mission waits for once the mission chained to has started: a key,
    // under a prompt in the corner of the stats' layout when there is one, the keys held let go,
    // or nothing.
    void waitToContinue(const support::CNewMsg &messages, const engine::SActStats *layout);
    // The heading, then the act's play time and the game's, in seconds, and the enemies dead as
    // the last session ended and those killed in the acts before, as a save holds them.
    void saveGameStats(CSaveText &save) const;
    // What saveGameStats writes; a stat it can't read is left as it was.
    void loadGameStats(common::CTextScanner &scanner);
    // The game written to save\filename, compressed, which becomes the current save file; outside
    // a cinematic, which an error box refuses, as does a file that won't write; true once written.
    bool saveGame(const SGameSessionOwners &session, std::string_view filename);
    // As above, under a name asked for: a slot from the save list, or with Ctrl held one typed into
    // save\, the current save file's offered when it is one, and the name always given .nsav.
    void saveGame(const SGameSessionOwners &session);
    // Once the missions end on an act the script ended: for the credits it rolled, "To be
    // continued..." and the credits, then the stats if the packages' finished act asks; the stats
    // are the act's time and body count added to the game's, and the game's so far laid out as
    // the finished act says until a key.
    void finishAct(const support::CNewMsg &messages);
    // data\credits.txt up the right of the stats image to the credits music, until the music ends
    // or Cancel is pressed.
    void rollCredits();

    // The settings nocturne.ini carries, read by readIniData under the keys their names spell.
    int game_pixx = 640;
    int game_pixy = 480;
    int game_bpp = 32;
    // 16.16 fixed point.
    int gamma = 0x10000;
    EHeroType hero_number = EHeroType::HERO_TYPE_GABRIELLA;
    EHaloMode halo_mode = EHaloMode::Off;
    EFlashlightRange flashlight_range = EFlashlightRange::Original;
    // Set until startup has shown the first run's calibration.
    int first_time_flag = 0;
    int subtitle_mode = 1;
    int blood_flag = 1;
    int nudity_flag = 1;
    int foul_language_flag = 1;
    int shadow_flag = 1;
    // Turns blood, nudity and foul language off whatever their own flags say.
    int quimby_flag = 0;
    EControlMode game_control = EControlMode::CONTROL_MODE_KEYBOARD;
    CControlBindings controls;
    int invert_mouse_y_axis = 0;
    int always_run = 0;
    // 16.16 fixed point; 1.0 is unscaled.
    int x_mouse_sensitivity = 0x10000;
    int y_mouse_sensitivity = 0x10000;
    // The joystick calibration, in getJoystickState's 0..65535; a zero centre is uncalibrated.
    int x_center = 0;
    int y_center = 0;
    int x_stick_min = 0;
    int x_stick_max = 0;
    int y_stick_min = 0;
    int y_stick_max = 0;
    EAimMode aim_mode = EAimMode::AIM_MODE_AUTO;
    // None until the player picks, when the stick aims; it is not written to the ini either, where
    // the decomp takes its own default from the movement type.
    std::optional<EStickUpDown> stick_up_down;
    EMovedView moved_view = EMovedView::Returns;
    int auto_use_health = 0;
    // The game saves to save\AUTO.NSAV by itself, as the Gameplay options set it.
    int autosave = 1;
    // The automap is shown, as the Gameplay options set it; what it has seen is kept either way.
    int automap = 1;
    int head_of_horror_cheat = 0;
    // The performance stats show over every screen.
    int perf_stats = 0;
    // The automap's zoom, in percent.
    int map_zoom = 320;
    // The puzzles' and the combat's difficulty, as a story's difficulty list or the options page
    // sets them: 0 normal, 1 hard. BW1 and BW2 keep them in their ini (readIniData).
    int puzzle_difficulty_mode = 0;
    int combat_difficulty_mode = 0;
    // Each frame's time is multiplied by it; 1 is real time.
    float time_scale_factor = 1.0F;
    // Set while a sim frame runs, when the game's random draws come off the sim stream.
    int is_processing = 0;
    // Set while a saved game loads, whose script is then not checked again.
    bool is_loading = false;
    // Set while the bindings page reads a key to bind, which is then no hotkey's press.
    bool is_binding_key = false;
    // The developers' hotkeys work, and Customize Keys lists them.
    bool developer_mode = false;
    // The console shows over the frame.
    bool console_enabled = false;
    // The developers' lines on the camera, frame rate, hero and memory show over the frame.
    bool camera_debug = false;
    // The sound effects playing are listed down the frame's left.
    bool sound_debug = false;
    // The editor's line on the heap shows.
    bool editor_tools_enabled = false;
    // The keys help shows over the frame.
    bool show_customizable_keys = false;
    // Off in edit mode, where the camera is the one picked rather than the director's.
    bool game_active = true;
    // The set's camera edit mode shows.
    int camera_view_index = 0;
    // The scene shown in the screen's top 240 lines, the script below it.
    bool script_view = false;
    // The developers' pause: the game stands still and the slew keys fly the hero.
    bool is_paused = false;
    // As the script last set it.
    ELetterbox letterbox_mode = ELetterbox::Off;
    // As the script ended the session's act; none as a session starts.
    EActEnd act_end = EActEnd::None;
    // A cinematic skipped with no skip label: its frames run undrawn until the letterbox is down.
    bool skipping_cinematic = false;
    // Whether the heroes can be hurt and the enemies attack, as the script last allowed.
    bool allow_damage = true;
    bool allow_enemy_attack = true;
    // The script has the heroes' controls: under a letterbox, or until it allows them again.
    bool hero_controls_blocked = false;

    // The gamma a session plays at is held between a half and one, 16.16.
    static constexpr int kMinGamma = 0x8000;
    static constexpr int kMaxGamma = 0x10000;

private:
    void clearOverlay();
    // The layout's image, then its lines over it: the act's time and kills as given, and the
    // game's so far.
    void drawStats(const support::CNewMsg &messages, const engine::SActStats &layout,
                   float act_time, int act_kills);
    // "To be continued..." centred on the screen in the layout's font, for the seconds.
    void showToBeContinued(const support::CNewMsg &messages, const engine::SActStats &layout,
                           double seconds);
    // A sim frame: the game moved on by the frame's time.
    void process(const SGameSessionOwners &session);
    void slewLocalHero(const SGameSessionOwners &session);
    // The automap shown what the hero sees, and its screen's frame.
    void processAutomap(const SGameSessionOwners &session);
    [[nodiscard]] SAutomapView getAutomapView(const SGameSessionOwners &session) const;
    void renderFrame(const SGameSessionOwners &session);
    // The frame is the scene's picture: its 4:3 column when pillarboxed, else the whole screen.
    // The letterbox is its bars' height, which the line and the title rise above.
    void renderMessageLine(const SGameSessionOwners &session, const common::SViewport &frame,
                           int letterbox);
    void renderChapterTitle(const common::SViewport &frame, int letterbox);
    void renderStatusBars(const SGameSessionOwners &session, const common::SViewport &frame);
    void renderDeathBanner(const SGameSessionOwners &session);
    void showCustomizableKeys(const SGameSessionOwners &session);
    // Two black pixels round the screen's edge.
    void drawScreenBorder();
    [[nodiscard]] engine::SIris getIrisContent() const;
    // The screen the script's letterbox and subtitles are measured on and drawn to.
    [[nodiscard]] SScriptScreen getScriptScreen(const SGameSessionOwners &session) const;
    // What the local hero's inventory is drawn with, in the scene's picture.
    [[nodiscard]] SInventoryHud getInventoryHud(const SGameSessionOwners &session) const;
    // Where the camera sees the middle of the actor's box, in 16.16 of its 640x480 space; nothing
    // without an actor or while it is off the screen.
    [[nodiscard]] static std::optional<common::CVector3i> projectMiddle(CDemonActor *actor,
                                                                        CDemonCamera &camera);
    // The pad's right stick moves the view up and down rather than aiming.
    [[nodiscard]] bool isStickMovingView() const;
    // 1 all the way up to -1 all the way down: the bindings', then the stick's. None while the
    // automap has the controls.
    [[nodiscard]] float getViewLook(const SGameSessionOwners &session) const;
    // The focus actor's middle where the screen shows it; nothing while it is off the screen.
    void calculateIrisFadeCenter(CDemonActor *focus, CDemonCamera &camera);
    // Black outside the iris's disc, or everywhere while it starts or once it has closed.
    void renderIrisFade(const SGameSessionOwners &session);
    void maskOutsideIris(int threshold);
    [[nodiscard]] bool isOutranked(const SKeyChord &chord, EGameAction action) const;
    void stepGamma(const SGameSessionOwners &session, int step);
    // The developer's edit mode toggled, then its cameras stepped while it is on.
    void processEditModeKeys(const SGameSessionOwners &session);
    // Edit mode's previous or next camera, as the keys ask.
    void stepEditModeCamera(const SGameSessionOwners &session);
    void togglePause();
    // The frame the display kept for a screenshot, saved, and the player told whether it was.
    void saveCapturedScreenshot(const SGameSessionOwners &session);
    // The picture as a PNG in the screenshots folder, named by when it was taken; false when it
    // wasn't written.
    [[nodiscard]] bool writeScreenshot(const platform::SWindowPicture &picture) const;
    // Over the frame, scrolled by its own keys and the wheel.
    void renderConsole(const SGameSessionOwners &session);
    // While it is off, its averages start again.
    void renderCameraDebug(const SGameSessionOwners &session);
    void renderSoundDebug();
    // An armed movie's key, and while it records the frame written and named over it.
    void captureDebugMovieFrame();
    void seedCalibration();
    // The screen at the game's resolution, falling back to 640x480, its camera sized for it.
    void setGameRes(const SGameSessionOwners &session);
    // Back to the front end: its mode, the menu's font for the editor tools', and the startup
    // picture shown.
    void setScreenResolutionAndDisplayFangs(const SGameSessionOwners &session) const;
    // The set's, the fire effects', the gore's and the inventory's textures, models and pictures.
    static void loadAssets(const SGameSessionOwners &session);
    // The session's frames, until it ends; true when the script ended the mission.
    [[nodiscard]] bool playSession(const SGameSessionOwners &session);
    void directSession(const SGameSessionOwners &session);
    // death_wait is the seconds the hero has been dead, negative once the screen is closing.
    [[nodiscard]] bool isDeathWaitOver(const SGameSessionOwners &session, float &death_wait);
    [[nodiscard]] static bool isLocalHeroDead(const SGameSessionOwners &session);
    // The scene camera, the set and how much of its water shows, which the session's sounds
    // follow.
    [[nodiscard]] static SSoundScene getSoundScene(const SGameSessionOwners &session);
    // What a frame's Escape did: nothing, the pause menu shown and put away, or Quit confirmed.
    enum class EPauseMenu : std::uint8_t { None, Closed, Quit };
    // Escape's pause menu, which a dead hero's Escape doesn't open.
    [[nodiscard]] EPauseMenu takePauseMenu(const SGameSessionOwners &session);
    // True when Quit was confirmed.
    [[nodiscard]] bool showPauseMenu(const SGameSessionOwners &session);
    // The Options screen in the front end's mode, then the game's mode, camera and scene back
    // for the pause menu to show over again.
    void showPauseOptions(const SGameSessionOwners &session);
    // The script run to its skip label's end at once, or else the cinematic's frames run undrawn
    // until the letterbox is down.
    void skipCinematic(const SGameSessionOwners &session);
    // A skip's frame once the script has moved on: once the letterbox is down the skip ends, the
    // sound starting again and the director choosing for the focus; until then the input waits.
    void processCinematicSkip(const SGameSessionOwners &session);
    // Under a letterbox, an error box saying there is no save during a cinematic; true then.
    [[nodiscard]] bool refuseCinematicSave(const SGameSessionOwners &session) const;
    // Runs the mission loaded, then each save a session asks for in its place, loaded in the
    // menu's font, until one asks for none or won't load. The editor's font is as it was after.
    void playMission(const SChapterSelectOwners &owners);
    // A save asked for, to be loaded once the session ends; none asked for when backed out.
    void promptLoadGame(const SGameSessionOwners &session);
    // The save list, or with Ctrl held the file dialog offering the save in play where it is a
    // save file; nothing when backed out.
    [[nodiscard]] std::optional<std::string> askForSave(const SGameSessionOwners &session) const;
    // How a save's reading went: its mission started, or not, the save too old to read at all.
    enum class ESaveRead : std::uint8_t { Started, TooOld, Failed };
    // save\filename's mission, heroes and state, the mission started; after saying why when it
    // can't be.
    [[nodiscard]] ESaveRead readSave(const SChapterSelectOwners &owners, std::string_view filename);
    // The heroes a save names, as the mission's; false, after an error box, when one isn't a hero
    // there or there are more than a mission holds.
    [[nodiscard]] static bool readSaveHeroes(const SChapterSelectOwners &owners,
                                             common::CTextScanner &scanner);
    // What a save holds after the heroes, as its version has it.
    void readSaveState(const SGameSessionOwners &session, common::CTextScanner &scanner,
                       int version);
    // The quick save asked for in place of the session once that is confirmed; a message when
    // there is none.
    void askQuickLoad(const SGameSessionOwners &session);
    // The master lights as the save loaded last holds them, if one does, once; the fire effects
    // start over otherwise.
    void restoreSavedLightStates(const SGameSessionOwners &session);
    // Shown again until Quit is picked, Load game asks for a save, or the window closes.
    void showGameOverMenu(const SGameSessionOwners &session);
    void processKeyboardControls(const SGameSessionOwners &session, SPlayerInput &input);
    // The keyboard's controls, then the mouse's movement from the screen's centre, where the
    // cursor is put back, turning or strafing and looking where it beats the keys.
    void processMouseControls(const SGameSessionOwners &session, SPlayerInput &input);
    // The pad's buttons through the bindings, as the keys are, then its sticks.
    void processJoystickControls(const SGameSessionOwners &session, SPlayerInput &input);
    // Each stick axis away from centre overrides what the bindings gave its speed, and the left
    // stick's deflection picks walking or running.
    void applyGamepadSticks(SPlayerInput &input) const;
    // Any of its bindings held.
    [[nodiscard]] bool isActionHeld(EGameAction action) const;
    // Any of its bindings to a keyboard's key held, rather than a pad's or a mouse's.
    [[nodiscard]] bool isActionHeldOnKeyboard(EGameAction action) const;
    // Held now and not on the last frame playerControls read, or the other way round.
    [[nodiscard]] bool hasActionChanged(EGameAction action) const;

    SGameOwners owners_;
    // In the game clock's ticks.
    int clocktime_ = 0;
    int delta_time_int_ = 0;
    float delta_time_float_ = 0.0F;
    // The seconds the act has been played, and the acts before it took.
    float total_play_time_ = 0.0F;
    float total_game_time_ = 0.0F;
    // The enemies dead as the last session ended, and those the acts before killed.
    int damageable_enemy_count_ = 0;
    int total_kill_count_ = 0;
    std::string current_save_file_;
    // The save a session asks to be loaded in its place; none when it asks for none.
    std::optional<std::string> chapter_reload_filename_;
    // Set as a save is read, for the session it starts, which then has nothing new to autosave.
    bool started_from_save_ = false;
    // The session's start or a cutscene's end waiting to be autosaved, the seconds played since,
    // and a letterbox up since the last autosave.
    bool autosave_due_ = false;
    float autosave_waited_ = 0.0F;
    bool autosave_letterboxed_ = false;
    // The master lights' states the save loaded last holds, until a session starts with them.
    std::optional<std::vector<bool>> saved_light_states_;
    // Each action held as playerControls last read it.
    std::array<bool, kGameActionCount> previous_held_{};
    // The camera the mouse was last measured under; a cut drops that frame's mouse look.
    int stored_camera_index_ = 0;
    std::string message_text_;
    // Seconds left.
    float message_timer_ = 0.0F;
    // The story's year and title, shown at a session's start.
    int chapter_year_ = 0;
    std::string chapter_title_;
    float chapter_title_timer_ = 0.0F;
    std::vector<SStatusLine> status_lines_;
    // The frames and seconds the camera debug's average frame rate is over.
    int debug_frames_ = 0;
    double debug_seconds_ = 0.0;
    SMovieSettings movie_;
    bool movie_armed_ = false;
    bool movie_recording_ = false;
    common::CPanAndScan pan_and_scan_;
    EIrisFade iris_fade_ = EIrisFade::Idle;
    // In screen pixels.
    float iris_radius_ = 0.0F;
    common::SPoint iris_center_;
    // The frames an iris has started for.
    int iris_black_frames_ = 0;
    // The next frame's number, from noc00000.raw.
    int movie_frame_ = 0;
};

} // namespace nocturne::core
