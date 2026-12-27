#include "engine/zraster/zraster.h"

#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/prim/prim.h"
#include "engine/rasteredges.h"
#include "engine/screenprojection.h"
#include "engine/softwareedge.h"
#include "engine/special/special.h"
#include "engine/texture/currenttexture.h"
#include "platform/rendervertex.h"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>

namespace nocturne::engine {

using platform::SRenderVertex;

CZRaster::CZRaster(CSpecial &special, const C2d &two_d, const C3d &three_d,
                   const SCurrentTexture &texture)
    : special_(special), two_d_(two_d), three_d_(three_d), texture_(texture) {}

bool CZRaster::isCulled(std::span<const SRenderVertex> vertices) const {
    const int culling_mode = three_d_.getCullingMode();
    if (culling_mode == 0) {
        return false;
    }
    const platform::SProjectedVertex &origin = vertices.front().projected_vertex;
    // Twice the area, positive for the way round culling mode 1 keeps.
    std::int64_t area = 0;
    for (std::size_t i = 2; i < vertices.size(); ++i) {
        const platform::SProjectedVertex &from = vertices[i - 1].projected_vertex;
        const platform::SProjectedVertex &to = vertices[i].projected_vertex;
        const std::int64_t from_x = std::int64_t{from.screen_x} - origin.screen_x;
        const std::int64_t from_y = std::int64_t{from.screen_y} - origin.screen_y;
        const std::int64_t to_x = std::int64_t{to.screen_x} - origin.screen_x;
        const std::int64_t to_y = std::int64_t{to.screen_y} - origin.screen_y;
        area += (from_x * to_y) - (from_y * to_x);
    }
    return culling_mode == 1 ? area <= 0 : area >= 0;
}

// The original stopped when a row set a global abort flag. It tested the facing of the first three
// corners alone, and clipping can leave two of them in one place, which dropped the polygon
// (isCulled; the decomp's NOCTURNE_AUTHENTIC_CLIPPED_FACING).
// dropped: renderScanline, a jump through the scanline function pointer; the state's
//   draw_scanline that raster::rasterizeDepthPolygon calls is that pointer
// nocedit 0x005fcfc0
// bw1 0x005bf120
// bw2 0x0059a0b0
// bw3 0x005a1ea0
void CZRaster::rasterizeTriangle(std::span<SRenderVertex> vertex_buffer,
                                 const SPolygonState &state) {
    const int preprocess_mode = state.mode.vertex_preprocess_mode;
    if (state.vertex_processing) {
        for (SRenderVertex &vertex : vertex_buffer) {
            if (vertex.projected_vertex.screen_x >= 0) {
                continue;
            }
            const int inv_z = vertex.projected_vertex.inv_z;
            projectToScreen(vertex.projected_vertex, two_d_.getProjection());
            if ((preprocess_mode & 7) == 0) {
                vertex.projected_vertex.inv_z = inv_z;
            }
        }
    }
    if (isCulled(vertex_buffer)) {
        return;
    }
    special_.addRenderedTriangles(1);
    if (special_.getUseExternalRenderer() && !texture_.textures_disabled) {
        special_.drawPolygon(vertex_buffer, static_cast<int>(state.mode.render_flags));
        return;
    }
    if (preprocess_mode == 1) {
        prepareDepthBuffer(vertex_buffer);
    } else if (preprocess_mode == 6) {
        replaceWWithDepth(vertex_buffer);
    }
    raster::rasterizeDepthPolygon(raster::getCorners(vertex_buffer), state);
}

// The original projected every vertex the clip left, whatever the vertex processing, and tested the
// facing as rasterizeTriangle's did (the decomp's NOCTURNE_AUTHENTIC_CLIPPED_FACING).
// nocedit 0x005fd4e0
// bw1 0x005bf640
// bw2 0x0059a5d0
// bw3 0x005a23c0
void CZRaster::rasterizePolygonCustom(std::span<SRenderVertex> vertex_buffer,
                                      const SPolygonState &state,
                                      const CustomScanlineDrawer &scanline_renderer) {
    for (SRenderVertex &vertex : vertex_buffer) {
        if (vertex.projected_vertex.screen_x < 0) {
            projectToScreen(vertex.projected_vertex, two_d_.getProjection());
        }
    }
    if (isCulled(vertex_buffer)) {
        return;
    }
    special_.addRenderedTriangles(1);
    raster::preprocessVertices(vertex_buffer, state.mode.vertex_preprocess_mode);
    raster::SEdgeList list = raster::buildEdges(
        raster::getCorners(vertex_buffer),
        [](const raster::SEdgeSlope &slope, const SRenderVertex &top, const SRenderVertex &bottom,
           SSoftwareEdge &edge) { raster::rampDepthEdge(slope, top, bottom, true, edge); });
    raster::walkEdges(
        list.edges, list.first_row, std::numeric_limits<int>::max(),
        [](SSoftwareEdge &edge) { raster::stepDepthEdge(edge, true); },
        [&scanline_renderer](const SSoftwareEdge &first, const SSoftwareEdge &second, int y) {
            scanline_renderer(y, first, second);
            return false;
        });
}

} // namespace nocturne::engine
