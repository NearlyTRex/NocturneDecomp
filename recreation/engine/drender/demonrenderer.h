#pragma once

#include "common/fwd.h"
#include "engine/drender/drender.h"
#include "engine/fwd.h"
#include "engine/polygonstate.h"
#include "platform/fwd.h"
#include "platform/inputface.h"

#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace nocturne::engine {

// core/xform's clip of the indexed polygon to the view's sides, which the renderer below it
// reaches through this.
using GeometryClipper = std::function<void(
    std::span<const platform::SRenderVertex> vertices, std::span<const int> vertex_indices,
    std::uint32_t render_flags, std::vector<platform::SRenderVertex> &clipped)>;

// The camera and model transforms in world units, and the polygon entry points, over the
// software renderer's fixed-point state.
class CDemonRenderer {
public:
    // The flags renderTexturedPoly takes for -1: textured, smooth, solid alpha, depth tested and
    // written, and vertex colour.
    static constexpr int kDefaultTexturedFlags = 0x2cd;

    // The polygons are drawn from vertex_buffer's corners.
    CDemonRenderer(CMatrix &matrix, CLight &light, C2d &two_d, C3d &three_d,
                   std::span<platform::SRenderVertex> vertex_buffer, CSpecial &special, CPrim &prim,
                   CZRaster &zraster, SCurrentTexture &texture, CTexture &textures,
                   IScreenDevice &screen, GeometryClipper clip_geometry);

    // The buffer the polygons' corners index.
    [[nodiscard]] std::span<platform::SRenderVertex> getVertexBuffer() const;
    // The projection's scale, in 16.16: the original's g_ProjectionScale.
    [[nodiscard]] int getProjectionScale() const;

    // The buffer's corners filled in the active render colour where they are nearer than the
    // depth already there, writing their depth; nothing for a polygon facing away while plane
    // culling is on.
    void renderSolidColorDepthDirect(const platform::SMRGLHeaderPrimitive &prim);
    // The same for a polygon's corners.
    void renderSolidColorPoly(const platform::SMRGLPrimitiveQuad &poly);
    void renderZPrepassPoly(SMRGLPrimitivePoly *poly);
    // Whether at least the budget's pixels of the polygon would show in front of the depth already
    // there, testing every other pixel of every other row and writing nothing; false for a
    // polygon facing away while plane culling is on.
    [[nodiscard]] bool renderDepthProfiledDirect(const platform::SMRGLHeaderPrimitive &prim,
                                                 int pixel_budget = 1);
    // Skips a polygon facing away while plane culling is on, and draws the buffer's corners
    // through the perspective scanline; -1 takes kDefaultTexturedFlags.
    void renderTexturedDirect(const platform::SMRGLHeaderPrimitive &prim, int render_flags);
    // These three skip a polygon facing away while plane culling is on, and give each corner the
    // polygon's texture coordinates before drawing it through the perspective scanline.
    void renderTexturedPoly(const platform::SMRGLPrimitiveQuad &poly, int render_flags);
    void renderAlphaBlendedPoly(const platform::SMRGLPrimitiveQuad &poly);
    // Like those, but each texel straight through the 32-bit palette where the polygon is no
    // further than the depth already there, through the further right edge, writing no depth.
    void renderDecalPoly(const platform::SMRGLPrimitiveQuad &poly);
    void renderSolidTexturedPoly(SMRGLPrimitivePoly *poly);
    // Blends against the screen, and skips a polygon wholly past a side of the view.
    void renderDestReadBlendPoly(const platform::SMRGLPrimitiveQuad &poly);
    // Skips a polygon facing away while plane culling is on, or wholly past a side of the view,
    // and blends the buffer's corners by their own colour and alpha.
    void renderVertexAlphaDirect(const platform::SMRGLHeaderPrimitive &prim);
    void renderVertexAlphaPoly(SMRGLPrimitivePoly *poly);
    // As renderBlendedPoly, for the buffer's corners as they are.
    void renderBlendedDirect(const platform::SMRGLHeaderPrimitive &prim);
    // Blends against the screen by the render alpha, lit by its corners' colours, testing the
    // depth but not writing it; skips a polygon wholly past a side of the view.
    void renderBlendedPoly(const platform::SMRGLPrimitiveQuad &poly);
    void renderOverlayDirect(platform::SMRGLHeaderPrimitive *prim);
    // The camera's place in the world, in 24.8.
    void setCameraOrigin(const common::CVector3i &origin);
    void setCameraOriginFromScaledPoint(const common::CVector3f &point);
    // Builds the camera's rotation from angles in radians, as setupCameraAndProjection takes it.
    void setupSceneRendering(const common::CVector3f &euler_angles);
    // Takes the camera's rotation, and bakes the projection scale and the clip rectangle's
    // aspect into the transform, so a transformed point's x and y divide by z to the screen.
    void setupCameraAndProjection(const common::CMatrix3x3f &transform_matrix);
    // Puts the camera relative to a point in 24.8.
    void copyAndTransform3DPoint(const common::CVector3i &point);
    void processCameraRelativeVertex(const common::CVector3f &world_position);
    // Pushes a turn by the fixed-point angles, as getCameraRotationFixed gives them.
    void applyDirectTransform(const common::CVector3i &angles);
    // Pushes a turn by the angles in radians, then a move by the translation if there is one.
    void applyScaledTransform(const common::CVector3f &euler_angles,
                              const common::CVector3f *translation);
    void matrixPush();
    void matrixPop();
    // Draws through another view's transform, the eye at relative_origin in 24.8 from the
    // transforms that follow: a push first keeps the camera's.
    void setTransform(const common::CMatrix3x3i &transform,
                      const common::CVector3i &relative_origin);
    // The field of view in the original's units, 18 being the unit projection scale.
    void setProjectionScale(float field_of_view);
    // The projection scale as a multiple of the unit one.
    void setProjectionScaleSimple(float scale);
    // How many of the polygon's pixels are no nearer than the depths in the rows, each row a
    // screen line's 32-bit depths; none for a polygon facing away while plane culling is on, or
    // wholly past one side of the view.
    [[nodiscard]] int countVisiblePixelsPoly(const platform::SMRGLPrimitiveQuad &poly,
                                             std::span<std::uint32_t *const> depth_rows);
    void setLightIntensity(float intensity);
    void setLightDirection(const common::CVector3i &direction);
    [[nodiscard]] common::CVector3i getCameraOriginFixed() const;
    common::CVector3f *getCameraOriginWorld(common::CVector3f *output);
    // The camera's pitch, roll and yaw, 65536 to a turn.
    [[nodiscard]] common::CVector3i getCameraRotationFixed() const;
    common::CVector3f *getCameraRotationRadians(common::CVector3f *output);
    float calculateProjectionFactor();
    // Draws into the rectangle as its own 3D window until the matching pop.
    void pushViewport(int x, int y, int width, int height);
    void popViewport();
    // The open window's projection shaped as width by height, whatever the window's own shape,
    // as CMatrix::setProjectionAspect has it.
    void setProjectionShape(int width, int height);
    // A polygon facing the eye, outside the shadow pass, clipped and drawn row by row through the
    // caller's routine, its colour ramped across and its depth taken for its reciprocal.
    void renderCustomScanline(const platform::SMRGLHeaderPrimitive &prim,
                              const CustomScanlineDrawer &scanline_renderer);
    void setCurrentPolygonColor(int color);
    // The active render colour from 8-bit levels: packed into the screen's channels at 32 bits,
    // 8-8-8 otherwise.
    void setRGBAColor(int red_component, int green_component, int blue_component);
    void setPlaneCullingEnabled(bool enabled);
    // Culling on tests each polygon's winding instead of its plane, keeping clockwise faces.
    void setRenderingState(bool culling);
    void setBlendMode(int blend_mode);
    int setRenderAlpha(int render_alpha);
    void setRenderAlphaNormalized(float render_alpha);
    // On, polygons may hold corners still in eye space and are clipped to the view; off, every
    // corner is on the screen and drawn as it is.
    void enableFaceCapture(bool enabled);
    // The transform's y column times the 16.16 scale, as a light whose beam is wider than tall
    // stretches its view.
    void scaleTransformY(int scale);
    // On, polygons draw only their depth, as 16-bit pixels into the screen's rows, which a
    // light's scene points at its shadow map, and textures are off.
    void setShadowPass(int value);
    [[nodiscard]] int isShadowPass() const;
    // What every polygon's depths are pushed back by as the software rasteriser draws them, in
    // 24.8 of the 24.8 depth, until it is set again; 0 at first.
    void setRasterizerDepthBias(int bias);
    [[nodiscard]] int getRasterizerDepthBias() const;
    void clipAndDrawLine3D(int vertex_index1, int vertex_index2);
    void setAlphaMask(int alpha_mask);
    int getAlphaMask();
    void enableAdvancedCulling(int enabled);
    void renderTriangleBatch(SMRGLPrimitiveTriangle *primitive_array, int primitive_count,
                             int render_flags);
    // Draws each as renderTexturedPoly would, -1 taking the same default. With culling on and
    // plane culling and face capture off, the corners go straight to the triangle rasteriser, or
    // the polygons facing the camera to the hardware renderer as one list.
    void renderQuadBatch(std::span<const platform::SMRGLPrimitiveQuad> primitives,
                         int render_flags);
    // As renderQuadBatch, for triangles with their own 0.16 texture coordinates.
    void renderFaceList(std::span<const platform::SInputFace> faces, int render_flags);
    // The triangle with its own 0.16 texture coordinates, through the perspective scanline; -1
    // takes kDefaultTexturedFlags. While capturing it is kept instead.
    void renderTexturedFace(const platform::SInputFace &face, int render_flags);
    // From here the textured polygons and faces are kept, each triangle with the texture current
    // as it came and its nearest corner's depth, not drawn, until processCapturedFaces draws them
    // in depth order: the farthest first, or the nearest first when nearest_first. Nothing is
    // kept in the shadow pass.
    void setTextureCaptureMode(bool nearest_first);
    // The kept triangles drawn and capture ended, culling by winding while face capture is on.
    void processCapturedFaces();
    // Makes the texture current for the polygons that follow; while capturing it is kept for the
    // triangles that follow it.
    void captureTexture(platform::SMRGLTextureBasic &texture);
    // Makes the texture current, loading it, without keeping it while capturing.
    void selectTexture(platform::SMRGLTextureBasic &texture);
    // The texture made current last: its texels and palette are the cache's own.
    [[nodiscard]] const SCurrentTexture &getSelectedTexture() const;
    // No texture current: no texels and no alpha.
    void clearSelectedTexture();
    // Makes the texture current again and hands the hardware renderer it with this palette, as
    // just loaded.
    void updateTexture(platform::SMRGLTextureBasic &texture, std::span<std::uint8_t> palette);
    // Whether the projected point is on the screen with nothing drawn in front of it; outside the
    // shadow pass its depth becomes its reciprocal depth.
    [[nodiscard]] bool depthTest(platform::SRenderVertex &vertex);

private:
    enum class ETextureCapture : std::uint8_t { Off, FarthestFirst, NearestFirst };

    // A kept triangle: the texture it was drawn with among the kept ones, none before the first.
    struct SCapturedFace {
        platform::SInputFace face;
        int texture = -1;
        int render_flags = 0;
        int depth = 0;
    };

    // Below, at or above 0 as the first face sorts before, with or after the second.
    [[nodiscard]] static int qsortByCapturedFaceDepthAscending(const SCapturedFace &first,
                                                               const SCapturedFace &second);
    [[nodiscard]] static int qsortByCapturedFaceDepthDescending(const SCapturedFace &first,
                                                                const SCapturedFace &second);
    // The polygon's first three corners kept, and with four or more its first, third and fourth.
    void processQuadPrimitive(const platform::SMRGLPrimitiveQuad &poly, int render_flags);
    // Kept unless it faces away or, while face capture is on, lies wholly past one side.
    void captureFace(const platform::SInputFace &face, int render_flags);
    [[nodiscard]] bool isFacing(const platform::SClipPlane &surface_normal) const;
    // The polygon's corner indices, each corner given the polygon's texture coordinates.
    std::vector<int> takeCorners(const platform::SMRGLPrimitiveQuad &poly);
    // The polygon's corner indices alone.
    static std::vector<int> takeIndices(const platform::SMRGLPrimitiveQuad &poly);
    [[nodiscard]] SPolygonState getPerspectiveState(std::uint32_t render_flags) const;
    // The shadow pass's draw: untextured, the corners' depths as they are, and only the depth
    // drawn, into the light's map.
    [[nodiscard]] SPolygonState getShadowState() const;
    // The active render colour where nearer, writing the depth; the shadow pass's draw in it.
    [[nodiscard]] SPolygonState getSolidColorState() const;
    // The polygon drawn with the state, its depths pushed back by the rasteriser's bias.
    void clipAndFillPoly(std::span<const int> vertex_indices, SPolygonState state);
    void renderFacetList(std::span<const platform::SMRGLPrimitiveQuad> primitives,
                         int render_flags);

    CMatrix &matrix_;
    CLight &light_;
    C2d &two_d_;
    C3d &three_d_;
    std::span<platform::SRenderVertex> vertex_buffer_;
    CSpecial &special_;
    CPrim &prim_;
    CZRaster &zraster_;
    SCurrentTexture &texture_;
    CTexture &textures_;
    IScreenDevice &screen_;
    GeometryClipper clip_geometry_;
    bool plane_culling_enabled_ = true;
    bool shadow_pass_ = false;
    int rasterizer_depth_bias_ = 0;
    // Ghidra's name; whether corners may come in eye space, as the vertex processing flag says.
    bool face_capture_enabled_ = true;
    ETextureCapture texture_capture_ = ETextureCapture::Off;
    std::vector<SCapturedFace> captured_faces_;
    std::vector<platform::SMRGLTextureBasic *> captured_textures_;
};

} // namespace nocturne::engine
