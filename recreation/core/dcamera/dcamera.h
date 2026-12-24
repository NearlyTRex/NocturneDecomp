#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "engine/fwd.h"

namespace nocturne::core {

// The whole display as the outline, at the farthest depth.
void initializeCoronaBuffers(SCoronaOutline &outline);
// A frame row of the corona's shape, between the edges in either order, into the display row it
// falls on, when it is that row's first frame row: the row's extents widened to it, and its
// depths ramped from the left edge's to just short of the right's.
void renderCoronaDepthScanline(SCoronaOutline &outline, int downscale_iterations,
                               const engine::SClipRect &clip, int scanline_y,
                               const engine::SSoftwareEdge &first,
                               const engine::SSoftwareEdge &second);
void renderVolumetricLightScanline(int scanline_y, engine::SSoftwareEdge *right,
                                   engine::SSoftwareEdge *left);
void renderFlatColorScanline(int scanline_y, engine::SSoftwareEdge *right,
                             engine::SSoftwareEdge *left);
// From a .SET file of the version; files before 26 had no temperature, and get 50.
void loadCameraFog(SFog &fog, common::CTextScanner &scanner, int file_version);

} // namespace nocturne::core
