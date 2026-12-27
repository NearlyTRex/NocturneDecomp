// =============================================================================
// BEAM RENDERER SUPPORT — implementation
// =============================================================================
//
// The globals as src/globals defines them, whose files pull in most of the game.
// g_CDemonRendererPtr2 is shadow_globals_support.cpp's.

#include "beam_renderer_support.h"

#include "renderer/trigl_device.h"
#include "renderer/trigl_exports.h"
#include "renderer/trigl_gl.h"

#include <algorithm>

CGame *g_CGamePtr = nullptr;
SLightGlowTable g_LightGlow = {};
int g_UseDirect3D = 0;
int g_PerspectiveReciprocal = 0;

namespace beam_support {

std::vector<Drawn> drawn;
CVector3f camera = {};
int renderer_ready = 1;
int layer = 0;
float reach = 0.0f;
int blend_mode = 0;
int transforms = 0;
const SMRGLTextureBasic *texture = nullptr;

namespace {

CGame game = {};
CDemonRenderer renderer = {};
std::array<SRenderVertex, 4> vertices = {};
CVector3f centre = {};

} // namespace

void reset() {
    drawn.clear();
    camera = {};
    renderer_ready = 1;
    layer = 0;
    reach = 0.0f;
    blend_mode = 0;
    transforms = 0;
    texture = nullptr;
    game.halo_mode = 2;
    renderer.vertex_buffer_ptr = vertices.data();
    g_CGamePtr = &game;
    g_CDemonRendererPtr2 = &renderer;
    g_UseDirect3D = 1;
    g_PerspectiveReciprocal = 0;
}

} // namespace beam_support

int nocturne_trigl_gl_ready(void) {
    return beam_support::renderer_ready;
}

void nocturne_trigl_device_set_layer(int layer, float reach) {
    beam_support::layer = layer;
    beam_support::reach = reach;
}

// Depth as deep as the distance, so that a test reads the distance back.
extern "C" float nocturne_trigl_depth_between(float, float further) {
    return further;
}

CVector3f *__cdecl engine_drender_cpp_CDemonRenderer_getCameraOriginWorld_FUN_0048c780(
    CDemonRenderer *, CVector3f *output) {
    *output = beam_support::camera;
    return output;
}

CVector3f *__cdecl engine_drender_cpp_CDemonRenderer_getCameraRotationRadians_FUN_0048c800(
    CDemonRenderer *, CVector3f *output) {
    *output = {};
    return output;
}

void __cdecl engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0048c450(
    CDemonRenderer *, CVector3f *world_position) {
    beam_support::centre = *world_position;
}

void __cdecl engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0048c4f0(CDemonRenderer *,
                                                                                 CVector3f *,
                                                                                 CVector3f *) {
    beam_support::transforms++;
}

void __cdecl engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0048c640(CDemonRenderer *) {
    beam_support::transforms--;
}

void __cdecl engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0048ca50(CDemonRenderer *,
                                                                         int blend_mode) {
    beam_support::blend_mode = blend_mode;
}

void __cdecl engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0048db80(
    CDemonRenderer *, SMRGLTextureBasic *texture) {
    beam_support::texture = texture;
}

void __cdecl engine_special_cpp_transformAndProjectPoint_FUN_005b575c(SProjectedVertex *output,
                                                                      CVector3i *input) {
    output->transformed_x = input->x;
    output->transformed_y = input->y;
    output->transformed_z = input->z;
}

void __cdecl engine_drender_cpp_CDemonRenderer_renderVertexAlphaDirect_FUN_0048bad0(
    CDemonRenderer *this_ptr, SMRGLHeaderPrimitive *prim) {
    using namespace beam_support;
    const SMRGLPrimitiveQuadIndex *quad = (const SMRGLPrimitiveQuadIndex *)prim;
    Drawn picture = {centre, layer, reach, beam_support::blend_mode, {}};
    for (size_t i = 0; i < picture.corners.size(); i++)
        picture.corners[i] = this_ptr->vertex_buffer_ptr[quad->vertices[i]];
    drawn.push_back(picture);
}
