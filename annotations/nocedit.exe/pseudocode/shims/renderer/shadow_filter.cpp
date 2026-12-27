// =============================================================================
// SHADOW FILTER — implementation
// =============================================================================
//
// See shadow_filter.h, and NOCTURNE_AUTHENTIC_SHADOW_FILTER in
// config/shim_config_authentic.h.

#include "renderer/shadow_filter.h"

#include "net/rng.h"
#include "nocturne.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdlib>

namespace {

// A whole share, and a texel in the points' 16.16.
const int kWhole = 256;
const float kTexel = 65536.0f;

// The game's own tolerance, and the most a slope adds to it: 0.5 and 3 feet.
const float kTolerance = 128.0f;
const float kMaxSlope = 768.0f;

// The cosine of the light's angle to the surface that lights it in full.
const float kFullCosine = 0.1f;

// Normals come from bytes, so one this short was never written.
const float kNoNormal = 0.5f;

// A surface as the light sees it. Over a plane 1 / depth is linear across the
// shadow map: `x` and `y` are its change a texel along, as a share of its
// value at the point.
struct Surface {
    float x = 0.0f;
    float y = 0.0f;
    float cosine = 1.0f;
};

// The light's axis `column` over the squared length its projection scales it
// by, along `normal`.
float along(const CVector3f &normal, float x, float y, float z) {
    const float squared = x * x + y * y + z * z;
    return (normal.x * x + normal.y * y + normal.z * z) * kTexel / squared;
}

Surface surface_at(const CDemonLight *light, const CVector3i *point, const CVector3f *normal) {
    Surface surface;
    if (normal == nullptr)
        return surface;
    const float length =
        sqrtf(normal->x * normal->x + normal->y * normal->y + normal->z * normal->z);
    if (length < kNoNormal)
        return surface;
    const CVector3i *m = light->base.source_matrix.m;
    const float x = along(*normal, (float)m[0].x, (float)m[1].x, (float)m[2].x);
    const float y = along(*normal, (float)m[0].y, (float)m[1].y, (float)m[2].y);
    const float z = along(*normal, (float)m[0].z, (float)m[1].z, (float)m[2].z);

    // The point's ray, at a depth of 1.
    const SProjectionParams &projection = light->base.cached_projection;
    const float half_width = (float)projection.half_width_fixed;
    const float half_height = (float)projection.neg_half_height_fixed;
    const float ray_x = (float)(point->x - projection.center_x_fixed) / half_width;
    const float ray_y = (float)(point->y - projection.center_y_fixed) / half_height;
    const float facing = x * ray_x + y * ray_y + z;
    surface.cosine = facing / (length * sqrtf(ray_x * ray_x + ray_y * ray_y + 1.0f));
    if (surface.cosine > 0.0f) {
        surface.x = x * kTexel / (half_width * facing);
        surface.y = y * kTexel / (half_height * facing);
    }
    return surface;
}

// How much nearer than the point its surface comes, `x` and `y` texels away.
float nearer(const Surface &surface, float depth, float x, float y) {
    const float rise = surface.x * x + surface.y * y;
    return rise <= 0.0f ? 0.0f : std::min(depth * rise / (1.0f + rise), kMaxSlope);
}

// The display's pixels are kept 320 a row.
const int kDisplayColumns = 320;

// Which of the beam's levels falls on the point.
int beam_texel(const CDemonLight *light, const CVector3i &point) {
    const int mask = (int)light->texture_coord_mask;
    const int row = (point.y >> light->shadow_y_shift) & mask;
    return (row << light->texture_row_shift) + ((point.x >> light->shadow_x_shift) & mask);
}

// Wraps, as the game's does.
void add_light(int y, int x, int level) {
    char &light = g_CoronaBlurOutputBuffer[y][x];
    light = (char)(light + level);
}

} // namespace

extern "C" int nocturne_shadow_beam_share(const CDemonLight *light, const CVector3i *point,
                                          const CVector3f *normal, int max_depth) {
    const Surface surface = surface_at(light, point, normal);
    if (surface.cosine <= 0.0f)
        return 0;
    const float depth = (float)point->z;
    const float within =
        nearer(surface, depth, copysignf(0.5f, surface.x), copysignf(0.5f, surface.y));

    // A square two texels wide round the point: the share of each of the nine
    // texels under it.
    const int column = point->x >> 16;
    const int row = point->y >> 16;
    const float x = (float)(point->x & 0xffff) / kTexel;
    const float y = (float)(point->y & 0xffff) / kTexel;
    const std::array<float, 3> across = {1.0f - x, 1.0f, x};
    const std::array<float, 3> down = {1.0f - y, 1.0f, y};
    float lit = 0.0f;
    float whole = 0.0f;
    for (int i = 0; i < 3; i++) {
        const int texel_y = row + i - 1;
        if (texel_y < 0 || texel_y >= light->shadow_map_height)
            continue;
        const ushort *texels =
            light->shadow_depth_buffer + (ptrdiff_t)texel_y * light->shadow_map_width;
        for (int j = 0; j < 3; j++) {
            const int texel_x = column + j - 1;
            if (texel_x < 0 || texel_x >= light->shadow_map_width)
                continue;
            const float share = across[(size_t)j] * down[(size_t)i];
            whole += share;
            const int drawn = texels[texel_x];
            if (drawn >= max_depth)
                continue;
            const float surface_depth =
                depth - nearer(surface, depth, (float)j - 0.5f - x, (float)i - 0.5f - y);
            if (surface_depth < (float)drawn + kTolerance + within)
                lit += share;
        }
    }
    const float facing = std::min(surface.cosine / kFullCosine, 1.0f);
    return (int)((float)kWhole * facing * lit / whole);
}

extern "C" int nocturne_shadow_slope(const CDemonLight *light, const CVector3i *point,
                                     const CVector3f *normal) {
    const Surface surface = surface_at(light, point, normal);
    return (int)nearer(surface, (float)point->z, copysignf(1.5f, surface.x),
                       copysignf(1.5f, surface.y));
}

extern "C" int nocturne_shadow_set_light(const CDemonLight *light, const ushort *texel, uint depth,
                                         int level) {
    const int width = light->shadow_map_width;
    const int at = (int)(texel - light->shadow_depth_buffer);
    const int column = at % width;
    const int row = at / width;
    const int left = std::max(column - 1, 0);
    const int right = std::min(column + 1, width - 1);
    const int top = std::max(row - 1, 0);
    const int bottom = std::min(row + 1, light->shadow_map_height - 1);
    int lit = 0;
    for (int y = top; y <= bottom; y++) {
        const ushort *texels = light->shadow_depth_buffer + (ptrdiff_t)y * width;
        for (int x = left; x <= right; x++)
            lit += (int)(depth <= texels[x]);
    }
    return level * lit / ((right - left + 1) * (bottom - top + 1));
}

extern "C" void nocturne_shadow_render_beam(const CDemonCamera *camera, CDemonLight *light) {
    // Through a mirror the light's view is the mirror's, which the normals are
    // not in: a surface is lit by the way the light points, as shipped.
    const bool mirrored =
        engine_drender_cpp_CDemonRenderer_getAlphaMask_FUN_0048ce00(g_CDemonRendererPtr2) != 0;
    const CVector3f *axes = light->base.base.rotation_matrix.m;

    // For the light's volumetric shafts.
    for (int &dither : g_DitherPatternTable) {
#if NOCTURNE_AUTHENTIC_RNG
        dither = rand() & 0xff;
#else
        dither = (int)(nocturne_rng_fx() & 0xff);
#endif
    }
    for (int y = 0; y < camera->display_height; y++) {
        g_CoronaLeftExtent[y] = camera->display_width;
        g_CoronaRightExtent[y] = 0;
    }
    core_dlight_cpp_CDemonLight_renderCoronaGeometry_FUN_004736c0(light);

    const float reach = light->base.max_distance * 256.0f;
    const int max_depth = (int)ROUND(reach);
    const int depth_shift = (int)ROUND((float)log((double)reach) / (float)log(2.0)) - 1;
    const int downscale = g_CameraDownscaleIterations.bytes[0] & 0x1f;
    for (int y = 0; y < camera->display_height; y++) {
        const uint *drawn = g_ZBufferScanlineArray[y << downscale];
        // A row the beam misses has its left at the display's width, its right at 0.
        for (int x = g_CoronaLeftExtent[y]; x < g_CoronaRightExtent[y]; x++) {
            if (drawn[x << downscale] >= (uint)g_CoronaDepthBuffer[y][x])
                continue;
            const CVector3f *normal = &g_PrecomputedSurfaceNormals[y][x];
            if (mirrored) {
                if (normal->z * axes[2].z + normal->x * axes[0].z + normal->y * axes[1].z < 0.0f)
                    continue;
                normal = nullptr;
            }
            CVector3i point;
            core_dcamera_cpp_CDemonCamera_worldToScreenWithFrustumCull_FUN_0044d7d0(
                &light->base, &g_TempWorldPositions[y][x], &point);
            if (point.z < 1 || point.z >= max_depth)
                continue;
            const int beam = light->precomputed_lighting_textures[beam_texel(light, point)];
            const int level = ((max_depth - point.z) * beam) >> depth_shift;
            const int share = nocturne_shadow_beam_share(light, &point, normal, max_depth);
            add_light(y, x, level * share / kWhole);
        }
    }
    g_BackdropSaveActive = 1;
}

extern "C" void nocturne_shadow_add_set_light(const CDemonCamera *camera,
                                              const CDemonLight *light) {
    for (int y = 0; y < camera->display_height; y++) {
        for (int x = light->left_extent[y]; x <= light->right_extent[y]; x++) {
            const int at = y * kDisplayColumns + x;
            const int depth = light->corona_visibility_buffers[at];
            if (depth == 0)
                continue;
            const int beam =
                light->precomputed_lighting_textures[light->corona_lightmap_indices[at]];
            add_light(y, x,
                      nocturne_shadow_set_light(light, light->corona_depth_buffer[at], (uint)depth,
                                                beam));
        }
    }
}

extern "C" void nocturne_shadow_allow_for_slopes(const CDemonCamera *camera, CDemonLight *light) {
    for (int y = 0; y < camera->display_height; y++) {
        for (int x = light->left_extent[y]; x <= light->right_extent[y]; x++) {
            const int at = y * kDisplayColumns + x;
            int &depth = light->corona_visibility_buffers[at];
            // 0 marks a pixel the light does not reach, and one nearer the
            // light than the game's tolerance is under it.
            if (depth <= 0)
                continue;
            CVector3i point;
            core_dcamera_cpp_CDemonCamera_worldToScreenWithFrustumCull_FUN_0044d7d0(
                &light->base, &g_PrecomputedWorldPositions[at], &point);
            const int slope =
                nocturne_shadow_slope(light, &point, &g_PrecomputedSurfaceNormals[y][x]);
            depth = std::max(depth - slope, 1);
        }
    }
}
