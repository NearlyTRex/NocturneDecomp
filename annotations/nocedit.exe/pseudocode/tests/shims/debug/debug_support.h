#pragma once

// =============================================================================
// DEBUG SUPPORT — the game state and engine calls the debug shims read
// =============================================================================
//
// The globals they look at, defined here, zeroed; the engine's console, the
// ini settings, the HUD's text drawing and the front-buffer dump, stood in
// for and recording what they were handed; and a clock for the frame-rate
// overlay, which this directory's build of perf_overlay.cpp reads in place of
// SDL's performance counter (CMakeLists.txt beside this), with the GL
// presenter's time in the swap on the same clock. A test sets the
// answers it needs and reads back the rest; reset() puts both back.

#include <cstddef>
#include <set>
#include <string>
#include <vector>

struct CBitFont;

namespace debug_support {

constexpr int kFrameWidth = 640;
constexpr int kFrameHeight = 480;

// What a line of text leaves in the frame: a block of this pixel at its top
// left, so many a side.
constexpr unsigned kTextPixel = 0xf8f8f8;
constexpr int kTextSize = 8;

struct Text {
    std::string text;
    int x;
    int y;
};

struct Stand {
    // The console, a line per CConsole::printf.
    std::vector<std::string> console;

    // What the ini holds as [Debug] perfStats, and each setting saved, as
    // "section/key=value".
    int perf_stats = 0;
    std::vector<std::string> saved;

    // The HUD's text drawing: every string drawn, and the font it was in.
    std::vector<Text> drawn;
    CBitFont *drawn_font = nullptr;

    // The render alpha and the screen clips in force for the last of it, and
    // the clips in force now.
    int drawn_alpha = 0;
    int drawn_clips = 0;
    int clips = 0;

    // The rectangles of the renderer's target held, as "left top width
    // height", whether one can be, and how many were returned.
    std::vector<std::string> held;
    int holds = 1;
    int returned = 0;

    // The frame drawn in, a row behind each g_ScreenBufferArray entry.
    std::vector<unsigned> frame;
    unsigned *frame_row(int y) {
        return &frame[(size_t)y * (size_t)kFrameWidth];
    }

    // Keys pressed and not yet taken.
    std::set<int> pressed;

    // The performance counter, in ticks of a 1000Hz frequency.
    unsigned long long counter = 0;

    // The presenter's time in the swap so far, on the same clock.
    unsigned long long swap_ticks = 0;

    // What nocturne_dump_frontbuffer answers, and the paths it was asked for.
    int dump_result = 0;
    std::vector<std::string> dumps;

    // The netplay view trace's: CDemonSet::findVdirBoxAtPosition, and the
    // session's state.
    int vdir_zone = -1;
    int session_active = 0;
    int session_frame = 0;

    // Puts the overlay's globals back too: a black 640x480 frame at 32 bits,
    // drawn in software, with the small font loaded.
    void reset();
};

extern Stand stand;

// Fonts to hand the overlay; never drawn with for real.
CBitFont *micro_font();
CBitFont *small_font();

} // namespace debug_support
