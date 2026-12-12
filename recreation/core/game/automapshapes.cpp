#include "core/game/automapshapes.h"

#include "common/math/vector3f.h"
#include "engine/2d/2d.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace nocturne::core {
namespace {

// The hero's pointer, in halo radii from the marker's centre: to its tip, to its base, which the
// marker covers, and half the base's width.
constexpr float kPointerTip = 1.9F;
constexpr float kPointerBase = 0.2F;
constexpr float kPointerHalfWidth = 0.75F;
// Shorter than this across the floor, the hero faces straight up or down, and has no pointer.
constexpr float kMinFacing = 1e-3F;
// A triangle's edge rising less than this has no rows of its own.
constexpr float kFlatEdge = 1e-4F;
constexpr int kLastPaletteIndex = 0xff;
constexpr int kRedShift = 16;
constexpr int kGreenShift = 8;
constexpr int kChannelMask = 0xff;

} // namespace

int matchColour(const engine::C2d &two_d, int rgb, float brightness) {
    const auto channel = [&](int shift) {
        return static_cast<int>(
            std::lround(static_cast<float>((rgb >> shift) & kChannelMask) * brightness));
    };
    return two_d.findBestPaletteMatch(channel(kRedShift), channel(kGreenShift), channel(0), 0,
                                      kLastPaletteIndex);
}

void fillDisc(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds) {
    for (int row = -radius; row <= radius; ++row) {
        const auto half = static_cast<int>(
            std::lround(std::sqrt(static_cast<float>((radius * radius) - (row * row)))));
        if (half > 0) {
            two_d.clipAndDrawLine(x - half, y + row, x + half, y + row, bounds);
        }
    }
}

void fillBox(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds) {
    for (int row = -radius; row <= radius; ++row) {
        two_d.clipAndDrawLine(x - radius, y + row, x + radius, y + row, bounds);
    }
}

void fillDiamond(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds) {
    for (int row = -radius; row <= radius; ++row) {
        const int half = radius - std::abs(row);
        two_d.clipAndDrawLine(x - half, y + row, x + half, y + row, bounds);
    }
}

void fillCross(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds) {
    two_d.clipAndDrawLine(x - radius, y - radius, x + radius, y + radius, bounds);
    two_d.clipAndDrawLine(x - radius, y + radius, x + radius, y - radius, bounds);
}

// The long edge from the top corner to the bottom spans every row, and the short side is the top
// to the middle corner above the middle and the middle to the bottom below it.
void fillTriangle(engine::C2d &two_d, std::array<SScreenPoint, 3> corners,
                  const engine::SClipRect &bounds) {
    std::ranges::sort(corners, {}, &SScreenPoint::y);
    const auto [top, middle, bottom] = corners;
    const auto first = static_cast<int>(std::ceil(top.y));
    const auto last = static_cast<int>(std::floor(bottom.y));
    for (int y = first; y <= last; ++y) {
        const auto row = static_cast<float>(y);
        const float long_x = top.x + ((bottom.x - top.x) * (row - top.y) / (bottom.y - top.y));
        float short_x = middle.x;
        if (row < middle.y) {
            short_x = top.x + ((middle.x - top.x) * (row - top.y) / (middle.y - top.y));
        } else if (bottom.y - middle.y >= kFlatEdge) {
            short_x = middle.x + ((bottom.x - middle.x) * (row - middle.y) / (bottom.y - middle.y));
        }
        const auto [left, right] = std::minmax({std::lround(long_x), std::lround(short_x)});
        two_d.clipAndDrawLine(static_cast<int>(left), y, static_cast<int>(right), y, bounds);
    }
}

void drawPointer(engine::C2d &two_d, const common::CVector3f &forward, int x, int y, int radius,
                 const engine::SClipRect &bounds) {
    const float length = std::hypot(forward.x, forward.z);
    if (length < kMinFacing) {
        return;
    }
    const auto size = static_cast<float>(radius);
    const float across = forward.x / length * size;
    const float down = -forward.z / length * size;
    const auto centre_x = static_cast<float>(x);
    const auto centre_y = static_cast<float>(y);
    const SScreenPoint base{.x = centre_x + (across * kPointerBase),
                            .y = centre_y + (down * kPointerBase)};
    fillTriangle(
        two_d,
        {SScreenPoint{.x = centre_x + (across * kPointerTip), .y = centre_y + (down * kPointerTip)},
         SScreenPoint{.x = base.x - (down * kPointerHalfWidth),
                      .y = base.y + (across * kPointerHalfWidth)},
         SScreenPoint{.x = base.x + (down * kPointerHalfWidth),
                      .y = base.y - (across * kPointerHalfWidth)}},
        bounds);
}

// A ring is the hero's own marker one size down, so that a hero reads apart from a character; a
// chest's lid line sets it apart from a door's box.
void drawMarker(engine::C2d &two_d, engine::EAutomapShape shape, SMarkerColours colours, int x,
                int y, int radius, int ring_halo, const engine::SClipRect &bounds) {
    two_d.setActiveRenderColor(colours.colour);
    switch (shape) {
    case engine::EAutomapShape::kRing:
        two_d.setActiveRenderColor(colours.halo);
        fillDisc(two_d, x, y, radius + ring_halo, bounds);
        two_d.setActiveRenderColor(colours.colour);
        fillDisc(two_d, x, y, radius, bounds);
        break;
    case engine::EAutomapShape::kDiamond:
        fillDiamond(two_d, x, y, radius, bounds);
        break;
    case engine::EAutomapShape::kBox:
        fillBox(two_d, x, y, radius, bounds);
        break;
    case engine::EAutomapShape::kChest:
        fillBox(two_d, x, y, radius, bounds);
        two_d.setActiveRenderColor(colours.halo);
        two_d.clipAndDrawLine(x - radius, y, x + radius, y, bounds);
        break;
    case engine::EAutomapShape::kCross:
        fillCross(two_d, x, y, radius, bounds);
        break;
    default:
        fillDisc(two_d, x, y, radius, bounds);
        break;
    }
}

int getMarkerReach(engine::EAutomapShape shape, int radius, int ring_halo) {
    return shape == engine::EAutomapShape::kRing ? radius + ring_halo : radius;
}

} // namespace nocturne::core
