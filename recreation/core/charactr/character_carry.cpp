#include "common/error/error.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/charactr/character.h"
#include "core/game/game.h"
#include "core/hero/herosteering.h"
#include "core/location.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/skeleton/pose.h"
#include "core/xform/xform.h"

#include <cstddef>
#include <utility>

namespace nocturne::core {

void CCharacter::setCarryPart(std::size_t hand, int part_index) {
    carry_grips_.at(hand).part = part_index;
}

void CCharacter::setCarryBone(std::size_t hand, int bone_index) {
    carry_grips_.at(hand).bone = bone_index;
}

const common::CMatrix3x4f &CCharacter::getCarryBoneMatrix(std::size_t hand) const {
    return model_.getPose().bone_model_matrices.at(
        static_cast<std::size_t>(carry_grips_.at(hand).bone));
}

// What the hand held is dropped first, even when the hand's part is gone and it takes nothing.
// nocedit 0x0042cdb0
// nocturne 0x00428f40
// bw1 0x004325b0
// bw2 0x00428b10
// bw3 0x004319d0
void CCharacter::pickupObjectNow(int hand_index, CDemonActor *object, float blend_time) {
    if (hand_index < 0 || std::cmp_greater_equal(hand_index, kCarryHands)) {
        common::displayErrorAndQuit("CCharacter::pickupObjectNow - invalid hand index");
    }
    if (object == nullptr) {
        return;
    }
    dropCarriedObject(hand_index, nullptr);
    const auto hand = static_cast<std::size_t>(hand_index);
    const SCarryGrip &grip = carry_grips_.at(hand);
    if (grip.part >= 0 &&
        model_.getPartVisibility(static_cast<std::size_t>(grip.part)) == EPartVisibility::kHidden) {
        return;
    }
    if (grip.bone < 0) {
        common::displayErrorAndQuit("CCharacter::pickupObjectNow - invalid bone!");
    }
    object->pickup(this);
    carried_actors_.at(hand) = object;
    computePickup(hand, blend_time);
}

// Where the object is now in the space of the bone that takes it, which it is brought from over
// the time.
// deferred: BW1-3's place of its own for an object in a hand (carry_offset), with BW's characters
// nocedit 0x0042ce80
// nocturne 0x00429010
// bw1 0x00432690
// bw2 0x00428bd0
// bw3 0x00431ab0
void CCharacter::computePickup(std::size_t hand, float blend_time) {
    SCarryGrip &grip = carry_grips_.at(hand);
    if (grip.bone < 0) {
        common::displayErrorAndQuit("CCharacter::computePickup - invalid bone!");
    }
    const CDemonActor &object = *carried_actors_.at(hand);
    const common::CMatrix3x4f to_object =
        buildMatrixFromEulerAndPosition(object.getLocation().position, object.getOrientation());
    const common::CMatrix3x4f to_world =
        buildMatrixFromEulerAndPositionDirect(getLocation().position, getOrientation());
    grip.initial_transform = inverse(
        multiplyMatrix3x4(getCarryBoneMatrix(hand), multiplyMatrix3x4(to_world, to_object)));
    const bool brought = 0.0F < blend_time;
    grip.blend = brought ? 0.0F : 1.0F;
    grip.blend_speed = brought ? 1.0F / blend_time : 0.0F;
}

void CCharacter::takeInHand() {
    for (std::size_t hand = 0; hand < kCarryHands; ++hand) {
        if (carried_actors_.at(hand) != nullptr) {
            computePickup(hand, 0.0F);
        }
    }
}

// Each object goes where its hand holds it, brought there from where it was taken up.
// deferred: BW1-3's place of its own for an object in a hand (carry_offset), with BW's characters
// nocedit 0x0042d090
// nocturne 0x00429220
// bw1 0x004328f0
// bw2 0x00428e30
// bw3 0x00431d10
void CCharacter::updateCarriedObjects(float delta_time) {
    for (std::size_t hand = 0; hand < kCarryHands; ++hand) {
        CDemonActor *object = carried_actors_.at(hand);
        if (object == nullptr) {
            continue;
        }
        common::CMatrix3x4f held;
        getCarryObjToBodyXForm(static_cast<int>(hand), &held);
        bringToHand(hand, held, delta_time);
        const common::CMatrix3x4f placed = multiplyMatrix3x4(
            held, buildMatrixFromEulerAndPositionDirect(getLocation().position, getOrientation()));
        CLocation location = object->getLocation();
        location.position = getTranslation(placed);
        object->setLocation(location);
        object->setOrientation(matrixToEulerAngles(placed));
        object->updateOrientationMatrix();
    }
}

void CCharacter::bringToHand(std::size_t hand, common::CMatrix3x4f &held, float delta_time) {
    SCarryGrip &grip = carry_grips_.at(hand);
    if (grip.blend >= 1.0F) {
        return;
    }
    grip.blend += grip.blend_speed * delta_time;
    if (grip.blend > 1.0F) {
        grip.blend = 1.0F;
        return;
    }
    const common::CMatrix3x4f &bone = getCarryBoneMatrix(hand);
    const common::CMatrix3x4f in_hand = multiplyMatrix3x4(held, inverse(bone));
    held = multiplyMatrix3x4(lerpMatrix3x4(grip.initial_transform, in_hand, grip.blend), bone);
}

// As the bone had it when it was taken up.
// nocedit 0x0042d300
// nocturne 0x00429490
// bw1 0x00432be0
// bw2 0x00429120
// bw3 0x00432000
common::CMatrix3x4f *CCharacter::getCarryObjToBodyXForm(int hand_index,
                                                        common::CMatrix3x4f *out_matrix) {
    const auto hand = static_cast<std::size_t>(hand_index);
    *out_matrix =
        multiplyMatrix3x4(carry_grips_.at(hand).initial_transform, getCarryBoneMatrix(hand));
    return out_matrix;
}

// The actor moved across toward where the character draws it, its point the one brought there.
// nocedit 0x0042c010
// nocturne 0x00428160
// bw1 0x004314f0
// bw2 0x00427ac0
// bw3 0x00430870
int CCharacter::attractActorToward(CDemonActor *actor, common::CVector3f *target_local_point) {
    constexpr float kDrawSpeed = 5.0F;
    common::CVector3f there;
    if (actor == nullptr || canBeAttracted(&there) == 0) {
        return 0;
    }
    common::CVector3f here;
    actor->localToWorldPoint(&here, target_local_point);
    common::CVector3f way{.x = there.x - here.x, .y = 0.0F, .z = there.z - here.z};
    const float length = lengthOf(way);
    const float most = classes_.getGame().getDeltaTimeFloat() * kDrawSpeed;
    if (most < length) {
        const float share = most / length;
        way = {.x = way.x * share, .y = 0.0F, .z = way.z * share};
    }
    const common::CVector3f &from = actor->getLocation().position;
    common::CVector3f position{.x = from.x + way.x, .y = from.y, .z = from.z + way.z};
    common::CVector3f orientation = actor->getOrientation();
    actor->setPositionAndOrientation(&position, &orientation);
    return 1;
}

// It draws nothing to it. The original's one body returning 0 fills this and other slots.
int CCharacter::canBeAttracted(common::CVector3f * /*out_attract_position*/) {
    return 0;
}

} // namespace nocturne::core
