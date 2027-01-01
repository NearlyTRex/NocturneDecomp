#pragma once

// =============================================================================
// FRONT SUPPORT — the engine and the shims the menu pages reach
// =============================================================================
//
// The menu routine answers from a script, a press a frame, and records each
// frame it was handed; every other engine call the pages make, and every shim
// they lean on, is stood in for and logged by name, in order. The game's
// globals they read are defined here. reset() puts it all back.

#include "nocturne.h"

#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace front_support {

// One frame's input to renderMenuAndGetChoice.
struct Press {
    int line = -1;       // the line the cursor is moved to; -1 leaves it
    bool choose = true;  // and, with a line, picked on this frame
    bool left = false;   // picked with a left press
    bool escape = false; // Escape down on this frame
    bool close = false;  // the window closing on this frame
};

// One frame as the menu routine was handed it.
struct Frame {
    std::string title; // empty for none
    std::vector<std::string> lines;
    int y = 0;
    int selected = 0; // the cursor, as handed in
};

struct Stand {
    std::deque<Press> presses; // a frame each; when they run out, Escape and a close
    std::vector<Frame> frames;
    std::vector<std::string> calls; // the engine calls and shims, by name

    std::set<int> held;    // getKeyState
    std::set<int> pressed; // getAndClearKeyState, once each

    // What the stood-in shims answer.
    std::deque<int> sp_choices;  // nocturne_single_player_menu; cancel after
    std::deque<int> net_choices; // nocturne_net_menu_multiplayer; cancel after
    std::deque<int> attract;     // nocturne_attract_tick; 0 after
    bool continue_found = true;  // nocturne_save_continue_target
    int muted = 0;               // isSoundMuted
    int pause_held = 0;          // nocturne_pause_sound_held
    int upscaler = NOCTURNE_UPSCALER_STANDARD;
    int antialias = NOCTURNE_ANTIALIAS_OFF;
    const char *gl_version = "";
    int window_mode = 0;   // nocturne_window_mode_get
    int vsync = 1;         // nocturne_vsync_get
    int refresh_rate = 0;  // nocturne_refresh_rate_get
    int frame_limit = 0;   // nocturne_frame_limit_get
    int mouse_capture = 1; // nocturne_mouse_capture_get: In game
    int cutscene_sim = 0;  // nocturne_cutscene_sim_requested
    // What getLocalizedString translates; anything else comes back as asked.
    std::map<std::string, std::string> translations;

    // What the renderer does when it is loaded: g_UseDirect3D after.
    int renderer_loads = 1;
    // What buildCardList lists.
    std::vector<std::string> cards;
    std::vector<int> vendors;
    std::vector<int> devices;

    // --- the mixer the Sound page reads and sets --------------------------------
    int channel_on[3] = {1, 1, 1};
    float channel_level[3] = {0.25f, 0.25f, 1.0f}; // effects, music, dialog
    float movie_level = 1.0f;
    int reverb = 1; // nocturne_reverb_enabled
    int rate = 22050;
    int bits = 16;
    int channels = 2;
    int hardware_3d = 0;
    int device = 0; // getCurrentSoundDevice
    std::vector<std::string> sound_devices = {"Speakers"};
    int device_mixes = 0; // the device's has_hardware_mixing
    int mixing = 0;       // isHardwareMixingEnabled
    int busy = 0;         // isSoundBusy
    float level = 0.5f;   // analyzeFrequencyBand
    // The spectrum's bars as drawn, each "left right foot top frame", in screen
    // pixels; and the renderer's alpha and blend after the last.
    std::vector<std::string> bars;
    int render_alpha = 0;
    int blend = -1;
    NocturneLayout layout = {1.0f, 0, 0}; // nocturne_layout
    // The mode nocturne_front_end_mode calls for, the screen's own size where
    // 0; and whether nocturne_front_end_set_mode takes it, the screen then
    // being that size.
    int front_end_width = 0;
    int front_end_height = 0;
    int front_end_takes = 1;
    // nocturne_front_end_mode_held: 1 once the mode is set and 0 once the
    // screen is put in software; until either, whether the screen is its size.
    int front_end_asked = -1;

    // --- the pick list ---------------------------------------------------------
    std::vector<std::string> rows; // CStrList_add, for the last list built
    std::string list_title;
    int list_initial = -2;
    int list_selected = -2;       // setSelectedResult
    std::deque<int> list_choices; // what it answers, in turn; -1 when empty

    // --- the keys the bindings capture reads -------------------------------------
    // getKeyState answers `held`; each swap moves the next set into it.
    std::deque<std::set<int>> held_after_swap;
    int invalid_code = -1; // isKeyCodeValidForMode reports this code
    int calibrates = 1;    // calibrateGamepad's answer
    int pad_invert = 1;    // the stick-look invert; each other setting is 10 its index
    int automap_key = 0;   // nocturne_automap_key_binding's int
    int view_keys[2] = {}; // nocturne_view_key_binding's
    int view_stick = 0;    // nocturne_view_stick_get
    int view_moved = 0;    // nocturne_view_moved_get

    void reset();

    int count(const std::string &call) const;

    // Whether `calls` holds `sequence` in that order, not necessarily together.
    bool in_order(const std::vector<std::string> &sequence) const;
};

extern Stand stand;
extern CGame *game;
extern CDemonMission *mission; // not running until g_CDemonMissionPtr is set to it

// The lines of the last frame drawn under `title` ("" for untitled), or none.
std::vector<std::string> lines_of(const std::string &title);

// The last frame drawn.
const Frame &last();

} // namespace front_support
