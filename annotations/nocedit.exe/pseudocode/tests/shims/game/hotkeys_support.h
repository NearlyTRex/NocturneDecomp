#pragma once

// =============================================================================
// HOTKEYS SUPPORT — the keys, messages, text and shims the hotkeys and the
// quick help reach
// =============================================================================
//
// Keys pressed this frame are taken once each; keys held stay down. Messages, the text drawn and
// where, and the shims asked are recorded. The HUD scale and the text metrics
// are the stand's: a character 6 pixels wide and 10 tall at scale 1, each
// scale multiplying both. reset() puts everything back, the game included.

#include "nocturne.h"

#include <map>
#include <set>
#include <string>
#include <vector>

namespace hotkeys_support {

struct Drawn {
    std::string text;
    int x;
    int y;
    int scale;
};

struct Stand {
    std::set<int> pressed; // getAndClearKeyState, once each
    std::set<int> held;    // getKeyState

    std::vector<std::string> messages; // displayMessage
    std::vector<Drawn> drawn;          // nocturne_ui_draw_text
    int alpha = -1;                    // the last setRenderAlpha

    int ui_scale = 1;              // nocturne_ui_scale
    std::string map_label = "Map"; // nocturne_automap_key_label
    int map_key = 50;              // its binding
    int view_keys[2] = {60, 61};   // nocturne_view_key_binding's

    int screenshots_asked = 0;      // nocturne_screenshot_request
    int screenshot_result = 0;      // nocturne_screenshot_result, then 0
    bool logging = true;            // what nocturne_logging_toggle flips
    int perf_toggles = 0;           // nocturne_perf_overlay_toggle
    std::vector<int> views_toggled; // nocturne_debug_view_toggle's views
    std::map<int, int> views_on;    // and what nocturne_debug_view_on says

    // What getLocalizedString translates; anything else comes back as asked.
    std::map<std::string, std::string> translations;

    void reset();
};

extern Stand stand;
extern CGame *game;

} // namespace hotkeys_support
