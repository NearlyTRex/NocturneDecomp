#include "core/dcamera/dcamera.h"

#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/dcamera/coronaoutline.h"
#include "core/dcamera/fog.h"
#include "engine/2d/2d.h"
#include "engine/softwareedge.h"

#include <algorithm>
#include <cstddef>
#include <span>

namespace nocturne::core {
namespace {

// The .SET version that first held the fog's temperature.
constexpr int kTemperatureVersion = 26;
constexpr int kFixedShift = 16;
// From the rasteriser's depths to the outline's.
constexpr int kDepthShift = 8;

} // namespace

// The original's right extent is the display's last column, which the outline's rows stop short
// of.
// nocedit 0x004502e0
void initializeCoronaBuffers(SCoronaOutline &outline) {
    std::ranges::fill(outline.depths, SCoronaOutline::kFarthest);
    outline.left_extents.fill(0);
    outline.right_extents.fill(static_cast<int>(SCoronaOutline::kWidth) - 1);
}

// The original skipped the rows between display rows only at one or two halvings, the most it
// made. It also kept the light level at each row's ends, which nothing read.
// nocedit 0x00450320
void renderCoronaDepthScanline(SCoronaOutline &outline, int downscale_iterations,
                               const engine::SClipRect &clip, int scanline_y,
                               const engine::SSoftwareEdge &first,
                               const engine::SSoftwareEdge &second) {
    const int frame_row = scanline_y - clip.top;
    if ((frame_row & ((1 << downscale_iterations) - 1)) != 0) {
        return;
    }
    const auto row = static_cast<std::size_t>(frame_row >> downscale_iterations);
    const int first_x = ((first.x_current >> kFixedShift) - clip.left) >> downscale_iterations;
    const int second_x = ((second.x_current >> kFixedShift) - clip.left) >> downscale_iterations;
    const bool second_leads = second_x < first_x;
    const engine::SSoftwareEdge &left_edge = second_leads ? second : first;
    const engine::SSoftwareEdge &right_edge = second_leads ? first : second;
    const int left = std::min(first_x, second_x);
    const int right = std::max(first_x, second_x);
    outline.left_extents.at(row) = std::min(outline.left_extents.at(row), left);
    outline.right_extents.at(row) = std::max(outline.right_extents.at(row), right);
    const int step = (right_edge.depth_current - left_edge.depth_current) / (right - left + 1);
    int depth = left_edge.depth_current;
    const std::span<int> depths =
        std::span(outline.depths).subspan(row * SCoronaOutline::kWidth, SCoronaOutline::kWidth);
    for (int x = left; x < right; ++x) {
        depths[static_cast<std::size_t>(x)] = depth >> kDepthShift;
        depth += step;
    }
}

// nocedit 0x00453e50
void loadCameraFog(SFog &fog, common::CTextScanner &scanner, int file_version) {
    scanner.skipLine();
    common::scanFormat(scanner, "%d,%d,%d\n", fog.color_index.r, fog.color_index.g,
                       fog.color_index.b);
    scanner.skipLine();
    common::scanFormat(scanner, "%f,%f,%f\n", fog.scroll.x, fog.scroll.y, fog.scroll.z);
    common::scanFormat(scanner, "%f,%f\n", fog.height_threshold, fog.density_multiplier);
    if (file_version < kTemperatureVersion) {
        fog.temperature = SFog::kDefaultTemperature;
        return;
    }
    common::scanFormat(scanner, "%f\n", fog.temperature);
}

} // namespace nocturne::core
