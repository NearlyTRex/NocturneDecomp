#include "core/fire/bullethole.h"

#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/xform/xform.h"

#include <cmath>

namespace nocturne::core {
namespace {

// How far off the surface it is drawn.
constexpr double kOffSurface = 0.1;
constexpr int kLastTexture = 3;

} // namespace

// The picture's draw is cosmetic, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG).
// deferred: BW3's decal type, the picture a hole of another kind is drawn with, with BW3's
//   weapons that leave them
// nocedit 0x004bf7f0
// nocturne 0x00482c80
// bw1 0x004ac3e0
// bw2 0x00493a40
// bw3 0x00497290
void CBulletHole::init(const common::CVector3f &hit_position,
                       const common::CVector3f &surface_normal, CDemonActor *hit_actor,
                       CActor &classes) {
    const auto off = [](float from, float facing) {
        return static_cast<float>(static_cast<double>(from) +
                                  (static_cast<double>(facing) * kOffSurface));
    };
    position_ = {.x = off(hit_position.x, surface_normal.x),
                 .y = off(hit_position.y, surface_normal.y),
                 .z = off(hit_position.z, surface_normal.z)};
    const auto x = static_cast<double>(surface_normal.x);
    const auto y = static_cast<double>(surface_normal.y);
    const auto z = static_cast<double>(surface_normal.z);
    euler_angles_ = {.x = static_cast<float>(-std::atan2(y, std::sqrt((x * x) + (z * z)))),
                     .y = static_cast<float>(std::atan2(x, z)),
                     .z = 0.0F};
    texture_index_ = classes.getCosmeticInt(0, kLastTexture);
    active_ = true;
    actor_ = hit_actor;
    if (actor_ == nullptr) {
        return;
    }
    const common::CMatrix3x4f in_actor = multiplyMatrix3x4(
        buildMatrixFromEulerAndPositionDirect(position_, euler_angles_),
        buildMatrixFromEulerAndPosition(actor_->getLocation().position, actor_->getOrientation()));
    position_in_actor_ = getTranslation(in_actor);
    euler_angles_ = matrixToEulerAngles(in_actor);
    common::CVector3f normal = surface_normal;
    actor_->inverseTransformVector(&normal_in_actor_, &normal);
}

// nocedit 0x004bfa00
// nocturne 0x00482e90
// bw1 0x004ac690
// bw2 0x00493cf0
// bw3 0x00497540
void CBulletHole::process() {
    if (actor_ != nullptr) {
        actor_->localToWorldPoint(&position_, &position_in_actor_);
    }
}

void CBulletHole::forgetActor(const CDemonActor &actor) {
    if (actor_ == &actor) {
        actor_ = nullptr;
        active_ = false;
    }
}

bool CBulletHole::isActive() const {
    return active_;
}

const common::CVector3f &CBulletHole::getPosition() const {
    return position_;
}

const common::CVector3f &CBulletHole::getEulerAngles() const {
    return euler_angles_;
}

const common::CVector3f &CBulletHole::getNormalInActor() const {
    return normal_in_actor_;
}

int CBulletHole::getTextureIndex() const {
    return texture_index_;
}

} // namespace nocturne::core
