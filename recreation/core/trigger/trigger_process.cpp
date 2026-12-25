#include "common/error/error.h"
#include "common/math/distance.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "common/text/wildcard.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actormission.h"
#include "core/actor/actorset.h"
#include "core/actor/notported.h"
#include "core/box/boundingbox3d.h"
#include "core/event/eventconditions.h"
#include "core/hero/hero.h"
#include "core/hero/hero_functions.h"
#include "core/location.h"
#include "core/trigger/trigger.h"
#include "core/trigger/triggercause.h"
#include "core/trigger/triggereventtype.h"
#include "core/trigger/triggershape.h"
#include "engine/console/console.h"

#include <algorithm>
#include <format>
#include <optional>
#include <span>
#include <utility>

namespace nocturne::core {
namespace {

// The trigger's state, as files save it.
constexpr int kOff = 0;
constexpr int kOn = 1;
// A cylinder's floor is the ellipse inside its box: a point is on it while x^2 + z^2 is within a
// quarter of the width times the depth.
constexpr double kEllipseScale = 0.25;
constexpr float kHalf = 0.5F;
// A light trigger's levels are fractions of full light, 0x10000 in the spatial lights' level.
constexpr double kFullLight = 65536.0;
constexpr float kDamageCooldownSeconds = 1.0F;
// What evaluateTriggerCondition answers where the action button does nothing.
constexpr float kNotUsable = -1.0F;

// Its edges count.
bool isInBox(const CBoundingBox3D &box, const common::CVector3f &point) {
    return box.min.x <= point.x && box.min.y <= point.y && box.min.z <= point.z &&
           point.x <= box.max.x && point.y <= box.max.y && point.z <= box.max.z;
}

// The first of the actors the test holds for, or null.
template <typename Actor, typename Test>
Actor *findFirst(std::span<Actor *const> actors, Test test) {
    const auto found = std::ranges::find_if(actors, test);
    return found == actors.end() ? nullptr : *found;
}

} // namespace

// The cause is tested, the event type turns it into the state, and the on or off event runs every
// frame. The original kept the actor it found by name even once that actor was deleted; it is
// found each frame. It also took its own box unused, and nocedit checked that actor's pointers.
// A light trigger near a hero is set off while the spatial lights at its box's centre are between
// its levels, unfaced.
// deferred: an explosion trigger set off by an explosion reaching its box's diagonal, near a
//   hero (BW3 passing it one argument more), with CFireEffect::getExplosionEffect
// A damage trigger's time before it takes damage again runs down first.
// deferred: noting the hero that set the trigger off for the network game's frame (the decomp's
//   nocturne_net_sim_note_trigger_hero, NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions
// nocedit 0x005dfac0
// bw1 0x0059b240
// bw2 0x005779d0
// bw3 0x0056e230
void CTrigger::process(float delta_time) {
    triggering_actor_ = nullptr;
    if (trigger_cause_ == ETriggerCause::kDamage) {
        damage_cooldown_ = std::max(damage_cooldown_ - delta_time, 0.0F);
    }
    const bool set_off = isSetOff();
    updateTriggerState(set_off);
    was_set_off_ = set_off;
    IEventConditions &events = classes_.getEvents();
    if (trigger_state_ == kOff) {
        events.executeCommands(off_event_);
        triggering_actor_ = nullptr;
        return;
    }
    events.executeCommands(on_event_);
}

// A damage trigger with no hit points left stays set off; a cause past the editor's list sets
// nothing off.
bool CTrigger::isSetOff() {
    switch (trigger_cause_) {
    case ETriggerCause::kHero:
        return isSetOffByHero();
    case ETriggerCause::kActor:
        return isSetOffByNamedActor();
    case ETriggerCause::kLight:
        return isAnyHeroNear() && isLitBetweenLevels();
    case ETriggerCause::kActionButton:
    case ETriggerCause::kBullet:
    case ETriggerCause::kLaser:
        return std::exchange(event_flag_, false);
    case ETriggerCause::kExplosion:
        if (isAnyHeroNear()) {
            quitNotPorted("CFireEffect", "getExplosionEffect");
        }
        return false;
    case ETriggerCause::kDamage:
        return hit_points_ <= 0.0F;
    case ETriggerCause::kMotion:
        return isSetOffByMovingActor();
    case ETriggerCause::kMatchedActors:
        return isSetOffByMatchedActor();
    }
    return false;
}

bool CTrigger::isAnyHeroNear() const {
    return isAnyHeroWithinRadius(classes_.getMission().getHeroes(), getLocation().position,
                                 test_radius_);
}

bool CTrigger::isLitBetweenLevels() {
    CBoundingBox3D box;
    getBoundingBox(&box);
    common::CVector3f centre{.x = (box.min.x + box.max.x) * kHalf,
                             .y = (box.min.y + box.max.y) * kHalf,
                             .z = (box.min.z + box.max.z) * kHalf};
    common::CVector3f world;
    localToWorldPoint(&world, &centre);
    const double level = getSet().calculateSpatialLighting(world.toFixed8(), std::nullopt);
    return double{light_min_} * kFullLight <= level && level <= double{light_max_} * kFullLight;
}

bool CTrigger::isSetOffByHero() {
    if (!isAnyHeroNear()) {
        return false;
    }
    triggering_actor_ = findFirst(classes_.getMission().getHeroes(), [this](CHero *hero) {
        return hero != nullptr && containsActor(*hero);
    });
    return triggering_actor_ != nullptr;
}

// Only while the actor is in the mission.
bool CTrigger::isSetOffByNamedActor() {
    CDemonActor *actor = classes_.getMission().findActorByName(actor_trigger_name_);
    if (actor == nullptr || actor->getLifecycleState() != EActorLifecycleState::kCreated ||
        !isWithinTestRadius(actor->getLocation().position) || !containsActor(*actor)) {
        return false;
    }
    triggering_actor_ = actor;
    return true;
}

// The first actor in the set in motion, while a hero is near.
bool CTrigger::isSetOffByMovingActor() {
    if (!isAnyHeroNear()) {
        return false;
    }
    triggering_actor_ = findFirst(classes_.getSet().getActors(), [this](CDemonActor *actor) {
        return actor->isInMotion() != 0 && containsActor(*actor);
    });
    return triggering_actor_ != nullptr;
}

// The first other actor in the set of one of the classes and matching the name's wildcard, in
// any case, while a hero is near.
bool CTrigger::isSetOffByMatchedActor() {
    if (!isAnyHeroNear()) {
        return false;
    }
    triggering_actor_ = findFirst(classes_.getSet().getActors(), [this](CDemonActor *actor) {
        return isWithinTestRadius(actor->getLocation().position) && actor != this &&
               isOfClass(actor, actor_trigger_types_) &&
               common::matchesWildcard(actor_trigger_name_, actor->getActorName()) &&
               containsActor(*actor);
    });
    return triggering_actor_ != nullptr;
}

// Momentary follows the cause, one-shot stays on once set off, and the edges are on only for the
// frame the cause arrives or leaves. A type past the editor's list keeps the state it has.
void CTrigger::updateTriggerState(bool set_off) {
    switch (event_type_) {
    case ETriggerEventType::kMomentary:
        trigger_state_ = set_off ? kOn : kOff;
        return;
    case ETriggerEventType::kOneShot:
        if (set_off) {
            trigger_state_ = kOn;
        }
        return;
    case ETriggerEventType::kRisingEdge:
        trigger_state_ = !was_set_off_ && set_off ? kOn : kOff;
        return;
    case ETriggerEventType::kFallingEdge:
        trigger_state_ = was_set_off_ && !set_off ? kOn : kOff;
        return;
    }
}

// The radius's square is held at the x87's precision, as each distance's is.
bool CTrigger::isWithinTestRadius(const common::CVector3f &point) const {
    const common::CExtendedFloat radius(test_radius_);
    return common::extendedDistanceSquared(point, getLocation().position) <= radius * radius;
}

// deferred: a pressure plate passing over a character off the ground, with CCharacter's ground
//   flag
// nocedit 0x005e0cd0
// bw1 0x0059c090
// bw2 0x00578800
// bw3 0x0056f080
bool CTrigger::containsActor(CDemonActor &actor) {
    CBoundingBox3D box;
    actor.getBoundingBox(&box);
    common::CVector3f centre = box.getCentre();
    common::CVector3f point;
    actor.localToWorldPoint(&point, &centre);
    if (pressure_plate_) {
        point.y = actor.getLocation().position.y;
    }
    if (!isWithinTestRadius(point)) {
        return false;
    }
    common::CVector3f local;
    worldToLocalPoint(&local, &point);
    return containsLocalPoint(local);
}

// An action button trigger answers at no distance from anywhere in its box, whatever its shape.
// deferred: the actor BW lights up while the trigger can be used, with BW's hilite
// nocedit 0x005e0980
// nocturne 0x00548460
// bw1 0x0059bc70
// bw2 0x005783f0
// bw3 0x0056ec60
float CTrigger::evaluateTriggerCondition(CDemonActor * /*querying_actor*/,
                                         common::CVector3f *query_position) {
    if (trigger_cause_ != ETriggerCause::kActionButton) {
        return kNotUsable;
    }
    CBoundingBox3D box;
    getBoundingBox(&box);
    common::CVector3f local;
    worldToLocalPoint(&local, query_position);
    return isInBox(box, local) ? 0.0F : kNotUsable;
}

// nocedit 0x005e0a20
// nocturne 0x00548500
// bw1 0x0059bd50
// bw2 0x005784d0
// bw3 0x0056ed40
int CTrigger::processActionButton() {
    if (trigger_cause_ == ETriggerCause::kActionButton) {
        event_flag_ = true;
    }
    return 1;
}

// nocedit 0x005e0aa0
// nocturne 0x00548580
// bw1 0x0059bdd0
// bw2 0x00578550
// bw3 0x0056edc0
void CTrigger::onProjectileHit() {
    if (trigger_cause_ == ETriggerCause::kBullet) {
        event_flag_ = true;
    }
}

// nocedit 0x005e0ac0
// nocturne 0x005485a0
// bw1 0x0059bdf0
// bw2 0x00578570
// bw3 0x0056ede0
bool CTrigger::acceptsDamageFrom(const CDemonActor *actor) const {
    if (actor == nullptr || trigger_cause_ != ETriggerCause::kDamage) {
        return false;
    }
    return damage_actor_wildcard_.empty() ||
           common::matchesWildcard(damage_actor_wildcard_, actor->getActorName());
}

// nocedit 0x005e0b00
// nocturne 0x005485e0
// bw1 0x0059be30
// bw2 0x005785b0
// bw3 0x0056ee20
void CTrigger::applyDamage(float hit_points) {
    if (trigger_cause_ != ETriggerCause::kDamage || damage_cooldown_ > 0.0F) {
        return;
    }
    hit_points_ = std::max(hit_points_ - hit_points, 0.0F);
    classes_.getConsole().printf(std::format("{} received {:g} damage, hitpoints {:g}\n",
                                             getActorName(), static_cast<double>(hit_points),
                                             static_cast<double>(hit_points_)));
    damage_cooldown_ = kDamageCooldownSeconds;
}

// A box takes its edges in; a cylinder stands on the ellipse inside its box.
bool CTrigger::containsLocalPoint(const common::CVector3f &point) {
    CBoundingBox3D box;
    getBoundingBox(&box);
    switch (trigger_shape_) {
    case ETriggerShape::kBox:
        return isInBox(box, point);
    case ETriggerShape::kCylinder: {
        if (point.y < box.min.y || box.max.y < point.y) {
            return false;
        }
        const common::CExtendedFloat x(point.x);
        const common::CExtendedFloat z(point.z);
        return (z * z) + (x * x) <=
               (common::CExtendedFloat(trigger_size_.x) * common::CExtendedFloat(trigger_size_.z)) *
                   common::CExtendedFloat(kEllipseScale);
    }
    }
    common::displayErrorAndQuit(
        std::format("CTrigger::containsActor - invalid trigger shape {} for {}",
                    std::to_underlying(trigger_shape_), getActorName()));
}

} // namespace nocturne::core
