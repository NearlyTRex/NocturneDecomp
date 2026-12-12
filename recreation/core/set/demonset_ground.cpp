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
#include "core/dtrace/dtrace.h"
#include "core/dtri/demontriangle.h"
#include "core/dtri/dtri.h"
#include "core/set/demonset.h"
#include "core/spike/spike.h"

#include <algorithm>
#include <array>
#include <cmath>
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
// The ground type a sweep leaves the set with.
constexpr int kSweptGroundType = 1;
// The least a cylinder already within another is pushed out by, as a fraction of its sweep.
constexpr double kLeastOverlap = -0.001;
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

// The box's twelve triangles, turned and placed in the world, are each tested against the swept
// cylinder.
// nocedit 0x00573140
// nocturne 0x00510710
// bw1 0x005580d0
// bw2 0x00536cb0
// bw3 0x0053da90
bool CDemonSet::testOBBCylinderCollision(SIntersectXZCylinder &cylinder,
                                         const CBoundingBox3D &bounding_box,
                                         const common::CVector3f &position,
                                         const common::CMatrix3x3f &orientation_matrix) {
    const float before = cylinder.closest_t;
    std::array<common::CVector3f, CBoundingBox3D::kCorners> corners;
    for (std::uint32_t i = 0; i < CBoundingBox3D::kCorners; ++i) {
        const common::CVector3f turned =
            orientation_matrix.transformVector(bounding_box.getCorner(i));
        corners[i] = {
            .x = turned.x + position.x, .y = turned.y + position.y, .z = turned.z + position.z};
    }
    for (const auto &face : kBoxFaces) {
        for (const auto &[first, second, third] : face) {
            CDemonTriangle triangle;
            triangle.buildCollision(corners[first], corners[second], corners[third]);
            cylinderTriangleTest(triangle, cylinder);
        }
    }
    return cylinder.closest_t < before;
}

// The geometry is met first, unless the cylinder doesn't move; then each collidable actor the set
// doesn't pass by whose box in the world reaches the box the sweep covers. The way the nearest
// met pushes back is kept, of length 1, and it is the actor met when it is one. The ray met them
// as a body's, setRayType not keeping any other yet.
// deferred: the met part and bone cleared, with CDemonSet::raycast, which keeps them
// deferred: the set's ray type and laser handed to the actors' collision tests, with
//   CDemonSet::setRayType and setRayTypeLaser
// nocedit 0x00573470
// nocturne 0x00510a40
// bw1 0x00558450
// bw2 0x00537030
// bw3 0x0053de10
float CDemonSet::testCylinderCollision(float start_x, float start_z, float dir_x, float dir_z,
                                       float radius, float bottom_y, float top_y) {
    SIntersectXZCylinder cylinder =
        initIntersectionCylinder(start_x, start_z, dir_x, dir_z, radius, bottom_y, top_y);
    if (dir_x != 0.0F || dir_z != 0.0F) {
        owners_.raytrace.testCylinderCollision(cylinder);
    }
    ray_state_.ground_type = kSweptGroundType;
    ray_state_.collision_actor = nullptr;
    if (ray_state_.rays_meet_actors) {
        CBoundingBox3D reach{
            .min = {.x = cylinder.center_x - radius,
                    .y = bottom_y,
                    .z = cylinder.center_z - radius},
            .max = {.x = cylinder.center_x + radius, .y = top_y, .z = cylinder.center_z + radius}};
        (dir_x <= 0.0F ? reach.min.x : reach.max.x) += dir_x;
        (dir_z <= 0.0F ? reach.min.z : reach.max.z) += dir_z;
        for (CDemonActor *actor : collidable_actors_) {
            if (isActorIgnored(*actor)) {
                continue;
            }
            SCollisionInfo collision_info;
            const ECollisionType collision_type = actor->getCollisionType(&collision_info);
            if (collision_type == ECollisionType::kNone ||
                !reach.doesBoxIntersect(
                    actor->getWorldBoundingBox(collision_info, collision_type))) {
                continue;
            }
            if (actorMeetsCylinder(*actor, collision_info, collision_type, cylinder)) {
                ray_state_.collision_actor = actor;
            }
        }
    }
    if (cylinder.closest_t <= 1.0F) {
        common::CVector3f &push = cylinder.push_normal;
        const float length = std::sqrt((push.z * push.z) + (push.y * push.y) + (push.x * push.x));
        if (length > 0.0F) {
            const float inverse = 1.0F / length;
            push = {.x = push.x * inverse, .y = push.y * inverse, .z = push.z * inverse};
        } else {
            push = {};
        }
        ray_state_.collision_normal = push;
    }
    return cylinder.closest_t;
}

// An actor with exact triangles is met by them, one met as a mesh by its box's triangles, one of
// its own shape as it says, in its own frame, and a cylinder as a circle swept towards it or
// already within it, which pushes the cylinder out. The original quit for a type of no other,
// which the type can't hold.
bool CDemonSet::actorMeetsCylinder(CDemonActor &actor, const SCollisionInfo &collision_info,
                                   ECollisionType collision_type, SIntersectXZCylinder &cylinder) {
    const common::CVector3f &position = actor.getLocation().position;
    const auto take = [&cylinder](const SIntersectXZCylinder &met,
                                  const common::CVector3f &push_normal) {
        if (!(met.closest_t < cylinder.closest_t)) {
            return false;
        }
        cylinder.closest_t = met.closest_t;
        cylinder.push_normal = push_normal;
        return true;
    };
    if (collision_info.keyframed_model != nullptr) {
        CKeyFramedModel &model = collision_info.keyframed_model->getModelPtr();
        if (model.getCollisionTriangles().empty()) {
            common::displayErrorAndQuit(std::format(
                "info.keyFramedModelInstancePtr != NULL, but {} doesn't have exact collision",
                model.getModelFilename()));
        }
        SIntersectXZCylinder local =
            initIntersectionCylinder(cylinder.center_x - position.x, cylinder.center_z - position.z,
                                     cylinder.dir_x, cylinder.dir_z, cylinder.radius,
                                     cylinder.bottom_y - position.y, cylinder.top_y - position.y);
        local.closest_t = cylinder.closest_t;
        model.intersectCylinder(0, local, actor.getOrientation());
        return take(local, local.push_normal);
    }
    if (collision_type == ECollisionType::kMesh) {
        CBoundingBox3D box;
        actor.getBoundingBox(&box);
        return testOBBCylinderCollision(cylinder, box, position, actor.getOrientationMatrix());
    }
    if (collision_type == ECollisionType::kCustom) {
        common::CVector3f world_start{.x = cylinder.center_x, .y = 0.0F, .z = cylinder.center_z};
        common::CVector3f start;
        actor.worldToLocalPoint(&start, &world_start);
        common::CVector3f world_sweep{.x = cylinder.dir_x, .y = 0.0F, .z = cylinder.dir_z};
        common::CVector3f sweep;
        actor.inverseTransformVector(&sweep, &world_sweep);
        SIntersectXZCylinder local =
            initIntersectionCylinder(start.x, start.z, sweep.x, sweep.z, cylinder.radius,
                                     cylinder.bottom_y - position.y, cylinder.top_y - position.y);
        local.closest_t = cylinder.closest_t;
        actor.customIntersectCylinderXZ(&local);
        common::CVector3f push_normal;
        actor.transformVector(&push_normal, &local.push_normal);
        return take(local, push_normal);
    }
    const float bottom = collision_info.cylinder_bottom_y + position.y;
    const float top = collision_info.cylinder_top_y + position.y;
    const bool heights_overlap = bottom < cylinder.top_y && cylinder.bottom_y < top;
    if (!heights_overlap) {
        return false;
    }
    const float to_x = position.x - cylinder.center_x;
    const float to_z = position.z - cylinder.center_z;
    const float reach = collision_info.cylinder_radius + cylinder.radius;
    const float reach_squared = reach * reach;
    const float apart_squared = (to_z * to_z) + (to_x * to_x);
    if (!(reach_squared <= apart_squared)) {
        // Already within it: pushed straight out, at least a little.
        const float overlap = static_cast<float>(
            std::min(std::sqrt(static_cast<double>(apart_squared)) - static_cast<double>(reach),
                     kLeastOverlap));
        if (!(overlap < cylinder.closest_t)) {
            return false;
        }
        cylinder.push_normal = {.x = -to_x, .y = 0.0F, .z = -to_z};
        cylinder.closest_t = overlap;
        return true;
    }
    // The sweep's line passes nearest the other's middle ahead; it meets the other where the
    // circles first touch, that far back along the line.
    const float ahead = (to_z * cylinder.normal_z) + (to_x * cylinder.normal_x);
    if (!(ahead > 0.0F)) {
        return false;
    }
    const float nearest_x = (cylinder.normal_x * ahead) + cylinder.center_x;
    const float nearest_z = (cylinder.normal_z * ahead) + cylinder.center_z;
    const float off_x = position.x - nearest_x;
    const float off_z = position.z - nearest_z;
    const float off_squared = (off_z * off_z) + (off_x * off_x);
    if (!(off_squared < reach_squared)) {
        return false;
    }
    const float back = std::sqrt(reach_squared - off_squared);
    const float meet_x = nearest_x - (cylinder.normal_x * back);
    const float meet_z = nearest_z - (cylinder.normal_z * back);
    const float along = std::abs(cylinder.dir_x) <= std::abs(cylinder.dir_z)
                            ? (meet_z - cylinder.center_z) / cylinder.dir_z
                            : (meet_x - cylinder.center_x) / cylinder.dir_x;
    const bool nearest_in_sweep = along >= 0.0F && along < cylinder.closest_t && along <= 1.0F;
    if (!nearest_in_sweep) {
        return false;
    }
    cylinder.push_normal = {.x = meet_x - position.x, .y = 0.0F, .z = meet_z - position.z};
    cylinder.closest_t = along;
    return true;
}

CDemonActor *CDemonSet::getCollisionActor() const {
    return ray_state_.collision_actor;
}

const common::CVector3f &CDemonSet::getCollisionNormal() const {
    return ray_state_.collision_normal;
}

const common::CVector3f &CDemonSet::getCameraPosition() const {
    return owners_.camera.getPosition();
}

int CDemonSet::getCollisionGroundType() const {
    return ray_state_.ground_type;
}

CDemonActor *CDemonSet::getProcessingActor() const {
    return processing_actor_;
}

} // namespace nocturne::core
