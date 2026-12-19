#pragma once

// =============================================================================
// SCREENSHOT SUPPORT — the frame read back, and the PNG written from it
// =============================================================================
//
// nocturne_gl_read_front hands over a frame of the size asked, or fails;
// nocturne_png_write notes what it was given, writes a marker to the file and
// answers as asked.

namespace screenshot_support {

struct Stand {
    bool read_fails = false;
    int width = 4;
    int height = 2;
    bool write_fails = false;
    int writes = 0;
    int written_width = 0;
    int written_height = 0;
};

extern Stand stand;

} // namespace screenshot_support
