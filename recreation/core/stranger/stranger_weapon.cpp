#include "common/math/extendedfloat.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/location.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/weapon/weapon.h"
#include "core/weapon/weapontype.h"
#include "core/xform/xform.h"

#include <cstddef>

namespace nocturne::core {

namespace {

using common::CMatrix3x4f;
using common::CVector3f;

// A weapon's place and turn on his hand.
struct SHold {
    CVector3f place;
    CVector3f turn;
};

// A weapon held one way where his arms are at the pose and another away from it.
struct SHolds {
    SHold at_pose;
    SHold away;
    int pose = 0;
};

constexpr SHolds kShotgunHolds{
    .at_pose = {.place = {.x = 0.53949F, .y = -0.235855F, .z = -0.412366F},
                .turn = {.x = 0.191601F, .y = 2.2981F, .z = 0.969617F}},
    .away = {.place = {.x = 0.40292F, .y = 0.095011F, .z = 0.26139F},
             .turn = {.x = -0.414435F, .y = 0.934256F, .z = 1.83791F}},
    .pose = stranger::kCoatPocketPose};
constexpr SHolds kLightGunHolds{
    .at_pose = {.place = {.x = 0.412537F, .y = -0.0957868F, .z = -0.233186F},
                .turn = {.x = 0.183005F, .y = 2.24986F, .z = 1.66375F}},
    .away = {.place = {.x = 0.483848F, .y = 0.0729828F, .z = 0.0731532F},
             .turn = {.x = -0.288645F, .y = 1.34731F, .z = 1.72744F}},
    .pose = stranger::kCoatPocketPose};
constexpr SHolds kTommyGunHolds{
    .at_pose = {.place = {.x = 0.334258F, .y = -0.18522F, .z = -0.409418F},
                .turn = {.x = 0.192169F, .y = 2.30755F, .z = 1.6361F}},
    .away = {.place = {.x = 0.381162F, .y = 0.0692056F, .z = -0.225393F},
             .turn = {.x = -0.464445F, .y = 1.15525F, .z = 1.77515F}},
    .pose = stranger::kCoatPocketPose};
constexpr SHolds kMeleeHolds{
    .at_pose = {.place = {.x = 0.414782F, .y = -0.161673F, .z = -0.489897F},
                .turn = {.x = -0.0900813F, .y = -0.242916F, .z = 0.649052F}},
    .away = {.place = {.x = 0.303704F, .y = 0.0649791F, .z = -0.273446F},
             .turn = {.x = 0.30057F, .y = -0.133049F, .z = 0.64525F}},
    .pose = stranger::kStandPose};
constexpr SHold kDynamiteHold{.place = {.x = 0.238337F, .y = -0.0656786F, .z = 0.0335054F},
                              .turn = {.x = -0.743729F, .y = 0.693486F, .z = -0.808348F}};
constexpr SHold kFlashlightHold{.place = {.x = 0.62F, .y = 0.0F, .z = 0.217F},
                                .turn = {.x = 0.0F, .y = 1.57F, .z = -1.57F}};
// A pistol's place in his right hand, turned a quarter about his up and a quarter about his side;
// in his left, across the other way.
constexpr CVector3f kPistolPlace{.x = 0.523F, .y = 0.056F, .z = 0.126F};
constexpr float kQuarterTurn = 1.5707964F;

CMatrix3x4f holdAt(const SHold &hold) {
    return buildMatrixFromEulerAndPositionDirect(hold.place, hold.turn);
}

} // namespace

// nocedit 0x005c06b0
// nocturne 0x0053a660
// bw1 0x0058aeb0
// bw2 0x005683d0
void CStranger::updateWeaponPosition(EArmSide hand) {
    if (weapon_ == nullptr || weapon_ == getCarriedActor(0) || weapon_ == getCarriedActor(1)) {
        return;
    }
    const CMatrix3x4f placed = multiplyMatrix3x4(
        computeWeaponAttachXForm(*weapon_, hand),
        buildMatrixFromEulerAndPositionDirect(getLocation().position, getOrientation()));
    CVector3f position = getTranslation(placed);
    CVector3f orientation = matrixToEulerAngles(placed);
    weapon_->setPositionAndOrientation(&position, &orientation);
}

// A shotgun, light gun, tommy gun or weapon hand to hand is held between its hold at the pose it
// is drawn from and its hold away from there, by how far his arms are away, that share taken at
// the x87's precision. Any other kind is held as a pistol is, his left hand's turned the other way
// about his up and across to his left. Each hand holds at its own bone.
// deferred: an actor that isn't a weapon carried: at the middle of his hands lifted by what he
//   holds up (getCarriedObjectVerticalOffset), a light at its middle, a flashlight turned to its
//   hand, and an actor he can swing as a weapon hand to hand is, with the code that carries
// deferred: BW1's, whose two weapon kinds of its own are held their own ways, and BW2's, with a
//   read of their bodies
// nocedit 0x005c07b0
// nocturne 0x0053a760
// bw1 0x0058afe0
// bw2 0x00568500
CMatrix3x4f CStranger::computeWeaponAttachXForm(const CWeapon &weapon, EArmSide hand) {
    const bool left = hand == EArmSide::kLeft;
    const CMatrix3x4f &bone = getModel().getPose().bone_model_matrices.at(
        static_cast<std::size_t>(left ? bones_.bones.left_hand : bones_.bones.right_hand));
    const auto between = [this, &bone](const SHolds &holds) {
        const float away = (common::CExtendedFloat(1.0) -
                            common::CExtendedFloat(getLayerActionBlendWeight(holds.pose)))
                               .toFloat();
        return multiplyMatrix3x4(lerpMatrix3x4(holdAt(holds.at_pose), holdAt(holds.away), away),
                                 bone);
    };
    switch (weapon.getWeaponType()) {
    case EWeaponType::kShotgun:
        return between(kShotgunHolds);
    case EWeaponType::kLightGun:
        return between(kLightGunHolds);
    case EWeaponType::kTommyGun:
        return between(kTommyGunHolds);
    case EWeaponType::kMelee:
        return between(kMeleeHolds);
    case EWeaponType::kDynamite:
        return multiplyMatrix3x4(holdAt(kDynamiteHold), bone);
    case EWeaponType::kFlashlight:
        return multiplyMatrix3x4(holdAt(kFlashlightHold), bone);
    default:
        break;
    }
    const CVector3f place{
        .x = left ? -kPistolPlace.x : kPistolPlace.x, .y = kPistolPlace.y, .z = kPistolPlace.z};
    const CMatrix3x4f pistol =
        multiplyMatrix3x4(multiplyMatrix3x4(buildRotationY(left ? -kQuarterTurn : kQuarterTurn),
                                            buildRotationX(kQuarterTurn)),
                          buildMatrixFromEulerAndPositionDirect(place, {}));
    return multiplyMatrix3x4(pistol, bone);
}

} // namespace nocturne::core
