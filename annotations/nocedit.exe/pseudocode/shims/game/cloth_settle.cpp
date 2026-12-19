// =============================================================================
// CLOTH SETTLE — implementation
// =============================================================================
//
// See cloth_settle.h, and NOCTURNE_AUTHENTIC_CLOTH in
// config/shim_config_authentic.h.

#include "game/cloth_settle.h"

#include "nocturne.h"

#if !NOCTURNE_AUTHENTIC_CLOTH

#include "core/debug_log.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <limits>
#include <unordered_map>
#include <vector>

namespace {

// The cloth steps at the rate the characters' motions are keyed at. Every
// setting is per step, so stepped once a frame it swung further the faster the
// game ran: Svetlana's cape, which pushes squeezed edges apart hardest, swayed
// over a foot at 60 frames a second and over two and a half at 144, against a
// fifth of a foot at 30.
constexpr float kStepsPerSecond = 30.0f;
constexpr float kStepTime = 1.0f / kStepsPerSecond;

// The most steps one frame catches up on. A longer frame, a load or a pause,
// drops the rest rather than stepping on and on to make it up.
constexpr int kMostStepsAFrame = 4;

// A whole turn, in radians.
constexpr float kFullTurn = 6.2831853f;
constexpr float kFastestTurn = 2.0f * kFullTurn;

// The model's units to the foot.
constexpr float kModelUnitsPerFoot = 256.0f;

// Cloth not seen since it was set up is stepped where the character stands
// until it is still, before it is drawn: its free vertices moving no more
// than a hundredth of a foot a step on average for half a second. On average,
// as a vertex pressed between a bone and the body can keep jittering; for half
// a second, as one still step can be a swing turning back. Five seconds at
// most, as cloth bunched against a bone can keep a slow whirl.
constexpr float kStillEnough = 0.01f;
constexpr int kStillSteps = static_cast<int>(kStepsPerSecond) / 2;
constexpr int kMostSettleSteps = 5 * static_cast<int>(kStepsPerSecond);

// No one on foot goes 60 feet a second or turns twice round in a second: a
// character that does was put there, by a warp or a skipped cutscene.
constexpr float kFastestMove = 60.0f;

// Followed unseen over more than one frame and this many seconds, a cloth
// comes to rest where the character is when it next steps. A shorter while,
// or one long frame, it steps on by the time.
constexpr float kLongestUnseen = 0.5f;

// Unseen that long, it only comes to rest if the character went more than
// this many feet or turned more than this many radians since its last step,
// or was posed anew. A cloth already at rest on a body standing as it was is
// still at rest, and steps on.
constexpr float kMovedUnseen = 0.1f;
constexpr float kTurnedUnseen = 0.1f;
// Posed anew is a pin more than this many feet from where the body is now
// posed to have it: an idle sways pins a fraction of a foot, which steps
// follow; a new pose moves them feet.
constexpr float kPosedUnseen = 0.5f;

// A frame longer than this, in seconds, is logged: under 20 frames a second.
constexpr float kLoggedSlowFrame = 0.05f;

// Where each cloth is in its steps.
struct ClothState {
    // The time it has not yet stepped.
    float unstepped = 0.0f;
    // Whether it has come to rest since it was set up.
    bool settled = false;
    // Whether it was followed since it last stepped: where to, the floor
    // there, and for how long and how many frames.
    bool followed = false;
    CVector3f followed_position = {0.0f, 0.0f, 0.0f};
    CVector3f followed_euler = {0.0f, 0.0f, 0.0f};
    float floor_y = 0.0f;
    float followed_time = 0.0f;
    int followed_frames = 0;
};

std::unordered_map<const CCloth *, ClothState> &cloth_states() {
    static std::unordered_map<const CCloth *, ClothState> states;
    return states;
}

// How far inside the body a cloth vertex can be and still be pushed out of it,
// and how far outside the surface it is put, in feet. Further in than the
// reach, the nearest surface may be the far side of an arm or a leg, and the
// bones keep it out instead.
constexpr float kBodyReach = 0.1f;
constexpr float kBodyClearance = 0.02f;

// How far cloth is drawn nearer the viewer than it is: the depth a coat lying
// on a body overlaps it by, in the renderer's eye-space units. A ninth of a
// foot, rounded to the nearest unit: the Stranger's chest stands just under a
// tenth of a foot through the coat pinned across it, whatever the cloth does.
constexpr int kEyeUnitsPerFoot = 256;
constexpr int kDepthPullPerFoot = 9;
constexpr int kDepthPull = (kEyeUnitsPerFoot + (kDepthPullPerFoot / 2)) / kDepthPullPerFoot;

// A projected vertex whose screen_x holds clip flags rather than a position:
// every flag carries the sign bit, as CDemonSet::rotateVerticies tests.
constexpr unsigned kClippedBit = 0x80000000u;

// The reciprocal depth the projection stores beside the depth.
constexpr int kInverseDepthNumerator = 0x7fffffff;

CVector3f sub(const CVector3f &a, const CVector3f &b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

CVector3f add_scaled(const CVector3f &a, const CVector3f &d, float s) {
    return {a.x + (d.x * s), a.y + (d.y * s), a.z + (d.z * s)};
}

float dot(const CVector3f &a, const CVector3f &b) {
    return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

CVector3f cross(const CVector3f &a, const CVector3f &b) {
    return {(a.y * b.z) - (a.z * b.y), (a.z * b.x) - (a.x * b.z), (a.x * b.y) - (a.y * b.x)};
}

// `p` through a bone's model matrix, as transformVector3x4 applies it: each row
// holds its x, y and z columns in its w, x and y, and the translation in z.
CVector3f transform(const CMatrix3x4f &m, const CVector3f &p) {
    return {(p.x * m.m[0].w) + (p.y * m.m[0].x) + (p.z * m.m[0].y) + m.m[0].z,
            (p.x * m.m[1].w) + (p.y * m.m[1].x) + (p.z * m.m[1].y) + m.m[1].z,
            (p.x * m.m[2].w) + (p.y * m.m[2].x) + (p.z * m.m[2].y) + m.m[2].z};
}

// The bone a body vertex mostly follows.
int main_bone(const SVert &vertex) {
    int best = 0;
    for (int k = 1; k < vertex.num_bone_influences; ++k) {
        if (vertex.bone_weights[k] > vertex.bone_weights[best]) {
            best = k;
        }
    }
    return vertex.bone_indices[best];
}

bool is_cloth_bone(const CCloth &cloth, int bone) {
    for (int i = 0; i < cloth.collide_bone_count; ++i) {
        if (cloth.collide_bones[i].parent_bone_index == bone) {
            return true;
        }
    }
    return false;
}

// A body triangle the cloth is kept off: its corners, its outward normal, and
// the sphere round it that rules it out for a vertex too far away.
struct BodyTriangle {
    CVector3f corners[3];
    CVector3f normal, centre;
    float radius;
};

// The point of `tri` nearest `p`: straight across to its plane when that is
// within all three edges, otherwise the nearest point of an edge.
CVector3f closest_on_triangle(const CVector3f &p, const BodyTriangle &tri) {
    bool within = true;
    CVector3f nearest = p;
    float nearest_distance = std::numeric_limits<float>::infinity();
    for (int i = 0; i < 3; ++i) {
        const CVector3f &from = tri.corners[i];
        const CVector3f edge = sub(tri.corners[(i + 1) % 3], from);
        const CVector3f to_p = sub(p, from);
        if (dot(cross(edge, to_p), tri.normal) < 0.0f) {
            within = false;
        }
        const float along = std::clamp(dot(to_p, edge) / dot(edge, edge), 0.0f, 1.0f);
        const CVector3f on_edge = add_scaled(from, edge, along);
        const CVector3f gap = sub(p, on_edge);
        const float distance = dot(gap, gap);
        if (distance < nearest_distance) {
            nearest = on_edge;
            nearest_distance = distance;
        }
    }
    if (within) {
        return add_scaled(p, tri.normal, -dot(sub(p, tri.corners[0]), tri.normal));
    }
    return nearest;
}

// `d` in `m`'s frame: its dot with each of m's columns, as applyConstraints
// takes a vertex into a bone's frame.
CVector3f into_frame(const CMatrix3x3f &m, const CVector3f &d) {
    return {(d.x * m.m[0].x) + (d.y * m.m[1].x) + (d.z * m.m[2].x),
            (d.x * m.m[0].y) + (d.y * m.m[1].y) + (d.z * m.m[2].y),
            (d.x * m.m[0].z) + (d.y * m.m[1].z) + (d.z * m.m[2].z)};
}

// `v` out of `m`'s frame, as CMatrix3x3f::transformVector brings it back.
CVector3f out_of_frame(const CMatrix3x3f &m, const CVector3f &v) {
    return {(v.x * m.m[0].x) + (v.y * m.m[0].y) + (v.z * m.m[0].z),
            (v.x * m.m[1].x) + (v.y * m.m[1].y) + (v.z * m.m[1].z),
            (v.x * m.m[2].x) + (v.y * m.m[2].y) + (v.z * m.m[2].z)};
}

// Where a pinned vertex is on `model` as it is posed now, as CCloth::step
// places it.
CVector3f pinned_on(const SClothVertex &vertex, const CDeformableModelInstance &model) {
    CVector3f out = {0.0f, 0.0f, 0.0f};
    for (int k = 0; k < vertex.bone_influence_count; ++k) {
        const CVector3f p =
            transform(model.bone_transform.bone_model_matrices[vertex.bone_index[k]],
                      vertex.bone_positions[k]);
        out = add_scaled(out, p, vertex.bone_weights[k]);
    }
    return out;
}

// Puts `cloth`'s model `along` the way from where its vertices were before its
// last step to where they are after it, the pinned ones where `model` now is.
void place_between_steps(CCloth *cloth, const CDeformableModelInstance *model, float along) {
    if (model != nullptr) {
        for (int i = 0; i < cloth->locked_vertex_count; ++i) {
            SClothVertex &vertex = cloth->vertices[cloth->locked_vertex_indices[i]];
            vertex.position = pinned_on(vertex, *model);
        }
    }
    for (int i = 0; i < cloth->model.vertex_count; ++i) {
        const SClothVertex &vertex = cloth->vertices[i];
        CVector3f p = vertex.position;
        if (vertex.locked == 0 && vertex.collide_bone_index == -1) {
            p = add_scaled(vertex.prev_position, sub(vertex.position, vertex.prev_position), along);
        }
        cloth->model.vertex_list[i].x = ROUND(p.x * kModelUnitsPerFoot);
        cloth->model.vertex_list[i].y = ROUND(p.y * kModelUnitsPerFoot);
        cloth->model.vertex_list[i].z = ROUND(p.z * kModelUnitsPerFoot);
    }
}

// Whether the free vertices of `cloth` moved no more than kStillEnough in its
// last step on average.
bool step_was_still(const CCloth *cloth) {
    float moved = 0.0f;
    int free_vertices = 0;
    for (int i = 0; i < cloth->model.vertex_count; ++i) {
        const SClothVertex &vertex = cloth->vertices[i];
        if (vertex.locked == 0) {
            const CVector3f step = sub(vertex.position, vertex.prev_position);
            moved += std::sqrt(dot(step, step));
            ++free_vertices;
        }
    }
    return moved <= kStillEnough * static_cast<float>(free_vertices);
}

// Milliseconds since the cloth log's first line, so a settle can be matched to
// a stutter.
double log_ms() {
    using Clock = std::chrono::steady_clock;
    static const Clock::time_point started = Clock::now();
    return std::chrono::duration<double, std::milli>(Clock::now() - started).count();
}

// The furthest any pin of `cloth` is from where `model` now has it, in feet;
// 0 with no model.
float largest_pin_gap(const CCloth *cloth, const CDeformableModelInstance *model) {
    float largest = 0.0f;
    if (model == nullptr) {
        return largest;
    }
    for (int i = 0; i < cloth->locked_vertex_count; ++i) {
        const SClothVertex &pin = cloth->vertices[cloth->locked_vertex_indices[i]];
        const CVector3f gap = sub(pinned_on(pin, *model), pin.position);
        largest = std::fmax(largest, std::sqrt(dot(gap, gap)));
    }
    return largest;
}

// Steps `cloth` with the character standing at `position`, facing `euler`,
// until it has been still for half a second. `why` names the cause in the
// cloth log.
void settle(CCloth *cloth, const CVector3f *position, const CVector3f *euler, float floor_y,
            CDeformableModelInstance *model, const char *why) {
    const CVector3f moved = sub(*position, cloth->last_position);
    const float turned = std::remainder(euler->y - cloth->last_euler.y, kFullTurn);
    const float pin_gap = largest_pin_gap(cloth, model);
    const double started = log_ms();
    cloth->last_position = *position;
    cloth->last_euler = *euler;
    int still = 0;
    int steps = 0;
    for (; steps < kMostSettleSteps && still < kStillSteps; ++steps) {
        CVector3f at = *position;
        CVector3f facing = *euler;
        core_cloth_cpp_CCloth_step_FUN_0043abb0(cloth, &at, &facing, kStepTime, floor_y, model);
        still = step_was_still(cloth) ? still + 1 : 0;
    }
    const double finished = log_ms();
    DLOG("cloth",
         "%10.1f ms  settle %-12s %s  steps=%d%s  took=%.2f ms  at=(%.2f,%.2f,%.2f) "
         "facing=%.2f  moved=%.2f ft  turned=%.2f rad  pins=%.2f ft",
         started, why, cloth->model.model_filename, steps,
         still < kStillSteps ? " (never still)" : "", finished - started, position->x, position->y,
         position->z, euler->y, std::sqrt(dot(moved, moved)), turned, pin_gap);
}

// Whether the character has gone or turned further since `cloth` last stepped,
// `elapsed` ago, than anyone on foot can.
bool jumped(const CCloth *cloth, const CVector3f &position, const CVector3f &euler, float elapsed) {
    const CVector3f moved = sub(position, cloth->last_position);
    const float reach = kFastestMove * elapsed;
    const float turned = std::fabs(std::remainder(euler.y - cloth->last_euler.y, kFullTurn));
    return dot(moved, moved) > reach * reach || turned > kFastestTurn * elapsed;
}

// Whether the character has gone or turned noticeably since `cloth` last
// stepped, or been posed anew.
bool changed_while_unseen(const CCloth *cloth, const CVector3f &position, const CVector3f &euler,
                          const CDeformableModelInstance *model) {
    const CVector3f moved = sub(position, cloth->last_position);
    const float turned = std::fabs(std::remainder(euler.y - cloth->last_euler.y, kFullTurn));
    return dot(moved, moved) > kMovedUnseen * kMovedUnseen || turned > kTurnedUnseen ||
           largest_pin_gap(cloth, model) > kPosedUnseen;
}

// Steps `cloth` on by `delta_time` and the time it was followed unseen. A
// cloth not at rest since it was set up, followed unseen too long or put
// somewhere new comes to rest where the character stands, then steps at once,
// so its model is never left between a step it has not taken and one it has.
void move_on(CCloth *cloth, ClothState &state, CVector3f *position, CVector3f *euler,
             float delta_time, float floor_y, CDeformableModelInstance *model) {
    float unseen_time = state.followed_time;
    const bool unseen_long = state.followed_frames > 1 && state.followed_time > kLongestUnseen;
    state.followed = false;
    state.followed_time = 0.0f;
    state.followed_frames = 0;
    const bool moved_unseen = unseen_long && changed_while_unseen(cloth, *position, *euler, model);
    const char *why = "set up";
    if (state.settled && (moved_unseen || jumped(cloth, *position, *euler,
                                                 state.unstepped + unseen_time + delta_time))) {
        state.settled = false;
        why = moved_unseen ? "drawn again" : "jumped";
    }
    if (!state.settled) {
        settle(cloth, position, euler, floor_y, model, why);
        state.settled = true;
        state.unstepped = kStepTime;
        unseen_time = 0.0f;
    }
    float &unstepped = state.unstepped;
    unstepped = std::min(unstepped + unseen_time + delta_time, kMostStepsAFrame * kStepTime);
    const int steps = static_cast<int>(unstepped / kStepTime);
    unstepped -= static_cast<float>(steps) * kStepTime;

    // Steps taken together share out the way the character went and turned.
    const CVector3f from_position = cloth->last_position;
    const CVector3f from_euler = cloth->last_euler;
    const CVector3f moved = sub(*position, from_position);
    CVector3f turned = sub(*euler, from_euler);
    turned.y = std::remainder(turned.y, kFullTurn);
    for (int i = 1; i <= steps; ++i) {
        const float share = static_cast<float>(i) / static_cast<float>(steps);
        CVector3f at = (i == steps) ? *position : add_scaled(from_position, moved, share);
        CVector3f facing = (i == steps) ? *euler : add_scaled(from_euler, turned, share);
        core_cloth_cpp_CCloth_step_FUN_0043abb0(cloth, &at, &facing, kStepTime, floor_y, model);
    }
    place_between_steps(cloth, model, unstepped / kStepTime);
}

} // namespace

// The original set cloth up in the shape it was made in, on the body at rest,
// and stepped it only while it was drawn, so the first time a character was
// seen its cloth fell from that shape into place on screen.
extern "C" void nocturne_cloth_set_up(CCloth *cloth) {
    cloth_states().erase(cloth);
}

// The original stepped once a frame by the frame's time, so cloth swung more
// the faster the game ran. A character put somewhere new swung its cloth by
// the whole way at once.
extern "C" void nocturne_cloth_process(CCloth *cloth, CVector3f *position, CVector3f *euler,
                                       float delta_time, float floor_y,
                                       CDeformableModelInstance *model) {
    // Every cloth stepped in a frame is given its time: one line a slow frame.
    static float logged_slow_frame = 0.0f;
    if (delta_time > kLoggedSlowFrame && delta_time != logged_slow_frame) {
        DLOG("cloth", "%10.1f ms  slow frame %.1f ms", log_ms(), delta_time * 1000.0f);
    }
    logged_slow_frame = delta_time;
    move_on(cloth, cloth_states()[cloth], position, euler, delta_time, floor_y, model);
}

// The push is added to the vertex's speed, as every correction the step makes
// is, so its speed stays the distance it has moved over the step.
extern "C" void nocturne_cloth_collide_with_bones(CCloth *cloth, SClothVertex *vertex) {
    for (int i = 0; i < cloth->collide_bone_count; ++i) {
        const SClothBone &bone = cloth->collide_bones[i];
        const CVector3f &offset = bone.position_offset;
        const CVector3f from_bone = {vertex->position.x - offset.x, vertex->position.y - offset.y,
                                     vertex->position.z - offset.z};
        const CVector3f local = into_frame(bone.local_matrix, from_bone);
        CVector3f surface_local;
        if (nocturne_cloth_push_out_of_bone(&bone, &local, &surface_local) == 0) {
            continue;
        }
        const CVector3f back = out_of_frame(bone.local_matrix, surface_local);
        const CVector3f surface = {offset.x + back.x, offset.y + back.y, offset.z + back.z};
        vertex->secondary_velocity.x += (surface.x - vertex->position.x) * cloth->inv_delta_time;
        vertex->secondary_velocity.y += (surface.y - vertex->position.y) * cloth->inv_delta_time;
        vertex->secondary_velocity.z += (surface.z - vertex->position.z) * cloth->inv_delta_time;
        vertex->position = surface;
        vertex->body_collision = 1;
    }
}

// The original pushed a vertex to 1.05 times the bone's radius, past its
// surface, so cloth resting on the body bounced off it. On a bone wider than
// deep it put the vertex at the angle it was at, not out along its own line
// from the axis, so each touch also slid the vertex round the bone. And its
// rough square root left a vertex up to 6% inside a bone alone.
extern "C" int nocturne_cloth_push_out_of_bone(const SClothBone *bone, const CVector3f *local,
                                               CVector3f *surface) {
    if (!(local->z >= 0.0f && local->z <= bone->child_distance)) {
        return 0;
    }
    const double a = double(local->x) * bone->inv_radius1;
    const double b = double(local->y) * bone->inv_radius2;
    const double inside = (a * a) + (b * b);
    if (!(inside < 1.0)) {
        return 0;
    }
    if (inside == 0.0) {
        *surface = {bone->radius1, 0.0f, local->z};
        return 1;
    }
    const double out = 1.0 / std::sqrt(inside);
    *surface = {static_cast<float>(local->x * out), static_cast<float>(local->y * out), local->z};
    return 1;
}

// The original left the cloth where the character was when it was last seen,
// so it swung from there by the whole way the character had gone, all in one
// step. And it was drawn the first frame the character was seen again before
// it stepped, as it stepped only once drawn: in the shape it was last seen in,
// on a body that may since have been posed and put anywhere.
extern "C" void nocturne_cloth_list_follow(CClothList *list, CVector3f *position, CVector3f *euler,
                                           float delta_time, float floor_y) {
    for (int i = 0; i < list->count; ++i) {
        ClothState &state = cloth_states()[list->cloths[i]];
        state.followed = true;
        state.followed_position = *position;
        state.followed_euler = *euler;
        state.floor_y = floor_y;
        state.followed_time += delta_time;
        ++state.followed_frames;
    }
}

extern "C" void nocturne_cloth_list_catch_up(CClothList *list, CDeformableModelInstance *model) {
    for (int i = 0; i < list->count; ++i) {
        CCloth *cloth = list->cloths[i];
        const auto entry = cloth_states().find(cloth);
        if (entry == cloth_states().end() || !entry->second.followed) {
            continue;
        }
        ClothState &state = entry->second;
        CVector3f position = state.followed_position;
        CVector3f euler = state.followed_euler;
        move_on(cloth, state, &position, &euler, 0.0f, state.floor_y, model);
    }
}

// The original kept cloth off the body with its bones alone, and they are
// thinner than the body they stand for, so a coat sank into the arms, chest
// and legs it lay against.
extern "C" void nocturne_cloth_push_out_of_body(CCloth *cloth, CDeformableModelInstance *model) {
    if (model == nullptr || model->model_ptr == nullptr) {
        return;
    }
    const CDeformableModel &body = *model->model_ptr;
    const int vertex_count = body.vertex_count[0];
    const SVert *verts = body.vertex_data_ptr[0];
    const SInputFace *faces = body.tri_data_ptr[0];
    if (vertex_count <= 0 || verts == nullptr || faces == nullptr) {
        return;
    }

    // The body where it is this step, posed as the cloth's pinned vertices are.
    static std::vector<CVector3f> skinned;
    static std::vector<char> on_cloth_bone;
    skinned.assign(static_cast<size_t>(vertex_count), CVector3f{0.0f, 0.0f, 0.0f});
    on_cloth_bone.assign(static_cast<size_t>(vertex_count), 0);
    for (int i = 0; i < vertex_count; ++i) {
        const SVert &vertex = verts[i];
        CVector3f &out = skinned[static_cast<size_t>(i)];
        for (int k = 0; k < vertex.num_bone_influences; ++k) {
            const CVector3f p =
                transform(model->bone_transform.bone_model_matrices[vertex.bone_indices[k]],
                          vertex.bone_offsets[k]);
            out = add_scaled(out, p, vertex.bone_weights[k]);
        }
        on_cloth_bone[static_cast<size_t>(i)] = is_cloth_bone(*cloth, main_bone(vertex)) ? 1 : 0;
    }

    static std::vector<BodyTriangle> triangles;
    triangles.clear();
    for (int t = 0; t < body.tri_count[0]; ++t) {
        const STrianglePackedIndices &f = faces[t].vertex_indices;
        const int idx[3] = {f.vertex_index_0, f.vertex_index_1, f.vertex_index_2};
        if (idx[0] >= vertex_count || idx[1] >= vertex_count || idx[2] >= vertex_count) {
            continue;
        }
        const int on_bone = on_cloth_bone[static_cast<size_t>(idx[0])] +
                            on_cloth_bone[static_cast<size_t>(idx[1])] +
                            on_cloth_bone[static_cast<size_t>(idx[2])];
        if (on_bone < 2) {
            continue;
        }
        BodyTriangle tri;
        float radius_squared = 0.0f;
        tri.centre = {0.0f, 0.0f, 0.0f};
        for (int k = 0; k < 3; ++k) {
            tri.corners[k] = skinned[static_cast<size_t>(idx[k])];
            tri.centre = add_scaled(tri.centre, tri.corners[k], 1.0f / 3.0f);
        }
        const CVector3f n =
            cross(sub(tri.corners[1], tri.corners[0]), sub(tri.corners[2], tri.corners[0]));
        const float length = std::sqrt(dot(n, n));
        if (!(length > 0.0f)) {
            continue;
        }
        tri.normal = {n.x / length, n.y / length, n.z / length};
        for (const CVector3f &corner : tri.corners) {
            const CVector3f out = sub(corner, tri.centre);
            radius_squared = std::fmax(radius_squared, dot(out, out));
        }
        tri.radius = std::sqrt(radius_squared);
        triangles.push_back(tri);
    }

    for (int i = 0; i < cloth->model.vertex_count; ++i) {
        SClothVertex &vertex = cloth->vertices[i];
        if (vertex.locked != 0) {
            continue;
        }
        const BodyTriangle *nearest = nullptr;
        CVector3f nearest_point = {0.0f, 0.0f, 0.0f};
        float nearest_distance = kBodyReach;
        for (const BodyTriangle &tri : triangles) {
            const CVector3f to_centre = sub(vertex.position, tri.centre);
            const float reach = nearest_distance + tri.radius;
            if (dot(to_centre, to_centre) >= reach * reach) {
                continue;
            }
            const CVector3f q = closest_on_triangle(vertex.position, tri);
            const CVector3f d = sub(vertex.position, q);
            const float distance = std::sqrt(dot(d, d));
            if (distance < nearest_distance) {
                nearest = &tri;
                nearest_point = q;
                nearest_distance = distance;
            }
        }
        if (nearest == nullptr) {
            continue;
        }
        const float outside = dot(sub(vertex.position, nearest_point), nearest->normal);
        if (!(outside < kBodyClearance)) {
            continue;
        }
        vertex.position = add_scaled(nearest_point, nearest->normal, kBodyClearance);
        const float inward = dot(vertex.secondary_velocity, nearest->normal);
        if (inward < 0.0f) {
            vertex.secondary_velocity =
                add_scaled(vertex.secondary_velocity, nearest->normal, -inward);
        }
    }
}

// The original drew cloth at its true depth, and a coat lies on the body
// closer than the depth buffer can tell apart, so the body showed through it
// in patches that came and went as it moved.
extern "C" void nocturne_cloth_draw_nearer(int count) {
    if (g_CDemonRendererPtr2 == nullptr) {
        return;
    }
    SRenderVertex *vertices = g_CDemonRendererPtr2->vertex_buffer_ptr;
    for (int i = 0; i < count; ++i) {
        SProjectedVertex &p = vertices[i].projected_vertex;
        // Cloth all but touching the camera keeps its depth: pulled, it would
        // reach the camera or pass it.
        if (p.transformed_z <= 2 * kDepthPull) {
            continue;
        }
        // Along its line of sight: moving the depth alone would move a
        // vertex near a screen edge across it for the clipper, which tests x
        // and y against the depth, and cut the cloth there. Scaled toward
        // zero, a vertex inside an edge stays inside it.
        const int64_t nearer = p.transformed_z - kDepthPull;
        p.transformed_x = static_cast<int>(p.transformed_x * nearer / p.transformed_z);
        p.transformed_y = static_cast<int>(p.transformed_y * nearer / p.transformed_z);
        p.transformed_z = static_cast<int>(nearer);
        if ((static_cast<unsigned>(p.screen_x) & kClippedBit) == 0) {
            p.inv_z = kInverseDepthNumerator / p.transformed_z;
        }
    }
}

#endif // !NOCTURNE_AUTHENTIC_CLOTH
