// =============================================================================
// KEYS HELP — implementation
// =============================================================================
//
// See keys_help.h, and NOCTURNE_AUTHENTIC_HOTKEYS in
// config/shim_config_authentic.h. CGame::showCustomizableKeys is the shipped
// screen this follows: the theme font, four characters in and four lines down,
// and a new column a third of the screen across when one fills.

#include "game/keys_help.h"

#include "game/bindings.h"
#include "nocturne.h"

#include <cstddef>
#include <string>
#include <vector>

namespace {

// A key as the player presses it, and what it does, untranslated.
struct KeyLine {
    const char *key;
    const char *label;
};

// The function keys and their shortcuts, in the game (shims/game/hotkeys.h for
// F4, F7 and F8).
const KeyLine kHotkeys[] = {
    {"F1", "Toggle help"},       {"F2", "Save game"},         {"F3", "Restore game"},
    {"F4", "Screenshot"},        {"F5", "Toggle mute"},       {"F6", "Quick save"},
    {"F7", "Performance stats"}, {"F8", "Logging"},           {"F9", "Quick load"},
    {"F10", "Enter cheat code"}, {"F11", "Gamma down"},       {"F12", "Gamma up"},
    {"Ctrl+S", "Save game"},     {"Ctrl+M", "Toggle mute"},   {"ESC", "Pause game"},
};

// The main menu's.
const KeyLine kMainMenu[] = {
    {"Ctrl+F", "File manager"},
#if !NOCTURNE_AUTHENTIC_NETPLAY
    {"Ctrl+H", "Host game"},
    {"Ctrl+J", "Join game"},
#endif
#if NOCTURNE_EDITOR_BUILD
    {"Ctrl+D", "Developer tools"},
#endif
};

// The developer's, in the game, in CGame::processHotkeys' order with the debug
// views together (shims/game/hotkeys.h for the ones it added).
const KeyLine kDeveloper[] = {
    {"Tab", "Console"},
    {"Ctrl+E", "Edit mode"},
    {"C", "Next camera (edit mode)"},
    {"Shift+C", "Previous camera (edit mode)"},
    {"Ctrl+Y", "Pause"},
    {"Ctrl+Z", "Camera debug"},
    {"Alt+M", "Motion debug"},
    {"Ctrl+W", "Script debug"},
    {"Ctrl+V", "Director debug"},
    {"Ctrl+P", "Geometry debug"},
    {"Ctrl+L", "Collision render"},
    {"Ctrl+N", "Event debug"},
    {"Ctrl+U", "Memory debug"},
    {"Ctrl+O", "Sound debug"},
    {"Ctrl+H", "Set lights on/off"},
    {"Alt+A", "Ambient light up"},
    {"Alt+Shift+A", "Ambient light down"},
    {"Ctrl+R", "Raise an event"},
    {"F5", "Run or stop script (script debug)"},
    {"F9", "Reset dialog (script debug)"},
    {"F10", "Resume script (script debug)"},
};

// The shipped screen's margins, in lines and characters, and its columns.
constexpr int kTitleLines = 4;
constexpr int kTopLines = 6;
constexpr int kBottomLines = 4;
constexpr int kLeftCharacters = 4;
constexpr int kColumns = 3;

// What the theme font is measured by.
constexpr int kMeasuredCharacter = 'X';

// drawText's colour mode and value for the shipped screen's text.
constexpr int kColourMode = 7;
constexpr int kColourValue = -1;
constexpr int kOpaque = 0xffff;

// The screen's rows, top to bottom, column after column; an empty one is a gap.
using Rows = std::vector<std::string>;

std::string localized(const char *text) {
    return support_newmsg_cpp_getLocalizedString_FUN_005441f0((char *)text);
}

template <std::size_t N>
void add_section(Rows &rows, const char *heading, const KeyLine (&lines)[N]) {
    rows.emplace_back();
    rows.push_back(localized(heading));
    for (const KeyLine &line : lines) {
        rows.push_back(std::string(line.key) + " = " + localized(line.label));
    }
}

Rows collect(const CGame &game) {
    Rows rows;
    add_section(rows, "Hotkeys", kHotkeys);
    rows.emplace_back();
    rows.push_back(localized("Controls"));
    for (int i = 0; i < NOCTURNE_BINDING_COUNT; ++i) {
        const std::string label = nocturne_binding_label(i);
        if (label.empty()) {
            continue;
        }
        const std::string key =
            core_menu_cpp_getKeyDisplayName_FUN_005134e0((EInputCodeType)*nocturne_binding_key(i));
        rows.push_back(key + " = " + label);
    }
    add_section(rows, "Main menu", kMainMenu);
    if (game.developer_mode_enabled != 0) {
        add_section(rows, "Developer mode", kDeveloper);
    }
    return rows;
}

struct Layout {
    int scale;
    int line;
    int left;
    int column;
    int top;
    int bottom;
};

Layout layout_at(int scale) {
    const int line = nocturne_ui_char_height(g_ThemeFont, kMeasuredCharacter, scale);
    char measured[] = {static_cast<char>(kMeasuredCharacter), '\0'};
    return {scale,
            line,
            kLeftCharacters * nocturne_ui_text_width(g_ThemeFont, measured, scale),
            g_WindowWidth / kColumns,
            kTopLines * line,
            g_WindowHeight - (kBottomLines * line)};
}

// Lays `rows` out down `layout`'s columns, a gap at the top of one dropped,
// handing each row and where it goes to `place`; how many columns that took.
template <typename Place> int lay_out(Rows &rows, const Layout &layout, Place place) {
    int column = 0;
    int y = layout.top;
    for (std::string &row : rows) {
        if (y + layout.line > layout.bottom) {
            ++column;
            y = layout.top;
        }
        if (row.empty() && y == layout.top) {
            continue;
        }
        place(row, layout.left + (column * layout.column), y);
        y += layout.line;
    }
    return column + 1;
}

// Whether `rows` fit `layout`'s columns, each row inside its column.
bool fits(Rows &rows, const Layout &layout) {
    bool inside = true;
    const int columns = lay_out(rows, layout, [&](std::string &row, int x, int) {
        const int right = x + nocturne_ui_text_width(g_ThemeFont, row.data(), layout.scale);
        inside = inside && right <= (x - layout.left) + layout.column;
    });
    return inside && columns <= kColumns;
}

} // namespace

extern "C" void nocturne_keys_help_render(CGame *game) {
    Rows rows = collect(*game);
    int scale = nocturne_ui_scale();
    while (scale > 1 && !fits(rows, layout_at(scale))) {
        --scale;
    }
    const Layout layout = layout_at(scale);
    engine_3d_c_setRenderAlpha_FUN_00406d80(kOpaque);
    std::string title = localized("Quick help");
    nocturne_ui_draw_text(g_ThemeFont, title.data(), layout.left, kTitleLines * layout.line,
                          kColourMode, kColourValue, scale);
    lay_out(rows, layout, [&](std::string &row, int x, int y) {
        nocturne_ui_draw_text(g_ThemeFont, row.data(), x, y, kColourMode, kColourValue, scale);
    });
}
