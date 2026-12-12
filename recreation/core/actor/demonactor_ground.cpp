#include "common/math/vector3f.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/groundtype.h"
#include "core/box/boundingbox3d.h"
#include "core/platfrm/platform.h"

#include <cstdint>

namespace nocturne::core {

// An actor is met as its box unless its class says otherwise. The original also checked the
// actor's pointers, in the editor build.
// nocedit 0x00408ca0
// nocturne 0x0040a090
// bw1 0x00408950
// bw2 0x00408b80
// bw3 0x00408990
ECollisionType CDemonActor::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kMesh;
}

// The original also checked the actor's pointers, in the editor build.
// nocedit 0x00408d90
// bw1 0x004089f0
// bw2 0x00408c20
// bw3 0x00408a30
EGroundType CDemonActor::getGroundType() {
    return EGroundType::kDefault;
}

// The set's collision state is kept aside while the ground is looked for, the actor and every
// character passed by, and put back after.
// nocedit 0x00408db0
// nocturne 0x0040a140
// bw1 0x00408a00
// bw2 0x00408c30
// bw3 0x00408a40
float CDemonActor::cylinderGroundCheck(float radius, common::CVector3f *out_normal) {
    IActorSet &set = getSet();
    set.pushRaytraceState();
    set.ignore(this);
    set.enableCollision();
    const float height = set.processCollisionTypes(location_.position, radius);
    standing_platform_ = castToClass<CPlatform>(set.getCollisionActor());
    if (out_normal != nullptr) {
        *out_normal = set.getCollisionNormal();
    }
    set.popRaytraceState();
    return height;
}

// A type of no other is taken as none.
// nocedit 0x00409270
// nocturne 0x0040a540
// bw1 0x00408ec0
// bw2 0x004090f0
// bw3 0x00408f00
CBoundingBox3D CDemonActor::getWorldBoundingBox(const SCollisionInfo &collision_info,
                                                ECollisionType collision_type) {
    // Where an actor that collides as nothing is put, out of everything's way.
    constexpr float kFarAway = 1e8F;
    const common::CVector3f &position = location_.position;
    if (collision_type == ECollisionType::kCylinder) {
        const float radius = collision_info.cylinder_radius;
        return {.min = {.x = position.x - radius,
                        .y = position.y + collision_info.cylinder_bottom_y,
                        .z = position.z - radius},
                .max = {.x = position.x + radius,
                        .y = position.y + collision_info.cylinder_top_y,
                        .z = position.z + radius}};
    }
    if (collision_type != ECollisionType::kMesh && collision_type != ECollisionType::kCustom) {
        const common::CVector3f far_away{.x = kFarAway, .y = kFarAway, .z = kFarAway};
        return {.min = far_away, .max = far_away};
    }
    CBoundingBox3D own;
    getBoundingBox(&own);
    const common::CVector3f first = orientation_matrix_.transformVector(own.getCorner(0));
    CBoundingBox3D turned{.min = first, .max = first};
    for (std::uint32_t corner = 1; corner < CBoundingBox3D::kCorners; ++corner) {
        turned.expand(orientation_matrix_.transformVector(own.getCorner(corner)));
    }
    return {.min = {.x = position.x + turned.min.x,
                    .y = position.y + turned.min.y,
                    .z = position.z + turned.min.z},
            .max = {.x = position.x + turned.max.x,
                    .y = position.y + turned.max.y,
                    .z = position.z + turned.max.z}};
}

CPlatform *CDemonActor::getStandingPlatform() const {
    return standing_platform_;
}

const common::CVector3f &CDemonActor::getPlatformPositionDelta() const {
    return platform_position_delta_;
}

const common::CVector3f &CDemonActor::getPlatformOrientationDelta() const {
    return platform_orientation_delta_;
}

void CDemonActor::setPlatformDeltas(const common::CVector3f &position_delta,
                                    const common::CVector3f &orientation_delta) {
    platform_position_delta_ = position_delta;
    platform_orientation_delta_ = orientation_delta;
}

void CDemonActor::clearPlatformHeightDelta() {
    platform_position_delta_.y = 0.0F;
}

} // namespace nocturne::core
