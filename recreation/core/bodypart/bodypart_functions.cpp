#include "core/bodypart/bodypart_functions.h"

#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/demonactor.h"
#include "core/bodypart/bodypart.h"

#include <cmath>
#include <memory>
#include <numbers>
#include <optional>
#include <utility>

namespace nocturne::core {
namespace {

// Up between an eighth and a quarter of a turn, any way around. Its speed is ten units a second.
common::CVector3f throwAtRandom(CActor &classes) {
    constexpr float kLowest = std::numbers::pi_v<float> / 4.0F;
    constexpr float kHighest = std::numbers::pi_v<float> / 2.0F;
    constexpr float kWholeTurn = std::numbers::pi_v<float> * 2.0F;
    constexpr double kSpeed = 10.0;
    const auto elevation = static_cast<double>(classes.getRandomFloatFromRange(kLowest, kHighest));
    const auto heading = static_cast<double>(classes.getRandomFloatFromRange(0.0F, kWholeTurn));
    const double across = kSpeed * std::cos(elevation);
    return {.x = static_cast<float>(std::cos(heading) * across),
            .y = static_cast<float>(std::sin(elevation) * kSpeed),
            .z = static_cast<float>(std::sin(heading) * across)};
}

} // namespace

// The original left the part in the mission's first set, so in any other it vanished; BW1 and BW3
// put it in its source's, as here.
// deferred: a part of glass, lit without normals and see-through, with CBoneGuy::explode
// deferred: the part traced for desync hunts (the decomp's NOCTURNE_AUTHENTIC_NETPLAY,
//   nocturne_sim_trace_bodypart), with CNetGame's sessions
// nocedit 0x00418e10
// nocturne 0x00415b30
// bw1 0x00418940
// bw2 0x004154f0
// bw3 0x00414550
CBodyPart &createBodyPart(CActor &classes, const CDemonActor &source,
                          const std::optional<common::CVector3f> &initial_velocity,
                          EBloodType blood_type) {
    auto owned = std::make_unique<CBodyPart>(classes);
    CBodyPart &body_part = *owned;
    body_part.setLocation(source.getLocation());
    body_part.setOrientation(source.getOrientation());
    body_part.updateOrientationMatrix();
    body_part.setInitialVelocity(initial_velocity ? *initial_velocity : throwAtRandom(classes));
    body_part.setScale(source.getScale());
    body_part.setBloodType(blood_type);
    classes.getMission().addActorToList(std::move(owned));
    return body_part;
}

} // namespace nocturne::core
