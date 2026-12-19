// =============================================================================
// SCENE OVERLAY — implementation
// =============================================================================
//
// See scene_overlay.h, and NOCTURNE_AUTHENTIC_HOTKEYS in
// config/shim_config_authentic.h.

#include "debug/scene_overlay.h"

#include "nocturne.h"

#include <string>
#include <vector>

namespace {

// One drawing kept for later: a thumbnail, or else text.
struct Kept {
    CZThumb *thumb;
    std::string text;
    int x;
    int y;
};

struct Overlay {
    bool in_scene = false;
    std::vector<Kept> kept;
};

Overlay &overlay() {
    static Overlay state;
    return state;
}

// setRenderAlpha's opaque: text is blended by whatever alpha the last actor
// drawn left behind otherwise.
constexpr int kOpaque = 0xffff;

} // namespace

extern "C" void nocturne_scene_overlay_open(void) {
    overlay().kept.clear();
    overlay().in_scene = true;
}

extern "C" void nocturne_scene_overlay_close(void) {
    overlay().in_scene = false;
}

extern "C" int nocturne_scene_overlay_keep_text(char *text, int x, int y) {
    if (!overlay().in_scene) {
        return 0;
    }
    overlay().kept.push_back({nullptr, text, x, y});
    return 1;
}

extern "C" int nocturne_scene_overlay_keep_thumb(CZThumb *thumb, int x, int y) {
    if (!overlay().in_scene) {
        return 0;
    }
    overlay().kept.push_back({thumb, std::string(), x, y});
    return 1;
}

extern "C" void nocturne_scene_overlay_draw(void) {
    Overlay &state = overlay();
    if (state.kept.empty()) {
        return;
    }
    engine_3d_c_setRenderAlpha_FUN_00406d80(kOpaque);
    for (Kept &drawing : state.kept) {
        if (drawing.thumb != nullptr) {
            core_setdir_cpp_CZThumb_render_FUN_00574f20(drawing.thumb, drawing.x, drawing.y);
        } else {
            engine_2d_c_drawText_FUN_00401fd0(drawing.text.data(), drawing.x, drawing.y);
        }
    }
    state.kept.clear();
}
