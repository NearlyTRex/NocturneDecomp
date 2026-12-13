// =============================================================================
// CLOTH SETTLE — cloth that comes to rest against the body
// =============================================================================
//
// A vertex inside a bone goes straight out from the bone's axis to its
// surface, the push added to its speed; a vertex a little inside the body's
// mesh is put just outside it; cloth is drawn a little nearer the viewer; an
// unseen character's cloth follows it; cloth steps 30 times a second and is
// drawn between its last two steps.

#include "game/cloth_settle.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <limits>
#include <vector>

CDemonRenderer *g_CDemonRendererPtr2 = nullptr;

namespace {

// Two radii and a length: 2 across x, 1 across y, 4 along z.
SClothBone wide_bone() {
    SClothBone bone = {};
    bone.radius1 = 2.0f;
    bone.radius2 = 1.0f;
    bone.inv_radius1 = 0.5f;
    bone.inv_radius2 = 1.0f;
    bone.child_distance = 4.0f;
    bone.local_matrix.m[0].x = 1.0f;
    bone.local_matrix.m[1].y = 1.0f;
    bone.local_matrix.m[2].z = 1.0f;
    return bone;
}

// A cloth stepped 60 times a second around one wide bone.
CCloth *cloth_with_bone() {
    static CCloth cloth;
    cloth = {};
    cloth.inv_delta_time = 60.0f;
    cloth.collide_bone_count = 1;
    cloth.collide_bones[0] = wide_bone();
    return &cloth;
}

CVector3f at(float x, float y, float z) {
    CVector3f v = {x, y, z};
    return v;
}

void check_vector(const CVector3f &v, float x, float y, float z) {
    CHECK_NEAR(v.x, x, 1e-5f);
    CHECK_NEAR(v.y, y, 1e-5f);
    CHECK_NEAR(v.z, z, 1e-5f);
}

// --- a body ------------------------------------------------------------------
// Bone 3 is the cloth's; bone 9 is a hand. Bone 3's matrix swaps x and z and
// lifts by 1, so a body vertex lands where it should only if the matrix is
// read as transformVector3x4 reads it.
constexpr int kClothBone = 3;
constexpr int kHandBone = 9;

void set_cloth_bone_matrix(CMatrix3x4f &m) {
    m = {};
    m.m[0].y = 1.0f; // x from z
    m.m[1].x = 1.0f; // y from y
    m.m[1].z = 1.0f; // lifted by 1
    m.m[2].w = 1.0f; // z from x
}

void set_identity(CMatrix3x4f &m) {
    m = {};
    m.m[0].w = 1.0f;
    m.m[1].x = 1.0f;
    m.m[2].y = 1.0f;
}

// What bone 3 is given to put a vertex at `p`.
CVector3f on_cloth_bone(const CVector3f &p) {
    return at(p.z, p.y - 1.0f, p.x);
}

void put_on(SVert &vertex, int bone, const CVector3f &p) {
    vertex = {};
    vertex.num_bone_influences = 1;
    vertex.bone_indices[0] = static_cast<uchar>(bone);
    vertex.bone_weights[0] = 1.0f;
    vertex.bone_offsets[0] = (bone == kClothBone) ? on_cloth_bone(p) : p;
}

// Two bones over one place: mostly the first.
void put_between(SVert &vertex, int first, float first_weight, int second, const CVector3f &p) {
    vertex = {};
    vertex.num_bone_influences = 2;
    vertex.bone_indices[0] = static_cast<uchar>(first);
    vertex.bone_indices[1] = static_cast<uchar>(second);
    vertex.bone_weights[0] = first_weight;
    vertex.bone_weights[1] = 1.0f - first_weight;
    vertex.bone_offsets[0] = (first == kClothBone) ? on_cloth_bone(p) : p;
    vertex.bone_offsets[1] = (second == kClothBone) ? on_cloth_bone(p) : p;
}

void set_face(SInputFace &face, int a, int b, int c) {
    face = {};
    face.vertex_indices.vertex_index_0 = static_cast<ushort>(a);
    face.vertex_indices.vertex_index_1 = static_cast<ushort>(b);
    face.vertex_indices.vertex_index_2 = static_cast<ushort>(c);
}

constexpr int kBodyVertices = 10;
constexpr int kBodyFaces = 8;
constexpr int kPastTheEnd = 200;

// A floor of body, facing up, at y = 0 over x, z in 0..1 in two triangles; the
// same far away; a hand above it at y = 0.5; a triangle with no area; and three
// that name a vertex the body does not have.
CDeformableModelInstance *body() {
    static CDeformableModel model;
    static CDeformableModelInstance instance;
    static SVert verts[kBodyVertices];
    static SInputFace faces[kBodyFaces];
    model = {};
    instance = {};
    set_cloth_bone_matrix(instance.bone_transform.bone_model_matrices[kClothBone]);
    set_identity(instance.bone_transform.bone_model_matrices[kHandBone]);

    put_on(verts[0], kClothBone, at(0.0f, 0.0f, 0.0f));
    put_between(verts[1], kHandBone, 0.4f, kClothBone, at(0.0f, 0.0f, 1.0f));
    put_between(verts[2], kClothBone, 0.6f, kHandBone, at(1.0f, 0.0f, 0.0f));
    put_on(verts[3], kClothBone, at(1.0f, 0.0f, 1.0f));
    put_on(verts[4], kClothBone, at(100.0f, 0.0f, 0.0f));
    put_on(verts[5], kClothBone, at(100.0f, 0.0f, 1.0f));
    put_on(verts[6], kClothBone, at(101.0f, 0.0f, 0.0f));
    put_on(verts[7], kHandBone, at(0.0f, 0.5f, 0.0f));
    put_on(verts[8], kHandBone, at(0.0f, 0.5f, 1.0f));
    put_on(verts[9], kHandBone, at(1.0f, 0.5f, 0.0f));

    set_face(faces[0], 0, 1, 2);
    set_face(faces[1], 2, 1, 3);
    set_face(faces[2], 4, 5, 6);
    set_face(faces[3], 7, 8, 9);
    set_face(faces[4], 0, 0, 1);
    set_face(faces[5], kPastTheEnd, 0, 1);
    set_face(faces[6], 0, kPastTheEnd, 1);
    set_face(faces[7], 0, 1, kPastTheEnd);

    model.vertex_count[0] = kBodyVertices;
    model.vertex_data_ptr[0] = verts;
    model.tri_count[0] = kBodyFaces;
    model.tri_data_ptr[0] = faces;
    instance.model_ptr = &model;
    return &instance;
}

// A cloth colliding with another bone and then the body's, with its vertices
// where the test puts them.
CCloth *cloth_over_body(const CVector3f *positions, int count) {
    static CCloth cloth;
    cloth = {};
    cloth.collide_bone_count = 2;
    cloth.collide_bones[0].parent_bone_index = 7;
    cloth.collide_bones[1].parent_bone_index = kClothBone;
    cloth.model.vertex_count = count;
    for (int i = 0; i < count; ++i) {
        cloth.vertices[i].position = positions[i];
    }
    return &cloth;
}

} // namespace

NOCTURNE_TEST(a_point_inside_a_bone_goes_to_its_surface) {
    const SClothBone bone = wide_bone();
    CVector3f surface = {};
    CVector3f local = at(1.0f, 0.0f, 2.0f);
    CHECK_EQ(nocturne_cloth_push_out_of_bone(&bone, &local, &surface), 1);
    check_vector(surface, 2.0f, 0.0f, 2.0f);

    local = at(0.0f, 0.5f, 1.0f);
    CHECK_EQ(nocturne_cloth_push_out_of_bone(&bone, &local, &surface), 1);
    check_vector(surface, 0.0f, 1.0f, 1.0f);
}

// The original put a point at (0.5, 0.5) on the surface at its angle, (1.41,
// 0.71), sliding it round the bone. It goes out along its own line instead.
NOCTURNE_TEST(a_point_goes_straight_out_from_the_axis) {
    const SClothBone bone = wide_bone();
    CVector3f surface = {};
    CVector3f local = at(0.5f, 0.5f, 1.0f);
    CHECK_EQ(nocturne_cloth_push_out_of_bone(&bone, &local, &surface), 1);
    CHECK_NEAR(surface.x, surface.y, 1e-6f);
    CHECK_NEAR((surface.x * surface.x / 4.0f) + (surface.y * surface.y), 1.0f, 1e-5f);
    CHECK_EQ(surface.z, 1.0f);
}

NOCTURNE_TEST(a_point_on_the_axis_goes_across) {
    const SClothBone bone = wide_bone();
    CVector3f surface = {};
    CVector3f local = at(0.0f, 0.0f, 3.0f);
    CHECK_EQ(nocturne_cloth_push_out_of_bone(&bone, &local, &surface), 1);
    check_vector(surface, 2.0f, 0.0f, 3.0f);
}

NOCTURNE_TEST(a_point_on_outside_or_past_a_bone_stays) {
    const SClothBone bone = wide_bone();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const CVector3f points[] = {at(2.0f, 0.0f, 2.0f), at(3.0f, 0.0f, 2.0f), at(1.0f, 0.0f, -0.1f),
                                at(1.0f, 0.0f, 4.5f), at(nan, 0.0f, 2.0f),  at(0.0f, 0.0f, nan)};
    for (const CVector3f &point : points) {
        CVector3f surface = at(7.0f, 8.0f, 9.0f);
        CHECK_EQ(nocturne_cloth_push_out_of_bone(&bone, &point, &surface), 0);
        check_vector(surface, 7.0f, 8.0f, 9.0f);
    }
}

NOCTURNE_TEST(a_vertex_is_put_on_the_bone_where_the_bone_is) {
    CCloth *cloth = cloth_with_bone();
    SClothBone &bone = cloth->collide_bones[0];
    // The bone's axis along world x, its wide way along world y, from (10,0,0).
    bone.local_matrix = {};
    bone.local_matrix.m[0].z = 1.0f;
    bone.local_matrix.m[1].x = 1.0f;
    bone.local_matrix.m[2].y = 1.0f;
    bone.position_offset = at(10.0f, 0.0f, 0.0f);
    SClothVertex vertex = {};
    vertex.position = at(12.0f, 1.0f, 0.0f);
    vertex.secondary_velocity = at(0.0f, -4.0f, 1.0f);

    nocturne_cloth_collide_with_bones(cloth, &vertex);
    check_vector(vertex.position, 12.0f, 2.0f, 0.0f);
    // A push of 1 over a 60th of a second.
    check_vector(vertex.secondary_velocity, 0.0f, 56.0f, 1.0f);
    CHECK_EQ(vertex.body_collision, 1);

    // On the surface now, it is left alone.
    vertex.body_collision = 0;
    nocturne_cloth_collide_with_bones(cloth, &vertex);
    check_vector(vertex.position, 12.0f, 2.0f, 0.0f);
    CHECK_EQ(vertex.body_collision, 0);
}

// The shipped push sent a vertex pulled onto a bone 5% past its surface, and
// the push became speed away from the bone, to be pulled back forever. Now
// the push takes back just the speed that carried it in, and it rests.
NOCTURNE_TEST(a_vertex_pulled_onto_a_bone_rests_on_it) {
    CCloth *cloth = cloth_with_bone();
    SClothVertex vertex = {};
    vertex.position = at(2.0f, 0.0f, 2.0f);
    const float pull = -0.5f;
    for (int frame = 0; frame < 100; ++frame) {
        vertex.secondary_velocity.x += pull;
        vertex.position.x += vertex.secondary_velocity.x / cloth->inv_delta_time;
        nocturne_cloth_collide_with_bones(cloth, &vertex);
        check_vector(vertex.position, 2.0f, 0.0f, 2.0f);
        CHECK_NEAR(vertex.secondary_velocity.x, 0.0f, 1e-4f);
    }
}

NOCTURNE_TEST(each_piece_of_a_characters_cloth_follows_it) {
    static CCloth coat;
    static CCloth hair;
    coat = {};
    hair = {};
    CClothList list = {};
    list.count = 2;
    list.cloths[0] = &coat;
    list.cloths[1] = &hair;
    CVector3f position = at(1.0f, 2.0f, 3.0f);
    CVector3f euler = at(0.0f, 0.5f, 0.0f);
    nocturne_cloth_list_follow(&list, &position, &euler);
    check_vector(coat.last_position, 1.0f, 2.0f, 3.0f);
    check_vector(hair.last_position, 1.0f, 2.0f, 3.0f);
    check_vector(hair.last_euler, 0.0f, 0.5f, 0.0f);
}

// --- a steady step -----------------------------------------------------------

namespace {

// What each step was given.
struct StepCall {
    CVector3f position, euler;
    float delta_time, floor_y;
    CDeformableModelInstance *model;
};
std::vector<StepCall> g_steps;

constexpr float kStepTime = 1.0f / 30.0f;

// A cloth of three vertices: 0 free, 1 pinned to the cloth's bone at (2, 3,
// 4), 2 hung on a collision bone. Each is its own cloth, as steps are kept by
// cloth.
CCloth *stepping_cloth() {
    auto *cloth = new CCloth{};
    static CVector3i vertex_lists[16][3];
    static int made = 0;
    cloth->model.vertex_list = vertex_lists[made++];
    cloth->model.vertex_count = 3;
    cloth->vertices[0].collide_bone_index = -1;
    SClothVertex &pinned = cloth->vertices[1];
    pinned.locked = 1;
    pinned.collide_bone_index = -1;
    pinned.position = at(9.0f, 9.0f, 9.0f);
    pinned.bone_influence_count = 1;
    pinned.bone_index[0] = kClothBone;
    pinned.bone_weights[0] = 1.0f;
    pinned.bone_positions[0] = on_cloth_bone(at(2.0f, 3.0f, 4.0f));
    cloth->locked_vertex_count = 1;
    cloth->locked_vertex_indices[0] = 1;
    cloth->vertices[2].collide_bone_index = 0;
    cloth->vertices[2].position = at(5.0f, 0.0f, 0.0f);
    return cloth;
}

void check_model_at(const CCloth &cloth, int i, int x, int y, int z) {
    CHECK_EQ(cloth.model.vertex_list[i].x, x);
    CHECK_EQ(cloth.model.vertex_list[i].y, y);
    CHECK_EQ(cloth.model.vertex_list[i].z, z);
}

} // namespace

// Stands in for CCloth::step: notes what it was given, takes it as where the
// character is, and moves the free vertex one foot along x.
void __cdecl core_cloth_cpp_CCloth_step_FUN_0043abb0(CCloth *cloth, CVector3f *position,
                                                     CVector3f *euler, float delta_time,
                                                     float floor_y,
                                                     CDeformableModelInstance *model) {
    g_steps.push_back({*position, *euler, delta_time, floor_y, model});
    cloth->last_position = *position;
    cloth->last_euler = *euler;
    SClothVertex &free_vertex = cloth->vertices[0];
    free_vertex.prev_position = free_vertex.position;
    free_vertex.position.x += 1.0f;
}

NOCTURNE_TEST(cloth_steps_thirty_times_a_second_whatever_the_frame_rate) {
    CCloth *cloth = stepping_cloth();
    CVector3f position = at(0.0f, 0.0f, 0.0f);
    CVector3f euler = at(0.0f, 0.0f, 0.0f);
    // New, it steps at once; then each step waits for a thirtieth of a second.
    const float frames[] = {0.02f, 0.02f, 0.02f, 0.0f};
    const size_t steps_after[] = {1, 2, 2, 2};
    g_steps.clear();
    for (int i = 0; i < 4; ++i) {
        nocturne_cloth_process(cloth, &position, &euler, frames[i], 1.5f, nullptr);
        CHECK_EQ(g_steps.size(), steps_after[i]);
    }
    for (const StepCall &step : g_steps) {
        CHECK_NEAR(step.delta_time, kStepTime, 1e-7f);
        CHECK_EQ(step.floor_y, 1.5f);
    }
}

NOCTURNE_TEST(a_long_frame_catches_up_four_steps_at_most) {
    CCloth *cloth = stepping_cloth();
    CVector3f position = at(0.0f, 0.0f, 0.0f);
    CVector3f euler = at(0.0f, 0.0f, 0.0f);
    g_steps.clear();
    nocturne_cloth_process(cloth, &position, &euler, 10.0f, 0.0f, nullptr);
    CHECK_EQ(g_steps.size(), size_t{4});
    // Nothing is left over: the next frame waits a whole step.
    nocturne_cloth_process(cloth, &position, &euler, 0.03f, 0.0f, nullptr);
    CHECK_EQ(g_steps.size(), size_t{4});
}

// Three steps in a frame go a third of the way each, and turn the short way
// round: from 3 to -3 radians is a turn of 2π - 6, not -6.
NOCTURNE_TEST(steps_taken_together_share_out_the_way_the_character_went) {
    CCloth *cloth = stepping_cloth();
    CDeformableModelInstance *model = body();
    cloth->last_euler = at(0.3f, 3.0f, 0.0f);
    CVector3f position = at(9.0f, 0.0f, -3.0f);
    CVector3f euler = at(0.6f, -3.0f, 0.0f);
    g_steps.clear();
    nocturne_cloth_process(cloth, &position, &euler, 0.09f, 0.0f, model);
    CHECK_EQ(g_steps.size(), size_t{3});
    const float turn = 6.2831853f - 6.0f;
    check_vector(g_steps[0].position, 3.0f, 0.0f, -1.0f);
    check_vector(g_steps[1].position, 6.0f, 0.0f, -2.0f);
    check_vector(g_steps[0].euler, 0.4f, 3.0f + (turn / 3.0f), 0.0f);
    check_vector(g_steps[1].euler, 0.5f, 3.0f + (turn * 2.0f / 3.0f), 0.0f);
    // The last is given just where the character is.
    CHECK_EQ(g_steps[2].position.x, 9.0f);
    CHECK_EQ(g_steps[2].euler.y, -3.0f);
    CHECK(g_steps[2].model == model);
}

// The model is drawn where the cloth is part way through the step after its
// last: the free vertex between where it was and is, the pinned one where the
// body now is, and one hung on a bone where its step put it.
NOCTURNE_TEST(the_model_is_put_between_the_last_two_steps) {
    CCloth *cloth = stepping_cloth();
    CDeformableModelInstance *model = body();
    CVector3f position = at(0.0f, 0.0f, 0.0f);
    CVector3f euler = at(0.0f, 0.0f, 0.0f);
    // New, it steps from 0 to 1 at once, with 0.3 of the next step left: 76.8
    // model units, cut to 76 as the step cuts them.
    nocturne_cloth_process(cloth, &position, &euler, kStepTime * 0.3f, 0.0f, model);
    check_model_at(*cloth, 0, 76, 0, 0);
    check_model_at(*cloth, 1, 512, 768, 1024);
    check_model_at(*cloth, 2, 1280, 0, 0);
    // A frame with no step moves it on between the same two.
    nocturne_cloth_process(cloth, &position, &euler, kStepTime * 0.4f, 0.0f, model);
    check_model_at(*cloth, 0, 179, 0, 0);
    // With no body, a pinned vertex stays where its step put it.
    CCloth *loose = stepping_cloth();
    nocturne_cloth_process(loose, &position, &euler, 0.0f, 0.0f, nullptr);
    check_model_at(*loose, 1, 2304, 2304, 2304);
}

// --- the body's own surface --------------------------------------------------

NOCTURNE_TEST(a_vertex_a_little_inside_the_body_goes_just_outside_it) {
    const CVector3f positions[] = {at(0.2f, -0.05f, 0.2f), at(0.2f, 0.01f, 0.2f)};
    CCloth *cloth = cloth_over_body(positions, 2);
    cloth->vertices[0].secondary_velocity = at(1.0f, -5.0f, 2.0f);
    cloth->vertices[1].secondary_velocity = at(0.0f, 3.0f, 0.0f);

    nocturne_cloth_push_out_of_body(cloth, body());
    check_vector(cloth->vertices[0].position, 0.2f, 0.02f, 0.2f);
    // Its speed into the body is gone; along it, it keeps.
    check_vector(cloth->vertices[0].secondary_velocity, 1.0f, 0.0f, 2.0f);
    // Already leaving, it keeps all its speed.
    check_vector(cloth->vertices[1].position, 0.2f, 0.02f, 0.2f);
    check_vector(cloth->vertices[1].secondary_velocity, 0.0f, 3.0f, 0.0f);
}

// Past the edges and corners of a triangle, a vertex goes out from the
// nearest point of it.
NOCTURNE_TEST(a_vertex_beside_a_triangle_goes_out_from_its_nearest_point) {
    const CVector3f positions[] = {
        at(-0.03f, -0.01f, -0.03f), // by the corner at the origin
        at(-0.03f, -0.01f, 1.03f),  // by the corner at z = 1
        at(1.03f, -0.01f, -0.03f),  // by the corner at x = 1
        at(-0.03f, -0.01f, 0.5f),   // by the edge along z
        at(0.5f, -0.01f, -0.03f),   // by the edge along x
        at(0.52f, -0.01f, 0.52f),   // over the diagonal, on the second triangle
    };
    CCloth *cloth = cloth_over_body(positions, 6);
    nocturne_cloth_push_out_of_body(cloth, body());
    check_vector(cloth->vertices[0].position, 0.0f, 0.02f, 0.0f);
    check_vector(cloth->vertices[1].position, 0.0f, 0.02f, 1.0f);
    check_vector(cloth->vertices[2].position, 1.0f, 0.02f, 0.0f);
    check_vector(cloth->vertices[3].position, 0.0f, 0.02f, 0.5f);
    check_vector(cloth->vertices[4].position, 0.5f, 0.02f, 0.0f);
    check_vector(cloth->vertices[5].position, 0.52f, 0.02f, 0.52f);
}

NOCTURNE_TEST(cloth_deep_in_clear_of_or_pinned_to_the_body_stays) {
    const CVector3f positions[] = {
        at(0.2f, -0.15f, 0.2f), // deeper than the push reaches: the bones' to keep out
        at(0.2f, 0.05f, 0.2f),  // clear of the body
        at(0.2f, 0.45f, 0.2f),  // just under the hand, which is not the cloth's bone
        at(50.0f, 0.0f, 0.5f),  // nowhere near
        at(0.2f, -0.05f, 0.2f), // inside, but pinned
    };
    CCloth *cloth = cloth_over_body(positions, 5);
    cloth->vertices[4].locked = 1;
    nocturne_cloth_push_out_of_body(cloth, body());
    for (int i = 0; i < 5; ++i) {
        check_vector(cloth->vertices[i].position, positions[i].x, positions[i].y, positions[i].z);
    }
}

NOCTURNE_TEST(cloth_with_no_body_is_left_alone) {
    const CVector3f positions[] = {at(0.2f, -0.05f, 0.2f)};
    CCloth *cloth = cloth_over_body(positions, 1);
    nocturne_cloth_push_out_of_body(cloth, nullptr);

    CDeformableModelInstance *model = body();
    CDeformableModel *shape = model->model_ptr;
    model->model_ptr = nullptr;
    nocturne_cloth_push_out_of_body(cloth, model);
    model->model_ptr = shape;

    shape->vertex_count[0] = 0;
    nocturne_cloth_push_out_of_body(cloth, model);
    shape->vertex_count[0] = kBodyVertices;

    SVert *verts = shape->vertex_data_ptr[0];
    shape->vertex_data_ptr[0] = nullptr;
    nocturne_cloth_push_out_of_body(cloth, model);
    shape->vertex_data_ptr[0] = verts;

    shape->tri_data_ptr[0] = nullptr;
    nocturne_cloth_push_out_of_body(cloth, model);
    check_vector(cloth->vertices[0].position, 0.2f, -0.05f, 0.2f);
}

// --- drawn nearer -------------------------------------------------------------

namespace {

SRenderVertex g_projected[4];
CDemonRenderer g_renderer;

void project(int i, int depth, int screen_x) {
    g_projected[i] = {};
    g_projected[i].projected_vertex.transformed_z = depth;
    g_projected[i].projected_vertex.inv_z = 0x7fffffff / depth;
    g_projected[i].projected_vertex.screen_x = screen_x;
}

void project_all() {
    g_renderer = {};
    g_renderer.vertex_buffer_ptr = g_projected;
    g_CDemonRendererPtr2 = &g_renderer;
    project(0, 2560, 100 << 16);                        // ten feet away, on screen
    project(1, 2560, static_cast<int>(GAME_CLIP_NEAR)); // clipped
    project(2, 20, 100 << 16);                          // all but touching the camera
    project(3, 5000, 100 << 16);                        // past the count drawn
}

} // namespace

NOCTURNE_TEST(cloth_is_drawn_a_ninth_of_a_foot_nearer) {
    project_all();
    nocturne_cloth_draw_nearer(3);
    CHECK_EQ(g_projected[0].projected_vertex.transformed_z, 2532);
    CHECK_EQ(g_projected[0].projected_vertex.inv_z, 0x7fffffff / 2532);
    CHECK_EQ(g_projected[0].projected_vertex.screen_x, 100 << 16);
    // A clipped vertex has no reciprocal of its own to keep in step.
    CHECK_EQ(g_projected[1].projected_vertex.transformed_z, 2532);
    CHECK_EQ(g_projected[1].projected_vertex.inv_z, 0x7fffffff / 2560);
    CHECK_EQ(g_projected[2].projected_vertex.transformed_z, 20);
    CHECK_EQ(g_projected[3].projected_vertex.transformed_z, 5000);
}

NOCTURNE_TEST(with_no_renderer_nothing_is_pulled) {
    project_all();
    g_CDemonRendererPtr2 = nullptr;
    nocturne_cloth_draw_nearer(1);
    CHECK_EQ(g_projected[0].projected_vertex.transformed_z, 2560);
}

NOCTURNE_TEST_MAIN()
