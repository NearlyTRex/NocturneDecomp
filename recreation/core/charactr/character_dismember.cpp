#include "common/math/matrix3x3f.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorset.h"
#include "core/bodypart/bodypart.h"
#include "core/bodypart/bodypart_functions.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/vecdir/vecdir.h"
#include "core/xform/xform.h"
#include "engine/drender/demonrenderer.h"

#include <algorithm>
#include <cstddef>
#include <numbers>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

using common::CMatrix3x4f;
using common::CVector3f;

// The stake left in a body, broken off.
constexpr std::string_view kStakeModel = "stake_b.kfm";

// The way from the first point to the second, a unit long; none for no way.
CVector3f getWay(const CVector3f &from, const CVector3f &to) {
    CVector3f way{.x = to.x - from.x, .y = to.y - from.y, .z = to.z - from.z};
    const float length = way.length();
    if (0.0F < length) {
        way = {.x = way.x / length, .y = way.y / length, .z = way.z / length};
    }
    return way;
}

} // namespace

bool CCharacter::hasPart(int part_index) const {
    return !model_.getModelName().empty() &&
           model_.getPartVisibility(static_cast<std::size_t>(part_index)) !=
               EPartVisibility::kHidden;
}

void CCharacter::setCarryPart(std::size_t hand, int part_index) {
    carry_parts_.at(hand) = part_index;
}

// nocedit 0x0042a3f0
// nocturne 0x00426570
// bw1 0x0042f390
// bw2 0x00425a70
// bw3 0x0042e370
int CCharacter::getPartDominantBone(int part_index) {
    return model_.getModelPtr()->getPart(part_index).dominant_bone;
}

// Sunk back 0.3 to 0.6 along the way it came, and turned up to two degrees off it about y and
// then x. The original loaded one model for every stake as each character was set up.
// nocedit 0x0042b190
// nocturne 0x00427310
// bw1 0x00430440
// bw2 0x00426a10
// bw3 0x0042f770
void CCharacter::addDamageDecal() {
    constexpr float kLeastSunk = 0.3F;
    constexpr float kMostSunk = 0.6F;
    constexpr float kMostTurned = std::numbers::pi_v<float> / 90.0F;
    const IActorSet &set = classes_.getSet();
    const int part = set.getCollisionPart();
    if (damage_decals_.size() >= kMaxDamageDecals || part < 0) {
        return;
    }
    const int met_bone = set.getCollisionBone();
    const int bone = met_bone < 0 ? getPartDominantBone(part) : met_bone;
    const CVector3f way = getWay(set.getRayOrigin(), set.getRayTarget());
    const float sunk = classes_.getRandomFloatFromRange(kLeastSunk, kMostSunk);
    const CVector3f &impact = set.getImpactPosition();
    const CVector3f position{.x = impact.x - (way.x * sunk),
                             .y = impact.y - (way.y * sunk),
                             .z = impact.z - (way.z * sunk)};
    const CMatrix3x4f turned_y =
        buildRotationY(classes_.getRandomFloatFromRange(-kMostTurned, kMostTurned));
    const CMatrix3x4f turned_x =
        buildRotationX(classes_.getRandomFloatFromRange(-kMostTurned, kMostTurned));
    CMatrix3x4f transform = multiplyMatrix3x4(turned_x, turned_y);
    multiplyMatrix3x4InPlace(transform, buildMatrixFromEulerAndPositionDirect(
                                            position, convertDirectionVectorToEulerAngles(way)));
    multiplyMatrix3x4InPlace(
        transform, buildMatrixFromEulerAndPosition(getLocation().position, getOrientation()));
    const CMatrix3x4f &bone_matrix =
        model_.getPose().bone_model_matrices.at(static_cast<std::size_t>(bone));
    multiplyMatrix3x4InPlace(transform, inverse(bone_matrix));
    CKeyFramedModelInstance model(classes_.getKeyFramedModels());
    model.setModelName(kStakeModel);
    model.preCache();
    damage_decals_.push_back(
        {.part_index = part, .bone_index = bone, .transform = transform, .model = model});
}

CMatrix3x4f CCharacter::placeDecal(const SDamageDecal &decal) const {
    return multiplyMatrix3x4(decal.transform, model_.getPose().bone_model_matrices.at(
                                                  static_cast<std::size_t>(decal.bone_index)));
}

// Drops from the stake's end, thrown to the character's side.
// nocedit 0x0042b670
// nocturne 0x004277f0
// bw1 0x00430960
// bw2 0x00426f30
// bw3 0x0042fc90
void CCharacter::processDamageDecals() {
    constexpr float kBleedChance = 0.1F;
    constexpr CVector3f kStakeEnd{.z = -0.2F};
    for (const SDamageDecal &decal : damage_decals_) {
        if (!hasPart(decal.part_index) || classes_.randomChance(kBleedChance) == 0) {
            continue;
        }
        CVector3f end = transformVector3x4(
            transformVector3x4(kStakeEnd, decal.transform),
            model_.getPose().bone_model_matrices.at(static_cast<std::size_t>(decal.bone_index)));
        CVector3f position;
        localToWorldPoint(&position, &end);
        CVector3f aside{.x = 3.0F};
        CVector3f velocity;
        transformVector(&velocity, &aside);
        classes_.getGoreEffects().spawnBloodParticles(position, velocity, blood_type_);
    }
}

// nocedit 0x0042b760
// nocturne 0x004278e0
// bw1 0x00430a90
// bw2 0x00427060
// bw3 0x0042fdc0
void CCharacter::spawnGoreAtBone(int part_index, int bone_index, float chance) {
    constexpr CVector3f kAside{.x = -3.0F};
    dripWherePartWas(part_index, bone_index, chance, kAside);
}

// nocedit 0x0042b810
// nocturne 0x00427990
// bw1 0x00430b60
// bw2 0x00427130
// bw3 0x0042fe90
void CCharacter::spawnBloodAtBone(int part_index, int bone_index, float chance) {
    constexpr CVector3f kUp{.y = 7.0F};
    dripWherePartWas(part_index, bone_index, chance, kUp);
}

void CCharacter::dripWherePartWas(int part_index, int bone_index, float chance, CVector3f way) {
    if (model_.getPartVisibility(static_cast<std::size_t>(part_index)) !=
            EPartVisibility::kHidden ||
        classes_.randomChance(chance) == 0) {
        return;
    }
    CVector3f bone;
    model_.getBoneCachedModelPosition(&bone, bone_index);
    CVector3f position;
    localToWorldPoint(&position, &bone);
    CVector3f velocity;
    transformVector(&velocity, &way);
    classes_.getGoreEffects().spawnBloodParticles(position, velocity, blood_type_);
}

bool CCharacter::hasDamageDecals() const {
    return !damage_decals_.empty();
}

bool CCharacter::hasDamageDecalIn(int part_index) const {
    return std::ranges::contains(damage_decals_, part_index, &SDamageDecal::part_index);
}

// nocedit 0x0042a420
// nocturne 0x004265a0
// bw1 0x0042f3c0
// bw2 0x00425aa0
// bw3 0x0042e3a0
void CCharacter::renderAttachedModels(const SActorRenderOwners &owners) {
    for (SDamageDecal &decal : damage_decals_) {
        if (!hasPart(decal.part_index)) {
            continue;
        }
        const CMatrix3x4f placed = placeDecal(decal);
        const CVector3f offset = getTranslation(placed);
        owners.renderer.applyScaledTransform(matrixToEulerAngles(placed), &offset);
        decal.model.prepareForRendering(0.0F, CKeyFramedModelInstance::kModelsOwnFlags,
                                        owners.renderer, owners.set);
        owners.renderer.matrixPop();
    }
}

// The force spreads the parts by up to as many radians about y and x, so any much above 3 throws
// them every way. A model of one part leaves none.
// deferred: a character burned away leaving no blood, with CCharacter::igniteBone
// deferred: BW3's enemies leaving their items as they come apart, with CEnemy::spawnItems
// nocedit 0x0042b9e0
// nocturne 0x00427b60
// bw1 0x00430d90
// bw2 0x00427360
// bw3 0x004300e0
void CCharacter::dismember(const std::optional<CVector3f> &impact, float impact_force,
                           EBodyPartBackground background) {
    constexpr float kUsualForce = 20.0F;
    constexpr int kDrops = 100;
    silenceCry();
    const float force = impact_force < 0.0F ? kUsualForce : impact_force;
    const std::size_t part_count =
        model_.getModelName().empty() ? 0 : model_.getModelPtr()->getParts().size();
    for (int part = 0; part_count > 1 && std::cmp_less(part, part_count); ++part) {
        std::optional<CVector3f> velocity = impact;
        if (impact && 0.0F < force) {
            CVector3f angles = convertDirectionVectorToEulerAngles(*impact);
            angles.y += classes_.getRandomFloatFromRange(-force, force);
            angles.x += classes_.getRandomFloatFromRange(-force, force);
            common::CMatrix3x3f turn;
            turn.buildRotationMatrix(angles);
            velocity = turn.transformVector({.z = impact->length()});
        }
        detachBodyPart(part, velocity, background);
    }
    CBoundingBox3D box;
    CVector3f middle = getBoundingBox(&box)->getCentre();
    CVector3f centre;
    localToWorldPoint(&centre, &middle);
    classes_.getGoreEffects().spawnBloodBurst(centre, impact, kDrops, blood_type_);
    setLifecycleState(EActorLifecycleState::kDestroyed);
}

// nocedit 0x0042bcc0
// nocturne 0x00427e40
// bw1 0x004311a0
// bw2 0x00427770
// bw3 0x00430520
void CCharacter::detachBodyPart(int part_index, const std::optional<CVector3f> &initial_velocity,
                                EBodyPartBackground background) {
    if (!hasPart(part_index)) {
        return;
    }
    CBodyPart &body_part = createBodyPart(classes_, *this, initial_velocity, blood_type_);
    dismemberPartInternal(body_part, part_index, background);
    body_part.finalizeGeometry();
}

void CCharacter::detachTogether(std::span<const int> parts,
                                const std::optional<CVector3f> &initial_velocity) {
    CBodyPart &body_part = createBodyPart(classes_, *this, initial_velocity, blood_type_);
    for (const int part : parts) {
        dismemberPartInternal(body_part, part, EBodyPartBackground::kNotDrawn);
    }
    body_part.finalizeGeometry();
}

// deferred: the fires on the part going with it (CBodyPart::addFire), with CCharacter::igniteBone
// nocedit 0x0042bd30
// nocturne 0x00427eb0
// bw1 0x00431210
// bw2 0x004277e0
// bw3 0x00430590
void CCharacter::dismemberPartInternal(CBodyPart &body_part, int part_index,
                                       EBodyPartBackground background) {
    if (!hasPart(part_index)) {
        return;
    }
    model_.dismemberPart(body_part, part_index);
    for (const SDamageDecal &decal : damage_decals_) {
        if (decal.part_index == part_index) {
            const CMatrix3x4f placed = placeDecal(decal);
            body_part.addAttachedModel(kStakeModel, getTranslation(placed),
                                       matrixToEulerAngles(placed));
        }
    }
    for (std::size_t hand = 0; hand < kCarryHands; ++hand) {
        if (carry_parts_.at(hand) == part_index) {
            dropCarriedObject(static_cast<int>(hand), nullptr);
        }
    }
    body_part.setBackground(background);
}

// nocedit 0x0042f300
// nocturne 0x0042b490
// bw1 0x004352e0
// bw2 0x0042b260
// bw3 0x00434810
void CCharacter::playSoundWithCooldown(std::string_view sound_name) {
    constexpr float kCooldown = 0.1F;
    if (0.0F < sound_cooldown_) {
        return;
    }
    sound_cooldown_ = kCooldown;
    std::string sound(sound_name);
    static_cast<void>(playSound(sound.data()));
}

} // namespace nocturne::core
