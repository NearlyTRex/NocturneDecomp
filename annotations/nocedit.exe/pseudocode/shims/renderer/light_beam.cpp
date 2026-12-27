// =============================================================================
// LIGHT BEAM — implementation
// =============================================================================
//
// See light_beam.h, and NOCTURNE_AUTHENTIC_LIGHT_BEAM in
// config/shim_config_authentic.h.

#include "renderer/light_beam.h"

#include "nocturne.h"
#include "renderer/trigl_device.h"
#include "renderer/trigl_exports.h"
#include "renderer/trigl_gl.h"

#include <cmath>

namespace {

// The game's layers, and how many are drawn for each.
const int kShippedLayers = 25;
const int kFiner = 3;
const int kLayers = kShippedLayers * kFiner;
// A shipped layer's alpha at the light, seen along the beam, of 0xffff. The
// renderer takes its top byte.
const float kLayerAlpha = 8192.0f;
const int kAlphaStep = 0x100;
// The focal length at which a cone is as wide each way as it is long.
const float kUnitFocalLength = 18.0f;
const float kToFixed = 256.0f;
// A layer fades out over the distance to the next one before the scenery it
// meets, so that no line shows where each of them ends, and this share of its
// radius more: seen from the side, they all end together.
const float kFadeOfRadius = 0.125f;
const int kWhite = 0xffff;
// The glow's corners, eight texels of 256 in from its edges.
const int kNearTexel = 0x8 << 16;
const int kFarTexel = 0xf8 << 16;

// How much of the beam the camera sees, 1 looking straight down it to 0 at twice
// its width and beyond, or from behind.
float share_seen(const CDemonLight &light) {
    CVector3f camera;
    engine_drender_cpp_CDemonRenderer_getCameraOriginWorld_FUN_0048c780(g_CDemonRendererPtr2,
                                                                        &camera);
    const CVector3f &position = light.base.base.position.f;
    const CVector3f *axes = light.base.base.rotation_matrix.m;
    const float x = camera.x - position.x;
    const float y = camera.y - position.y;
    const float z = camera.z - position.z;
    const float ahead = x * axes[0].z + y * axes[1].z + z * axes[2].z;
    if (ahead <= 0.0f)
        return 0.0f;
    const float across = x * axes[0].x + y * axes[1].x + z * axes[2].x;
    const float up = x * axes[0].y + y * axes[1].y + z * axes[2].y;
    const float width = 2.0f * ahead * kUnitFocalLength / light.base.base.focal_length;
    return 1.0f - (across * across + up * up) / (width * width);
}

void place_corner(int index, float x, float y, int alpha) {
    SRenderVertex &vertex = g_CDemonRendererPtr2->vertex_buffer_ptr[index];
    CVector3i point = {(int)ROUND(x * kToFixed), (int)ROUND(y * kToFixed), 0};
    engine_special_cpp_transformAndProjectPoint_FUN_005b575c(&vertex.projected_vertex, &point);
    vertex.r = kWhite;
    vertex.g = kWhite;
    vertex.b = kWhite;
    vertex.a = alpha;
    vertex.u = x > 0.0f ? kFarTexel : kNearTexel;
    vertex.v = y > 0.0f ? kFarTexel : kNearTexel;
}

// The glow as wide as the beam is at a layer, facing the camera.
void draw_layer(const CDemonLight &light, int layer, int alpha) {
    const float spacing = light.base.max_distance / (float)kLayers;
    const float distance = spacing * (float)layer;
    const CVector3f &position = light.base.base.position.f;
    const CVector3f *axes = light.base.base.rotation_matrix.m;
    CVector3f centre = {position.x + axes[0].z * distance, position.y + axes[1].z * distance,
                        position.z + axes[2].z * distance};
    CVector3f facing;
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0048c450(g_CDemonRendererPtr2,
                                                                               &centre);
    engine_drender_cpp_CDemonRenderer_getCameraRotationRadians_FUN_0048c800(g_CDemonRendererPtr2,
                                                                            &facing);
    engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0048c4f0(g_CDemonRendererPtr2,
                                                                        &facing, nullptr);
    const float radius = distance * kUnitFocalLength / light.base.base.focal_length;
    place_corner(0, radius, radius, alpha);
    place_corner(1, -radius, radius, alpha);
    place_corner(2, -radius, -radius, alpha);
    place_corner(3, radius, -radius, alpha);
    // Facing the camera, every corner is as deep as the first.
    const float eye_z =
        (float)g_CDemonRendererPtr2->vertex_buffer_ptr[0].projected_vertex.transformed_z;
    nocturne_trigl_device_set_layer(
        layer, nocturne_trigl_depth_between(eye_z, (spacing + radius * kFadeOfRadius) * kToFixed));
    SMRGLPrimitiveQuadIndex quad = {};
    quad.base.base.count = 4;
    for (int i = 0; i < 4; i++)
        quad.vertices[i] = i;
    engine_drender_cpp_CDemonRenderer_renderVertexAlphaDirect_FUN_0048bad0(g_CDemonRendererPtr2,
                                                                           &quad.base);
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0048c640(g_CDemonRendererPtr2);
}

} // namespace

extern "C" int nocturne_light_beam_render(const CDemonLight *light) {
    if (g_UseDirect3D == 0 || nocturne_trigl_gl_ready() == 0)
        return 0;
    // The beam is the high halo setting's, and none shows through solid fog.
    if (light->volumetric_enabled == 0 || g_CGamePtr->halo_mode != 2 ||
        g_PerspectiveReciprocal >= 0xffff)
        return 1;
    const float seen = share_seen(*light);
    if (seen <= 0.0f)
        return 1;

    engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0048ca50(g_CDemonRendererPtr2, 1);
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0048db80(g_CDemonRendererPtr2,
                                                                  &g_LightGlow.headlight);
    // What the whole steps drawn so far have left of the alpha: it goes on to
    // the next layer, so that the beam is as bright as its layers add up to.
    float owed = 0.0f;
    // The one at the light itself has no width.
    for (int layer = 1; layer < kLayers; layer++) {
        const float along = (float)layer / (float)kLayers;
        owed += kLayerAlpha / (float)kFiner * (1.0f - along) * seen;
        const int alpha = (int)owed / kAlphaStep * kAlphaStep;
        if (alpha == 0)
            continue;
        owed -= (float)alpha;
        draw_layer(*light, layer, alpha);
    }
    nocturne_trigl_device_set_layer(0, 0.0f);
    engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0048ca50(g_CDemonRendererPtr2, 0);
    return 1;
}
