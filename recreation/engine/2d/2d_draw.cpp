#include "common/error/error.h"
#include "engine/2d/2d.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "platform/spriterenderer.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>

namespace nocturne::engine {
namespace {

constexpr std::uint32_t kOpaque = 0xff000000;

// The same columns of each row.
template <typename TPixel>
void fillPixels(std::span<void *> rows, int x, int width, TPixel value) {
    for (void *const row : rows) {
        std::fill_n(static_cast<TPixel *>(row) + x, width, value);
    }
}

// The sides of the bounds a point is past, a bit each.
constexpr unsigned kPastBottom = 1;
constexpr unsigned kPastTop = 2;
constexpr unsigned kPastRight = 4;
constexpr unsigned kPastLeft = 8;
constexpr int kFixedShift = 16;

// nocedit 0x00402c10
[[nodiscard]] unsigned computeOutcode(int x, int y, const SClipRect &bounds) {
    unsigned outcode = y > bounds.bottom ? kPastBottom : 0;
    if (y < bounds.top) {
        outcode |= kPastTop;
    }
    if (x > bounds.right) {
        outcode |= kPastRight;
    }
    if (x < bounds.left) {
        outcode |= kPastLeft;
    }
    return outcode;
}

// How far along the line the other coordinate moves as this one goes from from to bound, across
// being this one's run and along the other's: in 16.16, the quotient cut toward zero and the
// product's fraction toward negative infinity, as the original's integer steps had it. The end
// being moved is past the bound and the line crosses it, so across isn't 0 and the quotient is at
// most 1.
[[nodiscard]] int stepAlong(int from, int bound, int across, int along) {
    const auto quotient =
        static_cast<std::int32_t>((std::int64_t{bound - from} << kFixedShift) / across);
    return static_cast<std::int32_t>((std::int64_t{quotient} * along) >> kFixedShift);
}

} // namespace

bool C2d::fillArea(int x, int y, int width, int height) {
    const auto color = static_cast<std::size_t>(active_render_color_);
    if (platform::ISpriteRenderer *const sprites = screen_.getSprites()) {
        sprites->drawSolidSprite({.x = static_cast<float>(x),
                                  .y = static_cast<float>(y),
                                  .width = static_cast<float>(width),
                                  .height = static_cast<float>(height),
                                  .color = screen_.getColorTable32()[color] | kOpaque});
        return true;
    }
    const std::span<void *> rows = screen_.getScreenRows().subspan(
        static_cast<std::size_t>(y), static_cast<std::size_t>(height));
    switch (screen_.getBitsPerPixel()) {
    case 8:
        fillPixels(rows, x, width, static_cast<std::uint8_t>(active_render_color_));
        return true;
    case 16:
        fillPixels(rows, x, width, screen_.getColorTable16()[color]);
        return true;
    case 32:
        fillPixels(rows, x, width, screen_.getColorTable32()[color]);
        return true;
    default:
        return false;
    }
}

// Bounded by the screen rather than the clip. The original drew any depth but 8 and 16 as 32-bit.
// The hardware renderer fills it as drawHLine's (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x00401140
void C2d::plotPixel(int x, int y) {
    if (static_cast<unsigned>(x) >= static_cast<unsigned>(screen_.getWindowWidth()) ||
        static_cast<unsigned>(y) >= static_cast<unsigned>(screen_.getWindowHeight())) {
        return;
    }
    fillArea(x, y, 1, 1);
}

// Bresenham's line from the upper end down, both ends drawn, by the hardware renderer too (the
// decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x004011b0
void C2d::drawLine(int x1, int y1, int x2, int y2) {
    if (y2 < y1) {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }
    const int dy = y2 - y1;
    int dx = x2 - x1;
    int x_step = 1;
    if (dx < 0) {
        dx = -dx;
        x_step = -1;
    }
    int x = x1;
    int y = y1;
    if (dy < dx) {
        int error = (dy * 2) - dx;
        for (int i = 0; i <= dx; ++i) {
            plotPixel(x, y);
            if (error > 0) {
                ++y;
                error -= dx;
            }
            x += x_step;
            error += dy;
        }
        return;
    }
    int error = (dx * 2) - dy;
    for (int i = 0; i <= dy; ++i) {
        plotPixel(x, y);
        if (error > 0) {
            error -= dy;
            x += x_step;
        }
        ++y;
        error += dx;
    }
}

// An end past the bounds is moved onto the side it is past, the bottom's first, then the top's,
// the right's and the left's, the first end's before the second's, until both are inside or both
// past one side. The original gave up, fatally, after 100 passes; a line takes at most four, as
// every line near a small window, searched, does.
// nocedit 0x00402ca0
void C2d::clipAndDrawLine(int x1, int y1, int x2, int y2, const SClipRect &bounds) {
    unsigned outside1 = computeOutcode(x1, y1, bounds);
    unsigned outside2 = computeOutcode(x2, y2, bounds);
    while (outside1 != 0 || outside2 != 0) {
        if ((outside1 & outside2) != 0) {
            return;
        }
        const unsigned outside = outside1 != 0 ? outside1 : outside2;
        const int dx = x2 - x1;
        const int dy = y2 - y1;
        int x = 0;
        int y = 0;
        if ((outside & kPastBottom) != 0) {
            y = bounds.bottom;
            x = x1 + stepAlong(y1, bounds.bottom, dy, dx);
        } else if ((outside & kPastTop) != 0) {
            y = bounds.top;
            x = x1 + stepAlong(y1, bounds.top, dy, dx);
        } else if ((outside & kPastRight) != 0) {
            x = bounds.right;
            y = y1 + stepAlong(x1, bounds.right, dx, dy);
        } else {
            x = bounds.left;
            y = y1 + stepAlong(x1, bounds.left, dx, dy);
        }
        if (outside1 == 0) {
            x2 = x;
            y2 = y;
            outside2 = computeOutcode(x2, y2, bounds);
        } else {
            x1 = x;
            y1 = y;
            outside1 = computeOutcode(x1, y1, bounds);
        }
    }
    drawLine(x1, y1, x2, y2);
}

// nocedit 0x00402c50
void C2d::clipLineGlobal(int x1, int y1, int x2, int y2) {
    clipAndDrawLine(x1, y1, x2, y2, getClipRect());
}

// The hardware renderer fills it where it draws the frame (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x00402ee0
void C2d::drawHLine(int x1, int y, int x2) {
    if (y < clip_top_ || y > clip_bottom_) {
        return;
    }
    x1 = std::max(x1, clip_left_);
    x2 = std::min(x2, clip_right_);
    const int count = (x2 - x1) + 1;
    if (count > 0 && !fillArea(x1, y, count, 1)) {
        common::displayErrorAndQuit("hLine - invalid bitsPerPixel");
    }
}

// The hardware renderer fills it as drawHLine's (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x00402ff0
void C2d::drawVLine(int x, int y1, int y2) {
    if (x < clip_left_ || x > clip_right_) {
        return;
    }
    y1 = std::max(y1, clip_top_);
    y2 = std::min(y2, clip_bottom_);
    if (y1 <= y2 && !fillArea(x, y1, 1, (y2 - y1) + 1)) {
        common::displayErrorAndQuit("vLine - invalid bitsPerPixel");
    }
}

// nocedit 0x00403120
void C2d::drawRect(int x1, int y1, int x2, int y2) {
    drawHLine(x1, y1, x2);
    drawHLine(x1, y2, x2);
    drawVLine(x1, y1, y2);
    drawVLine(x2, y1, y2);
}

// The original drew it a drawHLine to a row.
// nocedit 0x00403170
void C2d::fillRectColor(int x1, int y1, int x2, int y2, int color) {
    const int saved_color = active_render_color_;
    x1 = std::max(x1, clip_left_);
    x2 = std::min(x2, clip_right_);
    if (x1 <= x2) {
        y1 = std::max(y1, clip_top_);
        y2 = std::min(y2, clip_bottom_);
        active_render_color_ = color;
        if (y1 <= y2 && !fillArea(x1, y1, (x2 - x1) + 1, (y2 - y1) + 1)) {
            common::displayErrorAndQuit("hLine - invalid bitsPerPixel");
        }
    }
    active_render_color_ = saved_color;
}

// nocedit 0x00403200
void C2d::fillRectWithBorder(int x1, int y1, int x2, int y2, int fill_color, int border_color) {
    fillRectColor(x1, y1, x2, y2, fill_color);
    const int saved_color = active_render_color_;
    active_render_color_ = border_color;
    drawRect(x1 - 1, y1 - 1, x2 + 1, y2 + 1);
    active_render_color_ = saved_color;
}

// The original cleared, waited for the game clock to tick over and cleared again; the decomp
// doesn't wait, and nothing new arrives between two clears without a pump.
// nocedit 0x00403260
void C2d::clearInputAndWait() {
    raw_input_.clearInput();
}

} // namespace nocturne::engine
