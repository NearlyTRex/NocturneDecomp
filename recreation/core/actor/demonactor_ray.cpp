#include "common/error/error.h"
#include "common/math/vector3f.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorrayhit.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/box/boundingbox3d.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <cmath>
#include <optional>

namespace nocturne::core {
namespace {

// The cylinder's end the ray runs into from below or above it, within its radius.
std::optional<SActorRayHit> rayMeetsCylindersEnd(const SCollisionInfo &collision_info,
                                                 const common::CVector3f &ray_origin,
                                                 const common::CVector3f &ray_direction) {
    const bool below = ray_origin.y < collision_info.cylinder_bottom_y;
    const bool above = ray_origin.y > collision_info.cylinder_top_y;
    if (!below && !above) {
        return std::nullopt;
    }
    const double end = below ? collision_info.cylinder_bottom_y : collision_info.cylinder_top_y;
    const double to_end = end - static_cast<double>(ray_origin.y);
    const double rise = ray_direction.y;
    const bool reached = below ? (rise > 0.0 && to_end < rise) : (rise < 0.0 && to_end > rise);
    if (!reached) {
        return std::nullopt;
    }
    const double along = to_end / rise;
    const double x = (static_cast<double>(ray_direction.x) * along) + ray_origin.x;
    const double z = (static_cast<double>(ray_direction.z) * along) + ray_origin.z;
    const double radius = collision_info.cylinder_radius;
    if ((z * z) + (x * x) > radius * radius) {
        return std::nullopt;
    }
    return SActorRayHit{.along = static_cast<float>(along),
                        .normal = {.x = 0.0F, .y = below ? -1.0F : 1.0F, .z = 0.0F}};
}

// The side where the ray, seen from above, enters the circle it starts outside of, or an end where
// it is past the cylinder's ends there.
std::optional<SActorRayHit> rayMeetsCylinderFromOutside(const SCollisionInfo &collision_info,
                                                        const common::CVector3f &ray_origin,
                                                        const common::CVector3f &ray_direction) {
    const double x = ray_origin.x;
    const double z = ray_origin.z;
    const double way_x = ray_direction.x;
    const double way_z = ray_direction.z;
    const double length = std::sqrt((way_z * way_z) + (way_x * way_x));
    // Straight up or down, it can only meet an end's rim.
    if (!(length > 0.0)) {
        return rayMeetsCylindersEnd(collision_info, ray_origin, ray_direction);
    }
    const double inverse = 1.0 / length;
    const double unit_x = way_x * inverse;
    const double unit_z = way_z * inverse;
    // How far ahead the ray's line passes nearest the cylinder's middle.
    const double ahead = -((z * unit_z) + (x * unit_x));
    if (!(ahead > 0.0)) {
        return rayMeetsCylindersEnd(collision_info, ray_origin, ray_direction);
    }
    const double near_x = (unit_x * ahead) + x;
    const double near_z = (unit_z * ahead) + z;
    const double nearest_squared = (near_z * near_z) + (near_x * near_x);
    const double radius = collision_info.cylinder_radius;
    const double radius_squared = radius * radius;
    if (radius_squared <= nearest_squared) {
        return std::nullopt;
    }
    const double entry = ahead - std::sqrt(radius_squared - nearest_squared);
    if (entry > length) {
        return std::nullopt;
    }
    const double along = entry * inverse;
    const double height = (static_cast<double>(ray_direction.y) * along) + ray_origin.y;
    if (height < collision_info.cylinder_bottom_y || height > collision_info.cylinder_top_y) {
        return rayMeetsCylindersEnd(collision_info, ray_origin, ray_direction);
    }
    const common::CVector3f out{.x = static_cast<float>((way_x * along) + x),
                                .z = static_cast<float>((way_z * along) + z)};
    return SActorRayHit{.along = static_cast<float>(along), .normal = out.normalised()};
}

// The ray in the model's own frame against its exact triangles, as posed.
std::optional<SActorRayHit> rayMeetsSkinnedModel(CDeformableModelInstance &model,
                                                 const common::CVector3f &ray_origin,
                                                 const common::CVector3f &ray_direction) {
    const std::optional<SModelRayHit> met = model.rayIntersect(ray_origin, ray_direction);
    if (!met) {
        return std::nullopt;
    }
    return SActorRayHit{
        .along = met->along,
        .normal = met->normal,
        .part_index = met->part_index,
        .bone_index = model.getModelPtr()->findMaxWeightBone(met->lod_index, met->triangle_index)};
}

// The ray in the model's own frame against its first frame's exact triangles.
std::optional<SActorRayHit> rayMeetsKeyframedModel(CKeyFramedModelInstance &model,
                                                   const common::CVector3f &ray_origin,
                                                   const common::CVector3f &ray_direction) {
    SActorRayHit hit;
    hit.along = model.getModelPtr().intersectRay(0, ray_origin, ray_direction, &hit.normal);
    if (hit.along > 1.0F) {
        return std::nullopt;
    }
    return hit;
}

} // namespace

// The side is met where the ray, seen from above, enters the circle; where it is past the
// cylinder's ends there, an end may be met instead.
// unverified: worked in doubles where the original kept the x87's precision, against a
//   machine-code oracle
// nocedit 0x00408340
// nocturne 0x00409860
// bw1 0x004080c0
// bw2 0x00408290
// bw3 0x00408100
std::optional<SActorRayHit> rayCylinderIntersect(const SCollisionInfo &collision_info,
                                                 const common::CVector3f &ray_origin,
                                                 const common::CVector3f &ray_direction) {
    const double x = ray_origin.x;
    const double z = ray_origin.z;
    const double radius = collision_info.cylinder_radius;
    if (radius * radius <= (z * z) + (x * x)) {
        return rayMeetsCylinderFromOutside(collision_info, ray_origin, ray_direction);
    }
    if (ray_origin.y < collision_info.cylinder_bottom_y ||
        ray_origin.y > collision_info.cylinder_top_y) {
        return rayMeetsCylindersEnd(collision_info, ray_origin, ray_direction);
    }
    const common::CVector3f back{
        .x = -ray_direction.x, .y = -ray_direction.y, .z = -ray_direction.z};
    return SActorRayHit{.along = 0.0F, .normal = back.normalised()};
}

// A line in the actor's own space, met only by an actor a body meets as a cylinder.
// nocedit 0x00409150
// nocturne 0x0040a420
// bw1 0x00408d60
// bw2 0x00408f90
// bw3 0x00408da0
int CDemonActor::testLineIntersection(common::CVector3f *line_start, common::CVector3f *line_end,
                                      common::CVector3f *out_intersection_point) {
    SCollisionInfo cylinder;
    if (getCollisionType(&cylinder) != ECollisionType::kCylinder) {
        return 0;
    }
    const common::CVector3f way{.x = line_end->x - line_start->x,
                                .y = line_end->y - line_start->y,
                                .z = line_end->z - line_start->z};
    const std::optional<SActorRayHit> hit = rayCylinderIntersect(cylinder, *line_start, way);
    if (!hit) {
        return 0;
    }
    if (out_intersection_point != nullptr) {
        *out_intersection_point = {.x = line_start->x + (way.x * hit->along),
                                   .y = line_start->y + (way.y * hit->along),
                                   .z = line_start->z + (way.z * hit->along)};
    }
    return 1;
}

// The original also checked the actor's pointers first, in the editor build.
// nocedit 0x00408cc0
// nocturne 0x0040a0a0
// bw1 0x00408960
// bw2 0x00408b90
// bw3 0x004089a0
float CDemonActor::customRayIntersect(common::CVector3f * /*ray_origin*/,
                                      common::CVector3f * /*ray_direction*/,
                                      common::CVector3f * /*out_normal*/) {
    common::displayErrorAndQuit(
        "CDemonActor::customRayIntersect should not be called for this base class");
}

// The ray in the actor's own frame against its shape, as rayIntersect meets it first. The original
// quit for a type of no other, which the type can't hold.
std::optional<SActorRayHit> CDemonActor::rayMeetsShape(const common::CVector3f &ray_origin,
                                                       const common::CVector3f &ray_direction,
                                                       const SCollisionInfo &collision_info,
                                                       ECollisionType collision_type) {
    if (collision_type == ECollisionType::kCylinder) {
        return rayCylinderIntersect(collision_info, ray_origin, ray_direction);
    }
    SActorRayHit hit;
    if (collision_type == ECollisionType::kMesh) {
        CBoundingBox3D box;
        hit.along = getBoundingBox(&box)->doesRayIntersect(ray_origin, ray_direction, &hit.normal);
    } else {
        common::CVector3f origin = ray_origin;
        common::CVector3f direction = ray_direction;
        hit.along = customRayIntersect(&origin, &direction, &hit.normal);
    }
    if (hit.along < 0.0F || hit.along > 1.0F) {
        return std::nullopt;
    }
    return hit;
}

// Its shape is met first, then its exact triangles, unless they are skipped, by its skinned model
// or failing that its keyframed one. The original also built the ray's box when it was given none,
// which nothing asks of it.
// deferred: BW1's and BW3's shape of its own filling in the whole hit, its part and bone too, and
//   its normal in the world, with CDjien::customRayIntersect
// dropped: the level of detail and triangle met, which nothing reads from the hit
// nocedit 0x00409470
// nocturne 0x0040a740
// bw1 0x00409170
// bw2 0x004093a0
// bw3 0x004091b0
std::optional<SActorRayHit> CDemonActor::rayIntersect(const common::CVector3f &ray_origin,
                                                      const common::CVector3f &ray_direction,
                                                      const CBoundingBox3D &ray_bbox,
                                                      const SCollisionInfo &collision_info,
                                                      ECollisionType collision_type,
                                                      bool skip_exact_collisions) {
    if (collision_type == ECollisionType::kNone ||
        !ray_bbox.doesBoxIntersect(getWorldBoundingBox(collision_info, collision_type))) {
        return std::nullopt;
    }
    common::CVector3f world_origin = ray_origin;
    common::CVector3f world_direction = ray_direction;
    common::CVector3f origin;
    common::CVector3f direction;
    static_cast<void>(worldToLocalPoint(&origin, &world_origin));
    static_cast<void>(inverseTransformVector(&direction, &world_direction));
    std::optional<SActorRayHit> hit =
        rayMeetsShape(origin, direction, collision_info, collision_type);
    if (hit && !skip_exact_collisions) {
        if (collision_info.deformable_model != nullptr) {
            hit = rayMeetsSkinnedModel(*collision_info.deformable_model, origin, direction);
        } else if (collision_info.keyframed_model != nullptr) {
            hit = rayMeetsKeyframedModel(*collision_info.keyframed_model, origin, direction);
        }
    }
    if (!hit) {
        return std::nullopt;
    }
    common::CVector3f facing = hit->normal;
    static_cast<void>(transformVector(&hit->normal, &facing));
    return hit;
}

} // namespace nocturne::core
