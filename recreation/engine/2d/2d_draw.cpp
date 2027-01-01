#include "common/error/error.h"
#include "common/video/presentation.h"
#include "engine/2d/2d.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "platform/spriterenderer.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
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

// Bresenham's pixels of a line from its upper end down, numbered from 0: one further along its long
// side each, and across to the next row or column where the line is past half way to it.
class CLineSteps {
public:
    CLineSteps(int x1, int y1, int x2, int y2) {
        if (y2 < y1) {
            std::swap(x1, x2);
            std::swap(y1, y2);
        }
        start_ = {.x = x1, .y = y1};
        x_step_ = x2 < x1 ? -1 : 1;
        const int dx = std::abs(x2 - x1);
        const int dy = y2 - y1;
        shallow_ = dy < dx;
        last_ = std::max(dx, dy);
        rise_ = std::min(dx, dy);
    }

    [[nodiscard]] int getLast() const {
        return last_;
    }
    [[nodiscard]] common::SPoint at(int step) const {
        // A single pixel has no length to divide by.
        const std::int64_t length = std::max(last_, 1);
        const auto across =
            static_cast<int>(((std::int64_t{2} * rise_ * step) + length - 1) / (length * 2));
        return {.x = start_.x + (x_step_ * (shallow_ ? step : across)),
                .y = start_.y + (shallow_ ? across : step)};
    }

private:
    common::SPoint start_;
    int x_step_ = 1;
    bool shallow_ = false;
    int last_ = 0;
    int rise_ = 0;
};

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

// Bresenham's line from the upper end down, both ends drawn. The original stepped its error by the
// run and not twice it, which left the last step to the last pixel, a stray dot at the end of a
// line almost level or upright (the decomp's NOCTURNE_AUTHENTIC_LINE_STEP). The hardware renderer
// draws it whole (NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x004011b0
void C2d::drawLine(int x1, int y1, int x2, int y2) {
    if (platform::ISpriteRenderer *const sprites = screen_.getSprites()) {
        const auto color = static_cast<std::size_t>(active_render_color_);
        sprites->drawLine({.x1 = x1,
                           .y1 = y1,
                           .x2 = x2,
                           .y2 = y2,
                           .color = screen_.getColorTable32()[color] | kOpaque});
        return;
    }
    const CLineSteps steps(x1, y1, x2, y2);
    for (int step = 0; step <= steps.getLast(); ++step) {
        const common::SPoint pixel = steps.at(step);
        plotPixel(pixel.x, pixel.y);
    }
}

// The pixels of the whole line that are within the bounds. The original moved each end past them
// onto their side and drew the shorter line, whose steps fell elsewhere, so that a line sliding
// past an edge wavered (the decomp's NOCTURNE_AUTHENTIC_LINE_STEP).
// nocedit 0x00402ca0
void C2d::clipAndDrawLine(int x1, int y1, int x2, int y2, const SClipRect &bounds) {
    const unsigned outside1 = computeOutcode(x1, y1, bounds);
    const unsigned outside2 = computeOutcode(x2, y2, bounds);
    if ((outside1 & outside2) != 0) {
        return;
    }
    if ((outside1 | outside2) == 0) {
        drawLine(x1, y1, x2, y2);
        return;
    }
    const CLineSteps steps(x1, y1, x2, y2);
    const auto isInside = [&](int step) {
        const common::SPoint pixel = steps.at(step);
        return computeOutcode(pixel.x, pixel.y, bounds) == 0;
    };
    int first = 0;
    while (!isInside(first)) {
        if (first == steps.getLast()) {
            return;
        }
        ++first;
    }
    int last = first;
    while (last < steps.getLast() && isInside(last + 1)) {
        ++last;
    }
    if (platform::ISpriteRenderer *const sprites = screen_.getSprites()) {
        const common::SPoint upper = steps.at(0);
        const common::SPoint lower = steps.at(steps.getLast());
        const auto color = static_cast<std::size_t>(active_render_color_);
        sprites->drawLine({.x1 = upper.x,
                           .y1 = upper.y,
                           .x2 = lower.x,
                           .y2 = lower.y,
                           .left_out_first = first,
                           .left_out_last = steps.getLast() - last,
                           .color = screen_.getColorTable32()[color] | kOpaque});
        return;
    }
    for (int step = first; step <= last; ++step) {
        const common::SPoint pixel = steps.at(step);
        plotPixel(pixel.x, pixel.y);
    }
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
