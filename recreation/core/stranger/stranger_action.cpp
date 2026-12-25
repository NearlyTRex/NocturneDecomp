#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/actor/meleeattacktypes.h"
#include "core/actor/notported.h"
#include "core/box/boundingbox3d.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/door/doortype.h"
#include "core/location.h"
#include "core/playerinput.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/vecdir/vecdir.h"
#include "core/weapon/weapon.h"
#include "core/weapon/weapontype.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <optional>
#include <string_view>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;
using stranger::EStrangerState;
using stranger::kStandPose;

constexpr std::size_t kLeftHand = 0;
constexpr std::size_t kRightHand = 1;
constexpr std::array kHands{kLeftHand, kRightHand};
// He opens doors with more than so much of his motion standing or walking.
constexpr double kStandingOrWalking = 0.99990000000000001;
// How far his arms are at his stand, at least, for him to take hold of anything.
constexpr double kArmsAtRest = 0.98999999999999999;
// What he picks up first, before anything else he does, and last.
constexpr std::string_view kObjects = "!CBodyPart";
constexpr std::string_view kBodyParts = "CBodyPart";
// Where he reaches for an object, in his space, how far up or down from there its middle can be,
// and the square of how far across.
constexpr common::CVector3f kPickupReach{.x = 0.0F, .y = 3.0F, .z = 2.0F};
constexpr double kPickupHeight = 5.0;
constexpr double kPickupDistanceSquared = 4.0;
// How far to either side of a heavy box's middle he can stand to lift it. The original also
// asks that his bearing from it, in radians, be within 20, which any is.
constexpr double kHeavyBoxAside = 1.0;

// Whether he stands where the object lets him take it: behind one to search, and in front of or
// behind the middle of a heavy one.
bool isWellPlaced(EBoxPickupType kind, CDemonActor &object, const CStranger &stranger) {
    common::CVector3f position = stranger.getLocation().position;
    common::CVector3f local;
    object.worldToLocalPoint(&local, &position);
    switch (kind) {
    case EBoxPickupType::kCant:
        return false;
    case EBoxPickupType::kRummage:
        return local.z <= 0.0F;
    case EBoxPickupType::kInventory:
    case EBoxPickupType::kCarry:
        return true;
    case EBoxPickupType::kHeavy:
        return std::abs(local.x) <= kHeavyBoxAside;
    }
    return false;
}

// The square of how far across the object's middle is from the reach; none too far up or down.
std::optional<CExtendedFloat> pickupDistanceSquared(CDemonActor &object,
                                                    const common::CVector3f &reach) {
    CBoundingBox3D box;
    object.getBoundingBox(&box);
    common::CVector3f centre = box.getCentre();
    common::CVector3f world;
    object.localToWorldPoint(&world, &centre);
    if (std::abs(static_cast<double>(world.y) - static_cast<double>(reach.y)) > kPickupHeight) {
        return std::nullopt;
    }
    const CExtendedFloat x = CExtendedFloat(world.x) - CExtendedFloat(reach.x);
    const CExtendedFloat z = CExtendedFloat(world.z) - CExtendedFloat(reach.z);
    return (x * x) + (z * z);
}

} // namespace

// Fire readies a throw, and with his guns drawn does no more. With them away it does the first
// of what is in front of him to do, and is taken but for a box, which he pushes while he holds
// it. The original also checks no action is under way, which its frame already makes sure of,
// and shows an editor's error for a door it kept and shouldn't have.
// deferred: a ladder climbed up or down, then an actor he can use walked to, after the lever,
//   with CStranger::tryClimbLadder, CStranger::tryDescendLadder and
//   CHero::tryApproachNearbyActor
// nocedit 0x005c5b90
// nocturne 0x0053fc60
// bw1 0x00591120
// bw2 0x0056e4d0
void CStranger::handleActionButton() {
    bool &fire = getPlayerInput().action_state.fire;
    if (!fire || tryThrowDynamite() || guns_drawn_) {
        return;
    }
    if (openDoorInFront() || tryPlaceObject() || tryPickupObject(kObjects)) {
        fire = false;
        return;
    }
    if (tryInteract()) {
        return;
    }
    if (tryTalkToNearbyCharacter()) {
        fire = false;
        return;
    }
    if (tryPushNearbyBox()) {
        setDesiredState(EStrangerState::kPush, true);
        return;
    }
    if (getCarriedActor(kRightHand) == nullptr &&
        getLayerActionBlendWeight(kStandPose) > kArmsAtRest) {
        if (tryPullLever()) {
            setDesiredState(EStrangerState::kPullLever, true);
        } else {
            static_cast<void>(tryPickupObject(kBodyParts));
        }
    }
    fire = false;
}

// Part of handleActionButton in the original. A door that swings or slides opens as his motion
// reaches for it, any other at once.
bool CStranger::openDoorInFront() {
    const float standing_or_walking =
        stateBlendWeight(EStrangerState::kWalk) + stateBlendWeight(EStrangerState::kStand);
    if (!(standing_or_walking > kStandingOrWalking)) {
        return false;
    }
    const auto reachFor = [this](EStrangerState state) {
        setDesiredState(state, true);
        action_pending_ = stranger::kOpenDoorAction;
    };
    switch (tryOpenNearbyDoor()) {
    case EDoorMove::kNone:
        return false;
    case EDoorMove::kByItself:
        break;
    case EDoorMove::kSwingForward:
    case EDoorMove::kSwingBack:
        reachFor(EStrangerState::kOpenDoor);
        break;
    case EDoorMove::kSlideLeft:
        reachFor(EStrangerState::kOpenDoorSlideLeft);
        break;
    case EDoorMove::kSlideRight:
        reachFor(EStrangerState::kOpenDoorSlideRight);
        break;
    default:
        static_cast<void>(tryOpenDoor());
        break;
    }
    return true;
}

// Standing with his arms at rest and nothing in his hands, he takes the nearest object.
// deferred: the object found taken up, quitting until then: searched, picked up off the ground,
//   at his waist, or as a crate from the ground or a shelf, unless it is out of his reach
//   (getBoneModelPosition), and four seconds before the next (action_timer), with
//   CHero::executeObjectPickup
// nocedit 0x005c1680
// nocturne 0x0053b630
// bw2 0x00569620
bool CStranger::tryPickupObject(std::string_view class_names) {
    if (getObjectToPickUp() != nullptr || getLayerActionBlendWeight(kStandPose) < kArmsAtRest ||
        stateBlendWeight(EStrangerState::kStand) < 1.0F ||
        std::ranges::any_of(
            kHands, [this](std::size_t hand) { return getCarriedActor(hand) != nullptr; })) {
        return false;
    }
    common::CVector3f ahead = kPickupReach;
    common::CVector3f reach;
    localToWorldPoint(&reach, &ahead);
    for (CDemonActor *const actor : classes_.getSet().getActors()) {
        if (actor->getCarrier() != nullptr ||
            !isWellPlaced(static_cast<EBoxPickupType>(actor->canPickup(this)), *actor, *this)) {
            continue;
        }
        const std::optional<CExtendedFloat> distance = pickupDistanceSquared(*actor, reach);
        if (distance && *distance <= CExtendedFloat(kPickupDistanceSquared) &&
            isOfClass(actor, class_names)) {
            quitNotPorted("CStranger", "picking an object up");
        }
    }
    return false;
}

// deferred: what his right hand carries put down in front of him, quitting until then, with
//   CStranger::dropRightHandObject, CActorDestination::acceptsActor and
//   CDemonActor::getCarriedObjectVerticalOffset
// nocedit 0x005c2850
bool CStranger::tryPlaceObject() {
    if (getObjectToPickUp() != nullptr || getCarriedActor(kRightHand) == nullptr) {
        return false;
    }
    quitNotPorted("CStranger", "placing what he carries");
}

// deferred: his throw's speed, set to 10 (aim_speed_factor), with the tossing of
//   CStranger::updateWeaponLayerActions and CStranger::getThrowDirection, which read it
// nocedit 0x005c5e80
// nocturne 0x0053ff50
bool CStranger::tryThrowDynamite() {
    CDemonActor *carried = getCarriedActor(kRightHand);
    const bool held_out =
        carried != nullptr && (carried->getAllowedMeleeAttackTypes() & kHeldOutAttack) != 0;
    if (!held_out && (weapon_ == nullptr || weapon_->getWeaponType() != EWeaponType::kDynamite)) {
        return false;
    }
    action_pending_ = stranger::kTossAction;
    return true;
}

} // namespace nocturne::core
