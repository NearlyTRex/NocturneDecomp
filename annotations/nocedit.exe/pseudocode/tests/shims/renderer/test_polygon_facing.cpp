// =============================================================================
// POLYGON FACING — every corner counts, and one repeated changes nothing
// =============================================================================

#include "nocturne.h"
#include "nocturne_test.h"
#include "renderer/polygon_facing.h"

#include <algorithm>
#include <vector>

namespace {

SRenderVertex at(double x, double y) {
    SRenderVertex vertex = {};
    vertex.projected_vertex.screen_x = static_cast<int>(x * 65536.0);
    vertex.projected_vertex.screen_y = static_cast<int>(y * 65536.0);
    return vertex;
}

int faces(int culling_mode, const std::vector<SRenderVertex> &corners) {
    g_CullingMode = culling_mode;
    return nocturne_polygon_faces_viewer(corners.data(), static_cast<int>(corners.size()));
}

// Clockwise on the screen, whose rows run down.
std::vector<SRenderVertex> clockwise() {
    return {at(10, 2), at(14, 6), at(10, 6)};
}

} // namespace

NOCTURNE_TEST(each_culling_mode_keeps_its_own_way_round) {
    std::vector<SRenderVertex> corners = clockwise();
    CHECK_EQ(faces(1, corners), 1);
    CHECK_EQ(faces(2, corners), 0);
    std::reverse(corners.begin(), corners.end());
    CHECK_EQ(faces(1, corners), 0);
    CHECK_EQ(faces(2, corners), 1);
}

// A wall triangle in a flashlight's shadow map, its second corner a hair outside:
// the shipped test saw the repeated corner and dropped it.
NOCTURNE_TEST(a_corner_clipping_repeated_does_not_turn_the_polygon_away) {
    const std::vector<SRenderVertex> wall = {at(126.3049, 118.5946), at(1.0, 133.3068),
                                             at(1.0, 133.3068), at(126.0107, 18.3670)};
    CHECK_EQ(faces(1, wall), 1);
    CHECK_EQ(faces(2, wall), 0);
}

NOCTURNE_TEST(a_polygon_enclosing_nothing_faces_neither_way) {
    const std::vector<SRenderVertex> line = {at(1, 1), at(5, 5), at(9, 9)};
    CHECK_EQ(faces(1, line), 0);
    CHECK_EQ(faces(2, line), 0);
}

// Products of 16.16 positions this far apart overflow 32 bits.
NOCTURNE_TEST(the_widest_screen_does_not_overflow) {
    const std::vector<SRenderVertex> screen = {at(0, 0), at(3999, 0), at(3999, 2999), at(0, 2999)};
    CHECK_EQ(faces(1, screen), 1);
    CHECK_EQ(faces(2, screen), 0);
}

NOCTURNE_TEST_MAIN()
