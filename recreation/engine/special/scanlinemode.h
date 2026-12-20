#pragma once

#include <cstdint>

namespace nocturne::engine {

// What the polygon being drawn asks of the software scanlines.
struct SScanlineMode {
    // No vertex preprocessing.
    static constexpr int kNoPreprocess = 0;
    // The vertex preprocessing that leaves texture coordinates over depth, to divide back out.
    static constexpr int kPerspectiveTexture = 5;
    // The vertex preprocessing that gives each corner its reciprocal depth as its depth.
    static constexpr int kReplaceWithDepth = 6;

    // common::kRender* bits.
    std::uint32_t render_flags = 0;
    int vertex_preprocess_mode = 0;
};

} // namespace nocturne::engine
