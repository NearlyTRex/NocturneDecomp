#include "engine/3d/3d.h"
#include "engine/prim/prim.h"
#include "engine/rasteredges.h"
#include "engine/screenprojection.h"
#include "engine/softwareedge.h"
#include "engine/special/special.h"
#include "engine/texture/currenttexture.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <limits>
#include <span>
#include <vector>

namespace nocturne::engine {
namespace {

using platform::SRenderVertex;
using raster::EDepthSource;
using raster::preprocessVertices;

// The simple walks stop at the row the first row starts from. Both builds have setters for it
// that nothing calls.
constexpr int kScanlineLimit = raster::kFirstRowCeiling;

// What tells the simple rasterisers from the advanced: whether edges carry green and blue, where
// the rows stop, and whether an indexed polygon's corners are preprocessed.
struct SEdgeWalk {
    bool all_channels = false;
    int row_limit = kScanlineLimit;
    bool preprocess_corners = false;
};

constexpr SEdgeWalk kSimpleWalk{};
constexpr SEdgeWalk kAdvancedWalk{
    .all_channels = true, .row_limit = std::numeric_limits<int>::max(), .preprocess_corners = true};

// prim's walks ignore a request to stop.
void rasterizeEdges(std::span<const SRenderVertex *const> corners, EDepthSource depth_source,
                    const ScanlineDrawer &draw_scanline, const SEdgeWalk &walk) {
    raster::SEdgeList list = raster::buildEdges(
        corners, [depth_source, &walk](const raster::SEdgeSlope &slope, const SRenderVertex &top,
                                       const SRenderVertex &bottom, SSoftwareEdge &edge) {
            raster::rampTexturedEdge(slope, top, bottom, depth_source, walk.all_channels, edge);
        });
    raster::walkScanlines(
        list, walk.row_limit,
        [&walk](SSoftwareEdge &edge) { raster::stepTexturedEdge(edge, walk.all_channels); },
        draw_scanline, raster::ERowStop::Ignored);
}

} // namespace

// nocedit 0x00551f70
// bw1 0x0053db80
// bw2 0x0051c580
// bw3 0x005158e0
SSoftwareEdge *findEdgeInBuffer(std::span<SSoftwareEdge> edges, int y_value,
                                const SSoftwareEdge *edge_ptr) {
    const auto found = std::ranges::find_if(edges, [y_value, edge_ptr](const SSoftwareEdge &edge) {
        return edge.y_min == y_value && &edge != edge_ptr;
    });
    return found == edges.end() ? nullptr : &*found;
}

CPrim::CPrim(CSpecial &special, const C2d &two_d, const C3d &three_d,
             const SCurrentTexture &texture)
    : special_(special), two_d_(two_d), three_d_(three_d), texture_(texture) {}

bool CPrim::drawsInHardware() const {
    return special_.getUseExternalRenderer() && !texture_.textures_disabled;
}

void CPrim::renderPolygon(std::span<SRenderVertex> vertices, const SPolygonState &state,
                          EVariant variant) {
    const SEdgeWalk &walk = variant == EVariant::Simple ? kSimpleWalk : kAdvancedWalk;
    if (state.vertex_processing) {
        for (SRenderVertex &vertex : vertices) {
            if (vertex.projected_vertex.screen_x < 0) {
                projectToScreen(vertex.projected_vertex, two_d_.getProjection());
            }
        }
    }
    const std::vector<const SRenderVertex *> corners = raster::getCorners(vertices);
    if (raster::isBackFacing(corners, raster::ETriangles::Fan, three_d_.getCullingMode())) {
        return;
    }
    if (drawsInHardware()) {
        special_.addRenderedTriangles(static_cast<int>(vertices.size()) - 2);
        special_.drawPolygon(vertices, static_cast<int>(state.mode.render_flags));
        return;
    }
    special_.addRenderedTriangles(1);
    preprocessVertices(vertices, state.mode.vertex_preprocess_mode);
    rasterizeEdges(corners, EDepthSource::Transformed, state.draw_scanline, walk);
}

// Unlike the vertex-list rasterisers, the original culled each run of three corners, a strip
// rather than a fan, and gathered the hardware renderer's corners into 16 slots without a bound.
// With preprocessing 1 the edges take the reciprocal depth, which the vertex already holds.
void CPrim::renderIndexedPolygon(std::span<SRenderVertex> vertex_buffer,
                                 std::span<const int> vertex_indices, const SPolygonState &state,
                                 EVariant variant) {
    const SEdgeWalk &walk = variant == EVariant::Simple ? kSimpleWalk : kAdvancedWalk;
    std::vector<SRenderVertex *> corners = raster::getCorners(vertex_buffer, vertex_indices);
    const std::vector<const SRenderVertex *> read_corners(corners.begin(), corners.end());
    if (raster::isBackFacing(read_corners, raster::ETriangles::Strip, three_d_.getCullingMode())) {
        return;
    }
    if (drawsInHardware()) {
        special_.addRenderedTriangles(static_cast<int>(corners.size()) - 2);
        special_.drawPolygon2(corners, static_cast<int>(state.mode.render_flags));
        return;
    }
    special_.addRenderedTriangles(1);
    if (walk.preprocess_corners) {
        for (SRenderVertex *corner : corners) {
            preprocessVertices({corner, 1}, state.mode.vertex_preprocess_mode);
        }
    }
    rasterizeEdges(read_corners,
                   state.mode.vertex_preprocess_mode == 1 ? EDepthSource::Reciprocal
                                                          : EDepthSource::Transformed,
                   state.draw_scanline, walk);
}

// dropped: renderScanline, a jump through the scanline function pointer; the state's
//   draw_scanline that rasterizeEdges hands raster::walkScanlines is that pointer
// nocedit 0x00552510
// bw1 0x0053e120
// bw2 0x0051cb20
// bw3 0x00515e80
void CPrim::renderPolygonSoftware(std::span<SRenderVertex> vertices, const SPolygonState &state) {
    renderPolygon(vertices, state, EVariant::Simple);
}

// The original also took preprocessing 1's edge depth as 0x7fffffff less z for a processor type
// other than 0, which neither build ever sets.
// dropped: renderScanline, a jump through the scanline function pointer; the state's
//   draw_scanline that rasterizeEdges hands raster::walkScanlines is that pointer
// nocedit 0x00552a40
// bw1 0x0053e650
// bw2 0x0051d050
// bw3 0x005163b0
void CPrim::renderIndexedPolygonSoftware(std::span<SRenderVertex> vertex_buffer,
                                         std::span<const int> vertex_indices,
                                         const SPolygonState &state) {
    renderIndexedPolygon(vertex_buffer, vertex_indices, state, EVariant::Simple);
}

// dropped: renderScanline, a jump through the scanline function pointer; the state's
//   draw_scanline that rasterizeEdges hands raster::walkScanlines is that pointer
// nocedit 0x00553470
// bw1 0x0053f080
// bw2 0x0051da80
// bw3 0x00516de0
void CPrim::renderScanlinePolygon(std::span<SRenderVertex> vertices, const SPolygonState &state) {
    renderPolygon(vertices, state, EVariant::Advanced);
}

// The original also took preprocessing 1's edge depth as 0x7fffffff less z for a processor type
// other than 0, which neither build ever sets.
// dropped: renderScanline, a jump through the scanline function pointer; the state's
//   draw_scanline that rasterizeEdges hands raster::walkScanlines is that pointer
// nocedit 0x00553b10
// bw1 0x0053f720
// bw2 0x0051e130
// bw3 0x00517480
void CPrim::renderIndexedPolygonAdvanced(std::span<SRenderVertex> vertex_buffer,
                                         std::span<const int> vertex_indices,
                                         const SPolygonState &state) {
    renderIndexedPolygon(vertex_buffer, vertex_indices, state, EVariant::Advanced);
}

} // namespace nocturne::engine
