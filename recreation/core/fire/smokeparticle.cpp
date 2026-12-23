#include "core/fire/smokeparticle.h"

#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/dcamera/fog.h"
#include "core/game/game.h"

namespace nocturne::core {
namespace {

constexpr double kAgePerSecond = 30.0;
// Each puff rises a little slower or faster than the next.
constexpr float kSlowestRise = 0.95F;
constexpr float kFastestRise = 1.05F;

// The point carried along for the time.
common::CVector3f carried(const common::CVector3f &point, const common::CVector3f &velocity,
                          double seconds) {
    const auto carry = [seconds](float from, float speed) {
        return static_cast<float>(static_cast<double>(from) +
                                  (static_cast<double>(speed) * seconds));
    };
    return {.x = carry(point.x, velocity.x),
            .y = carry(point.y, velocity.y),
            .z = carry(point.z, velocity.z)};
}

} // namespace

// nocedit 0x004bf2e0
// nocturne 0x00482770
// bw1 0x004abea0
// bw2 0x00493500
// bw3 0x00496d50
void CSmokeParticle::reset() {
    active_ = false;
}

// The rise's draw is cosmetic, the enhanced game's fx door (the decomp's NOCTURNE_AUTHENTIC_RNG),
// as process's are.
// nocedit 0x004bf2f0
// nocturne 0x00482780
// bw1 0x004abeb0
// bw2 0x00493510
// bw3 0x00496d60
void CSmokeParticle::init(const common::CVector3f &position, float drag_factor,
                          const common::CVector3f &wind_influence, int alpha_value,
                          CActor &classes) {
    position_ = position;
    wind_influence_ = wind_influence;
    age_ = 0.0F;
    drag_factor_ = drag_factor;
    vertical_accel_ = classes.getCosmeticFloatFromRange(kSlowestRise, kFastestRise);
    alpha_value_ = alpha_value;
    active_ = true;
}

// It wanders as it rises, by cosmetic draws, the enhanced game's (the decomp's
// NOCTURNE_AUTHENTIC_RNG), and the shown fog's drift carries it too.
// unverified: the steps' sums in double, not run against the original's code
// nocedit 0x004bf390
// nocturne 0x00482820
// bw1 0x004abf50
// bw2 0x004935b0
// bw3 0x00496e00
void CSmokeParticle::process(CActor &classes) {
    const auto seconds = static_cast<double>(classes.getGame().getDeltaTimeFloat());
    age_ = static_cast<float>((seconds * kAgePerSecond) + static_cast<double>(age_));
    if (age_ >= kLastAge) {
        active_ = false;
        return;
    }
    const float wander_x = classes.getCosmeticFloatFromRange(-1.0F, 1.0F);
    const float wander_z = classes.getCosmeticFloatFromRange(-1.0F, 1.0F);
    position_ = carried(
        position_, {.x = wander_x, .y = vertical_accel_ * drag_factor_, .z = wander_z}, seconds);
    position_ = carried(position_, wind_influence_, seconds);
    position_ = carried(position_, classes.getSet().getActiveFog().scroll, seconds);
}

bool CSmokeParticle::isActive() const {
    return active_;
}

const common::CVector3f &CSmokeParticle::getPosition() const {
    return position_;
}

float CSmokeParticle::getAge() const {
    return age_;
}

int CSmokeParticle::getAlphaValue() const {
    return alpha_value_;
}

} // namespace nocturne::core
