#include "common/error/error.h"
#include "common/math/vector3f.h"
#include "core/actor/actor_functions.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/groundtype.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/dtrace/demonraytrace.h"
#include "core/dtri/demontriangle.h"
#include "core/dtri/dtri.h"
#include "core/set/demonset.h"
#include "core/spike/spike.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <format>

namespace nocturne::core {
namespace {

// How many states the stack keeps, and how many actors the set passes by.
constexpr std::size_t kRaytraceStackDepth = 5;
constexpr std::size_t kMostIgnored = 10;
// How far above the position the ground is looked for from, and how far below that actors are.
constexpr float kGroundSearchAbove = 2.0F;
constexpr float kActorSearchBelow = -10.0F;
constexpr common::CVector3f kUp{.x = 0.0F, .y = 1.0F, .z = 0.0F};
// The geometry's ground type that takes the set's default.
constexpr int kUnsetGroundType = 0;
// Each face of a box as two triangles, by its corners as CBoundingBox3D::getCorner numbers them.
constexpr std::array<std::array<std::array<std::size_t, 3>, 2>, 6> kBoxFaces{{
    {{{0, 4, 6}, {0, 6, 2}}},
    {{{1, 3, 7}, {1, 7, 5}}},
    {{{0, 1, 5}, {0, 5, 4}}},
    {{{2, 6, 7}, {2, 7, 3}}},
    {{{0, 2, 3}, {0, 3, 1}}},
    {{{4, 5, 7}, {4, 7, 6}}},
}};

} // namespace

// The original wrote a sixth state past its stack's end.
// nocedit 0x00573e10
// nocturne 0x005113e0
// bw1 0x00558eb0
// bw2 0x00537a90
// bw3 0x0053e870
void CDemonSet::pushRaytraceState() {
    if (ray_state_stack_.size() >= kRaytraceStackDepth) {
        common::displayErrorAndQuit("CDemonSet::pushRaytraceState - stack full");
    }
    ray_state_stack_.push_back(ray_state_);
}

// nocedit 0x00573fc0
// nocturne 0x00511590
// bw1 0x00559060
// bw2 0x00537c40
// bw3 0x0053ea20
void CDemonSet::popRaytraceState() {
    if (ray_state_stack_.empty()) {
        common::displayErrorAndQuit("CDemonSet::popRaytraceState - stack empty");
    }
    ray_state_ = ray_state_stack_.back();
    ray_state_stack_.pop_back();
}

// nocedit 0x00574170
// nocturne 0x00511740
// bw1 0x00559210
// bw2 0x00537df0
// bw3 0x0053ebd0
void CDemonSet::skipExactCollisions() {
    ray_state_.skip_exact_collisions = true;
}

// No actor is nothing to pass by.
// nocedit 0x005741b0
// nocturne 0x00511780
// bw1 0x00559250
// bw2 0x00537e30
// bw3 0x0053ec10
void CDemonSet::ignore(CDemonActor *actor) {
    if (actor == nullptr || !ray_state_.rays_meet_actors) {
        return;
    }
    if (ray_state_.ignored.size() >= kMostIgnored) {
        common::displayErrorAndQuit("CDemonSet::ignore - ignore list is full");
    }
    ray_state_.ignored.push_back(actor);
}

// nocedit 0x00574220
// nocturne 0x005117f0
// bw1 0x005592c0
// bw2 0x00537ea0
// bw3 0x0053ec80
void CDemonSet::enableCollision() {
    ray_state_.characters_passed = true;
}

// nocedit 0x00572e20
// nocturne 0x005103f0
// bw1 0x00557db0
// bw2 0x00536990
// bw3 0x0053d770
bool CDemonSet::isActorIgnored(const CDemonActor &actor) const {
    if (ray_state_.characters_passed && isOfClassHash(&actor, CCharacter::kType.name_hash)) {
        return true;
    }
    return std::ranges::find(ray_state_.ignored, &actor) != ray_state_.ignored.end();
}

// Each collidable actor the set doesn't pass by, but spikes, is met when its box in the world
// reaches the line the search runs down. The original meant a box the cylinder's width from 2
// above the position to 10 below that, but its min was overwritten by its max, leaving the line
// up the cylinder's corner furthest along x and z.
// deferred: the met part and bone cleared, with CDemonSet::raycast, which keeps them
// nocedit 0x005716b0
// nocturne 0x0050ec80
// bw1 0x005562c0
// bw2 0x00534ea0
// bw3 0x0053bc80
float CDemonSet::processCollisionTypes(const common::CVector3f &position, float radius) {
    const CDemonRaytrace::SGround ground =
        radius > 0.0F ? owners_.raytrace.cylinderGroundCheck(position, radius)
                      : owners_.raytrace.getGroundHeight(position);
    ray_state_.ground_type =
        ground.ground_type == kUnsetGroundType ? default_ground_type_ : ground.ground_type;
    ray_state_.collision_normal = ground.normal;
    ray_state_.collision_actor = nullptr;
    float height = ground.height;
    if (!ray_state_.rays_meet_actors) {
        return height;
    }
    const common::CVector3f top{
        .x = position.x, .y = position.y + kGroundSearchAbove, .z = position.z};
    const common::CVector3f corner{.x = top.x + radius, .y = top.y, .z = top.z + radius};
    const CBoundingBox3D reach{
        .min = {.x = corner.x, .y = corner.y + kActorSearchBelow, .z = corner.z}, .max = corner};
    for (CDemonActor *actor : collidable_actors_) {
        if (isActorIgnored(*actor) || isOfClassHash(actor, CSpike::kType.name_hash)) {
            continue;
        }
        SCollisionInfo collision_info;
        const ECollisionType collision_type = actor->getCollisionType(&collision_info);
        if (collision_type == ECollisionType::kNone ||
            !reach.doesBoxIntersect(actor->getWorldBoundingBox(collision_info, collision_type))) {
            continue;
        }
        if (actorFloorHeight(*actor, collision_info, collision_type, top, radius, height)) {
            ray_state_.collision_actor = actor;
        }
    }
    if (ray_state_.collision_actor != nullptr) {
        ray_state_.ground_type = static_cast<int>(ray_state_.collision_actor->getGroundType());
    }
    return height;
}

// An actor with exact triangles is stood on by them, facing up; one met as a mesh by its box's
// twelve triangles, the face last stood on facing the way its second triangle does, turned by
// the actor again; one of its own shape as it says, facing up. A cylinder is never stood on. The
// original quit for a type of no other, which the type can't hold.
bool CDemonSet::actorFloorHeight(CDemonActor &actor, const SCollisionInfo &collision_info,
                                 ECollisionType collision_type, const common::CVector3f &top,
                                 float radius, float &height) {
    const common::CVector3f &position = actor.getLocation().position;
    const auto stand_on = [&height, &position, this](float actor_height) {
        height = actor_height + position.y;
        ray_state_.collision_normal = kUp;
    };
    if (!ray_state_.skip_exact_collisions && collision_info.keyframed_model != nullptr) {
        CKeyFramedModel &model = collision_info.keyframed_model->getModelPtr();
        if (model.getCollisionTriangles().empty()) {
            common::displayErrorAndQuit(std::format(
                "info.keyFramedModelInstancePtr != NULL, but {} doesn't have exact collision",
                model.getModelFilename()));
        }
        const common::CVector3f local{
            .x = top.x - position.x, .y = top.y - position.y, .z = top.z - position.z};
        float actor_height = height - position.y;
        if (!model.getFloorHeight(0, local, radius, actor_height, actor.getOrientation())) {
            return false;
        }
        stand_on(actor_height);
        return true;
    }
    if (collision_type == ECollisionType::kCustom) {
        common::CVector3f local;
        common::CVector3f world = top;
        actor.worldToLocalPoint(&local, &world);
        float actor_height = height - position.y;
        if (actor.customGetFloorHeight(&local, radius, &actor_height) == 0) {
            return false;
        }
        stand_on(actor_height);
        return true;
    }
    if (collision_type != ECollisionType::kMesh) {
        return false;
    }
    CBoundingBox3D box;
    actor.getBoundingBox(&box);
    std::array<common::CVector3f, CBoundingBox3D::kCorners> corners;
    for (std::uint32_t i = 0; i < CBoundingBox3D::kCorners; ++i) {
        common::CVector3f corner = box.getCorner(i);
        actor.localToWorldPoint(&corners[i], &corner);
    }
    bool met = false;
    common::CVector3f facing;
    for (const auto &face : kBoxFaces) {
        bool face_met = false;
        CDemonTriangle triangle;
        for (const auto &[first, second, third] : face) {
            triangle.buildCollision(corners[first], corners[second], corners[third]);
            if (rayTriangleFloorTest(triangle, top, radius, height)) {
                face_met = true;
            }
        }
        if (face_met) {
            facing = {.x = -triangle.normal.x, .y = -triangle.normal.y, .z = -triangle.normal.z};
            met = true;
        }
    }
    if (met) {
        actor.transformVector(&ray_state_.collision_normal, &facing);
    }
    return met;
}

CDemonActor *CDemonSet::getCollisionActor() const {
    return ray_state_.collision_actor;
}

const common::CVector3f &CDemonSet::getCollisionNormal() const {
    return ray_state_.collision_normal;
}

int CDemonSet::getCollisionGroundType() const {
    return ray_state_.ground_type;
}

CDemonActor *CDemonSet::getProcessingActor() const {
    return processing_actor_;
}

} // namespace nocturne::core
