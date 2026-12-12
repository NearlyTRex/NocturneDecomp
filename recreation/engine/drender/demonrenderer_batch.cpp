#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/drender/drender.h"
#include "engine/polygonstate.h"
#include "engine/prim/prim.h"
#include "engine/special/special.h"
#include "platform/inputface.h"
#include "platform/mrglprimitivequad.h"
#include "platform/rendervertex.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::engine {

using platform::SInputFace;
using platform::SMRGLPrimitiveQuad;
using platform::SRenderVertex;

namespace {

// A face's 0.16 texture coordinate in the buffer's 8.24.
constexpr int kToBufferCoordinate = 8;

[[nodiscard]] std::array<int, 3> getFaceIndices(const SInputFace &face) {
    return {face.vertex_indices.vertex_index_0, face.vertex_indices.vertex_index_1,
            face.vertex_indices.vertex_index_2};
}

// The triangle's corner indices, each corner given the face's texture coordinates.
[[nodiscard]] std::array<int, 3> takeFaceCorners(std::span<SRenderVertex> buffer,
                                                 const SInputFace &face) {
    const std::array<int, 3> corners = getFaceIndices(face);
    const std::array<std::uint16_t, 3> u{face.u_coord_0, face.u_coord_1, face.u_coord_2};
    const std::array<std::uint16_t, 3> v{face.v_coord_0, face.v_coord_1, face.v_coord_2};
    for (std::size_t i = 0; i < corners.size(); ++i) {
        SRenderVertex &corner = buffer[static_cast<std::size_t>(corners.at(i))];
        corner.u = static_cast<int>(u.at(i)) << kToBufferCoordinate;
        corner.v = static_cast<int>(v.at(i)) << kToBufferCoordinate;
    }
    return corners;
}

} // namespace

// The original drew only a polygon's first four corners on the straight path, reading past them
// for one of more, and quit past 1999 polygons facing the camera. In the shadow pass the straight
// path draws only the depth, into the light's map, the corners keeping their texture coordinates.
// deferred: keeping the buffer's own texture coordinates while skip_uv_extraction is set, with
//   CCharacter::renderEthereal
// deferred: the scanline's light level and solid colour, 0 until set, with the scene camera's
//   fog setup
// nocedit 0x0048cf00
void CDemonRenderer::renderFacetList(std::span<const SMRGLPrimitiveQuad> primitives,
                                     int render_flags) {
    const int culling_mode = three_d_.getCullingMode();
    if (face_capture_enabled_ || plane_culling_enabled_ || culling_mode == 0) {
        for (const SMRGLPrimitiveQuad &poly : primitives) {
            renderTexturedPoly(poly, render_flags);
        }
        return;
    }
    if (shadow_pass_) {
        SPolygonState state = getShadowState();
        state.depth_bias = rasterizer_depth_bias_;
        for (const SMRGLPrimitiveQuad &poly : primitives) {
            renderTriangleSimple(vertex_buffer_, takeIndices(poly), state, special_, three_d_,
                                 texture_);
        }
        return;
    }
    if (!special_.getUseExternalRenderer()) {
        const SPolygonState state = getPerspectiveState(static_cast<std::uint32_t>(render_flags));
        for (const SMRGLPrimitiveQuad &poly : primitives) {
            const std::vector<int> vertex_indices = takeCorners(poly);
            renderTriangleTextured(vertex_buffer_, vertex_indices, state, special_, three_d_,
                                   texture_);
        }
        return;
    }
    std::vector<const SMRGLPrimitiveQuad *> facing;
    for (const SMRGLPrimitiveQuad &poly : primitives) {
        if (calculateTriangleWindingOrderFromIndices(vertex_buffer_, poly, culling_mode)) {
            facing.push_back(&poly);
        }
    }
    if (!facing.empty()) {
        special_.drawPolyList(vertex_buffer_.data(), facing, render_flags);
    }
}

// While capturing each polygon is kept instead.
// nocedit 0x0048ce90
void CDemonRenderer::renderQuadBatch(std::span<const SMRGLPrimitiveQuad> primitives,
                                     int render_flags) {
    const int flags = render_flags == -1 ? kDefaultTexturedFlags : render_flags;
    if (texture_capture_ == ETextureCapture::Off) {
        renderFacetList(primitives, flags);
        return;
    }
    for (const SMRGLPrimitiveQuad &poly : primitives) {
        processQuadPrimitive(poly, flags);
    }
}

// The original quit past 1999 triangles facing the camera.
// deferred: keeping the buffer's own texture coordinates while skip_uv_extraction is set, with
//   CCharacter::renderEthereal
// deferred: the scanline's light level and solid colour, 0 until set, with the scene camera's
//   fog setup
// nocedit 0x0048d170
void CDemonRenderer::renderFaceList(std::span<const SInputFace> faces, int render_flags) {
    const int flags = render_flags == -1 ? kDefaultTexturedFlags : render_flags;
    if (texture_capture_ != ETextureCapture::Off) {
        for (const SInputFace &face : faces) {
            captureFace(face, flags);
        }
        return;
    }
    const int culling_mode = three_d_.getCullingMode();
    if (face_capture_enabled_ || plane_culling_enabled_ || culling_mode == 0) {
        for (const SInputFace &face : faces) {
            renderTexturedFace(face, flags);
        }
        return;
    }
    if (shadow_pass_) {
        SPolygonState state = getShadowState();
        state.depth_bias = rasterizer_depth_bias_;
        for (const SInputFace &face : faces) {
            renderTriangleSimple(vertex_buffer_, getFaceIndices(face), state, special_, three_d_,
                                 texture_);
        }
        return;
    }
    if (!special_.getUseExternalRenderer()) {
        const SPolygonState state = getPerspectiveState(static_cast<std::uint32_t>(flags));
        for (const SInputFace &face : faces) {
            renderTriangleTextured(vertex_buffer_, takeFaceCorners(vertex_buffer_, face), state,
                                   special_, three_d_, texture_);
        }
        return;
    }
    std::vector<const SInputFace *> facing;
    for (const SInputFace &face : faces) {
        if (getTriangleWindingFromPackedIndices(vertex_buffer_, face.vertex_indices,
                                                culling_mode)) {
            facing.push_back(&face);
        }
    }
    if (!facing.empty()) {
        special_.drawPolyList2(vertex_buffer_.data(), facing, flags);
    }
}

} // namespace nocturne::engine
