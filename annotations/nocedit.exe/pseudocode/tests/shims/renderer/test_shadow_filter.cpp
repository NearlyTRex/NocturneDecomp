// =============================================================================
// SHADOW FILTER — a grazed floor stays lit, and what stands on it still shades it
// =============================================================================

#include "nocturne.h"
#include "nocturne_test.h"
#include "renderer/shadow_filter.h"
#include "shadow_globals_support.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

namespace {

const int kSize = 256;
const float kFixed = 65536.0f;
const int kMaxDepth = 60 * 256;
const float kLens = 1.25f; // a set light's: 77 degrees across

const CVector3f kFloor = {0.0f, -1.0f, 0.0f}; // into the ground, as the backdrop's are

// A light four feet above a floor, pointing along it and a little down, its
// shadow map drawn a texel at a time. A wall `wall` feet away, to its left
// half, stands as high as the light.
struct Scene {
    std::unique_ptr<CDemonLight> light{new CDemonLight()};
    std::vector<ushort> map = std::vector<ushort>((size_t)kSize * kSize);
    CVector3f forward;
    CVector3f up;

    explicit Scene(float pitch = 0.15f, float wall = 0.0f)
        : forward{0.0f, -sinf(pitch), cosf(pitch)}, up{0.0f, cosf(pitch), sinf(pitch)} {
        light->shadow_map_width = kSize;
        light->shadow_map_height = kSize;
        light->shadow_depth_buffer = map.data();
        // The renderer scales the first two axes by the lens.
        CVector3i *m = light->base.source_matrix.m;
        m[0] = {(int)(kLens * kFixed), 0, 0};
        m[1] = {0, (int)(up.y * kLens * kFixed), (int)(forward.y * kFixed)};
        m[2] = {0, (int)(up.z * kLens * kFixed), (int)(forward.z * kFixed)};
        SProjectionParams &projection = light->base.cached_projection;
        projection.half_width_fixed = 128 * 0x10000;
        projection.neg_half_height_fixed = -128 * 0x10000;
        projection.center_x_fixed = 128 * 0x10000;
        projection.center_y_fixed = 128 * 0x10000;
        for (int y = 0; y < kSize; y++) {
            for (int x = 0; x < kSize; x++) {
                const float across = ((float)x + 0.5f - 128.0f) / 128.0f / kLens;
                const float over = -((float)y + 0.5f - 128.0f) / 128.0f / kLens;
                const float ray_y = forward.y + over * up.y;
                const float ray_z = forward.z + over * up.z;
                float depth = ray_y < 0.0f ? -4.0f / ray_y : 1.0e6f;
                if (wall > 0.0f && across < 0.0f && ray_y < 0.0f)
                    depth = std::min(depth, wall / ray_z);
                map[(size_t)y * kSize + (size_t)x] = (ushort)std::min(depth * 256.0f, 65535.0f);
            }
        }
    }

    // The floor `x` feet across and `z` along, as the light sees it.
    CVector3i floor_at(float x, float z) const {
        const float depth = -4.0f * forward.y + z * forward.z;
        const float over = -4.0f * up.y + z * up.z;
        return {(int)((128.0f + 128.0f * kLens * x / depth) * kFixed),
                (int)((128.0f - 128.0f * kLens * over / depth) * kFixed), (int)(depth * 256.0f)};
    }

    int share(float x, float z, const CVector3f *normal = &kFloor) const {
        const CVector3i point = floor_at(x, z);
        return nocturne_shadow_beam_share(light.get(), &point, normal, kMaxDepth);
    }

    // The game's own test: one texel, half a foot of tolerance.
    bool lit_as_shipped(float x, float z) const {
        const CVector3i point = floor_at(x, z);
        return point.z < map[(size_t)(point.y >> 16) * kSize + (size_t)(point.x >> 16)] + 0x80;
    }

    // Whether a set light at the same place lights the floor, of a level of 90.
    int set_light(float x, float z) const {
        const CVector3i point = floor_at(x, z);
        const int depth = point.z - 0x80 - nocturne_shadow_slope(light.get(), &point, &kFloor);
        const ushort *texel = &map[(size_t)(point.y >> 16) * kSize + (size_t)(point.x >> 16)];
        return nocturne_shadow_set_light(light.get(), texel, (uint)depth, 90);
    }
};

} // namespace

// Along a floor the light grazes, the game's test fails in stripes; the
// filter lights it without a break, and a set light with it.
NOCTURNE_TEST(a_grazed_floor_does_not_shade_itself) {
    const Scene scene;
    int stripes = 0;
    int darkest = 256;
    int darkest_set = 90;
    int brightest_step = 0;
    int last = scene.share(1.0f, 10.0f);
    for (float z = 10.0f; z < 36.0f; z += 0.05f) {
        stripes += (int)!scene.lit_as_shipped(1.0f, z);
        const int share = scene.share(1.0f, z);
        darkest = std::min(darkest, share);
        brightest_step = std::max(brightest_step, std::abs(share - last));
        last = share;
        darkest_set = std::min(darkest_set, scene.set_light(1.0f, z));
    }
    CHECK_AT(stripes > 20, std::to_string(stripes));
    CHECK_AT(darkest > 245, std::to_string(darkest));
    CHECK_AT(brightest_step < 12, std::to_string(brightest_step));
    CHECK_EQ(darkest_set, 90);
}

// What stands on the floor shades it as before, and the edge is a slope from
// lit to dark instead of a step.
NOCTURNE_TEST(a_wall_shades_the_floor_behind_it_softly) {
    const Scene scene(0.3f, 10.0f);
    CHECK_EQ(scene.share(-2.0f, 16.0f), 0);
    CHECK_EQ(scene.set_light(-2.0f, 16.0f), 0);
    CHECK_EQ(scene.share(2.0f, 16.0f), 256);
    CHECK_EQ(scene.set_light(2.0f, 16.0f), 90);
    int between = 0;
    int last = 0;
    for (float x = -0.2f; x < 0.2f; x += 0.01f) {
        const int share = scene.share(x, 16.0f);
        CHECK_AT(share >= last, std::to_string(x));
        between += (int)(share > 0 && share < 256);
        last = share;
    }
    CHECK_AT(between > 4, std::to_string(between));
    const int edge = scene.set_light(0.0f, 16.0f);
    CHECK_AT(edge > 0 && edge < 90, std::to_string(edge));
}

// The light fades out as it comes to graze a surface, and a surface facing
// away from it has none. Which way the light points is no matter.
NOCTURNE_TEST(a_surface_is_lit_by_how_it_faces_the_light) {
    for (float pitch : {0.15f, -0.05f}) {
        const Scene scene(pitch);
        CHECK_EQ_AT(scene.share(0.0f, 20.0f), 256, std::to_string(pitch));
    }
    const Scene scene;
    const CVector3f away = {0.0f, 1.0f, 0.0f};
    CHECK_EQ(scene.share(0.0f, 20.0f, &away), 0);
    // The light comes down at four in twenty: a surface leaning off it by
    // nearly that much is lit in part.
    const float lean = atanf(4.0f / 20.0f) - 0.05f;
    const CVector3f grazed = {0.0f, -cosf(lean), -sinf(lean)};
    const int share = scene.share(0.0f, 20.0f, &grazed);
    CHECK_AT(share > 100 && share < 156, std::to_string(share));
}

// With no normal, or one that was never written, the tolerance is the game's.
NOCTURNE_TEST(without_a_normal_the_tolerance_is_the_games) {
    const Scene scene;
    const CVector3f none = {0.0f, 0.0f, 0.0f};
    CHECK_EQ(scene.share(0.0f, 9.0f, nullptr), 256);
    CHECK_EQ(scene.share(0.0f, 9.0f, &none), 256);
    const CVector3i point = scene.floor_at(0.0f, 30.0f);
    CHECK_EQ(nocturne_shadow_slope(scene.light.get(), &point, &none), 0);
    CHECK(nocturne_shadow_slope(scene.light.get(), &point, &kFloor) > 0x80);
}

// At the map's edge the texels past it count for nothing, and one with
// nothing drawn in it is dark to a beam.
NOCTURNE_TEST(the_maps_edges_and_empty_texels) {
    Scene scene;
    std::fill(scene.map.begin(), scene.map.end(), (ushort)(20 * 256));
    const CDemonLight *light = scene.light.get();
    for (int at : {0x100, kSize * 0x10000 - 0x100}) {
        const CVector3i corner = {at, at, 10 * 256};
        CHECK_EQ_AT(nocturne_shadow_beam_share(light, &corner, nullptr, kMaxDepth), 256,
                    std::to_string(at));
    }
    CHECK_EQ(nocturne_shadow_set_light(light, scene.map.data(), 10 * 256, 90), 90);
    CHECK_EQ(nocturne_shadow_set_light(light, &scene.map.back(), 10 * 256, 90), 90);
    CHECK_EQ(nocturne_shadow_set_light(light, &scene.map.back(), 30 * 256, 90), 0);
    const CVector3i middle = {0x800000, 0x800000, 10 * 256};
    CHECK_EQ(nocturne_shadow_beam_share(light, &middle, nullptr, 20 * 256), 0);
}

// -----------------------------------------------------------------------------
// The hooks: a display two rows high, and a light looking straight at it whose
// map is 20 feet deep everywhere, its beam a level of 64 in every texel.
// -----------------------------------------------------------------------------

namespace {

const int kRow = 1;
const int kNear = 10 * 256;
const CVector3f kFacing = {0.0f, 0.0f, 1.0f};
const CVector3f kBackwards = {0.0f, 0.0f, -1.0f};

struct Display {
    Scene scene{0.0f};
    CDemonLight *light = scene.light.get();
    std::unique_ptr<CDemonCamera> camera{new CDemonCamera()};
    std::vector<uchar> beam = std::vector<uchar>(64 * 64, 64);
    std::vector<uint> drawn = std::vector<uint>(640, 1);
    std::vector<int> depths = std::vector<int>(2 * 320);
    std::vector<ushort *> texels = std::vector<ushort *>(2 * 320);
    std::vector<int> levels = std::vector<int>(2 * 320);

    Display() {
        shadow_support::reset();
        std::fill(scene.map.begin(), scene.map.end(), (ushort)(20 * 256));
        camera->display_width = 320;
        camera->display_height = 2;
        light->base.max_distance = 64.0f;
        light->base.base.rotation_matrix.m[2].z = 1.0f;
        light->precomputed_lighting_textures = beam.data();
        light->texture_coord_mask = 63;
        light->texture_row_shift = 6;
        light->shadow_x_shift = 18;
        light->shadow_y_shift = 18;
        light->corona_visibility_buffers = depths.data();
        light->corona_depth_buffer = texels.data();
        light->corona_lightmap_indices = levels.data();
        // Rows of 640 behind a display of 320.
        g_CameraDownscaleIterations.bytes[0] = 1;
        for (int row = 0; row < 2; row++) {
            g_ZBufferScanlineArray[row * 2] = drawn.data();
            light->left_extent[row] = 999;
            light->right_extent[row] = 0;
        }
        shadow_support::beam_row = kRow;
        shadow_support::beam_left = 10;
        shadow_support::beam_right = 20;
        shadow_support::beam_depth = 2;
        for (int x = 0; x < 320; x++)
            place(x, kNear, kFacing);
    }

    // The pixel at the middle of the light's view, so deep in it.
    void place(int x, int depth, const CVector3f &normal) {
        g_TempWorldPositions[kRow][x] = {0x800000, 0x800000, depth};
        g_PrecomputedWorldPositions[kRow * 320 + x] = {0x800000, 0x800000, depth};
        g_PrecomputedSurfaceNormals[kRow][x] = normal;
    }

    static int lit(int x) {
        return (uchar)g_CoronaBlurOutputBuffer[kRow][x];
    }
};

} // namespace

// Reach 64 feet is 0x4000 in depth: the beam is 64 * (0x4000 - 0xa00) >> 13.
NOCTURNE_TEST(the_beam_lights_what_it_is_drawn_over) {
    Display display;
    display.drawn[12 * 2] = 2;                 // something nearer than the beam
    display.place(13, 0, kFacing);             // out of the light's view
    display.place(14, 0x4000, kFacing);        // past its reach
    display.place(15, 30 * 256, kFacing);      // behind its shadow map
    display.place(16, kNear, kBackwards);      // facing away
    g_CoronaBlurOutputBuffer[kRow][17] = '\3'; // lit already
    nocturne_shadow_render_beam(display.camera.get(), display.light);
    const int level = (64 * (0x4000 - kNear)) >> 13;
    CHECK_EQ(shadow_support::beams_drawn, 1);
    CHECK_EQ(Display::lit(9), 0);
    CHECK_EQ(Display::lit(10), level);
    CHECK_EQ(Display::lit(11), level);
    for (int x : {12, 13, 14, 15, 16})
        CHECK_EQ_AT(Display::lit(x), 0, std::to_string(x));
    CHECK_EQ(Display::lit(17), level + 3);
    CHECK_EQ(Display::lit(19), level);
    CHECK_EQ(Display::lit(20), 0);
    // The row the beam missed has nothing in it.
    CHECK_EQ(g_CoronaLeftExtent[0], 320);
    CHECK_EQ(g_CoronaRightExtent[0], 0);
    CHECK_EQ((int)g_CoronaBlurOutputBuffer[0][10], 0);
    // What the shafts and the fog go by.
    CHECK_EQ(g_DitherPatternTable[0], 0x34);
    CHECK_EQ(g_DitherPatternTable[255], 0x34);
    CHECK_EQ(g_BackdropSaveActive, 1);
}

// The normals are not in a mirror's view: a surface is lit in full by the way
// the light points, however the light grazes it.
NOCTURNE_TEST(through_a_mirror_a_surface_is_lit_as_shipped) {
    Display display;
    const CVector3f grazed = {1.0f, 0.0f, 0.01f};
    display.place(11, kNear, grazed);
    display.place(12, kNear, kBackwards);
    nocturne_shadow_render_beam(display.camera.get(), display.light);
    CHECK(Display::lit(11) < Display::lit(10));
    shadow_support::reset();
    display = Display();
    display.place(11, kNear, grazed);
    display.place(12, kNear, kBackwards);
    shadow_support::alpha_mask = 0xff;
    nocturne_shadow_render_beam(display.camera.get(), display.light);
    CHECK(Display::lit(10) > 0);
    CHECK_EQ(Display::lit(11), Display::lit(10));
    CHECK_EQ(Display::lit(12), 0);
}

// A set light's level goes on each pixel found in it, by its share of the map,
// and a pixel's own slope comes off its depth first.
NOCTURNE_TEST(a_set_light_is_added_where_it_was_found) {
    Display display;
    CDemonLight *light = display.light;
    light->left_extent[kRow] = 10;
    light->right_extent[kRow] = 14;
    const CVector3f sloping = {0.7f, 0.0f, 0.7f};
    display.place(11, kNear, sloping);
    display.place(14, 1, sloping);
    for (int x = 10; x < 16; x++) {
        display.depths[(size_t)(320 + x)] = kNear - 0x80;
        display.texels[(size_t)(320 + x)] = &display.scene.map[128 * 256 + 128];
    }
    display.depths[320 + 12] = 0;        // not reached
    display.depths[320 + 13] = 30 * 256; // behind the map
    display.depths[320 + 14] = 1;        // its slope is all of its depth
    display.place(13, 30 * 256, kFacing);
    nocturne_shadow_allow_for_slopes(display.camera.get(), light);
    CHECK_EQ(display.depths[320 + 10], kNear - 0x80);
    CHECK(display.depths[320 + 11] < kNear - 0x80);
    CHECK_EQ(display.depths[320 + 12], 0);
    CHECK_EQ(display.depths[320 + 13], 30 * 256);
    CHECK_EQ(display.depths[320 + 14], 1);
    nocturne_shadow_add_set_light(display.camera.get(), light);
    CHECK_EQ(Display::lit(9), 0);
    CHECK_EQ(Display::lit(10), 64);
    CHECK_EQ(Display::lit(11), 64);
    CHECK_EQ(Display::lit(12), 0);
    CHECK_EQ(Display::lit(13), 0);
    CHECK_EQ(Display::lit(14), 64);
    CHECK_EQ(Display::lit(15), 0);
}

NOCTURNE_TEST_MAIN()
