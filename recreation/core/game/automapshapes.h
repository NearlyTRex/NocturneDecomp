#pragma once

#include "common/fwd.h"
#include "engine/fwd.h"

#include <array>

namespace nocturne::core {

// The automap screen's filled shapes, drawn in the active colour, row by row, clipped to the
// bounds. Up the screen is the world's +z.

// A point on the screen, between pixels.
struct SScreenPoint {
    float x = 0.0F;
    float y = 0.0F;
};

// The palette's entry closest to the 0xRRGGBB colour at the brightness, from 0 to 1.
[[nodiscard]] int matchColour(const engine::C2d &two_d, int rgb, float brightness);
// A disc; a radius of 0 draws nothing.
void fillDisc(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds);
// A square radius out from its centre each way.
void fillBox(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds);
// A square on its corner, its corners radius out from its centre.
void fillDiamond(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds);
// The two diagonals of the box of that radius, a mark on the map rather than a thing standing on
// it.
void fillCross(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds);
// A triangle: it must rise more than a ten-thousandth of a pixel from top to bottom.
void fillTriangle(engine::C2d &two_d, std::array<SScreenPoint, 3> corners,
                  const engine::SClipRect &bounds);
// A wedge from the marker at x, y the way the actor faces, radius the marker's outermost, drawn
// before the marker so that only its point shows. Facing straight up or down, there is none.
void drawPointer(engine::C2d &two_d, const common::CVector3f &forward, int x, int y, int radius,
                 const engine::SClipRect &bounds);

// A marker's colours, as palette entries: its own, and the dark one a ring's halo and a chest's
// lid line draw in.
struct SMarkerColours {
    int colour = 0;
    int halo = 0;
};

// A marker of the shape at x, y; a ring's halo reaches ring_halo past its radius.
void drawMarker(engine::C2d &two_d, engine::EAutomapShape shape, SMarkerColours colours, int x,
                int y, int radius, int ring_halo, const engine::SClipRect &bounds);
// How far the marker reaches from its centre, a ring's halo included.
[[nodiscard]] int getMarkerReach(engine::EAutomapShape shape, int radius, int ring_halo);

} // namespace nocturne::core
