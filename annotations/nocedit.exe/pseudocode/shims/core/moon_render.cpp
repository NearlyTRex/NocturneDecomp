// =============================================================================
// MOON RENDER — implementation
// =============================================================================
//
// See moon_render.h. CMoon::render's keep is the shipped routine this follows.

#include "core/moon_render.h"

#include "core/front_end_layout.h"
#include "core/menu_screen.h"
#include "core/screen_sprites.h"
#include "nocturne.h"

#include <cmath>
#include <vector>

#if !NOCTURNE_AUTHENTIC_MENU

namespace {

const float kFieldOfView = 112.0f;
const float kMoonSwing = 48.0f;
const float kMoonDepth = 72.0f;
const int kMoonLight = 37000;
const int kMoonAmbient = 0x280;
const int kMoonFlatScale = 0x10000;
const int kMoonRenderFlags = 0x205;
const int kBatLight = 0x4844;
const int kBatAmbient = 0x2000;
const int kBatCount = 30;
const float kBatYawOffset = 1.570796f;
const int kAnimationFrames = 30;
const int kAnimationAlpha = 48000;
const int kTrueColourBits = 0x20;
const uint kTexelMask = 0xff;
const uint kCloudSide = 0x100;
const size_t kCloudColours = 64;
const uint kOpaque = 0xff000000;

// The cloud texture is 256 by 256, read at (u, v) as u * 0x100 + v. A layout
// pixel's u and v at one layer's scale, which halves it per step, scrolled and
// wrapped: the texel's top six bits pick one of the palette's first 64 colours.
uint texel_row(uint layout_x, uint shift, int scroll_x) {
    return (((layout_x >> shift) + (uint)scroll_x) & kTexelMask) * 0x100;
}
uint texel_column(uint layout_y, uint shift, int scroll_y) {
    return ((layout_y >> shift) + (uint)scroll_y) & kTexelMask;
}

// PADDUSB: each byte added, held at 0xff; the low seven bits of each added
// apart so no carry crosses into the next byte.
uint add_saturating(uint a, uint b) {
    const uint kLow = 0x7f7f7f7fu;
    const uint kHigh = 0x80808080u;
    const uint low = (a & kLow) + (b & kLow);
    const uint either_high = (a ^ b) & kHigh;
    const uint overflow = (a & b & kHigh) | (either_high & low);
    return (low ^ either_high) | ((overflow >> 7) * 0xff);
}

void add_row(uint *row, const uint *added, int width) {
    for (int x = 0; x < width; x++)
        row[x] = add_saturating(row[x], added[x]);
}

void render_moon(CMoon *moon, float field_of_view) {
    CVector3f position;
    engine_drender_cpp_CDemonRenderer_setCameraOriginFromScaledPoint_FUN_0048c150(
        g_CDemonRendererPtr2, &g_ZeroVector.f);
    engine_drender_cpp_CDemonRenderer_setProjectionScale_FUN_0048c650(g_CDemonRendererPtr2,
                                                                      field_of_view);
    engine_drender_cpp_CDemonRenderer_setupSceneRendering_FUN_0048c1d0(g_CDemonRendererPtr2,
                                                                       &g_ZeroVector.f);
    position.x = (moon->rotation_phase - 0.5f) * kMoonSwing;
    position.y = kMoonSwing * (moon->rotation_phase - 0.5f);
    position.z = kMoonDepth;
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0048c450(g_CDemonRendererPtr2,
                                                                               &position);
    CDemonSet *set = g_CDemonSetPtr;
    set->rendering_mode = 1;
    set->light_direction.x = -kMoonLight;
    set->light_direction.y = -kMoonLight;
    set->light_direction.z = kMoonLight;
    set->ambient_base_quick = kMoonAmbient;
    core_set_cpp_CDemonSet_setFlatColor_FUN_00570ca0(set, kMoonFlatScale, kMoonFlatScale,
                                                     kMoonFlatScale);
    core_dmodel_cpp_CKeyFramedModel_prepareForRender_FUN_00477850(
        &moon->moon, 0, (CKeyFramedModelInstance *)0, kMoonRenderFlags);
}

void render_bat(const SBat &bat) {
    CVector3f position;
    CVector3f euler;
    core_course_cpp_CCourse_evaluate_FUN_00442710(g_MoonBatCourses + bat.course_index,
                                                  bat.course_position, &position, &euler);
    position.x = position.x + bat.random_offset.x;
    position.y = position.y + bat.random_offset.y;
    position.z = position.z + bat.random_offset.z;
    euler.y = euler.y + kBatYawOffset;
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0048c450(g_CDemonRendererPtr2,
                                                                               &position);
    engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0048c4f0(g_CDemonRendererPtr2,
                                                                        &euler, (CVector3f *)0);
    core_dmodel_cpp_CKeyFramedModel_prepareForRender_FUN_00477850(
        &g_MoonBatModel, (int)ROUND(ROUND(bat.animation_frame)), (CKeyFramedModelInstance *)0, -1);
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0048c640(g_CDemonRendererPtr2);
}

// Each bat's place on its course sets the ambient level the next is lit by:
// brightest at the ends, darkest halfway.
void render_bats() {
    CDemonSet *set = g_CDemonSetPtr;
    set->light_direction.x = -kBatLight;
    set->light_direction.y = -kBatLight;
    set->light_direction.z = kBatLight;
    set->ambient_base_quick = kBatAmbient;
    if (g_MoonBatsEnabled == 0)
        return;
    for (int i = 0; i < kBatCount; i++) {
        const SBat &bat = g_MoonBats[i];
        if (bat.course_position < 0.0f)
            continue;
        const int length = g_MoonBatCourses[bat.course_index].len;
#if !NOCTURNE_AUTHENTIC_MENU_BAT_WRAP
        if (bat.course_position <= (float)(length + -1))
#endif
            render_bat(bat);
        const float share = bat.course_position / (float)length;
        double ambient;
        if (0.5f <= share)
            ambient = ((double)share + -0.5) * 8192;
        else
            ambient = (double)8192.0f - (double)share * (double)16384.0f;
        g_CDemonSetPtr->ambient_base_quick = (int)ROUND(ROUND(ambient));
    }
}

// The cloud texture as the layers colour it, for the renderer; false where it
// cannot be had.
bool cloud_image(NocturneSpriteImage *image) {
    const size_t texels = (size_t)kCloudSide * kCloudSide;
    const uchar *raw = (const uchar *)g_MoonCloudTexture.raw;
    uint64_t key = nocturne_screen_key(raw, texels, 0);
    key = nocturne_screen_key(g_MoonCloudTexture.act, kCloudColours * sizeof(uint), key);
    if (nocturne_sprite_find(key, image) != 0)
        return true;
    std::vector<uint> pixels(texels);
    for (uint v = 0; v < kCloudSide; v++) {
        for (uint u = 0; u < kCloudSide; u++)
            pixels[v * kCloudSide + u] =
                g_MoonCloudTexture.act[raw[u * kCloudSide + v] >> 2] | kOpaque;
    }
    return nocturne_sprite_keep(key, kCloudSide, kCloudSide, pixels.data(), image) != 0;
}

// One layer, the texture repeated over the screen, `texel` screen pixels to
// each of its own.
void stamp_cloud_layer(const NocturneSpriteImage &clouds, float texel, int scroll_x, int scroll_y) {
    const float side = (float)kCloudSide * texel;
    const float left = -(float)((uint)scroll_x & kTexelMask) * texel;
    const float top = -(float)((uint)scroll_y & kTexelMask) * texel;
    const int across = (int)std::ceil(((float)g_WindowWidth - left) / side);
    const int down = (int)std::ceil(((float)g_WindowHeight - top) / side);
    for (int i = 0; i < across * down; i++) {
        const int column = i % across;
        const int row = i / across;
        const NocturneSprite sprite = {
            left + (float)column * side, top + (float)row * side, side, side, 0xffffffffu, 1, 0};
        nocturne_sprite_draw(&sprite, &clouds);
    }
}

// Two layers of the cloud texture added over the frame, the nearer at twice
// the scale of the farther, over the whole screen, each screen pixel taking
// the layout pixel under it.
void render_clouds(const NocturneLayout &layout) {
    engine_alphabit_cpp_CAlphaBitmap_initPalette_FUN_00410cf0(&g_MoonCloudTexture);
    if (g_BitsPerPixel != kTrueColourBits)
        return;
    const uchar *texels = (const uchar *)g_MoonCloudTexture.raw;
    const int scroll_x = g_MoonCloudScrollX >> 0x10;
    const int scroll_y = g_MoonCloudScrollY >> 0x10;
    NocturneSpriteImage image;
    if (nocturne_screen_on_target() != 0 && cloud_image(&image)) {
        stamp_cloud_layer(image, layout.scale * 2.0f, scroll_x, scroll_y);
        stamp_cloud_layer(image, layout.scale * 4.0f, scroll_x, scroll_y);
        return;
    }
    nocturne_screen_settle();
    // A column's texel rows in each layer, the same on every screen row.
    std::vector<uint> near_u((size_t)g_WindowWidth);
    std::vector<uint> far_u((size_t)g_WindowWidth);
    for (int x = 0; x < g_WindowWidth; x++) {
        const uint layout_x = (uint)((float)x / layout.scale);
        near_u[(size_t)x] = texel_row(layout_x, 1, scroll_x);
        far_u[(size_t)x] = texel_row(layout_x, 2, scroll_x);
    }
    // The two layers' sum along a row, worked out only where the texels under it
    // change, every two layout rows. Held at 0xff a byte, it adds to the frame
    // as the layers do one after the other.
    std::vector<uint> clouds((size_t)g_WindowWidth);
    uint summed_row = ~0u;
    for (int y = 0; y < g_WindowHeight; y++) {
        const uint layout_y = (uint)((float)y / layout.scale);
        if (layout_y >> 1 != summed_row) {
            summed_row = layout_y >> 1;
            const uchar *near_texels = texels + texel_column(layout_y, 1, scroll_y);
            const uchar *far_texels = texels + texel_column(layout_y, 2, scroll_y);
            for (size_t x = 0; x < clouds.size(); x++) {
                clouds[x] = add_saturating(g_Hardware32BitPalette[near_texels[near_u[x]] >> 2],
                                           g_Hardware32BitPalette[far_texels[far_u[x]] >> 2]);
            }
        }
        add_row((uint *)g_ScreenBufferArray[y], clouds.data(), g_WindowWidth);
    }
}

} // namespace

extern "C" void nocturne_moon_render(struct CMoon *moon) {
#if !NOCTURNE_AUTHENTIC_MENU_LIGHTING
    const CVector3i saved_light_direction = g_CDemonSetPtr->light_direction;
    const int saved_ambient_base = g_CDemonSetPtr->ambient_base_quick;
    const int saved_rendering_mode = g_CDemonSetPtr->rendering_mode;
    const int saved_flat_color_r = g_CDemonSetPtr->flat_color.r;
    const int saved_flat_color_g = g_CDemonSetPtr->flat_color.g;
    const int saved_flat_color_b = g_CDemonSetPtr->flat_color.b;
#endif
    sound_sndmain_cpp_processAudio_FUN_005abe20();
    engine_special_cpp_clearScreen_FUN_005b3e70();
    // The renderer clears its own depth as the scene begins.
    if (g_UseExternalRenderer == 0)
        engine_special_cpp_clearZBufferNative_FUN_005b3ed4();
    render_moon(moon, nocturne_menu_scene_begin(kFieldOfView));
    render_bats();
    g_CDemonSetPtr->rendering_mode = 0;
    nocturne_menu_scene_end();
    render_clouds(nocturne_layout());
    engine_3d_c_setBlendMode_FUN_00406dd0(1);
    int frame = (int)ROUND(ROUND(g_MoonAnimationTimer));
    if (frame >= kAnimationFrames)
        frame = 0;
    nocturne_layout_display(g_MoonAnimTextures + frame, 0, 0, kAnimationAlpha);
    engine_3d_c_setBlendMode_FUN_00406dd0(0);
#if !NOCTURNE_AUTHENTIC_MENU_LIGHTING
    g_CDemonSetPtr->light_direction = saved_light_direction;
    g_CDemonSetPtr->ambient_base_quick = saved_ambient_base;
    g_CDemonSetPtr->rendering_mode = saved_rendering_mode;
    core_set_cpp_CDemonSet_setFlatColor_FUN_00570ca0(g_CDemonSetPtr, saved_flat_color_r,
                                                     saved_flat_color_g, saved_flat_color_b);
#endif
}

#endif // !NOCTURNE_AUTHENTIC_MENU
