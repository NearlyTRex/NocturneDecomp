#pragma once

#include "common/fwd.h"
#include "common/math/vector3i.h"
#include "engine/fwd.h"
#include "platform/fwd.h"

#include <cstdint>

namespace nocturne::engine {

// The software renderer's polygon state: plane culling, line drawing and the render alpha that
// text and polygons blend by.
class C3d {
public:
    // Fully opaque.
    static constexpr int kOpaqueAlpha = 0xff;
    // The blend mode that mixes the source with the screen by its alpha, and the one that adds the
    // source to the screen instead.
    static constexpr int kMixedBlend = 0;
    static constexpr int kAdditiveBlend = 1;

    explicit C3d(CMatrix &matrix);

    // Points the camera at its origin from point, in 24.8 world units.
    void processCameraRelativePoint(const common::CVector3i &point);
    // Whether the camera is on the plane's front side, or culling is off.
    [[nodiscard]] bool isVisiblePlane(const platform::SClipPlane &plane) const;
    // Non-zero turns plane culling off and back-face culling on; 1 keeps clockwise faces.
    void setCullingMode(int culling_mode);
    [[nodiscard]] int getCullingMode() const;
    // Takes a 16-bit level and keeps its top byte, clamped to a byte; returns the inverted grey.
    int setRenderAlpha(int alpha_color_value);
    void setBlendMode(int blend_mode);
    void drawLine2DFromIndices(int vertex_index1, int vertex_index2);
    void clipAndDrawLine2D(platform::SRenderVertex vertex1, platform::SRenderVertex vertex2);

    // The byte setRenderAlpha keeps. This and the blend mode are references so the renderer
    // bridge can keep their addresses.
    [[nodiscard]] const int &getCurrentAlphaValue() const;
    // That byte in each of the three colour bytes.
    [[nodiscard]] std::uint32_t getCurrentRenderColor() const;
    [[nodiscard]] const int &getBlendMode() const;
    // The point processCameraRelativePoint was last given.
    [[nodiscard]] const common::CVector3i &getStoredPoint() const;

private:
    CMatrix &matrix_;
    common::CVector3i stored_point_;
    int culling_mode_ = 0;
    int current_alpha_value_ = kOpaqueAlpha;
    int blend_mode_ = 0;
    std::uint32_t current_render_color_ = 0xffffff;
};

} // namespace nocturne::engine
