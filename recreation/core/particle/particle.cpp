#include "core/particle/particle.h"

#include "common/error/error.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/dtrace/raygeometry.h"
#include "core/dtrace/voxelgeometry.h"
#include "core/game/game.h"

#include <array>
#include <cmath>
#include <numbers>
#include <optional>

namespace nocturne::core {
namespace {

constexpr float kLifetimeSeconds = 5.0F;
// Without a velocity it is thrown at this speed, from an eighth of a turn up to straight up.
constexpr double kThrownSpeed = 10.0;
constexpr float kLowestThrow = std::numbers::pi_v<float> / 4.0F;
constexpr float kHighestThrow = std::numbers::pi_v<float> / 2.0F;
constexpr float kFullTurn = 2.0F * std::numbers::pi_v<float>;
// Meeting the geometry, it stops this share of the way there, and a bounce keeps this much of
// its speed.
constexpr double kShareOfWay = 0.8;
constexpr double kBounce = 0.7;
// Each step of a tail goes back seven tenths the time of the one before it, and is seven tenths
// its size.
constexpr float kTailSeconds = 0.025F;
constexpr double kTailShrink = 0.7;

float moved(float from, double by) {
    return static_cast<float>(static_cast<double>(from) + by);
}

float scaled(float value, double by) {
    return static_cast<float>(static_cast<double>(value) * by);
}

} // namespace

// nocedit 0x00545650
// nocturne 0x004ef010
// bw1 0x00532130
// bw2 0x00510dd0
// bw3 0x00509e10
CParticle::CParticle() = default;

// nocedit 0x00545670
// nocturne 0x004ef030
// bw1 0x00532150
// bw2 0x00510df0
// bw3 0x00509e30
CParticle::~CParticle() = default;

// The throw's draws are cosmetic, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG). A particle starts outside the geometry; the original kept whether the
// last one in its place had ended in it, for one frame.
// nocedit 0x00545680
// nocturne 0x004ef040
// bw1 0x00532160
// bw2 0x00510e00
// bw3 0x00509e40
void CParticle::setup(const common::CVector3f &position,
                      const std::optional<common::CVector3f> &velocity, CActor &classes) {
    position_ = position;
    lifetime_remaining_ = kLifetimeSeconds;
    is_in_solid_ = false;
    if (velocity) {
        velocity_ = *velocity;
        return;
    }
    const auto pitch =
        static_cast<double>(classes.getCosmeticFloatFromRange(kLowestThrow, kHighestThrow));
    const auto yaw = static_cast<double>(classes.getCosmeticFloatFromRange(0.0F, kFullTurn));
    velocity_ = {.x = static_cast<float>(std::cos(yaw) * kThrownSpeed * std::cos(pitch)),
                 .y = static_cast<float>(std::sin(pitch) * kThrownSpeed),
                 .z = static_cast<float>(std::sin(yaw) * kThrownSpeed * std::cos(pitch))};
}

// unverified: the step's sums in double, not run against the original's code
// nocedit 0x00545760
// nocturne 0x004ef120
// bw1 0x00532250
// bw2 0x00510ef0
// bw3 0x00509f30
void CParticle::process(CActor &classes) {
    move(classes, classes.getGame().getDeltaTimeFloat());
}

// The geometry is only asked where a voxel at either end of the step is solid.
void CParticle::move(CActor &classes, float delta_time) {
    if (!isAlive()) {
        return;
    }
    const auto seconds = static_cast<double>(delta_time);
    const common::CVector3f previous = position_;
    const bool was_in_solid = is_in_solid_;
    velocity_.y = moved(velocity_.y, kGravity * seconds);
    position_ = {.x = moved(position_.x, static_cast<double>(velocity_.x) * seconds),
                 .y = moved(position_.y, static_cast<double>(velocity_.y) * seconds),
                 .z = moved(position_.z, static_cast<double>(velocity_.z) * seconds)};
    const IVoxelGeometry &voxels = classes.getSet().getVoxels();
    is_in_solid_ = voxels.testVoxelAtCoords(voxels.worldPositionToVoxelCoords(position_));
    if (is_in_solid_ || was_in_solid) {
        meetGeometry(classes, previous);
    }
    lifetime_remaining_ = std::fmax(lifetime_remaining_ - delta_time, 0.0F);
}

void CParticle::meetGeometry(CActor &classes, const common::CVector3f &previous) {
    common::CVector3f normal;
    const float along =
        classes.getSet().getGeometry().rayVoxelIntersection(previous, position_, &normal, nullptr);
    if (along < 0.0F || along >= 1.0F) {
        return;
    }
    const double share = static_cast<double>(along) * kShareOfWay;
    const auto step = [share](float from, float to) {
        return moved(from, (static_cast<double>(to) - static_cast<double>(from)) * share);
    };
    position_ = {.x = step(previous.x, position_.x),
                 .y = step(previous.y, position_.y),
                 .z = step(previous.z, position_.z)};
    if (onCollision(normal, classes)) {
        lifetime_remaining_ = 0.0F;
        return;
    }
    const double into = ((static_cast<double>(normal.x) * static_cast<double>(velocity_.x)) +
                         (static_cast<double>(normal.y) * static_cast<double>(velocity_.y)) +
                         (static_cast<double>(normal.z) * static_cast<double>(velocity_.z))) *
                        2.0;
    const auto bounce = [into](float speed, float facing) {
        return static_cast<float>(
            (static_cast<double>(speed) - (static_cast<double>(facing) * into)) * kBounce);
    };
    velocity_ = {.x = bounce(velocity_.x, normal.x),
                 .y = bounce(velocity_.y, normal.y),
                 .z = bounce(velocity_.z, normal.z)};
}

// The original worked it out in each particle's render.
std::array<CParticle::STailStep, CParticle::kTailSteps> CParticle::getTail() const {
    std::array<STailStep, kTailSteps> tail{};
    common::CVector3f position = position_;
    common::CVector3f velocity = velocity_;
    float seconds = kTailSeconds;
    float scale = 1.0F;
    for (STailStep &step : tail) {
        seconds = scaled(seconds, kTailShrink);
        scale = scaled(scale, kTailShrink);
        const auto back = static_cast<double>(seconds);
        velocity.y = moved(velocity.y, -(back * kGravity));
        position = {.x = position.x - scaled(velocity.x, back),
                    .y = position.y - scaled(velocity.y, back),
                    .z = position.z - scaled(velocity.z, back)};
        step = {.position = position, .scale = scale};
    }
    return tail;
}

// nocedit 0x00545a80
// nocturne 0x004ef440
// bw1 0x005326d0
// bw2 0x00511370
// bw3 0x0050a3b0
void CParticle::render(const SActorRenderOwners & /*owners*/) {
    common::displayErrorAndQuit("Base class shouldn't render");
}

// nocedit 0x00545ab0
// nocturne 0x004ef470
// bw1 0x00532700
// bw2 0x005113a0
// bw3 0x0050a3e0
bool CParticle::onCollision(const common::CVector3f & /*collision_normal*/, CActor & /*classes*/) {
    return true;
}

const common::CVector3f &CParticle::getPosition() const {
    return position_;
}

const common::CVector3f &CParticle::getVelocity() const {
    return velocity_;
}

float CParticle::getLifetime() const {
    return lifetime_remaining_;
}

bool CParticle::isAlive() const {
    return lifetime_remaining_ > 0.0F;
}

void CParticle::setLifetime(float seconds) {
    lifetime_remaining_ = seconds;
}

} // namespace nocturne::core
