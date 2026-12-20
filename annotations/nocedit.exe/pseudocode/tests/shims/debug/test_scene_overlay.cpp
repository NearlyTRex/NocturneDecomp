// =============================================================================
// SCENE OVERLAY — 2D drawn during the 3D pass, drawn after it
// =============================================================================
//
// drawText and CZThumb::render stand in here, noting what reached the frame;
// each asks the overlay first, as the engine's do.

#include "debug/scene_overlay.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <string>
#include <vector>

namespace {

std::vector<std::string> drawn; // "text@x,y", "thumb@x,y" as they reached the frame
int alpha = -1;

CZThumb *const kThumb = reinterpret_cast<CZThumb *>(0x10);

std::string at(const std::string &what, int x, int y) {
    return what + "@" + std::to_string(x) + "," + std::to_string(y);
}

void fresh() {
    nocturne_scene_overlay_close();
    nocturne_scene_overlay_draw();
    drawn.clear();
    alpha = -1;
}

} // namespace

void __cdecl engine_2d_c_drawText_FUN_00401fd0(char *text, int x, int y) {
    if (nocturne_scene_overlay_keep_text(text, x, y) != 0) {
        return;
    }
    drawn.push_back(at(text, x, y));
}

void __cdecl core_setdir_cpp_CZThumb_render_FUN_00574f20(CZThumb *thumb, int x, int y) {
    if (nocturne_scene_overlay_keep_thumb(thumb, x, y) != 0) {
        return;
    }
    drawn.push_back(at(thumb == kThumb ? "thumb" : "?", x, y));
}

int __cdecl engine_3d_c_setRenderAlpha_FUN_00406d80(int value) {
    alpha = value;
    return 0;
}

// Outside a scene everything draws at once, and nothing waits.
NOCTURNE_TEST(outside_a_scene_drawing_is_immediate) {
    fresh();
    char text[] = "menu";
    engine_2d_c_drawText_FUN_00401fd0(text, 1, 2);
    core_setdir_cpp_CZThumb_render_FUN_00574f20(kThumb, 3, 4);
    nocturne_scene_overlay_draw();
    CHECK(drawn == (std::vector<std::string>{"menu@1,2", "thumb@3,4"}));
    CHECK_EQ(alpha, -1);
}

// Drawn in a scene, it waits for the lock, past the scene's close, and is then
// drawn opaque in its order, once; the text was copied.
NOCTURNE_TEST(drawn_in_a_scene_it_waits_for_the_lock) {
    fresh();
    nocturne_scene_overlay_open();
    char text[] = "Mike";
    engine_2d_c_drawText_FUN_00401fd0(text, 5, 6);
    text[0] = 'X';
    core_setdir_cpp_CZThumb_render_FUN_00574f20(kThumb, 7, 8);
    nocturne_scene_overlay_close();
    char after[] = "pause";
    engine_2d_c_drawText_FUN_00401fd0(after, 0, 0);
    CHECK(drawn == (std::vector<std::string>{"pause@0,0"}));
    nocturne_scene_overlay_draw();
    CHECK(drawn == (std::vector<std::string>{"pause@0,0", "Mike@5,6", "thumb@7,8"}));
    CHECK_EQ(alpha, 0xffff);
    drawn.clear();
    nocturne_scene_overlay_draw();
    CHECK(drawn.empty());
}

// A scene never shown leaves nothing for the next.
NOCTURNE_TEST(a_scene_never_shown_is_dropped) {
    fresh();
    nocturne_scene_overlay_open();
    char text[] = "lost";
    engine_2d_c_drawText_FUN_00401fd0(text, 0, 0);
    nocturne_scene_overlay_close();
    nocturne_scene_overlay_open();
    nocturne_scene_overlay_close();
    nocturne_scene_overlay_draw();
    CHECK(drawn.empty());
}

NOCTURNE_TEST_MAIN()
