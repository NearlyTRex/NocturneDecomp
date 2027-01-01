// =============================================================================
// SCREEN SHAPES — built with NOCTURNE_AUTHENTIC_LINE_STEP
// =============================================================================

#include "core/screen_shapes.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "screen_sprites_support.h"

#include <utility>
#include <vector>

int g_ActiveRenderColor = 0;
int g_ClipLeft = 0;
int g_ClipTop = 0;
int g_ClipRight = 0;
int g_ClipBottom = 0;
int g_WindowWidth = 0;
int g_WindowHeight = 0;
int g_UseExternalRenderer = 1; // the sprites' stand-in asks
uint g_ColorTable32[448] = {};
SFontGlyph g_FontTable[224] = {};

using screen_sprites_support::stand;

namespace {

std::vector<std::pair<int, int>> plotted;

} // namespace

void __cdecl engine_2d_c_plotPixel_FUN_00401140(int x, int y) {
    plotted.push_back({x, y});
}

// A line one pixel off level is flat to its last pixel, which is left a row
// away, whichever draws it.
NOCTURNE_TEST(a_nearly_level_line_ends_in_a_stray_dot) {
    nocturne_plot_line(0, 0, 20, 1);
    CHECK_EQ(plotted.size(), (size_t)21);
    CHECK(plotted[19] == std::make_pair(19, 0));
    CHECK(plotted[20] == std::make_pair(20, 1));

    stand.reset();
    stand.on_target = 1;
    CHECK_EQ(nocturne_screen_line(0, 0, 20, 1), 1);
    CHECK_EQ(stand.drawn.size(), (size_t)2);
    CHECK_EQ(stand.drawn[0].width, 20.0f);
    CHECK_EQ(stand.drawn[1].width, 1.0f);
}

NOCTURNE_TEST_MAIN()
