// =============================================================================
// LIGHT BEAM — more layers than shipped, the same light
// =============================================================================

#include "beam_renderer_support.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "renderer/light_beam.h"

#include <cstddef>
#include <memory>

namespace {

using beam_support::Drawn;
using beam_support::drawn;

// The flashlight's reach and lens, at 10, 5, 0 and pointing along x.
std::unique_ptr<CDemonLight> flashlight() {
    std::unique_ptr<CDemonLight> light(new CDemonLight());
    light->volumetric_enabled = 1;
    light->base.max_distance = 32.0f;
    light->base.base.focal_length = 32.0f;
    light->base.base.position.f = {10.0f, 5.0f, 0.0f};
    CVector3f *axes = light->base.base.rotation_matrix.m;
    axes[0] = {0.0f, 0.0f, 1.0f};
    axes[1] = {0.0f, 1.0f, 0.0f};
    axes[2] = {-1.0f, 0.0f, 0.0f};
    return light;
}

// The alpha of all the layers, in the whole steps the renderer takes it in.
int steps_drawn() {
    int steps = 0;
    for (const Drawn &picture : drawn) {
        CHECK_EQ(picture.corners[0].a % 0x100, 0);
        steps += picture.corners[0].a / 0x100;
    }
    return steps;
}

} // namespace

// Looking straight down the beam: as much light as the 25 layers shipped, which
// fall from 32 steps at the light to none at the beam's end, and no layer much
// brighter than its neighbour.
NOCTURNE_TEST(the_layers_add_up_to_the_shipped_beam) {
    const std::unique_ptr<CDemonLight> light = flashlight();
    beam_support::reset();
    beam_support::camera = {30.0f, 5.0f, 0.0f};
    CHECK_EQ(nocturne_light_beam_render(light.get()), 1);
    CHECK(drawn.size() > 60);
    CHECK(drawn.size() < 75);
    float shipped = 0.0f;
    for (int layer = 1; layer < 25; layer++)
        shipped += 32.0f * (1.0f - (float)layer / 25.0f);
    // The shipped sum leaves out the light's own layer, a third of whose share
    // the finer ones take up.
    CHECK_NEAR((float)steps_drawn(), shipped + 32.0f / 3.0f, 1.5f);
    for (size_t i = 1; i < drawn.size(); i++) {
        CHECK(drawn[i].layer > drawn[i - 1].layer);
        CHECK(drawn[i].corners[0].a <= drawn[i - 1].corners[0].a + 0x100);
    }
    // Left as it was found.
    CHECK_EQ(beam_support::layer, 0);
    CHECK_EQ(beam_support::blend_mode, 0);
    CHECK_EQ(beam_support::transforms, 0);
    CHECK(beam_support::texture == &g_LightGlow.headlight);
}

// Each is the whole glow, added on, as wide as the beam is there.
NOCTURNE_TEST(a_layer_is_the_glow_at_the_beams_width) {
    const std::unique_ptr<CDemonLight> light = flashlight();
    beam_support::reset();
    beam_support::camera = {30.0f, 5.0f, 0.0f};
    nocturne_light_beam_render(light.get());
    const Drawn &picture = drawn[29];
    CHECK_EQ(picture.layer, 30);
    CHECK_EQ(picture.blend_mode, 1);
    const float distance = 32.0f * 30.0f / 75.0f;
    CHECK_NEAR(picture.centre.x, 10.0f + distance, 0.001f);
    CHECK_NEAR(picture.centre.y, 5.0f, 0.001f);
    CHECK_NEAR(picture.centre.z, 0.0f, 0.001f);
    const int radius = (int)(distance * 18.0f / 32.0f * 256.0f + 0.5f);
    const int signs[4][2] = {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}};
    for (size_t i = 0; i < 4; i++) {
        const SRenderVertex &corner = picture.corners[i];
        CHECK_EQ(corner.projected_vertex.transformed_x, signs[i][0] * radius);
        CHECK_EQ(corner.projected_vertex.transformed_y, signs[i][1] * radius);
        CHECK_EQ(corner.projected_vertex.transformed_z, 0);
        CHECK_EQ(corner.u, signs[i][0] > 0 ? 0xf8 << 16 : 0x8 << 16);
        CHECK_EQ(corner.v, signs[i][1] > 0 ? 0xf8 << 16 : 0x8 << 16);
        CHECK_EQ(corner.r, 0xffff);
        CHECK_EQ(corner.g, 0xffff);
        CHECK_EQ(corner.b, 0xffff);
        CHECK_EQ(corner.a, picture.corners[0].a);
    }
}

// Each layer fades out over at least the step to the next one before what it
// meets, so that their edges run together, and over more the wider it is.
NOCTURNE_TEST(a_layer_fades_out_before_the_scenery_it_meets) {
    const std::unique_ptr<CDemonLight> light = flashlight();
    beam_support::reset();
    beam_support::camera = {30.0f, 5.0f, 0.0f};
    nocturne_light_beam_render(light.get());
    const float step = 32.0f / 75.0f;
    for (const Drawn &picture : drawn) {
        const float radius = step * (float)picture.layer * 18.0f / 32.0f;
        CHECK_NEAR(picture.reach / 256.0f, step + radius / 8.0f, 0.001f);
    }
    CHECK_NEAR(beam_support::reach, 0.0f, 0.0f);
}

// It fades to nothing at twice the beam's width, each way, and there is none
// from behind.
NOCTURNE_TEST(the_beam_fades_as_the_camera_leaves_it) {
    const std::unique_ptr<CDemonLight> light = flashlight();
    beam_support::reset();
    beam_support::camera = {26.0f, 5.0f, 0.0f};
    nocturne_light_beam_render(light.get());
    const int full = steps_drawn();
    // 16 along, the beam is 9 across to each side.
    const float off = 18.0f * 0.70710678f;
    for (const CVector3f &camera :
         {CVector3f{26.0f, 5.0f + off, 0.0f}, CVector3f{26.0f, 5.0f, off}}) {
        drawn.clear();
        beam_support::camera = camera;
        CHECK_EQ(nocturne_light_beam_render(light.get()), 1);
        CHECK_NEAR((float)steps_drawn(), (float)full / 2.0f, 1.5f);
    }
    for (const CVector3f &camera : {CVector3f{26.0f, 5.0f, 18.5f}, CVector3f{4.0f, 5.0f, 0.0f},
                                    CVector3f{10.0f, 5.0f, 0.0f}}) {
        drawn.clear();
        beam_support::camera = camera;
        CHECK_EQ(nocturne_light_beam_render(light.get()), 1);
        CHECK(drawn.empty());
    }
}

// So faint a beam that most layers owe less than a step still gets its light.
NOCTURNE_TEST(a_faint_beam_skips_layers_and_keeps_its_light) {
    const std::unique_ptr<CDemonLight> light = flashlight();
    beam_support::reset();
    beam_support::camera = {26.0f, 5.0f, 17.8f};
    nocturne_light_beam_render(light.get());
    CHECK(!drawn.empty());
    CHECK(drawn.size() < 20);
    const float seen = 1.0f - 17.8f * 17.8f / (18.0f * 18.0f);
    CHECK_NEAR((float)steps_drawn(), 394.67f * seen, 1.5f);
}

NOCTURNE_TEST(no_beam_without_the_setting_the_light_or_a_clear_view) {
    const std::unique_ptr<CDemonLight> light = flashlight();
    beam_support::reset();
    beam_support::camera = {30.0f, 5.0f, 0.0f};
    g_CGamePtr->halo_mode = 1;
    CHECK_EQ(nocturne_light_beam_render(light.get()), 1);
    g_CGamePtr->halo_mode = 2;
    g_PerspectiveReciprocal = 0xffff;
    CHECK_EQ(nocturne_light_beam_render(light.get()), 1);
    g_PerspectiveReciprocal = 0;
    light->volumetric_enabled = 0;
    CHECK_EQ(nocturne_light_beam_render(light.get()), 1);
    CHECK(drawn.empty());
}

// The software renderer is left to draw the shipped one.
NOCTURNE_TEST(without_the_hardware_renderer_the_game_draws_it) {
    const std::unique_ptr<CDemonLight> light = flashlight();
    beam_support::reset();
    beam_support::camera = {30.0f, 5.0f, 0.0f};
    g_UseDirect3D = 0;
    CHECK_EQ(nocturne_light_beam_render(light.get()), 0);
    g_UseDirect3D = 1;
    beam_support::renderer_ready = 0;
    CHECK_EQ(nocturne_light_beam_render(light.get()), 0);
    CHECK(drawn.empty());
}

NOCTURNE_TEST_MAIN()
