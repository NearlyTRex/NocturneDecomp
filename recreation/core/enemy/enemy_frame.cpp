#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/actor/actorsounds.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/enemy/bipedbones.h"
#include "core/enemy/enemy.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>

// What the enemies' frames share, which the original repeated in each class.

namespace nocturne::core {
namespace {

using common::CExtendedFloat;

// A place a hero may aim at while its part shows; an arm's is drawn toward the spine.
struct STargetLimb {
    int part = 0;
    int bone = 0;
    bool toward_spine = false;
};

// Halfway across to the spine, and three tenths of the way down.
common::CVector3f drawToSpine(const common::CVector3f &arm, const common::CVector3f &spine) {
    constexpr double kAcross = 0.5;
    constexpr double kArmHeight = 0.7;
    constexpr double kSpineHeight = 0.3;
    const auto mix = [](float from, double from_share, float to, double to_share) {
        return ((CExtendedFloat(from) * CExtendedFloat(from_share)) +
                (CExtendedFloat(to) * CExtendedFloat(to_share)))
            .toFloat();
    };
    return {.x = mix(spine.x, kAcross, arm.x, kAcross),
            .y = mix(spine.y, kSpineHeight, arm.y, kArmHeight),
            .z = arm.z};
}

} // namespace

void CEnemy::sendTo(int state) {
    getModel().setDesiredState(state, true);
}

void CEnemy::say(std::string_view sound_name) {
    std::string sound(sound_name);
    static_cast<void>(playSound(sound.data()));
}

void CEnemy::sayOnce(std::uint32_t &handle, std::string_view sound_name) {
    if (!classes_.getSounds().isSoundPlaying(handle)) {
        std::string sound(sound_name);
        handle = playSound(sound.data());
    }
}

int CEnemy::takeTargetPoints(common::CVector3f *out_points_array, const SLimbs &limbs,
                             const SBipedBones &bones) {
    const std::array<STargetLimb, 4> targets = {{
        {.part = limbs.left_arm, .bone = bones.left_upper_arm, .toward_spine = true},
        {.part = limbs.right_arm, .bone = bones.right_upper_arm, .toward_spine = true},
        {.part = limbs.head, .bone = bones.head, .toward_spine = false},
        {.part = limbs.torso, .bone = bones.spine2, .toward_spine = false},
    }};
    const std::span<common::CVector3f, targets.size() + 1> points(out_points_array,
                                                                  targets.size() + 1);
    CDeformableModelInstance &model = getModel();
    common::CVector3f spine;
    model.getBoneCachedModelPosition(&spine, bones.spine);
    points[0] = spine;
    std::size_t count = 1;
    const auto first = static_cast<std::size_t>(getListIndex());
    for (std::size_t i = 0; i < targets.size(); ++i) {
        const STargetLimb &target = targets.at((i + first) % targets.size());
        if (!hasPart(target.part)) {
            continue;
        }
        common::CVector3f point;
        model.getBoneCachedModelPosition(&point, target.bone);
        points[count++] = target.toward_spine ? drawToSpine(point, spine) : point;
    }
    return static_cast<int>(count);
}

common::CVector3f CEnemy::findMiddle(const common::CVector3f &a, const common::CVector3f &b) {
    constexpr float kHalf = 0.5F;
    return {.x = (a.x + b.x) * kHalf, .y = (a.y + b.y) * kHalf, .z = (a.z + b.z) * kHalf};
}

void CEnemy::moveForFrame(float delta_time) {
    // How fast its fall quickens, in units a second each second.
    constexpr float kGravity = 32.0F;
    CCharacter *victim = getVictimCharacter();
    if (victim != nullptr && victim->getGrabber() == this) {
        classes_.getSet().ignore(victim);
    }
    CDeformableModelInstance &model = getModel();
    common::CVector3f velocity = getVelocity();
    velocity.y -= delta_time * kGravity;
    setVelocity(velocity);
    const common::CVector3f &delta = getPositionDelta();
    const common::CVector3f &root = model.getAccumulatedRootMotion();
    const common::CVector3f move{.x = (velocity.x * delta_time) + delta.x + root.x,
                                 .y = (velocity.y * delta_time) + delta.y + root.y,
                                 .z = (velocity.z * delta_time) + delta.z + root.z};
    setPositionDelta({});
    model.setAccumulatedRootMotion({});
    moveAndCollide(move);
}

void CEnemy::bleedFromStumps(const SLimbs &limbs, const SBipedBones &bones) {
    constexpr float kArmChance = 0.2F;
    constexpr float kHeadChance = 0.7F;
    constexpr float kTorsoChance = 0.5F;
    if (!hasPart(limbs.torso)) {
        spawnBloodAtBone(limbs.torso, bones.spine2, kTorsoChance);
        return;
    }
    spawnGoreAtBone(limbs.left_arm, bones.left_upper_arm, kArmChance);
    if (hasPart(limbs.left_arm)) {
        spawnGoreAtBone(limbs.left_forearm, bones.left_forearm, kArmChance);
    }
    spawnGoreAtBone(limbs.right_arm, bones.right_upper_arm, kArmChance);
    if (hasPart(limbs.right_arm)) {
        spawnGoreAtBone(limbs.right_forearm, bones.right_forearm, kArmChance);
    }
    spawnBloodAtBone(limbs.head, bones.head, kHeadChance);
}

bool CEnemy::hasRoomToRise() {
    constexpr int kWays = 4;
    constexpr double kFullTurn = 6.283185307;
    constexpr double kTurnPerWay = 0.25;
    constexpr double kALittle = 0.05;
    constexpr float kLeastHeight = 0.5F;
    const SCollisionCylinder &cylinder = getCollisionCylinder();
    float top = cylinder.top;
    if (top < cylinder.bottom) {
        top = getModel().getBoundingBox().max.y;
    }
    if (top < cylinder.bottom) {
        top = cylinder.bottom + kLeastHeight;
    }
    IActorSet &set = classes_.getSet();
    const common::CVector3f &here = getLocation().position;
    for (int way = 0; way < kWays; ++way) {
        const auto angle = static_cast<float>(way * kFullTurn * kTurnPerWay);
        set.init();
        set.ignore(this);
        const float along = set.testCylinderCollision(
            here.x, here.z, static_cast<float>(std::sin(static_cast<double>(angle)) * kALittle),
            static_cast<float>(std::cos(static_cast<double>(angle)) * kALittle), cylinder.radius,
            here.y + cylinder.bottom, here.y + top);
        set.init();
        if (along < 1.0F) {
            return false;
        }
    }
    return true;
}

} // namespace nocturne::core
