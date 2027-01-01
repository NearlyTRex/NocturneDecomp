#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::engine {

struct SGameChapter {
    std::string name;
    std::string mission;
    // Listed only when the whole game is installed.
    bool needs_full_install = false;

    bool operator==(const SGameChapter &) const = default;
};

// The key in nocturne.ini's Game section, and the value there that opens a story's chapters.
struct SStoryUnlock {
    std::string key;
    int code = 0;

    bool operator==(const SStoryUnlock &) const = default;
};

struct SGameStory {
    std::string id;
    // Its line in the list of stories.
    std::string name;
    // Over its chapters, and over the screen as its session starts.
    std::string title;
    // Shown with the title; 0 shows none.
    int year = 0;
    // A loading picture's id, or empty for none.
    std::string loading;
    std::optional<SStoryUnlock> unlock;
    // Stories whose chapters must all be open before this one is listed.
    std::vector<std::string> required_stories;
    std::vector<SGameChapter> chapters;

    bool operator==(const SGameStory &) const = default;
};

// How a 640x480 picture fills a screen of another shape: stretched over all of it, or scaled to
// fit whole, keeping its shape, against one side or in the middle with black beside it. What
// stands on the picture goes with it.
enum class EPictureFit : std::uint8_t {
    KeepAspect,
    Stretch,
};

enum class EPictureAnchor : std::uint8_t {
    Centre,
    Left,
    Right,
};

struct SPictureFit {
    EPictureFit fit = EPictureFit::KeepAspect;
    // Only for KeepAspect.
    EPictureAnchor anchor = EPictureAnchor::Centre;

    bool operator==(const SPictureFit &) const = default;
};

// Where the moon indicator turns over a loading picture, and its tint.
struct SMoonWindow {
    int x = 0;
    int y = 0;
    // Red, green and blue, from 0 to 0xff00.
    std::array<int, 3> tint{};

    bool operator==(const SMoonWindow &) const = default;
};

// A shape, width to height, as "16:9" gives it.
struct SAspect {
    int width = 4;
    int height = 3;

    bool operator==(const SAspect &) const = default;
};

// The icon the icon indicator fades in over a loading picture's version: its art, and its top
// left and size on the version's art.
struct SLoadingIcon {
    std::string picture;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;

    bool operator==(const SLoadingIcon &) const = default;
};

// The picture shown, by default, for an aspect: 640x480 art.
inline constexpr int kDefaultPictureWidth = 640;
inline constexpr int kDefaultPictureHeight = 480;

// A loading picture as screens nearest its aspect show it: the art and its size, and what
// stands on it, in its own pixels.
struct SLoadingVersion {
    SAspect aspect;
    std::string picture;
    int width = kDefaultPictureWidth;
    int height = kDefaultPictureHeight;
    // For the moon indicator; without it the moon is drawn as it is without a picture.
    std::optional<SMoonWindow> moon;
    // For the icon indicator, the icon it fades in over this one; none shows none.
    std::optional<SLoadingIcon> icon;

    bool operator==(const SLoadingVersion &) const = default;
};

// A picture the loading screen shows, in a version for each aspect it is drawn for.
struct SLoadingPicture {
    std::string id;
    SPictureFit fit;
    // One of those a mission without a story picks from.
    bool random = false;
    // At least one.
    std::vector<SLoadingVersion> pictures;

    bool operator==(const SLoadingPicture &) const = default;
};

// What the credits roll: a text file in "data", the picture beside them, and the music under them.
// The column_scroll credits: a column up the right of the image, between strips over its top and
// foot, each line centred in it; the roll ends with the music or on Cancel.
struct SCreditsColumnScroll {
    std::string font;
    // The column's left edge, the top strip's foot and the bottom strip's top, on the picture.
    int column_left = 0;
    // The column, and its strips, run on to the screen's right edge, past a picture that keeps
    // its shape, as Nocturne's and BW1's do; otherwise they end with the picture.
    bool column_to_screen_edge = false;
    int top_strip_bottom = 0;
    int bottom_strip_top = 0;
    int strip_colour = 0;
    int text_colour = 0;
    int heading_colour = 0;
    int shadow_colour = 0;
    // Layout pixels a second, from start_y.
    int scroll_speed = 0;
    int start_y = 0;
    // The line the credits stop before.
    std::string end_line;
    // A line starting with the marker loses it and the character after; with heading after, it
    // is a heading.
    char marker = 0;
    char heading = 0;

    bool operator==(const SCreditsColumnScroll &) const = default;
};

// BW2's credits: the image at its point, every line centred across the layout and faded by how
// far it is from the fade's centre, scrolling up and starting over until the music ends.
struct SCreditsFadeLoop {
    std::string font;
    // The image's top left on the layout.
    int image_x = 0;
    int image_y = 0;
    int text_colour = 0;
    int heading_colour = 0;
    int shadow_colour = 0;
    // Layout pixels a second, from start_y; once the top is above loop_below, from restart_y.
    int scroll_speed = 0;
    int start_y = 0;
    int loop_below = 0;
    int restart_y = 0;
    // A line at fade_centre is opaque, and fade_reach from it clear.
    int fade_centre = 0;
    int fade_reach = 0;
    std::string end_line;
    char marker = 0;
    char heading = 0;

    bool operator==(const SCreditsFadeLoop &) const = default;
};

// BW3's credits, with no image: a line centred between centre_left and centre_right, or one
// split in two columns, between black strips across the whole width, starting over once none
// is on the screen and its top is above the screen's.
struct SCreditsTwoColumn {
    std::string font;
    int centre_left = 0;
    int centre_right = 0;
    // A line led by the marker and left_column is split where the marker and right_column are;
    // one without them both draws nothing.
    int left_x = 0;
    int right_x = 0;
    char left_column = 0;
    char right_column = 0;
    int top_strip_bottom = 0;
    int bottom_strip_top = 0;
    int strip_colour = 0;
    int text_colour = 0;
    int heading_colour = 0;
    int shadow_colour = 0;
    int scroll_speed = 0;
    int start_y = 0;
    std::string end_line;
    // A line led by the marker and heading is a heading, and loses the two.
    char marker = 0;
    char heading = 0;

    bool operator==(const SCreditsTwoColumn &) const = default;
};

struct SGameCredits {
    std::string text;
    // Empty for none, as two_column draws none.
    std::string image;
    // How the image, and the lines over it, fill the screen.
    SPictureFit fit;
    // Empty for none.
    std::string music;
    // Each style's values.
    std::optional<SCreditsColumnScroll> column_scroll;
    std::optional<SCreditsFadeLoop> fade_loop;
    std::optional<SCreditsTwoColumn> two_column;

    bool operator==(const SGameCredits &) const = default;
};

// A stat a stats screen shows: the act's play time or body count, or the game's so far, the
// act's added.
enum class EActStat : std::uint8_t {
    Time,
    Kills,
    TotalTime,
    TotalKills,
};

// A layout of the act's stats over their picture as the next mission loads, and the prompt to go
// on once it has; picture points. Each of the lines is its heading and its value, wrapped to
// wrap_width and centred between the column's inclusive edges from top; the prompt's right edge
// and foot are at prompt_right and prompt_foot.
struct SActStats {
    std::string id;
    std::vector<EActStat> lines{EActStat::Time, EActStat::Kills};
    std::string image;
    SPictureFit fit;
    std::string font;
    int column_left = 0;
    int column_right = 0;
    int top = 0;
    int wrap_width = 0;
    int prompt_right = 0;
    int prompt_foot = 0;
    int text_colour = 0;
    int shadow_colour = 0;

    bool operator==(const SActStats &) const = default;
};

// An action's default codes in a control mode; none leaves it unbound.
struct SControlDefault {
    // The action's INI key without "key", in snake case: walk, strafe_left, next_ammo.
    std::string action;
    std::vector<int> codes;

    bool operator==(const SControlDefault &) const = default;
};

// A control mode the Control line steps through: how it reads the devices is the engine's, by
// id (keyboard, keyboard_mouse, gamepad); its label, aim and default bindings are the game's.
struct SControlMode {
    std::string id;
    std::string label;
    bool manual_aim = false;
    // Every play action the mode binds by default; one not listed starts unbound.
    std::vector<SControlDefault> defaults;

    bool operator==(const SControlMode &) const = default;
};

// A row of the bindings page, and of the keys help, which names it help where it gives one.
struct SBindingRowSpec {
    std::string action;
    std::string label;
    std::optional<std::string> help;

    bool operator==(const SBindingRowSpec &) const = default;
};

// The control modes, in the order the Control line steps, and the bindings page's rows above
// its hotkeys, in order.
struct SControls {
    std::vector<SControlMode> modes;
    std::vector<SBindingRowSpec> bindings;

    bool operator==(const SControls &) const = default;
};

// A run of characters drawn lower by offset pixels.
struct SFontYOffset {
    int offset = 0;
    int first = 0;
    int last = 0;

    bool operator==(const SFontYOffset &) const = default;
};

// The OS font a bitmap font hands its text to when OS text is on.
struct SOsFontSize {
    int height = 0;
    int y_offset1 = 0;
    int y_offset2 = 0;

    bool operator==(const SOsFontSize &) const = default;
};

// A bitmap font's sheet and set-up, under the role the game's code asks for it by: medium, tiny,
// theme, small_editor, console or micro.
struct SFontSpec {
    std::string id;
    std::string file;
    int width = 0;
    int height = 0;
    // The sheet's palette index left clear.
    int transparent = 0;
    // Drawn in the sheet's own colours, not grey levels the text colour covers.
    bool own_colours = false;
    std::vector<SFontYOffset> y_offsets;
    int space_width = 0;
    int shadow_x = 0;
    // None for a font that never takes OS text.
    std::optional<SOsFontSize> os_font;

    bool operator==(const SFontSpec &) const = default;
};

// The sky_scene title backdrop: the moon turning into place, bats flying their courses across it
// once it has, two layers of cloud drifting over, and the title's animation on top. Rates are
// per second; the doubles are the x87's, compared before they are rounded to float.
struct SSkyScene {
    std::string model;
    // The model the head-of-horror cheat code swaps in.
    std::string cheat_model;
    int cheat_code = 0;
    // The moon's turn: where it starts, how fast it goes, where it stops.
    double start_phase = 0.0;
    double turn_per_second = 0.0;
    double rest_phase = 0.0;
    double projection = 0.0;
    // How far the moon swings across the sky over its turn, and how far before the camera.
    double swing = 0.0;
    double depth = 0.0;
    std::array<int, 3> moon_light{};
    int moon_ambient = 0;
    // The flat colour's three channels, 16.16.
    int moon_flat = 0;
    std::string bat_model;
    std::vector<std::string> bat_courses;
    int bat_count = 0;
    // Course frames, and the model's frames, a second.
    double bat_speed = 0.0;
    double bat_animation_speed = 0.0;
    // Each bat flies up to this far off its course each way.
    double bat_scatter = 0.0;
    std::array<int, 3> bat_light{};
    int bat_ambient = 0;
    std::string cloud_image;
    int cloud_size = 0;
    // 16.16 texels a 16.16 second, as shifts of the frame time.
    int cloud_shift_x = 0;
    int cloud_shift_y = 0;
    // The title's frames, prefix then the index in frame_digits digits.
    std::string frame_prefix;
    int frame_digits = 0;
    int frame_count = 0;
    int frame_x = 0;
    int frame_y = 0;
    int frame_width = 0;
    int frame_height = 0;
    int frame_alpha = 0;
    double frame_rate = 0.0;
    // The timer wraps here; past the frames, the first is held.
    double frame_wrap = 0.0;

    bool operator==(const SSkyScene &) const = default;
};

// A figure_scene model: a frame further each of the scene's steps, from frame 1, back to 0 once
// past frame_wrap.
struct SFigureModel {
    std::string file;
    int frame_wrap = 0;

    bool operator==(const SFigureModel &) const = default;
};

// The tiled_scroll title backdrop, BW3's: one picture tiled two by two, the tiles stepping and
// wrapping, a picture over them whose alpha swings between two levels, and an overlay on top.
// Positions are on the layout.
struct STiledScroll {
    // How the tiles, hand and overlay fill the screen, together as one picture.
    SPictureFit fit;
    std::string tile;
    // The two tiles' starting columns and rows, and BW3's step, which they move steps_per_second
    // times a second, smoothly in between. BW3 stepped once a drawing, so its speed followed the
    // frame rate. The hand's alpha step goes the same.
    std::array<int, 2> columns{};
    std::array<int, 2> rows{};
    int step_x = 0;
    int step_y = 0;
    int steps_per_second = 0;
    // A column past wrap_x_above goes to wrap_x_to; a row under wrap_y_below to wrap_y_to.
    int wrap_x_above = 0;
    int wrap_x_to = 0;
    int wrap_y_below = 0;
    int wrap_y_to = 0;
    std::string hand;
    int hand_x = 0;
    int hand_y = 0;
    int hand_width = 0;
    int hand_height = 0;
    // From hand_alpha_start the alpha falls by hand_alpha_step to hand_alpha_low, rises to
    // hand_alpha_high, and falls again.
    int hand_alpha_start = 0;
    int hand_alpha_low = 0;
    int hand_alpha_high = 0;
    int hand_alpha_step = 0;
    std::string overlay;

    bool operator==(const STiledScroll &) const = default;
};

// The figure_scene title backdrop: a still picture, animated models before a fixed camera over
// it, and the title's animation on top. The doubles are the binary's constants.
struct SFigureScene {
    // How the backdrop fills the screen; the models and the title's frames stand on it, and keep
    // to where it would be without one.
    SPictureFit fit;
    // Over the whole picture.
    std::string backdrop;
    int backdrop_alpha = 0;
    std::vector<SFigureModel> models;
    // The models' frame steps a second. The originals stepped once a drawing, so their speed
    // followed the frame rate.
    int steps_per_second = 0;
    // The head-of-horror cheat code loads this in the first model's place, and none of the rest.
    std::string cheat_model;
    int cheat_code = 0;
    // The camera's rotation, row by row, its origin and its field of view.
    std::array<double, 9> camera_rotation{};
    std::array<double, 3> camera_origin{};
    double projection = 0.0;
    std::array<int, 3> light{};
    // The flat colour's three channels, 16.16.
    std::array<int, 3> flat{};
    int ambient = 0;
    // The title's frames, prefix then the index in frame_digits digits; the timer's nearest
    // frame is drawn, the first past the last.
    std::string frame_prefix;
    int frame_digits = 0;
    int frame_count = 0;
    int frame_x = 0;
    int frame_y = 0;
    int frame_width = 0;
    int frame_height = 0;
    int frame_alpha = 0;
    double frame_rate = 0.0;
    double frame_wrap = 0.0;

    bool operator==(const SFigureScene &) const = default;
};

// The startup picture as screens nearest its aspect show it: the art and its size, and the
// label's centre on it, in its own pixels.
struct SStartupPicture {
    SAspect aspect;
    std::string picture;
    int width = kDefaultPictureWidth;
    int height = kDefaultPictureHeight;
    int label_x = 0;
    int label_y = 0;

    bool operator==(const SStartupPicture &) const = default;
};

// What startup shows: the picture while archives unpack and the game loads, "Loading..." over it,
// then the opening movie. The picture shows again, at its return alpha, as a session goes back to
// the front end.
struct SStartup {
    // At least one, for each aspect it is drawn for.
    std::vector<SStartupPicture> pictures;
    SPictureFit fit;
    int picture_alpha = 0;
    int return_alpha = 0;
    std::string label_font;
    int label_colour = 0;
    std::string movie_directory;
    std::string movie;
    // The least seconds the loading screen stays up, however soon the game is ready; 0 for as
    // long as loading takes.
    double min_seconds = 0.0;

    bool operator==(const SStartup &) const = default;
};

// The status line a loading indicator shows over the whole screen: a box, and the loader's text
// centred in it.
struct SLoadingStatus {
    // Left, top, width and height on a 640x480 screen, scaled to the screen's.
    std::array<int, 4> status_box{};
    int status_box_colour = 0;
    std::string status_font;
    int status_colour = 0;

    bool operator==(const SLoadingStatus &) const = default;
};

// BW2's progress_bar loading indicator: across the top of the screen, a frame, a trough inside it
// a pixel in, and the bar a pixel further in growing with the frames; then the status line.
struct SProgressBarIndicator {
    // The frame's rows from the top, on the layout.
    int height = 0;
    int frame_colour = 0;
    int trough_colour = 0;
    int bar_colour = 0;
    SLoadingStatus status;

    bool operator==(const SProgressBarIndicator &) const = default;
};

// BW3's icon loading indicator: a picture's icon at its point on it, fading in as loading goes
// on, and nothing else drawn: no moon, no status line.
struct SIconIndicator {
    // From none done to all of them.
    int alpha_start = 0;
    int alpha_end = 0;
    // The updates a loading screen takes, whatever the loader asked for, as BW3's 12.
    int frames = 0;
    // Every loading screen picks one of the pictures marked random, as BW3's did, rather than
    // the one it was given.
    bool always_random = false;

    bool operator==(const SIconIndicator &) const = default;
};

// The moon loading indicator: the moon turning in its light with a glow before it, in a picture's
// window, in the corner window it is given, or over the whole screen above a status line.
struct SMoonIndicator {
    std::string model;
    std::string glow_texture;
    // A picture's moon window's size, and the corner window, on the layout.
    int window_size = 0;
    int corner_x = 0;
    int corner_y = 0;
    int corner_size = 0;
    // Red, green and blue, from 0 to 0xff00, without a picture's own.
    std::array<int, 3> default_tint{};
    int full_projection = 0;
    int window_projection = 0;
    // World units before the camera.
    int depth = 0;
    int light_reach = 0;
    int ambient = 0;
    // The glow's half side, 256 to a world unit.
    int glow_half_size = 0;
    SLoadingStatus status;

    bool operator==(const SMoonIndicator &) const = default;
};

// A line of the difficulty list, and the puzzle and combat modes it sets: 0 normal, 1 hard.
struct SStoryDifficulty {
    std::string label;
    int puzzle = 0;
    int combat = 0;

    bool operator==(const SStoryDifficulty &) const = default;
};

// The story_list story select: the stories, then the chosen one's chapters, then a difficulty.
struct SStorySelect {
    // A file only a whole install has; without it the install is partial.
    std::string full_install_probe;
    // The loading screen's frames before the chosen mission loads.
    int loading_frames = 0;
    // Listed under the chosen story's title; Cancel goes back to the stories. None asks for no
    // difficulty.
    std::vector<SStoryDifficulty> difficulties;

    bool operator==(const SStorySelect &) const = default;
};

// The direct_start story select, BW2's and BW3's: START plays the first story's first chapter,
// with no list.
struct SDirectStart {
    // The loading screen's frames before the mission loads.
    int loading_frames = 0;

    bool operator==(const SDirectStart &) const = default;
};

// The point of the HUD's frame, the scene's picture, that an element is placed from: a corner,
// the middle of an edge, or the middle.
enum class EHudAnchor : std::uint8_t {
    TopLeft,
    Top,
    TopRight,
    Left,
    Centre,
    Right,
    BottomLeft,
    Bottom,
    BottomRight,
};

// Where a HUD element goes: its box x and y in from the anchor's edges, or right and down from
// the middle along an axis the anchor centres on. Each element says its unit.
struct SHudPlace {
    EHudAnchor anchor = EHudAnchor::TopLeft;
    int x = 0;
    int y = 0;

    bool operator==(const SHudPlace &) const = default;
};

// The flashlight's battery, as the game has it.
struct SBattery {
    // Its gauge on the HUD, Nocturne's alone: BW1 and BW3 keep a charge but draw none, and BW2
    // kept the code but never shows it.
    bool gauge = true;

    bool operator==(const SBattery &) const = default;
};

// The battery's gauge on the HUD, while the battery has one.
struct SBatteryGauge {
    // The gauge's box, its battery picture's size, in HUD pixels: 640x480 ones at the HUD's
    // whole-number scale.
    SHudPlace place{.anchor = EHudAnchor::BottomLeft, .x = 4, .y = 4};

    bool operator==(const SBatteryGauge &) const = default;
};

// The local hero's health bar while the inventory shows.
struct SHealthBar {
    // The bar's box, its pictures' size, in HUD pixels.
    SHudPlace place{.anchor = EHudAnchor::TopRight, .x = 4, .y = 4};

    bool operator==(const SHealthBar &) const = default;
};

// The inventory's weapon and item panels.
struct SInventoryPanel {
    // The panels' box, the inventory's size, in the scene camera's pixels laid onto the frame at
    // its height.
    SHudPlace place{.anchor = EHudAnchor::BottomRight, .x = 0, .y = 0};

    bool operator==(const SInventoryPanel &) const = default;
};

// How a model is shown in the item panels, each value left out taking the item's class's own:
// turned about x, y and z in degrees, the y turn on top of the panel's own, and drawn this many
// times its largest half-extent back. A package's view of a model replaces an earlier one.
struct SInventoryItemView {
    // The model's file, in lower case.
    std::string id;
    std::optional<double> turn_x;
    std::optional<double> turn_y;
    std::optional<double> turn_z;
    std::optional<double> distance;
    // False leaves the panel's own turn out, so turn_y is the whole of it.
    std::optional<bool> spin;

    bool operator==(const SInventoryItemView &) const = default;
};

// The bars of the other heroes' and characters' health, and any the script shows.
struct SStatusBars {
    // The first bar's corner, the rest stacked away from the anchor's edge, in 640x480 shares of
    // the frame.
    SHudPlace place{.anchor = EHudAnchor::BottomLeft, .x = 8, .y = 6};

    bool operator==(const SStatusBars &) const = default;
};

// The message line, such as an item's pickup.
struct SMessageLine {
    // The text's block, a line clear of the letterbox bar on the anchor's edge, in 640x480 pixels
    // at the HUD's text scale; each line is centred on an anchor that centres across.
    SHudPlace place{.anchor = EHudAnchor::Bottom, .x = 0, .y = 0};

    bool operator==(const SMessageLine &) const = default;
};

// The line over the frame while the local hero is dead.
struct SDeathBanner {
    std::string text;
    // In 640x480 shares of the frame: by default centred across and about a quarter of the way
    // down, clear of the message line and the Game Over dialog.
    SHudPlace place{.anchor = EHudAnchor::Top, .x = 0, .y = 112};

    bool operator==(const SDeathBanner &) const = default;
};

// The flashlight, as the game has it.
struct SFlashlight {
    // Graphic Options' halo and range lines, for a game whose hero lights a weapon: Nocturne's
    // and BW1's; BW2's and BW3's heroes carry lanterns.
    bool options = true;

    bool operator==(const SFlashlight &) const = default;
};

// The flames missions place, as the game has them.
struct SFlame {
    // The sound a torch plays while it draws its corona, as CSound::playSound names one, without
    // its pitch: Nocturne's, BW1's and BW2's torch.wav, BW3's env-torch.wav.
    std::string torch_sound = "torch.wav";

    bool operator==(const SFlame &) const = default;
};

// How long a scripted walk is given: by its distance, held between the least and the most.
struct SWalkTime {
    double seconds_per_unit = 0.0;
    double least_seconds = 0.0;
    double most_seconds = 0.0;

    bool operator==(const SWalkTime &) const = default;
};

// The scripted walks that give up in time, as the game has them. Nocturne's never do.
struct SWalkTimeout {
    // A walk to what isn't a character, its walker then put there, as BW1's to BW3's; none never
    // gives up.
    std::optional<SWalkTime> walk;
    // A turn on the spot, ending as it stands, as BW3's; none never gives up.
    std::optional<double> turn_seconds;

    bool operator==(const SWalkTimeout &) const = default;
};

// The smoke of shots and put-out flames, as the game has it.
struct SSmoke {
    // How solid a puff starts, up to 0xffff: Nocturne's, BW1's and BW2's whole, BW3's a quarter.
    int opacity = 0xffff;

    bool operator==(const SSmoke &) const = default;
};

// The holes bullets leave, as the game has them.
struct SBulletHoles {
    // On floors and ceilings too, as BW3's; the others' are left only in walls.
    bool on_level_ground = false;
    // How solid they are, up to 0xffff: Nocturne's whole, BW1's to BW3's half.
    int opacity = 0xffff;
    // Those in the set take the colour of what is behind them, as Nocturne's; else white.
    bool tinted_by_backdrop = true;

    bool operator==(const SBulletHoles &) const = default;
};

// The blood that isn't red, and how the splats of all of it are drawn, as the game has them.
struct SBlood {
    // The colour of the blood of those who don't bleed red, by channel up to 0xffff: Nocturne's,
    // BW1's and BW3's green, BW2's a pale violet.
    std::array<int, 3> ichor_colour{0, 0x7f80, 0};
    // How solid a splat is, up to 0xffff: Nocturne's, BW1's and BW3's whole, BW2's half.
    int splat_opacity = 0xffff;

    bool operator==(const SBlood &) const = default;
};

// The iris the game fades its scenes in and out through.
struct SIris {
    // The session opens on an iris; BW2's starts on its scene.
    bool opens_session = true;
    // The frames an opening iris holds the screen black before it widens: Nocturne's one, BW1's
    // and BW3's three.
    int black_frames = 1;

    bool operator==(const SIris &) const = default;
};

// The font the chapter title takes on a screen shorter than below_height; 0 for any height.
struct SChapterTitleFont {
    int below_height = 0;
    std::string font;

    bool operator==(const SChapterTitleFont &) const = default;
};

// The chosen story's year and title over the game's bottom left for its first seconds.
struct SChapterTitle {
    int seconds = 0;
    // {year} and {title} stand for the story's; a story with no year shows its title alone.
    std::string format;
    int colour = 0;
    int shadow = 0;
    int alpha = 0;
    // Clear of the letterbox bar on the anchor's edge, in glyph widths at the HUD's text scale.
    SHudPlace place{.anchor = EHudAnchor::BottomLeft, .x = 0, .y = 0};
    // The first whose height the screen is under; the last has none.
    std::vector<SChapterTitleFont> fonts;

    bool operator==(const SChapterTitle &) const = default;
};

// Colours are palette indices; a shadow of kNoMenuShadow draws none.
inline constexpr int kNoMenuShadow = -1;

// A copy of a line drawn under it, offset in layout pixels and in its own colour, as BW2 shadows
// its menus.
struct SMenuDrop {
    int x = 0;
    int y = 0;
    int colour = 0;

    bool operator==(const SMenuDrop &) const = default;
};

// Where a menu's title and items start across the layout.
enum class EMenuAlign : std::uint8_t {
    // At the layout's `left`.
    Left,
    // Each about the layout's middle, as BW2's are.
    Centre,
};

// A corner a footer line is placed from.
enum class EFooterCorner : std::uint8_t {
    BottomLeft,
    BottomRight,
    TopLeft,
    TopRight,
};

// Whose corner: the screen's, as Nocturne's footer hugs a wide screen's edges; the 640x480
// layout's, centred; or the title backdrop's, as BW1's copyright ends at 619 on its picture, which
// is the layout's or the screen's as the picture keeps its shape or stretches.
enum class EFooterEdge : std::uint8_t {
    Screen,
    Layout,
    Backdrop,
};

// Where a footer line goes: its outer edges x and y layout pixels in from the corner.
struct SFooterPlace {
    EFooterCorner corner = EFooterCorner::BottomLeft;
    EFooterEdge edge = EFooterEdge::Screen;
    int x = 0;
    int y = 0;

    bool operator==(const SFooterPlace &) const = default;
};

// A page's title, and the gap in lines between it and the page's lines.
struct SMenuTitle {
    int colour = 0;
    int shadow = 0;
    int gap_lines = 0;
    std::optional<SMenuDrop> drop;
    // A [[looks.font]] id; empty for the items' font.
    std::string font;

    bool operator==(const SMenuTitle &) const = default;
};

// Copies of the selected item drawn about it at random offsets and alphas.
struct SMenuGlow {
    int colour = 0;
    int copies = 0;
    // Pulsing with the title backdrop's animation; without it the selected item is steady.
    bool flicker = false;
    // The glowing item's own colour; none draws it in the copies' colour, as Nocturne did.
    std::optional<int> item_colour;

    bool operator==(const SMenuGlow &) const = default;
};

// Where a menu line goes on the layout: its left edge at x, or its middle there when centred.
struct SMenuPoint {
    int x = 0;
    int y = 0;
    bool centred = false;

    bool operator==(const SMenuPoint &) const = default;
};

struct SMenuItems {
    // A [[looks.font]] id, for the lines under a title.
    std::string font;
    // Those of a list without a title, as BW3's main menu; empty for font.
    std::string untitled_font;
    // Each line of a list without a title at its own point, as BW3's main menu centres its
    // lines on 320; lines past the last follow it as they would without them.
    std::vector<SMenuPoint> untitled_positions;
    int colour = 0;
    int selected_colour = 0;
    int alpha = 0;
    int shadow = 0;
    // Lines from one item to the next, under a title and without one.
    int spacing_titled = 0;
    int spacing_untitled = 0;
    SMenuGlow glow;
    std::optional<SMenuDrop> drop;

    bool operator==(const SMenuItems &) const = default;
};

// The copyright in the screen's bottom right and the build's line in a corner.
struct SMenuFooter {
    std::string font;
    int colour = 0;
    int shadow = 0;
    int version_alpha = 0;
    SFooterPlace copyright;
    // The recreation's build line, where the game drew its version, or Nocturne's when it drew
    // none.
    SFooterPlace version;

    bool operator==(const SMenuFooter &) const = default;
};

// A glyph beside the title art, drawn in the footer's font and colours.
struct SMenuTrademark {
    int x = 0;
    int y = 0;
    // The character, in the font's Windows-1252.
    int glyph = 0;
    int alpha = 0;

    bool operator==(const SMenuTrademark &) const = default;
};

// The monitor calibration: each step over the image, the title above and the prompt below.
struct SMenuCalibration {
    std::string image;
    SPictureFit fit;
    std::vector<std::string> steps;
    std::string title;
    // After each step's text.
    std::string prompt;
    std::string font;
    int colour = 0;
    // The title's line from the top, and the prompt's from the bottom.
    int title_lines = 0;
    int prompt_lines = 0;

    bool operator==(const SMenuCalibration &) const = default;
};

// The sound page's level bars, each drawn in a frame one on from the last column's.
struct SMenuSpectrum {
    std::vector<std::string> frames;
    // Frames the counter steps a second.
    int fps = 0;
    // Layout pixels from one bar to the next, and half a bar's width.
    int pitch = 0;
    int half_width = 0;
    // The margin each side of a channel's share of the screen's width, as a fraction of it.
    int margin_divisor = 0;
    // A full level's height, as a percentage of the screen's.
    int height_percent = 0;
    int alpha = 0;
    // A bar right of the middle is drawn as far left of the screen's right edge, so the right
    // half runs backwards, as BW2's does.
    bool mirrored = false;

    bool operator==(const SMenuSpectrum &) const = default;
};

// The modal bar a sensitivity is set on.
struct SMenuSlider {
    // Its width, as share parts of the screen's.
    int width_share = 0;
    int width_parts = 0;
    int height = 0;
    int bar_colour = 0;
    int trough_colour = 0;
    int border_colour = 0;
    int text_colour = 0;
    int text_shadow = 0;

    bool operator==(const SMenuSlider &) const = default;
};

// The movies the main menu plays when its music ends, one at random.
struct SMenuAttract {
    std::string directory;
    std::vector<std::string> movies;

    bool operator==(const SMenuAttract &) const = default;
};

// The puzzle and combat difficulty, BW1's alone.
struct SDifficulty {
    // The gameplay page's puzzle and combat difficulty lines.
    bool options = false;

    bool operator==(const SDifficulty &) const = default;
};

// The mission script, as the game runs it.
struct SScriptRun {
    // The most steps a frame's run takes, its loop warned of past them: Nocturne's and BW2's
    // 201, BW1's and BW3's 1551.
    int steps_per_frame = 201;

    bool operator==(const SScriptRun &) const = default;
};

// A dead hero's wait before the session ends.
struct SDeath {
    // Whether the screen closes on the hero four seconds after it died, ending the session as
    // Enter does: Nocturne's, BW1's and BW3's. BW2's waits for Enter alone.
    bool fades = true;

    bool operator==(const SDeath &) const = default;
};

// What a started mission that the last one chained to waits for, after a set that shows the act's
// stats: a key, under a prompt; the keys held let go; or nothing.
enum class EContinueWait : std::uint8_t {
    Key,
    Release,
    None,
};

// Going on to the mission the last one chained to.
struct SNextMission {
    // Nocturne's waits for a key, BW2's for the keys to be let go, and BW1's and BW3's for
    // nothing.
    EContinueWait continue_wait = EContinueWait::Key;

    bool operator==(const SNextMission &) const = default;
};

// The game's saves.
struct SSaveFormat {
    // The original game they are of: how their actors' classes are read, and the format an export
    // is in. One of savegame::findOriginalLayout's.
    std::string game = "nocturne";

    bool operator==(const SSaveFormat &) const = default;
};

// The end of an act a script finishes. act_stats names the layout the game's stats so far show in
// until a key is pressed; none shows none. A script that rolls the credits shows, in order,
// "To be continued..." for to_be_continued_seconds when given, centred on the screen in that
// layout's font, colours and scale (Nocturne's 5); the credits; then the stats when
// stats_after_credits is set (BW2's and BW3's).
struct SFinishedAct {
    std::optional<std::string> act_stats;
    std::optional<double> to_be_continued_seconds;
    bool stats_after_credits = false;

    bool operator==(const SFinishedAct &) const = default;
};

// The automap: the set's geometry drawn as a map that fills in, cube by cube of the raytrace
// grid, as the local hero sees it. Distances are world units. The values are the decomp's
// (AUTOMAP), measured against Nocturne's castle.
struct SAutomap {
    // How far across the ground from the hero a cube is seen.
    double reveal_radius = 22.0;
    // How far above the hero's feet the sight lines start.
    double eye_height = 5.0;
    // How far short of a cube's middle a sight line stops, so that it ends on the face turned to
    // the hero rather than inside the wall the cube holds: a little over half a cube.
    double cell_pullback = 5.5;
    // The storey the hero is on, from below its feet to above them; a cube is seen as far up and
    // down as the storey is tall.
    double band_below = 2.0;
    double band_above = 11.0;
    // The share of the cubes holding walls seen, as a percentage, past which the whole map shows.
    int completion_percent = 75;
    // The screen's zoom, where 1 fits the level's width or depth, the larger, in the map's window:
    // the least and the most, and how fast a held zoom key changes it, a multiple a second.
    double zoom_min = 0.5;
    double zoom_max = 8.0;
    double zoom_rate = 2.2;
    // How fast a held pan moves the view, in world units a second at zoom 1, and how far past the
    // level's bounds it may go.
    double pan_rate = 260.0;
    double pan_margin = 40.0;
    // How brightly the storeys the hero isn't on draw, from 0, not at all, to 1, as brightly as
    // the hero's own: where it starts, and how far a second a held dim key moves it.
    double other_storeys = 0.5;
    double dim_rate = 0.9;
    // How far a pad's trigger is pulled before it dims, as a resting trigger may read a little.
    double trigger_deadzone = 0.08;
    // An enemy's marker shows while the hero can see it: the sight line ends this far above the
    // enemy's feet, at its chest, and this far short of it, clear of the enemy's own box.
    double sight_height = 3.0;
    double sight_pullback = 3.5;

    bool operator==(const SAutomap &) const = default;
};

// What a set is in the game's terms. act_stats names the layout a mission that ends there and
// chains on shows the act's stats in; none makes it a place missions start from, as Nocturne's
// headquarters is: no stats, the next mission loading behind a fixed picture and going straight
// on. A set without a table, and no default, shows no stats but loads and waits as any other.
struct SSetMeaning {
    std::string id;
    std::optional<std::string> act_stats;

    bool operator==(const SSetMeaning &) const = default;
};

// A weapon the game knows: a weapon actor of the class, or one it derives from, and of the model
// and the actor's name when they are given, matched in either case. Each value an actor takes
// comes from the most specific weapon that gives it: one naming the actor first, then one naming
// the model, then the one of the nearest class. A package's weapon of an id replaces an earlier
// one.
struct SWeaponSpec {
    std::string id;
    std::string class_name;
    std::string model;
    std::string actor;
    // Its name and description where the item list has no row for its model; empty for none.
    std::string name;
    std::string description;
    // Whether its panel shows its count; a weapon none gives it for does.
    std::optional<bool> counted;
    // Whether its description names the rounds it loads; a weapon none gives it for doesn't.
    std::optional<bool> names_rounds;
    // What a shot takes, drawn between the two, the chance it takes a limb off, and the seconds
    // before the next; a weapon none gives one for has its class's own.
    std::optional<double> damage_min;
    std::optional<double> damage_max;
    std::optional<double> dismember_chance;
    std::optional<double> seconds_between_shots;
    // Whether its blanks do no harm; a weapon none gives it for hurts with them.
    std::optional<bool> harmless_blanks;

    bool operator==(const SWeaponSpec &) const = default;
};

// What the menus play: one sample for an output rate of 30000Hz or less, one for the rest.
struct SMenuMusic {
    std::string low_rate;
    std::string high_rate;

    bool operator==(const SMenuMusic &) const = default;
};

// How the menus look and where their lists go on the front end's layout, a list moving up to fit
// the screen.
struct SMenuLayout {
    // The items' left edge, where they start unless centred.
    int left = 0;
    EMenuAlign align = EMenuAlign::Left;
    // A list without a title, the main menu's among them.
    int top = 0;
    int titled_top = 0;
    // The title backdrop moves on behind a titled page, the options and theirs, as Nocturne's
    // and BW2's; BW1's and BW3's only drew it there, so it held still.
    bool animate_titled_backdrop = false;
    // The [[looks.font]] ids the Menu text setting picks between for the menus' lists and dialogs.
    std::string text_font_large;
    std::string text_font_small;
    // Beside the title art, or none.
    std::optional<SMenuTrademark> trademark;
    // A titled page's own top, by its id; a page not listed takes titled_top.
    std::map<std::string, int, std::less<>> page_tops;
    SMenuTitle title;
    SMenuItems item;
    SMenuFooter footer;
    SMenuCalibration calibration;
    // The hero type the options pages show the controls of, whoever is playing.
    int options_hero = 0;
    // The most characters of the 3D card's name the graphic page shows, "..." standing for the
    // rest; its list shows the whole name.
    int card_name_length = 0;
    // What the sound page plays as the effects volume changes.
    std::string effects_sample;
    // None draws no bars.
    std::optional<SMenuSpectrum> spectrum;
    SMenuSlider slider;
    // None plays no movies.
    std::optional<SMenuAttract> attract;
    SMenuMusic music;

    bool operator==(const SMenuLayout &) const = default;
};

// The style each part of the front end is drawn in, by what it draws rather than by game, so a
// game takes any mix of the parts this build has.
struct SFrontEndParts {
    // Behind the main menu.
    std::optional<std::string> title_backdrop;
    // What shows a level loading.
    std::optional<std::string> loading_indicator;
    // How the credits roll.
    std::optional<std::string> credits;
    // How START picks the mission.
    std::optional<std::string> story_select;

    bool operator==(const SFrontEndParts &) const = default;
};

// The pointer the dialogs draw: it cycles through four colours, a phase each 65536 game-clock
// ticks.
struct SPointerLook {
    // Colour-cube entries, the nearest palette colours to these 5-5-5 colours, as Nocturne's
    // and BW2's; or palette indices as they are, as BW1's and BW3's.
    std::array<int, 4> colours{};
    bool palette_indices = false;
    // Its size before any cursor sets one, and a cursor's height that gives none.
    int size = 0;
    int default_height = 0;

    bool operator==(const SPointerLook &) const = default;
};

// Times are game-clock ticks, 18 x 65536 a second.
struct SScrollBarLook {
    // A held press repeats after the first delay, then every repeat delay.
    int first_repeat_ticks = 0;
    int repeat_ticks = 0;
    int track_fill_colour = 0;
    int track_border_colour = 0;

    bool operator==(const SScrollBarLook &) const = default;
};

// The pick lists every front-end and editor list draws.
struct SListLook {
    int item_colour = 0;
    int disabled_colour = 0;
    // The selection's highlight, and its colour once picked.
    int selected_colour = 0;
    int confirmed_colour = 0;
    int separator_colour = 0;
    int alpha = 0;
    int shadow = 0;
    // Either side of a column's text, at the HUD scale; then the window's room around the
    // columns.
    int column_padding = 0;
    int margin_width = 0;
    int margin_height = 0;
    // A field is followed by a gap of this fraction of the screen's width.
    int field_gap_divisor = 0;
    // A row is a line of the font and these pixels more.
    int row_extra = 0;
    // The lines of the screen's height a list leaves free, and the share of its width its
    // columns may take.
    int reserved_lines = 0;
    int width_share = 0;
    int width_parts = 0;
    int double_click_ticks = 0;
    SPointerLook pointer;
    SScrollBarLook scroll_bar;

    bool operator==(const SListLook &) const = default;
};

// The windows, prompts, progress bar and controls of every dialog.
struct SDialogLook {
    int content_colour = 0;
    int border_colour = 0;
    int title_colour = 0;
    // A message's text, a warning's and an error's.
    int text_colour = 0;
    int warning_colour = 0;
    // The progress bar's status line, and the status message's.
    int window_status_colour = 0;
    int status_colour = 0;
    int progress_background_colour = 0;
    int progress_border_colour = 0;
    int progress_fill_colour = 0;
    // A control's edges lit and shaded, its face, and its marks.
    int bevel_highlight_colour = 0;
    int bevel_shade_colour = 0;
    int bevel_face_colour = 0;
    int bevel_mark_colour = 0;
    // A typed field's text, its cursor and its selection's fill, and its label, which shows in
    // the other colour once the field is taken.
    int field_text_colour = 0;
    int field_cursor_colour = 0;
    int field_selection_colour = 0;
    int field_label_colour = 0;
    int field_taken_label_colour = 0;
    // A window's room each side, as a fraction of the screen's width and height.
    int margin_width_divisor = 0;
    int margin_height_divisor = 0;
    // The controls' grid, as a fraction of the screen's width, and a button's room above its
    // text, as a fraction of its height.
    int grid_divisor = 0;
    int button_margin_divisor = 0;
    // A prompt's room around its text: widest characters across, lines down.
    int prompt_padding_chars = 0;
    int prompt_padding_lines = 0;

    bool operator==(const SDialogLook &) const = default;
};

// A marker's shape on the automap, filled: a disc; a ring, a disc on a dark halo; a diamond; a
// box; a chest, a box with a dark lid line across it; a cross of two strokes.
enum class EAutomapShape : std::uint8_t {
    kDisc,
    kRing,
    kDiamond,
    kBox,
    kChest,
    kCross,
};

// How the actors of a class, and of the classes under it, are marked; an actor takes its nearest
// class's marker. Its radius is at the 480-line screen.
struct SAutomapMarker {
    std::string class_name;
    EAutomapShape shape = EAutomapShape::kDisc;
    int colour = 0;
    int radius = 0;

    bool operator==(const SAutomapMarker &) const = default;
};

// A door's box: grey open; closed, green when the hero may open it, orange when only from one side,
// and red when locked against the hero's keys or from both sides.
struct SAutomapDoorLook {
    int radius = 5;
    int open_colour = 0x6e826e;
    int free_colour = 0x3cdc5a;
    int one_way_colour = 0xff8c14;
    int locked_colour = 0xeb3c37;

    bool operator==(const SAutomapDoorLook &) const = default;
};

// What the hero could pick up and has no marker of its class: a chest to search through, or a
// diamond to take.
struct SAutomapPickupLook {
    int item_colour = 0x5aebd7;
    int item_radius = 5;
    int chest_colour = 0xcd7df0;
    int chest_radius = 5;

    bool operator==(const SAutomapPickupLook &) const = default;
};

// The text over and under the map: the heading, the marker key in its place, and the help line of
// the controls borrowed. Its sizes are at the 480-line screen, in screen pixels.
struct SAutomapTextLook {
    // The heading, the key's labels and the help line's binding names.
    int colour = 0xaacdeb;
    // The help line's labels: a reminder, not part of the map.
    int faded_colour = 0x4a5c74;
    // Above and below the text in its band.
    int padding = 4;
    // Between a key's swatch and its label, and between one key item and the next.
    int swatch_gap = 3;
    int item_gap = 10;
    // Between two controls on a row of the help line.
    int control_gap = 14;

    bool operator==(const SAutomapTextLook &) const = default;
};

// What a marker key item's swatch is drawn as: a class's marker, the hero's own, or a pickup's or a
// door's.
enum class EAutomapSwatch : std::uint8_t {
    kMarker,
    kPlayer,
    kItem,
    kChest,
    kDoorOpen,
    kDoorFree,
    kDoorOneWay,
    kDoorLocked,
};

// One item of the marker key: a swatch and its label, which the message file translates. A
// marker's swatch names the class whose marker it is.
struct SAutomapLegendItem {
    std::string label;
    EAutomapSwatch swatch = EAutomapSwatch::kMarker;
    std::string class_name;

    bool operator==(const SAutomapLegendItem &) const = default;
};

// The automap screen's look. Its colours are 0xRRGGBB, matched to the palette as the map draws,
// as a palette's index means whatever that palette holds there. The values are the decomp's
// (AUTOMAP).
struct SAutomapLook {
    // The ground types a wall's line is coloured by, in their order in the files.
    static constexpr std::size_t kGroundCount = 14;

    // How far the map's window is inset from the screen's edges, in screen pixels.
    int margin = 24;
    // The hero's marker, a disc on a dark halo with a pale core, its radii at the 480-line screen
    // the HUD is scaled from; the pointer the way the hero faces is the halo's size, so it has one.
    int halo_colour = 0x0a0a0e;
    int halo_radius = 11;
    int player_colour = 0xff4030;
    int player_radius = 8;
    int core_colour = 0xffdcc8;
    int core_radius = 3;
    // A wall's line, by its ground type; close in brightness, as the ground is a hint on a
    // drawing that works without it. Default and none are the ordinary wall's.
    std::array<int, kGroundCount> ground_colours{0xaacdeb, 0xaacdeb, 0xa8bac8, 0xc6a87c, 0x84d08a,
                                                 0x98bad6, 0x60acf0, 0xd6a468, 0xdedce8, 0xa4926e,
                                                 0xd496ba, 0xe66a68, 0x96e0e6, 0xbab6a6};
    // How far a ring's halo, in the hero's halo colour, reaches past its disc.
    int ring_halo = 3;
    SAutomapDoorLook doors{};
    SAutomapPickupLook pickups{};
    // A character draws only when a class of its has a marker here; a pickup with one draws with
    // it in place of its item or chest.
    std::vector<SAutomapMarker> markers{
        {.class_name = "CBodyPart",
         .shape = EAutomapShape::kCross,
         .colour = 0x962d2d,
         .radius = 5},
        {.class_name = "CHero", .shape = EAutomapShape::kRing, .colour = 0x5aaaff, .radius = 7},
        {.class_name = "CEnemy", .shape = EAutomapShape::kDisc, .colour = 0xff3c82, .radius = 5},
        {.class_name = "CCharacter",
         .shape = EAutomapShape::kDisc,
         .colour = 0xfac83c,
         .radius = 5}};
    SAutomapTextLook text{};
    // The marker key, in its order across the screen: the hero and the other characters, then the
    // pickups, then the doors.
    std::vector<SAutomapLegendItem> legend{
        {.label = "YOU", .swatch = EAutomapSwatch::kPlayer, .class_name = {}},
        {.label = "ALLY", .swatch = EAutomapSwatch::kMarker, .class_name = "CHero"},
        {.label = "ENEMY", .swatch = EAutomapSwatch::kMarker, .class_name = "CEnemy"},
        {.label = "NEUTRAL", .swatch = EAutomapSwatch::kMarker, .class_name = "CCharacter"},
        {.label = "ITEM", .swatch = EAutomapSwatch::kItem, .class_name = {}},
        {.label = "SEARCH", .swatch = EAutomapSwatch::kChest, .class_name = {}},
        {.label = "REMAINS", .swatch = EAutomapSwatch::kMarker, .class_name = "CBodyPart"},
        {.label = "DOOR", .swatch = EAutomapSwatch::kDoorFree, .class_name = {}},
        {.label = "LOCKED", .swatch = EAutomapSwatch::kDoorLocked, .class_name = {}},
        {.label = "ONE WAY", .swatch = EAutomapSwatch::kDoorOneWay, .class_name = {}},
        {.label = "OPEN", .swatch = EAutomapSwatch::kDoorOpen, .class_name = {}}};

    bool operator==(const SAutomapLook &) const = default;
};

// The copyright the menus show: in the bitmap fonts, and in the OS fonts, which alone have the
// (c).
struct SCopyright {
    std::string bitmap_font;
    std::string os_font;

    bool operator==(const SCopyright &) const = default;
};

// English text to a language's, as msglist.txt maps it.
using TranslationTable = std::map<std::string, std::string, std::less<>>;

// What the shipped binary hard-coded about its own game, as a package gives it. Whatever a
// package leaves unset an earlier one's gives.
struct SGameContent {
    // The packages it was merged from, in load order; empty in one package's own.
    std::vector<std::string> packages;
    // The game's name as its own folders spell it, such as the one in the user's cache.
    std::optional<std::string> title;
    // Each part set by the package that sets it last.
    SFrontEndParts front_end;
    std::optional<SCopyright> copyright;
    // None shows nothing.
    std::optional<SDeathBanner> death_banner;
    // None runs Nocturne's.
    std::optional<SIris> iris;
    // Each feature none of whose table a package gives is Nocturne's.
    std::optional<SBattery> battery;
    std::optional<SFlashlight> flashlight;
    std::optional<SDifficulty> difficulty;
    std::optional<SScriptRun> script;
    std::optional<SDeath> death;
    std::optional<SNextMission> next_mission;
    std::optional<SSaveFormat> save_format;
    // None finishes an act with nothing shown.
    std::optional<SFinishedAct> finished_act;
    // None has no automap, as the shipped games had none.
    std::optional<SAutomap> automap;
    std::optional<SFlame> flame;
    std::optional<SSmoke> smoke;
    std::optional<SBulletHoles> bullet_holes;
    std::optional<SBlood> blood;
    std::optional<SWalkTimeout> walk_timeout;
    // [sets.<name>], by the set file's stem; "default" is the sets' without their own. None
    // shows no stats, as BW2 shows none.
    std::vector<SSetMeaning> sets;
    // [[weapons.weapon]], by id.
    std::vector<SWeaponSpec> weapons;
    // Each HUD element none of whose table a package gives is where Nocturne's is.
    std::optional<SBatteryGauge> battery_gauge;
    std::optional<SHealthBar> health_bar;
    std::optional<SInventoryPanel> inventory_panel;
    // [[hud.inventory.view]], by model.
    std::vector<SInventoryItemView> inventory_views;
    // Whether a hero's panels start in the description view; none is Nocturne's, off.
    std::optional<bool> inventory_detail_view;
    std::optional<SStatusBars> status_bars;
    std::optional<SMessageLine> message_line;
    std::optional<SGameCredits> credits;
    // [menu.act_stats.<id>], by id.
    std::vector<SActStats> act_stats;
    std::optional<SMenuLayout> menu;
    // By id; a later package's replaces an earlier one's with the same id.
    std::vector<SFontSpec> fonts;
    std::optional<SControls> controls;
    std::optional<SListLook> list;
    std::optional<SDialogLook> dialog;
    // The automap screen's look, which a game with [features.automap] needs.
    std::optional<SAutomapLook> automap_look;
    std::optional<SStartup> startup;
    // The sky_scene title backdrop's values.
    std::optional<SSkyScene> sky_scene;
    // The figure_scene title backdrop's values.
    std::optional<SFigureScene> figure_scene;
    // The tiled_scroll title backdrop's values.
    std::optional<STiledScroll> tiled_scroll;
    std::vector<SLoadingPicture> loading;
    // The least seconds a level's loading screen stays up; none or 0 for as long as loading takes.
    std::optional<double> loading_min_seconds;
    // The moon loading indicator's values.
    std::optional<SMoonIndicator> moon_indicator;
    std::optional<SProgressBarIndicator> progress_bar_indicator;
    std::optional<SIconIndicator> icon_indicator;
    std::vector<SGameStory> stories;
    // The story_list style's values.
    std::optional<SStorySelect> story_select;
    // The direct_start style's values.
    std::optional<SDirectStart> direct_start;
    // None shows no title.
    std::optional<SChapterTitle> chapter_title;
    // The engine's English text to the game's, before translation; key by key over earlier
    // packages'.
    TranslationTable labels;
    // By language code.
    std::map<std::string, TranslationTable, std::less<>> translations;

    bool operator==(const SGameContent &) const = default;
};

struct SMergedGameContent {
    SGameContent content;
    // A story naming a loading picture or another story, or a set or the finished act naming act
    // stats, that no package has.
    std::vector<std::string> notes;
};

// The packages' content, first loaded first. A later package's value wins, and its story or
// loading picture replaces an earlier one with the same id where it stands; new ones go at the end.
// Sets' names are compared ignoring case.
[[nodiscard]] SMergedGameContent mergeGameContent(std::span<const SGameContent *const> in_order);

// The set's [sets.<name>] table, its name compared ignoring case, or without one the default's;
// none when there is neither.
[[nodiscard]] const SSetMeaning *findSetMeaning(const SGameContent &content,
                                                std::string_view set_name);
// The act's stats layout by its id, or none when no package has it.
[[nodiscard]] const SActStats *findActStats(const SGameContent &content, std::string_view id);

} // namespace nocturne::engine
