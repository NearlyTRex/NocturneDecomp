// =============================================================================
// POLYGON FACING — see polygon_facing.h
// =============================================================================

#include "renderer/polygon_facing.h"

#include "nocturne.h"

#include <cstdint>

extern "C" int nocturne_polygon_faces_viewer(const SRenderVertex *vertices, int count) {
    const SProjectedVertex &origin = vertices[0].projected_vertex;
    // Twice the area, positive for the way round culling mode 1 keeps.
    std::int64_t area = 0;
    for (int i = 2; i < count; ++i) {
        const SProjectedVertex &from = vertices[i - 1].projected_vertex;
        const SProjectedVertex &to = vertices[i].projected_vertex;
        const std::int64_t from_x = std::int64_t{from.screen_x} - origin.screen_x;
        const std::int64_t from_y = std::int64_t{from.screen_y} - origin.screen_y;
        const std::int64_t to_x = std::int64_t{to.screen_x} - origin.screen_x;
        const std::int64_t to_y = std::int64_t{to.screen_y} - origin.screen_y;
        area += (from_x * to_y) - (from_y * to_x);
    }
    return static_cast<int>(g_CullingMode == 1 ? area > 0 : area < 0);
}
