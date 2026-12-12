#include "common/math/vector3f.h"
#include "core/actor/actorset.h"
#include "core/actor/actorsounds.h"
#include "core/actor/demonactor.h"
#include "core/actor/groundtype.h"
#include "core/ground/ground_functions.h"

#include <cstdint>
#include <format>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

// Footsteps further than 100 from the camera aren't heard, squared.
constexpr float kFootstepHearingSquared = 10000.0F;
// How far below the actor's own ground a step's must be for the step to sound as the actor's.
constexpr float kStepDropToOwnGround = -1.0F;

// Whether the point is within hearing of the camera.
[[nodiscard]] bool isHeardAt(const common::CVector3f &position, const common::CVector3f &camera) {
    const float x = position.x - camera.x;
    const float y = position.y - camera.y;
    const float z = position.z - camera.z;
    return !(kFootstepHearingSquared < (z * z) + (y * y) + (x * x));
}

} // namespace

void CDemonActor::setFootstepSoundCode(std::string_view footstep_sound_code) {
    footstep_sound_code_ = footstep_sound_code;
}

// On the ground under the actor, the actor itself passed by.
// unverified: the distance from the camera worked in floats where the original kept the x87's
//   precision, against a machine-code oracle
// nocedit 0x0040c830
// nocturne 0x0040d930
// bw1 0x0040c6a0
// bw2 0x0040c990
// bw3 0x0040c8e0
std::uint32_t CDemonActor::processFootstep(float volume) {
    IActorSet &set = getSet();
    const common::CVector3f position = location_.position;
    if (!isHeardAt(position, set.getCameraPosition())) {
        return 0;
    }
    set.ignore(this);
    static_cast<void>(set.processCollisionTypes(position, 0.0F));
    set.init();
    return handleFootstep(position, static_cast<EGroundType>(set.getCollisionGroundType()), volume);
}

// On the ground under the point, unless that is more than a unit below the actor's, as a foot
// over an edge is; then on the actor's.
// unverified: the distance from the camera worked in floats where the original kept the x87's
//   precision, against a machine-code oracle
// nocedit 0x0040c8f0
// nocturne 0x0040d9f0
// bw1 0x0040c750
// bw2 0x0040ca40
// bw3 0x0040c990
std::uint32_t CDemonActor::processFootstepAtOffset(const common::CVector3f &location,
                                                   float volume) {
    common::CVector3f local = location;
    common::CVector3f position;
    localToWorldPoint(&position, &local);
    IActorSet &set = getSet();
    if (!isHeardAt(position, set.getCameraPosition())) {
        return 0;
    }
    set.ignore(this);
    const float step_ground = set.processCollisionTypes(position, 0.0F);
    int ground_type = set.getCollisionGroundType();
    const float own_ground = set.processCollisionTypes(location_.position, 0.0F);
    set.init();
    if (step_ground < own_ground + kStepDropToOwnGround) {
        ground_type = set.getCollisionGroundType();
    }
    return handleFootstep(position, static_cast<EGroundType>(ground_type), volume);
}

// The actor's footstep sound on the ground, as loud as asked.
// unverified: the distance from the camera worked in floats where the original kept the x87's
//   precision, against a machine-code oracle
// deferred: a step in water sounding as water, with CDemonSet::isPointInWater
// deferred: BW1-3's FeetAreWet events run for the hero stepping in water, with
//   CDemonSet::isPointInWater
// deferred: the footprints a step leaves, in dirt, and bloody ones for a while after stepping
//   in blood, with CGore::findBloodTypeAtPosition and CGore::createFootstep
// nocedit 0x0040ca10
// nocturne 0x0040db50
// bw1 0x0040c870
// bw2 0x0040cb60
// bw3 0x0040cab0
std::uint32_t CDemonActor::handleFootstep(const common::CVector3f &position,
                                          EGroundType ground_type, float volume) {
    if (!isHeardAt(position, getSet().getCameraPosition())) {
        return 0;
    }
    const std::string sound = std::format("footstep-{}-!-{}-?.wav @ {:f}", footstep_sound_code_,
                                          getGroundTypeCode(ground_type), volume);
    return getSounds().playActorSound(this, sound, position);
}

} // namespace nocturne::core
