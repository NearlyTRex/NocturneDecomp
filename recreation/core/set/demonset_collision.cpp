#include "common/error/error.h"
#include "common/math/vector3f.h"
#include "core/actor/actorrayhit.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/groundtype.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/dtrace/demonraytrace.h"
#include "core/set/demonset.h"

#include <algorithm>
#include <optional>

namespace nocturne::core {
namespace {

// How far below and above a point the height query's ray runs.
constexpr float kHeightQueryBelow = 1.0F;
constexpr float kHeightQueryAbove = 150.0F;
// How far along a ray actors are tested to when the geometry stops nothing: just past its end.
constexpr float kPastRayEnd = 1.01F;
// The least distance along a ray actors are tested from: none.
constexpr float kFromRayStart = -1.0F;
// The geometry's ground type that takes the set's default.
constexpr int kUnsetGroundType = 0;

// A ray as far as it reaches, and the box around it.
struct SRay {
    common::CVector3f direction;
    CBoundingBox3D box;
};

// The share of the way from the origin to the target.
SRay shortenRay(const common::CVector3f &origin, const common::CVector3f &target, float share) {
    const auto shorten = [share](float from, float to) {
        return static_cast<float>((static_cast<double>(to) - static_cast<double>(from)) *
                                  static_cast<double>(share));
    };
    SRay ray{.direction = {.x = shorten(origin.x, target.x),
                           .y = shorten(origin.y, target.y),
                           .z = shorten(origin.z, target.z)},
             .box = {.min = origin, .max = origin}};
    ray.box.expand({.x = origin.x + ray.direction.x,
                    .y = origin.y + ray.direction.y,
                    .z = origin.z + ray.direction.z});
    return ray;
}

} // namespace

// Rays are a body's again, and meet the collidable actors, none passed by, and their exact
// triangles.
// nocedit 0x00574180
// nocturne 0x00511750
// bw1 0x00559220
// bw2 0x00537e00
// bw3 0x0053ebe0
void CDemonSet::init() {
    ray_state_.rays_meet_actors = true;
    ray_state_.ignored.clear();
    ray_state_.characters_passed = false;
    ray_state_.skip_exact_collisions = false;
    ray_state_.ray_type = ERayType::kBody;
}

// nocedit 0x00574230
// nocturne 0x00511800
// bw1 0x005592d0
// bw2 0x00537eb0
// bw3 0x0053ec90
void CDemonSet::setRayType(ERayType ray_type) {
    if (ray_type == ERayType::kLaser) {
        common::displayErrorAndQuit("CDemonSet::setRayType - use setRayTypeLaser");
    }
    ray_state_.ray_type = ray_type;
}

// Rays pass through every actor until init.
// nocedit 0x00574210
// nocturne 0x005117e0
// bw1 0x005592b0
// bw2 0x00537e90
// bw3 0x0053ec70
void CDemonSet::disableIgnore() {
    ray_state_.rays_meet_actors = false;
    ray_state_.ignored.clear();
}

// The point's height, from a ray up through it from a unit below it to 150 above: where the ray
// first meets the geometry or an actor, or 1.01 of the way up when it meets neither. The way what
// it met faces and its ground type are kept, the set's own for the geometry's unset one.
// nocedit 0x00572340
// nocturne 0x0050f910
// bw1 0x00557110
// bw2 0x00535cf0
// bw3 0x0053cad0
float CDemonSet::rayVoxelHeightQuery(const common::CVector3f &position) {
    const common::CVector3f below{
        .x = position.x, .y = position.y - kHeightQueryBelow, .z = position.z};
    const common::CVector3f above{
        .x = position.x, .y = position.y + kHeightQueryAbove, .z = position.z};
    float along = owners_.raytrace.rayVoxelIntersection(below, above, &ray_state_.collision_normal,
                                                        &ray_state_.ground_type);
    if (along < 0.0F) {
        along = kPastRayEnd;
    }
    if (along < 1.0F && ray_state_.ground_type == kUnsetGroundType) {
        ray_state_.ground_type = default_ground_type_;
    }
    const float met = raycastAgainstActors(kFromRayStart, below, above, along);
    return ((above.y - below.y) * met) + below.y;
}

// An actor the line starts within doesn't stand between them, as raycastAgainstActors passes over
// one met at the very start.
// nocedit 0x00572460
// nocturne 0x0050fa30
// bw1 0x00557230
// bw2 0x00535e10
// bw3 0x0053cbf0
bool CDemonSet::testLineOcclusion(const common::CVector3f &start_pos,
                                  const common::CVector3f &end_pos) {
    return owners_.raytrace.rayVoxelGridTest(start_pos, end_pos) ||
           raycastAgainstActors(kFromRayStart, start_pos, end_pos, kPastRayEnd) <= 1.0F;
}

// nocedit 0x00572510
// nocturne 0x0050fae0
// bw1 0x005572e0
// bw2 0x00535ec0
// bw3 0x0053cca0
bool CDemonSet::testVoxelRaycast(const common::CVector3f &start_pos,
                                 const common::CVector3f &end_pos) const {
    return owners_.raytrace.voxelRaycast3D(start_pos, end_pos);
}

// dropped: how far along the geometry and the first thing were met, and the geometry's point and
//   ground type, kept for CDemonSet::refinedRaycast, which nothing calls
// nocedit 0x00572530
// nocturne 0x0050fb00
// bw1 0x00557300
// bw2 0x00535ee0
// bw3 0x0053ccc0
float CDemonSet::raycast(const common::CVector3f &start_pos, const common::CVector3f &end_pos) {
    ray_state_.ray_origin = start_pos;
    ray_state_.ray_target = end_pos;
    float along = owners_.raytrace.rayVoxelIntersection(
        start_pos, end_pos, &ray_state_.collision_normal, &ray_state_.ground_type);
    if (along < 0.0F) {
        along = kPastRayEnd;
    }
    along = raycastAgainstActors(kFromRayStart, start_pos, end_pos, along);
    if (along <= 1.0F) {
        ray_state_.impact_position = {.x = start_pos.x + ((end_pos.x - start_pos.x) * along),
                                      .y = start_pos.y + ((end_pos.y - start_pos.y) * along),
                                      .z = start_pos.z + ((end_pos.z - start_pos.z) * along)};
    }
    return along;
}

// max_t when it meets none, or while rays pass through actors, and 0 for a max_t of 0 or less. An
// actor the set passes by, or whose collision type is none, is passed over, and so is one met at
// min_t or, for a min_t below 0, at the ray's very start. Each actor met shortens the ray for the
// rest.
// deferred: the set's laser handed to the actors' collision tests, with
//   CDemonSet::setRayTypeLaser
// nocedit 0x00572a10
// nocturne 0x0050ffe0
// bw1 0x005578b0
// bw2 0x00536490
// bw3 0x0053d270
float CDemonSet::raycastAgainstActors(float min_t, const common::CVector3f &ray_origin,
                                      const common::CVector3f &ray_target, float max_t) {
    forgetMetActor();
    if (!ray_state_.rays_meet_actors) {
        return max_t;
    }
    if (max_t <= 0.0F) {
        return 0.0F;
    }
    const double nearest_allowed = std::max(min_t, 0.0F);
    float reach = std::min(max_t, 1.0F);
    SRay ray = shortenRay(ray_origin, ray_target, reach);
    for (CDemonActor *actor : collidable_actors_) {
        if (isActorIgnored(*actor)) {
            continue;
        }
        SCollisionInfo collision_info{.ray_type = ray_state_.ray_type};
        const ECollisionType collision_type = actor->getCollisionType(&collision_info);
        const std::optional<SActorRayHit> hit =
            actor->rayIntersect(ray_origin, ray.direction, ray.box, collision_info, collision_type,
                                ray_state_.skip_exact_collisions);
        if (!hit) {
            continue;
        }
        const double along = static_cast<double>(hit->along) * static_cast<double>(reach);
        if (along >= max_t || along <= nearest_allowed) {
            continue;
        }
        ray_state_.collision_normal = hit->normal;
        ray_state_.collision_actor = actor;
        ray_state_.collision_part = hit->part_index;
        ray_state_.collision_bone = hit->bone_index;
        max_t = static_cast<float>(along);
        reach = max_t;
        ray = shortenRay(ray_origin, ray_target, reach);
    }
    if (ray_state_.collision_actor != nullptr) {
        ray_state_.ground_type = static_cast<int>(ray_state_.collision_actor->getGroundType());
    }
    return max_t;
}

void CDemonSet::forgetMetActor() {
    ray_state_.collision_actor = nullptr;
    ray_state_.collision_part = SActorRayHit::kNone;
    ray_state_.collision_bone = SActorRayHit::kNone;
}

int CDemonSet::getCollisionPart() const {
    return ray_state_.collision_part;
}

int CDemonSet::getCollisionBone() const {
    return ray_state_.collision_bone;
}

const common::CVector3f &CDemonSet::getImpactPosition() const {
    return ray_state_.impact_position;
}

const common::CVector3f &CDemonSet::getRayOrigin() const {
    return ray_state_.ray_origin;
}

const common::CVector3f &CDemonSet::getRayTarget() const {
    return ray_state_.ray_target;
}

// deferred: resetting every path map around the new shadow, with resetAllPathMaps and the path
//   maps
// nocedit 0x00574440
// bw1 0x00559440
// bw2 0x00538020
// bw3 0x0053ee00
void CDemonSet::castVoxelShadow(CDemonActor &actor) {
    CBoundingBox3D box;
    actor.getBoundingBox(&box);
    owners_.raytrace.markShadowVoxels(actor.getLocation().position, actor.getOrientation(), box.min,
                                      box.max);
}

// deferred: resetting every path map around the cleared shadow, with resetAllPathMaps and the
//   path maps
// nocedit 0x005744d0
// bw1 0x005594e0
// bw2 0x005380c0
// bw3 0x0053eea0
void CDemonSet::transferVoxelShadow(CDemonActor &actor) {
    CBoundingBox3D box;
    actor.getBoundingBox(&box);
    owners_.raytrace.transferShadowVoxels(actor.getLocation().position, actor.getOrientation(),
                                          box.min, box.max);
}

const IRayGeometry &CDemonSet::getGeometry() const {
    return owners_.raytrace;
}

const IVoxelGeometry &CDemonSet::getVoxels() const {
    return owners_.raytrace;
}

// Each character is given its own copy of the blow, which it may change as it takes it.
// nocedit 0x005742b0
// bw1 0x00559350
// bw2 0x00537f30
// bw3 0x0053ed10
void CDemonSet::notifyDamageListeners(const common::CVector3f &start, const common::CVector3f &end,
                                      const SDamageInfo &damage_info) {
    common::CVector3f line_start = start;
    common::CVector3f line_end = end;
    for (CCharacter *character : characters_) {
        SDamageInfo blow = damage_info;
        character->testDamageLine(&line_start, &line_end, &blow, nullptr);
    }
}

} // namespace nocturne::core
