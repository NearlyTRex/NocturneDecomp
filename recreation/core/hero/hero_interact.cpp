#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/box/boundingbox3d.h"
#include "core/boxactor/boxactor.h"
#include "core/charactr/character.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/event/eventconditions.h"
#include "core/event/rulelist.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/inv/inventory.h"
#include "core/lever/lever.h"
#include "core/location.h"
#include "core/vecdir/vecdir.h"

#include <cmath>
#include <cstdint>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

constexpr float kHalf = 0.5F;
// How far ahead of the hero, at the middle of its height, it uses an actor.
constexpr float kUseAhead = 1.5F;
// An actor this far away or more isn't used, and a lever isn't pulled.
constexpr float kNowhere = 1e30F;
// How far up or down, and across, a character can be to be talked to, and how far to either
// side of the way the hero faces: 20 degrees.
constexpr double kTalkHeight = 4.0;
constexpr double kTalkDistance = 5.0;
constexpr double kTalkAngle = 0.34906585038888899;
// How far up or down where a door is reached for can be, and how near it must be across.
constexpr double kDoorHeight = 5.0;
constexpr double kDoorDistance = 4.0;
// How far a lever can be up or down, ahead and to either side, and how far round, 60 degrees; and
// where the hero pulls one from best.
constexpr double kLeverHeight = 5.0;
constexpr double kLeverAhead = 3.0;
constexpr double kLeverAside = 3.0;
constexpr double kLeverAngle = 1.04719755116667;
constexpr float kBestLeverAhead = 2.0F;
constexpr float kBestLeverAside = 0.5F;
// How far ahead the near side of a box can be, how high its middle, and how far round it can be,
// 35 degrees.
constexpr double kBoxAhead = 1.2;
constexpr double kLowestBox = 1.0;
constexpr double kHighestBox = 5.0;
constexpr double kBoxAngle = 0.61086523818055505;
constexpr float kMessageSeconds = 5.0F;

CExtendedFloat lengthAcross(float x, float z) {
    const CExtendedFloat along_x(x);
    const CExtendedFloat along_z(z);
    return ((along_z * along_z) + (along_x * along_x)).sqrt();
}

double heightBetween(const common::CVector3f &from, const common::CVector3f &to) {
    return std::abs(static_cast<double>(from.y) - static_cast<double>(to.y));
}

common::CVector3f placeIn(CDemonActor &space, const CDemonActor &actor) {
    common::CVector3f position = actor.getLocation().position;
    common::CVector3f local;
    space.worldToLocalPoint(&local, &position);
    return local;
}

// By the middle of the box, and as near as its corners could be.
bool isPushableBy(CDemonActor &hero, CBoxActor &box) {
    if (!box.canBePushed() || box.getPushedBy() != nullptr) {
        return false;
    }
    CBoundingBox3D bounds;
    box.getBoundingBox(&bounds);
    common::CVector3f centre = bounds.getCentre();
    common::CVector3f world;
    box.localToWorldPoint(&world, &centre);
    common::CVector3f local;
    hero.worldToLocalPoint(&local, &world);
    const CExtendedFloat reach =
        lengthAcross((bounds.max.x - bounds.min.x) * kHalf, (bounds.max.z - bounds.min.z) * kHalf);
    if (!(CExtendedFloat(local.z) - reach <= CExtendedFloat(kBoxAhead)) || local.y < kLowestBox ||
        local.y > kHighestBox) {
        return false;
    }
    const float yaw = normalizeAngleToPi(convertDirectionVectorToEulerAngles(local).y);
    return std::abs(yaw) <= kBoxAngle;
}

// In the hero's space.
bool isInLeverReach(const common::CVector3f &lever) {
    return std::abs(lever.y) <= kLeverHeight && lever.z >= 0.0F && lever.z <= kLeverAhead &&
           std::abs(lever.x) <= kLeverAside &&
           std::abs(convertDirectionVectorToEulerAngles(lever).y) <= kLeverAngle;
}

} // namespace

// deferred: BW's action chosen from what is nearest and lit up until the button runs it, with a
//   read of BW's bodies; so for each of these
// nocedit 0x004f2af0
// nocturne 0x004b4e90
bool CHero::tryInteract() {
    CBoundingBox3D box;
    getBoundingBox(&box);
    common::CVector3f ahead{.y = (box.min.y + box.max.y) * kHalf, .z = kUseAhead};
    common::CVector3f point;
    localToWorldPoint(&point, &ahead);
    CDemonActor *nearest = nullptr;
    float least = kNowhere;
    for (CDemonActor *const actor : getSet().getActors()) {
        const float distance = actor->evaluateTriggerCondition(this, &point);
        if (distance >= 0.0F && distance < least) {
            nearest = actor;
            least = distance;
        }
    }
    if (nearest == nullptr) {
        return false;
    }
    if (nearest->processActionButton() != 0) {
        player_input_.action_state.fire = false;
    }
    return true;
}

// nocedit 0x004f2c40
// nocturne 0x004b4fe0
bool CHero::tryTalkToNearbyCharacter() {
    const common::CVector3f &from = getLocation().position;
    for (const CCharacter *const character : getSet().getCharacters()) {
        if (character->getTalkToMeEvent().empty() || character == this) {
            continue;
        }
        const common::CVector3f &to = character->getLocation().position;
        common::CVector3f way{.x = to.x - from.x, .z = to.z - from.z};
        if (heightBetween(to, from) > kTalkHeight ||
            lengthAcross(way.x, way.z) > CExtendedFloat(kTalkDistance)) {
            continue;
        }
        common::CVector3f local;
        inverseTransformVector(&local, &way);
        if (std::abs(convertDirectionVectorToEulerAngles(local).y) <= kTalkAngle) {
            classes_.getEvents().executeCommands(character->getTalkToMeEvent());
            return true;
        }
    }
    return false;
}

// nocedit 0x004f2d70
// nocturne 0x004b5110
EDoorMove CHero::tryOpenNearbyDoor() {
    door_to_open_ = nullptr;
    const common::CVector3f &from = getLocation().position;
    for (CDemonActor *const actor : getSet().getActors()) {
        auto *const door = castToClass<CDoor>(actor);
        if (door == nullptr || door->getDoorState() != EDoorState::kClosed) {
            continue;
        }
        const common::CVector3f &reach = door->getOpenPosition();
        if (!(placeIn(*this, *door).z > 0.0F) || heightBetween(from, reach) > kDoorHeight ||
            !(lengthAcross(from.x - reach.x, from.z - reach.z) < CExtendedFloat(kDoorDistance))) {
            continue;
        }
        if (door->getOpenRules().evaluateAndRun(classes_.getEvents()) != 0) {
            return EDoorMove::kByItself;
        }
        const EDoorMove move = door->getMoveType(this);
        if (move == EDoorMove::kNone) {
            continue;
        }
        if (move == EDoorMove::kByItself) {
            door->onOpened();
        } else {
            door_to_open_ = door;
        }
        return move;
    }
    return EDoorMove::kNone;
}

// The original's inventory says which key it needs, and when one was used.
// deferred: "You used a key." and the hero's key-unlock.wav, with CKeyActor
// deferred: BW2's "This door will not open", with the games' own text for a locked door
// nocedit 0x004f2ed0
// nocturne 0x004b5270
// bw1 0x004eb5e0
// bw2 0x004cf230
// bw3 0x004d3250
bool CHero::tryOpenDoor() {
    auto *const door = castToClass<CDoor>(door_to_open_);
    door_to_open_ = nullptr;
    if (door == nullptr) {
        return false;
    }
    if (inventory_.checkHasMatchingKey(static_cast<std::uint32_t>(door->getKeyMask())) != 0) {
        door->onOpened();
        return true;
    }
    classes_.getGame().displayLocalizedMessage("You need the right key", kMessageSeconds);
    door->onLocked();
    return false;
}

// The lever nearest to where the hero pulls one from best; the last, of several as near.
// nocedit 0x004f2f50
// nocturne 0x004b52f0
bool CHero::tryPullLever() {
    lever_to_pull_ = nullptr;
    CLever *nearest = nullptr;
    CExtendedFloat least(kNowhere);
    for (CDemonActor *const actor : getSet().getActors()) {
        auto *const lever = castToClass<CLever>(actor);
        if (lever == nullptr) {
            continue;
        }
        const common::CVector3f local = placeIn(*this, *lever);
        common::CVector3f position = getLocation().position;
        if (!isInLeverReach(local) || lever->isAccessibleFrom(&position) == 0) {
            continue;
        }
        const CExtendedFloat distance =
            lengthAcross(local.x - kBestLeverAside, local.z - kBestLeverAhead);
        if (distance <= least) {
            nearest = lever;
            least = distance;
        }
    }
    lever_to_pull_ = nearest;
    if (nearest == nullptr || nearest->getRules().evaluateAndRun(classes_.getEvents()) != 0) {
        return false;
    }
    player_input_.action_state.fire = false;
    return true;
}

// nocedit 0x004f30f0
// nocturne 0x004b5490
bool CHero::executeLeverPull() {
    auto *const lever = castToClass<CLever>(lever_to_pull_);
    lever_to_pull_ = nullptr;
    if (lever == nullptr) {
        return false;
    }
    lever->activate();
    return true;
}

// nocedit 0x004f3120
// nocturne 0x004b54c0
bool CHero::tryPushNearbyBox() {
    if (isCarryingAnything()) {
        return false;
    }
    if (pushed_object_ != nullptr) {
        return true;
    }
    for (CDemonActor *const actor : getSet().getActors()) {
        auto *const box = castToClass<CBoxActor>(actor);
        if (box != nullptr && isPushableBy(*this, *box)) {
            pushed_object_ = box;
            box->startPush(*this);
            break;
        }
    }
    return pushed_object_ != nullptr;
}

// The order the original's heroes who fight hand to hand take them in (the decomp's
// hero_interact.h).
bool CHero::interactWithWorld() {
    if (tryInteract()) {
        return true;
    }
    const EDoorMove move = tryOpenNearbyDoor();
    if (move != EDoorMove::kNone) {
        if (move != EDoorMove::kByItself) {
            static_cast<void>(tryOpenDoor());
        }
        return true;
    }
    if (tryTalkToNearbyCharacter()) {
        return true;
    }
    if (!tryPullLever()) {
        return false;
    }
    static_cast<void>(executeLeverPull());
    return true;
}

} // namespace nocturne::core
