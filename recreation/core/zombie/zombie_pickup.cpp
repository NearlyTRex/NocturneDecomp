#include "common/math/extendedfloat.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/bodypart/bodypart.h"
#include "core/box/boundingbox3d.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/charactr/character.h"
#include "core/hero/herosteering.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/xform/xform.h"
#include "core/zombie/zombie.h"
#include "core/zombie/zombiestates.h"
#include "engine/console/console.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using common::CExtendedFloat;

constexpr int kCarried = std::to_underlying(EBoxPickupType::kCarry);

common::CVector3f getSize(CDemonActor &object) {
    CBoundingBox3D box;
    object.getBoundingBox(&box);
    return {.x = box.max.x - box.min.x, .y = box.max.y - box.min.y, .z = box.max.z - box.min.z};
}

// Where it is held: near one end, in the middle across.
common::CVector3f getGrip(CDemonActor &object) {
    constexpr double kFromEnd = 0.4;
    CBoundingBox3D box;
    object.getBoundingBox(&box);
    common::CVector3f grip = box.getCentre();
    grip.z = static_cast<float>(static_cast<double>(box.min.z) + kFromEnd);
    return grip;
}

} // namespace

// Zombies of the later models hold things turned another way.
// dropped: boulders, objects under 2 and over 0.7 each way, which classifyObjectShape finds and
//   gives as nothing: every hand and hold for them, and lugging them (states 12 and 13, signal 11)
// nocedit 0x005fbd00
// nocturne 0x005617e0
// bw1 0x005bdec0
// bw2 0x00598e40
// bw3 0x0058bd50
bool CZombie::hasPickupHand() {
    return !common::equalsIgnoringAsciiCase(getModel().getModelName(), "jeff.dfm");
}

// nocedit 0x005fbda0
// nocturne 0x00561880
// bw1 0x005bdf60
// bw2 0x00598ee0
// bw3 0x0058bdf0
bool CZombie::canPickupWithHand() {
    return hasPickupHand() && isPartShown(kRightForearm);
}

CDemonActor *CZombie::getHeldObject() {
    return hasPickupHand() ? getCarriedActor(kRightHand) : nullptr;
}

float CZombie::getClubReach(CDemonActor &club) {
    constexpr double kHalf = 0.5;
    constexpr double kArm = 1.0;
    return static_cast<float>((static_cast<double>(getSize(club).z) * kHalf) + kArm);
}

// Longer than it is thick, and less than a unit so: from 2 to 6 long a club, from 1 to 2 a
// missile.
// nocedit 0x005f8e50
// nocturne 0x0055e940
// bw1 0x005ba990
// bw2 0x00595910
// bw3 0x00588750
CZombie::EObjectShape CZombie::classifyObjectShape(const common::CVector3f &size) {
    constexpr float kThick = 1.0F;
    constexpr double kBoulderThick = 0.7;
    constexpr float kShortest = 1.0F;
    constexpr float kClubLength = 2.0F;
    constexpr float kLongest = 6.0F;
    const float across = std::max(size.x, size.y);
    if (across >= kThick || size.z <= across || size.z <= kShortest || size.z >= kLongest) {
        return EObjectShape::kNone;
    }
    if (size.z > kClubLength) {
        return EObjectShape::kClub;
    }
    const bool boulder = static_cast<double>(std::min(size.x, size.y)) > kBoulderThick;
    return boulder || size.z == kClubLength ? EObjectShape::kNone : EObjectShape::kMissile;
}

// It picks nothing up without a waist, carrying something, or for a while after giving up.
// dropped: the seed moved on every 5 to 10 seconds, as its timer is only ever below 0
// dropped: addVector and scaleVector, which only find the box's centre, as getCentre does
// nocedit 0x005fb530
// nocturne 0x00561010
// bw1 0x005bd560
// bw2 0x005984e0
// bw3 0x0058b3f0
bool CZombie::processPickup(float delta_time) {
    if (parts_[kWaist] < 0 || isCarryingAnything()) {
        return false;
    }
    if (0.0F < approach_progress_) {
        approach_progress_ = std::max(approach_progress_ - delta_time, 0.0F);
        return false;
    }
    return pickup_target_ == nullptr ? choosePickup() : goToPickup(delta_time);
}

// What it is good for, if it lies about between 5 and as much as 15 units off, a height counting
// for its eighth power, as the original has it. It picks up only one in four body parts, by their
// places in the set's list.
CZombie::EObjectShape CZombie::judgeObject(CDemonActor &object) {
    constexpr float kNearest = 5.0F;
    constexpr float kFarthest = 15.0F;
    constexpr int kBodyPartKinds = 4;
    if (object.getCarrier() != nullptr || object.canPickup(this) != kCarried) {
        return EObjectShape::kNone;
    }
    if (isOfClassHash(&object, CBodyPart::kType.name_hash) &&
        object.getListIndex() % kBodyPartKinds != pickup_seed_ % kBodyPartKinds) {
        return EObjectShape::kNone;
    }
    common::CVector3f way = towards(*this, object);
    way.y *= way.y;
    way.y *= way.y;
    const float distance = lengthOf(way);
    if (distance < kNearest || distance > pickup_range_factor_ * kFarthest) {
        return EObjectShape::kNone;
    }
    return classifyObjectShape(getSize(object));
}

// One of the first ten it finds.
bool CZombie::choosePickup() {
    constexpr std::size_t kMostChoices = 10;
    // How long it tries to reach what it chose.
    constexpr float kApproachSeconds = 40.0F;
    if (!canPickupWithHand()) {
        return false;
    }
    std::vector<std::pair<CDemonActor *, EObjectShape>> choices;
    for (CDemonActor *object : classes_.getSet().getActors()) {
        if (choices.size() == kMostChoices) {
            break;
        }
        if (const EObjectShape shape = judgeObject(*object); shape != EObjectShape::kNone) {
            choices.emplace_back(object, shape);
        }
    }
    if (choices.empty()) {
        return false;
    }
    const int chosen = classes_.getRandomInt(0, static_cast<int>(choices.size()) - 1);
    std::tie(pickup_target_, object_shape_) = choices.at(static_cast<std::size_t>(chosen));
    approach_progress_ = -kApproachSeconds;
    ++pickup_seed_;
    classes_.getConsole().printf(std::format("{} is going to try to pick up {}\n", getActorName(),
                                             pickup_target_->getActorName()));
    return true;
}

// Its time runs out up to 5 times as fast the nearer it is.
bool CZombie::goToPickup(float delta_time) {
    constexpr double kFastest = 5.0;
    constexpr double kSlowerPerUnit = 0.333333333333333;
    constexpr float kSlowest = 1.0F;
    // How long after giving up it looks for something else.
    constexpr float kGiveUpSeconds = 20.0F;
    engine::CConsole &console = classes_.getConsole();
    if (pickup_target_->getCarrier() != nullptr) {
        console.printf(std::format("{} can't pick up {}, sombody else beat me to it!\n",
                                   getActorName(), pickup_target_->getActorName()));
        abandonPickup(0.0F);
        return false;
    }
    common::CVector3f way = towards(*this, *pickup_target_);
    way.y = 0.0F;
    const float hurry =
        std::max((CExtendedFloat(kFastest) - extendedLengthOf(way) * CExtendedFloat(kSlowerPerUnit))
                     .toFloat(),
                 kSlowest);
    approach_progress_ += delta_time * hurry;
    if (approach_progress_ >= 0.0F || pickup_target_->canPickup(this) != kCarried ||
        !canPickupWithHand()) {
        console.printf(std::format("{} can't pick up {}, giving up\n", getActorName(),
                                   pickup_target_->getActorName()));
        abandonPickup(kGiveUpSeconds);
        return false;
    }
    if (walkToPickup() == 1) {
        console.printf(std::format("{} beginning to pickup {}\n", getActorName(),
                                   pickup_target_->getActorName()));
        sendTo(zombie::kPickUpState);
    }
    return true;
}

// Straight to it, its right hand over its grip.
int CZombie::walkToPickup() {
    common::CVector3f grip = getGrip(*pickup_target_);
    common::CVector3f at;
    pickup_target_->localToWorldPoint(&at, &grip);
    common::CVector3f off{.x = 1.5F};
    return walkToPoint(&at, nullptr, &off, 0.0F, 0.0F);
}

void CZombie::abandonPickup(float wait) {
    pickup_target_ = nullptr;
    approach_progress_ = wait;
    resetChaseState();
}

// By its grip, in the palm; what it was never seen to pick up, as the hand found it.
// nocedit 0x005fb1f0
// nocturne 0x00560cd0
// bw1 0x005bd120
// bw2 0x005980a0
// bw3 0x0058af90
common::CMatrix3x4f *CZombie::getCarryObjToBodyXForm(int hand_index,
                                                     common::CMatrix3x4f *out_matrix) {
    constexpr common::CVector3f kNewModelTurn{.x = -1.15383F, .y = 0.950253F, .z = -0.986001F};
    constexpr common::CVector3f kOldModelTurn{.x = 0.155F, .y = 0.904F, .z = 0.0F};
    constexpr float kPalm = 0.4F;
    constexpr std::string_view kNewModels = "new";
    CDemonActor &object = *getCarriedActor(static_cast<std::size_t>(hand_index));
    const bool left = std::cmp_equal(hand_index, kLeftHand);
    const common::CMatrix3x4f &bone = getModel().getPose().bone_model_matrices.at(
        static_cast<std::size_t>(left ? bones_.left_hand : bones_.right_hand));
    common::CVector3f grip;
    if (object_shape_ == EObjectShape::kNone) {
        CCharacter::getCarryObjToBodyXForm(hand_index, out_matrix);
        CBoundingBox3D box;
        grip = object.getBoundingBox(&box)->getCentre();
    } else {
        const bool is_new = common::equalsIgnoringAsciiCase(
            std::string_view(getModel().getModelName()).substr(0, kNewModels.size()), kNewModels);
        *out_matrix = multiplyMatrix3x4(
            buildMatrixFromEulerAndPositionDirect({}, is_new ? kNewModelTurn : kOldModelTurn),
            bone);
        grip = getGrip(object);
    }
    const common::CVector3f palm = transformVector3x4({.x = left ? -kPalm : kPalm}, bone);
    const common::CVector3f held = transformVector3x4(grip, *out_matrix);
    out_matrix->m[0].back() += palm.x - held.x;
    out_matrix->m[1].back() += palm.y - held.y;
    out_matrix->m[2].back() += palm.z - held.z;
    return out_matrix;
}

} // namespace nocturne::core
