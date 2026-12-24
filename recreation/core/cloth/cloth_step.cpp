#include "common/math/extendedfloat.h"
#include "common/math/matrix3x3f.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor_functions.h"
#include "core/chain/chain_functions.h"
#include "core/cloth/cloth.h"
#include "core/cloth/cloth_functions.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/xform/xform.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using X = common::CExtendedFloat;

// A floor this high or higher is none.
constexpr float kNoFloor = 9999.0F;
constexpr float kFarBelow = -9999.0F;
// How many times the ties are pulled back into shape after the points move.
constexpr int kConstraintPasses = 5;

X widen(float value) {
    return X(static_cast<double>(value));
}

// y, then x, then z, as the original sums each row's products on the x87.
X dotYXZ(const common::CVector3f &v, float x, float y, float z) {
    return ((widen(v.y) * widen(y)) + (widen(v.x) * widen(x))) + (widen(v.z) * widen(z));
}

// The bone's frame within its parent bone as the model is now posed.
// nocedit 0x0043a2b0
// bw1 0x0043fbd0
// bw2 0x005af3b0
// bw3 0x0043d830
void computeBoneTransform(SClothBone &bone, const CDeformableModelInstance &model) {
    const common::CMatrix3x4f in_parent = multiplyMatrix3x4(
        inverse(
            model.getPose().bone_model_matrices[static_cast<std::size_t>(bone.parent_bone_index)]),
        bone.world_matrix);
    for (std::size_t r = 0; r < 3; ++r) {
        bone.local_matrix.m[r] = {
            .x = in_parent.m[0][r], .y = in_parent.m[1][r], .z = in_parent.m[2][r]};
    }
    const common::CMatrix3x4f back = inverse(in_parent);
    bone.position_offset = {.x = back.m[0][3], .y = back.m[1][3], .z = back.m[2][3]};
}

// Where the pin's bones have it in the pose.
common::CVector3f getPinnedPosition(const SClothVertex &pin, const SPose &pose) {
    common::CVector3f position;
    for (std::size_t k = 0; std::cmp_less(k, pin.bone_influence_count); ++k) {
        const common::CVector3f p = transformVector3x4(
            pin.bone_positions[k],
            pose.bone_model_matrices[static_cast<std::size_t>(pin.bone_index[k])]);
        const float weight = pin.bone_weights[k];
        position = {.x = position.x + (p.x * weight),
                    .y = position.y + (p.y * weight),
                    .z = position.z + (p.z * weight)};
    }
    return position;
}

} // namespace

// The original stepped once a frame by the frame's time, so cloth swung more the faster the game
// ran. Steps taken together share out the character's movement and turn, the turn the short way
// round, the last step where the character now is. The original set cloth up in the shape it was
// made in, on the body at rest, and moved it on only while it was drawn, so the first time a
// character was seen its cloth fell from that shape into place on screen. A character put
// somewhere new swung its cloth by the whole way at once. Stepping 30 times a second, drawn between
// steps, and settling are the enhanced game's (the decomp's NOCTURNE_AUTHENTIC_CLOTH).
// deferred: a cloth just settled given a whole step's time, so it steps at once rather than being
//   drawn between its last two settle steps, with CCloth::process (the decomp's
//   NOCTURNE_AUTHENTIC_CLOTH)
// deferred: the cloth log's settle and slow-frame lines, with a cloth channel in platform/log.h
//   (the decomp's NOCTURNE_AUTHENTIC_CLOTH)
// nocedit 0x0043ab80
void CCloth::process(const common::CVector3f &position, const common::CVector3f &euler,
                     float delta_time, float floor_y, CDeformableModelInstance *model_ptr,
                     const common::CVector3f &wind) {
    float unseen_time = followed_time_;
    const bool unseen_long = followed_frames_ > 1 && followed_time_ > kLongestUnseen;
    followed_ = false;
    followed_time_ = 0.0F;
    followed_frames_ = 0;
    const float elapsed = unstepped_time_ + unseen_time + delta_time;
    const float distance = std::hypot(position.x - last_position_.x, position.y - last_position_.y,
                                      position.z - last_position_.z);
    const float turn = std::abs(normalizeAngleToPi(euler.y - last_euler_.y));
    const bool jumped = distance > kFastestMove * elapsed || turn > kFastestTurn * elapsed;
    const bool changed_unseen =
        unseen_long && (distance > kMovedUnseen || turn > kTurnedUnseen ||
                        (model_ptr != nullptr && havePinsMoved(*model_ptr)));
    if (jumped || changed_unseen) {
        settled_ = false;
    }
    if (!settled_) {
        settle(position, euler, floor_y, model_ptr, wind);
        settled_ = true;
        unseen_time = 0.0F;
    }
    unstepped_time_ =
        std::min(unstepped_time_ + unseen_time + delta_time, kMostStepsAFrame * kStepTime);
    const int steps = static_cast<int>(unstepped_time_ / kStepTime);
    unstepped_time_ -= static_cast<float>(steps) * kStepTime;
    const common::CVector3f from_position = last_position_;
    const common::CVector3f from_euler = last_euler_;
    const common::CVector3f moved = {.x = position.x - from_position.x,
                                     .y = position.y - from_position.y,
                                     .z = position.z - from_position.z};
    const common::CVector3f turned = {.x = euler.x - from_euler.x,
                                      .y = normalizeAngleToPi(euler.y - from_euler.y),
                                      .z = euler.z - from_euler.z};
    const auto shared = [](const common::CVector3f &from, const common::CVector3f &way,
                           float share) {
        return common::CVector3f{.x = from.x + (way.x * share),
                                 .y = from.y + (way.y * share),
                                 .z = from.z + (way.z * share)};
    };
    for (int i = 1; i < steps; ++i) {
        const float share = static_cast<float>(i) / static_cast<float>(steps);
        step(shared(from_position, moved, share), shared(from_euler, turned, share), kStepTime,
             floor_y, model_ptr, wind);
    }
    if (steps > 0) {
        step(position, euler, kStepTime, floor_y, model_ptr, wind);
    }
    if (model_ptr != nullptr) {
        followPins(*model_ptr);
    }
    movePointsToModelBetweenSteps(unstepped_time_ / kStepTime);
}

void CCloth::settle(const common::CVector3f &position, const common::CVector3f &euler,
                    float floor_y, CDeformableModelInstance *model_ptr,
                    const common::CVector3f &wind) {
    last_position_ = position;
    last_euler_ = euler;
    int still = 0;
    for (int i = 0; i < kMostSettleSteps && still < kStillSteps; ++i) {
        step(position, euler, kStepTime, floor_y, model_ptr, wind);
        still = wasStepStill() ? still + 1 : 0;
    }
}

bool CCloth::wasStepStill() const {
    float moved = 0.0F;
    int free_points = 0;
    for (const SClothVertex &vertex : vertices_) {
        if (!vertex.locked) {
            moved += std::hypot(vertex.position.x - vertex.previous_position.x,
                                vertex.position.y - vertex.previous_position.y,
                                vertex.position.z - vertex.previous_position.z);
            ++free_points;
        }
    }
    return moved <= kStillEnough * static_cast<float>(free_points);
}

// The original left the cloth where the character was when it was last seen, so it swung from
// there by the whole way the character had gone, all in one step. And it was drawn the first frame
// the character was seen again before it was moved on, as it was moved on only once drawn: in the
// shape it was last seen in, on a body that may since have been posed and put anywhere.
void CCloth::follow(const common::CVector3f &position, const common::CVector3f &euler,
                    float delta_time, float floor_y, const common::CVector3f &wind) {
    followed_ = true;
    followed_position_ = position;
    followed_euler_ = euler;
    followed_floor_y_ = floor_y;
    followed_wind_ = wind;
    followed_time_ += delta_time;
    ++followed_frames_;
}

void CCloth::catchUp(CDeformableModelInstance *model_ptr) {
    if (!followed_) {
        return;
    }
    const common::CVector3f position = followed_position_;
    const common::CVector3f euler = followed_euler_;
    process(position, euler, 0.0F, followed_floor_y_, model_ptr, followed_wind_);
}

// Each point's place before the step is kept, to draw it between steps. The original's shortest
// step, a hundredth of a second, is shorter than every step taken. A point held by a bone's end is
// put there, as the model posed the bone when it was last followed. The cloth's own wind is added
// to the fog's and then calms. Last, a point a little inside the body is put just outside it, by
// pushOutOfBody as the enhanced game does (the decomp's NOCTURNE_AUTHENTIC_CLOTH).
// unverified: the pins' skinned sums, not run against the original with a model
// nocedit 0x0043abb0
void CCloth::step(const common::CVector3f &position, const common::CVector3f &euler,
                  float delta_time, float floor_y, CDeformableModelInstance *model_ptr,
                  const common::CVector3f &wind) {
    if (floor_y >= kNoFloor) {
        floor_y = kFarBelow;
    }
    inv_delta_time_ = 1.0F / delta_time;
    floor_y_ = floor_y - position.y;
    if (model_ptr != nullptr) {
        followBones(*model_ptr);
    }
    for (SClothVertex &vertex : vertices_) {
        if (vertex.collide_bone_index == -1) {
            continue;
        }
        const SClothBone &bone =
            collide_bones_.at(static_cast<std::size_t>(vertex.collide_bone_index));
        const common::CVector3f end = bone.local_matrix.transformVector({.z = bone.child_distance});
        vertex.position = {.x = bone.position_offset.x + end.x,
                           .y = bone.position_offset.y + end.y,
                           .z = bone.position_offset.z + end.z};
    }
    common::CMatrix3x3f turn;
    turn.buildRotationMatrix(euler);
    const double wind_length = std::sqrt(dotYXZ(wind, wind.x, wind.y, wind.z).toDouble());
    common::CVector3f wind_direction;
    if (!(wind_length <= 0.0)) {
        const X inverse_length = X(1.0) / widen(static_cast<float>(wind_length));
        wind_direction = {.x = (widen(wind.x) * inverse_length).toFloat(),
                          .y = (widen(wind.y) * inverse_length).toFloat(),
                          .z = (widen(wind.z) * inverse_length).toFloat()};
    }
    // Only the wind blowing against the character's facing blows the cloth.
    const float facing =
        std::min(dotYXZ(wind_direction, turn.m[0].z, turn.m[1].z, turn.m[2].z).toFloat(), 0.0F);
    const float against = facing * -1.0F;
    const common::CVector3f fog_blown = turn.transformVectorTranspose(
        {.x = wind.x * against, .y = wind.y * against, .z = wind.z * against});
    const common::CVector3f blown = {.x = fog_blown.x + wind_velocity_.x,
                                     .y = fog_blown.y + wind_velocity_.y,
                                     .z = fog_blown.z + wind_velocity_.z};
    wind_velocity_ = {};
    const common::CVector3f moved =
        turn.transformVectorTranspose({.x = position.x - last_position_.x,
                                       .y = position.y - last_position_.y,
                                       .z = position.z - last_position_.z});
    last_position_ = position;
    const X per_second = X(1.0) / widen(delta_time);
    const auto accelerate = [&per_second](const X &speed, float blow) {
        return ((speed - widen(blow)) * per_second).toFloat();
    };
    // y's speed is stored as a float before the wind is taken from it; x's and z's are not.
    const common::CVector3f acceleration = {
        .x = accelerate(widen(moved.x) * per_second, blown.x),
        .y = accelerate(widen((widen(moved.y) * per_second).toFloat()), blown.y),
        .z = accelerate(widen(moved.z) * per_second, blown.z)};
    const float yaw_change = normalizeAngleToPi(euler.y - last_euler_.y);
    const float yaw_rate = ((widen(yaw_change) * per_second) * per_second).toFloat();
    last_euler_ = euler;
    for (SClothVertex &vertex : vertices_) {
        vertex.force = {};
        vertex.body_collision = false;
        vertex.floor_collision = false;
        vertex.previous_position = vertex.position;
    }
    const common::CVector3f gravity = turn.transformVectorTranspose({.y = -weight_});
    const float mass = weight_ / gravity_;
    const float spin = yaw_rate * mass * mom_inert_;
    const X inverse_mass = X(1.0) / widen(mass);
    for (const int index : vertex_order_) {
        SClothVertex &vertex = vertices_[static_cast<std::size_t>(index)];
        if (vertex.locked) {
            continue;
        }
        vertex.secondary_velocity = {.x = dampen_ * vertex.secondary_velocity.x,
                                     .y = dampen_ * vertex.secondary_velocity.y,
                                     .z = dampen_ * vertex.secondary_velocity.z};
        vertex.force = {.x = vertex.force.x - (acceleration.x * mass * wind_area_),
                        .y = vertex.force.y - (acceleration.y * mass * wind_area_),
                        .z = vertex.force.z - (acceleration.z * mass * wind_area_)};
        vertex.force = {.x = vertex.force.x + gravity.x,
                        .y = vertex.force.y + gravity.y,
                        .z = vertex.force.z + gravity.z};
        const common::CVector3f &p = vertex.position;
        vertex.force = {.x = vertex.force.x + ((0.0F * p.y) - (p.z * spin)),
                        .y = vertex.force.y + ((0.0F * p.z) - (0.0F * p.x)),
                        .z = vertex.force.z + ((p.x * spin) - (0.0F * p.y))};
        vertex.velocity = {.x = (widen(vertex.force.x) * inverse_mass).toFloat(),
                           .y = (widen(vertex.force.y) * inverse_mass).toFloat(),
                           .z = (inverse_mass * widen(vertex.force.z)).toFloat()};
        vertex.secondary_velocity = {
            .x = vertex.secondary_velocity.x + (vertex.velocity.x * delta_time),
            .y = vertex.secondary_velocity.y + (vertex.velocity.y * delta_time),
            .z = vertex.secondary_velocity.z + (vertex.velocity.z * delta_time)};
        vertex.position = {.x = vertex.position.x + (vertex.secondary_velocity.x * delta_time),
                           .y = vertex.position.y + (vertex.secondary_velocity.y * delta_time),
                           .z = vertex.position.z + (delta_time * vertex.secondary_velocity.z)};
        applyConstraints(vertex);
    }
    for (int pass = 0; pass < kConstraintPasses; ++pass) {
        for (const int index : vertex_order_) {
            SClothVertex &vertex = vertices_[static_cast<std::size_t>(index)];
            if (!vertex.locked) {
                applyConstraints(vertex);
            }
        }
    }
    applyFriction();
    if (model_ptr != nullptr) {
        pushOutOfBody(*model_ptr);
    }
}

void CCloth::followBones(const CDeformableModelInstance &model) {
    followPins(model);
    for (SClothBone &bone : collide_bones_) {
        computeBoneTransform(bone, model);
    }
}

void CCloth::followPins(const CDeformableModelInstance &model) {
    for (const int index : locked_vertex_indices_) {
        SClothVertex &pin = vertices_[static_cast<std::size_t>(index)];
        pin.position = getPinnedPosition(pin, model.getPose());
    }
}

bool CCloth::havePinsMoved(const CDeformableModelInstance &model) const {
    return std::ranges::any_of(locked_vertex_indices_, [this, &model](int index) {
        const SClothVertex &pin = vertices_[static_cast<std::size_t>(index)];
        const common::CVector3f now = getPinnedPosition(pin, model.getPose());
        return std::hypot(now.x - pin.position.x, now.y - pin.position.y, now.z - pin.position.z) >
               kPosedUnseen;
    });
}

// Points against a bone or the floor are slowed by its friction.
void CCloth::applyFriction() {
    for (const int index : vertex_order_) {
        SClothVertex &vertex = vertices_[static_cast<std::size_t>(index)];
        common::CVector3f &v = vertex.secondary_velocity;
        if (vertex.body_collision) {
            v = {.x = body_friction_ * v.x, .y = body_friction_ * v.y, .z = body_friction_ * v.z};
        }
        if (vertex.floor_collision) {
            v = {
                .x = floor_friction_ * v.x, .y = floor_friction_ * v.y, .z = floor_friction_ * v.z};
        }
    }
}

// The floor and the ties hold the point, then each bone it has gone into pushes it out, straight
// out from its axis onto its surface, by collideWithBones as the enhanced game does (the decomp's
// NOCTURNE_AUTHENTIC_CLOTH).
// nocedit 0x0043a420
// bw1 0x0043fd50
// bw2 0x005af530
// bw3 0x0043d9b0
void CCloth::applyConstraints(SClothVertex &vertex) {
    if (vertex.position.y < floor_y_) {
        vertex.secondary_velocity.y = 0.0F;
        vertex.position.y = floor_y_;
        vertex.floor_collision = true;
    }
    for (std::size_t i = 0; i < vertex.connected_indices.size(); ++i) {
        const SClothVertex &tied = vertices_[static_cast<std::size_t>(vertex.connected_indices[i])];
        const common::CVector3f d = {.x = vertex.position.x - tied.position.x,
                                     .y = vertex.position.y - tied.position.y,
                                     .z = vertex.position.z - tied.position.z};
        const float length = fastSqrt(dotYXZ(d, d.x, d.y, d.z).toFloat());
        const float rest = vertex.rest_lengths[i];
        const X inverse_length = X(1.0) / widen(length);
        // The offset along the tie, by the amount, as the x87 holds it before the store.
        const auto along = [&d, &inverse_length](float amount) {
            return common::CVector3f{.x = (widen(d.x) * widen(amount) * inverse_length).toFloat(),
                                     .y = (widen(d.y) * widen(amount) * inverse_length).toFloat(),
                                     .z = (widen(d.z) * widen(amount) * inverse_length).toFloat()};
        };
        if (rest < length) {
            const common::CVector3f pull = along(length - rest);
            vertex.position = {.x = vertex.position.x - pull.x,
                               .y = vertex.position.y - pull.y,
                               .z = vertex.position.z - pull.z};
            vertex.secondary_velocity = {
                .x = vertex.secondary_velocity.x - (pull.x * inv_delta_time_),
                .y = vertex.secondary_velocity.y - (pull.y * inv_delta_time_),
                .z = vertex.secondary_velocity.z - (pull.z * inv_delta_time_)};
        }
        if (length < rest) {
            const common::CVector3f slack = along(rest - length);
            const common::CVector3f push = {
                .x = slack.x * spring_, .y = slack.y * spring_, .z = slack.z * spring_};
            vertex.position = {.x = vertex.position.x + push.x,
                               .y = vertex.position.y + push.y,
                               .z = vertex.position.z + push.z};
            vertex.secondary_velocity = {
                .x = vertex.secondary_velocity.x + (push.x * inv_delta_time_),
                .y = vertex.secondary_velocity.y + (push.y * inv_delta_time_),
                .z = vertex.secondary_velocity.z + (push.z * inv_delta_time_)};
        }
    }
    collideWithBones(vertex);
}

// Out onto the bone's surface, the push added to its speed as every correction of the step is, so
// its speed stays the way it has moved over the step.
void CCloth::collideWithBones(SClothVertex &vertex) {
    for (const SClothBone &bone : collide_bones_) {
        const common::CMatrix3x3f &m = bone.local_matrix;
        const common::CVector3f r = {.x = vertex.position.x - bone.position_offset.x,
                                     .y = vertex.position.y - bone.position_offset.y,
                                     .z = vertex.position.z - bone.position_offset.z};
        const std::optional<common::CVector3f> out =
            pushOutOfBone(bone, {.x = dotYXZ(r, m.m[0].x, m.m[1].x, m.m[2].x).toFloat(),
                                 .y = dotYXZ(r, m.m[0].y, m.m[1].y, m.m[2].y).toFloat(),
                                 .z = dotYXZ(r, m.m[0].z, m.m[1].z, m.m[2].z).toFloat()});
        if (!out) {
            continue;
        }
        const common::CVector3f onto = m.transformVector(*out);
        const common::CVector3f surface = {.x = bone.position_offset.x + onto.x,
                                           .y = bone.position_offset.y + onto.y,
                                           .z = bone.position_offset.z + onto.z};
        vertex.secondary_velocity = {
            .x = vertex.secondary_velocity.x + ((surface.x - vertex.position.x) * inv_delta_time_),
            .y = vertex.secondary_velocity.y + ((surface.y - vertex.position.y) * inv_delta_time_),
            .z = vertex.secondary_velocity.z + ((surface.z - vertex.position.z) * inv_delta_time_)};
        vertex.position = surface;
        vertex.body_collision = true;
    }
}

// The original kept the cloth off the body with its bones alone, and they are thinner than the
// body they stand for, so a coat sank into the arms, chest and legs it lay against. A point deeper
// than the reach is left to the bones: the nearest surface could be the body's far side.
void CCloth::pushOutOfBody(CDeformableModelInstance &model) {
    const std::span<const SLodMesh> lods = model.getModelPtr()->getLodMeshes();
    if (lods.empty()) {
        return;
    }
    std::vector<int> bones;
    bones.reserve(collide_bones_.size());
    for (const SClothBone &bone : collide_bones_) {
        bones.push_back(bone.parent_bone_index);
    }
    const std::vector<SBodyTriangle> triangles =
        bodyTrianglesOn(lods.front(), model.getPose(), bones);
    for (SClothVertex &vertex : vertices_) {
        if (vertex.locked) {
            continue;
        }
        if (const std::optional<SBodyPush> push =
                pushOffTriangles(vertex.position, triangles, kBodyReach, kBodyClearance)) {
            vertex.position = push->position;
            vertex.secondary_velocity = stopMovingAgainst(vertex.secondary_velocity, push->normal);
        }
    }
}

} // namespace nocturne::core
