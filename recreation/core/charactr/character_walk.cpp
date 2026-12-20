#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/notported.h"
#include "core/charactr/character.h"
#include "core/charactr/walkstate.h"
#include "core/hero/hero.h"
#include "core/hero/hero_functions.h"
#include "core/hero/herosteering.h"
#include "core/location.h"
#include "core/motion/motionlist.h"
#include "core/vecdir/vecdir.h"

#include <cmath>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// In an armed hero's aim: within an eighth of a turn of where it faces.
constexpr double kInAim = 0.785398163375;
// In the hero's way: no more than 4 above or below, within a twelfth of a turn of where it faces,
// and 4.5 off; and for how long before stepping aside.
constexpr float kMostHeightApart = 4.0F;
constexpr double kInFront = 0.523598775583333;
constexpr double kInTheWay = 4.5;
constexpr double kStandFacingTime = 1.75;

} // namespace

// In the nearest hero's way, it counts how long the hero has stood there; out of it, the count
// starts over. It stays put either way until it would walk aside.
// deferred: in an armed hero's aim, running to the first place a walk can be found to, tried at
//   six headings off the way from the hero (3/4, 5/4, 1/2, 3/2, 1/4 and 7/4 of a half turn, each
//   pair the other way round when left of the hero) from 6.5 off down a unit at a time while more
//   than 2.4, its walk lasting 4 seconds, with CCharacter::walkToPoint
// deferred: in the way for 1.75 seconds, walking to the first place a walk can be found to, tried
//   straight out from the hero then an eighth of a quarter turn more each side in turn out to a
//   quarter turn, from 4.5 off down a unit at a time while more than 2.4, its walk lasting 5
//   seconds, and the console's note when there is none, with CCharacter::walkToPoint and a
//   console the actor classes reach
// deferred: a walk aside under way kept up until its time runs out, it stops, or it has gone
//   nowhere for more than 1.5 seconds, with CCharacter::walkToPoint
// unverified: BW1-3 hold an eighth, a twelfth and a quarter of a turn as floats, nocedit as
//   doubles; which lands nearer the exact cones and headings, with the machine-code oracle
// nocedit 0x0042ede0
// nocturne 0x0042af70
// bw1 0x00434c60
// bw2 0x0042abe0
// bw3 0x00434190
int CCharacter::moveOutOfHeroWay(float delta_time) {
    CHero &hero = closestHeroToPoint(classes_.getMission().getHeroes(), getLocation());
    common::CVector3f position = getLocation().position;
    common::CVector3f local;
    hero.worldToLocalPoint(&local, &position);
    const double off_aim = std::abs(convertDirectionVectorToEulerAngles(local).y);
    if (hero.isWeaponDrawn() != 0 && !(off_aim >= kInAim)) {
        quitNotPorted("CCharacter", "walkToPoint");
    }
    if (std::abs(local.y) > kMostHeightApart || off_aim > kInFront ||
        extendedLengthOf(local) > CExtendedFloat(kInTheWay)) {
        hero_proximity_timer_ = 0.0F;
        return kStayPut;
    }
    const CExtendedFloat stood = CExtendedFloat(hero_proximity_timer_) + CExtendedFloat(delta_time);
    hero_proximity_timer_ = stood.toFloat();
    if (!(stood >= CExtendedFloat(kStandFacingTime))) {
        return kStayPut;
    }
    quitNotPorted("CCharacter", "walkToPoint");
}

void CCharacter::resetHeroProximityTimer() {
    hero_proximity_timer_ = 0.0F;
}

// A walk to the target begins; none stops the walk, a character that was on its way standing.
// The original also asks that it had a target, which any walk here has.
// deferred: how near the walk is to bring it and how far it may fall behind before hurrying, and
//   the walk's timeout put away, with CCharacter::processWalking's walk
// deferred: BW1-3's walk to what isn't a character timing out after half its distance in seconds,
//   5 to 60 (twice that for BW2's basic enemies), with the walk's timeout
// nocedit 0x0042c920
// nocturne 0x00428ab0
// bw1 0x00432050
// bw2 0x004285f0
// bw3 0x00431470
void CCharacter::setWalkTarget(CDemonActor *target, float /*min_distance*/,
                               float /*max_distance*/) {
    if (target == nullptr) {
        const CMotionList *motions = model_.getMotionList();
        if (walk_state_ != EWalkState::kIdle && motions != nullptr &&
            motions->findStateIndex("STAND", false) >= 0) {
            model_.setDesiredStateByName("STAND", true);
        }
        walk_state_ = EWalkState::kIdle;
    } else {
        walk_state_ = EWalkState::kWalking;
    }
    walk_to_target_ = target;
}

// With no walk to go on, nothing, and the character's own controls move it.
// deferred: a walk timed out put at its target, turned as it is, with its door target cleared,
//   with the walk's timeout
// deferred: the walk along the waypoints to the target, or to the door to stand where it opens
//   and turn to it, quitting until then (the decomp's WALK_UNPIN sidestepping a walker pinned on
//   a doorframe), with CWayPoint::findNearestReachable, CCharacter::followActor and walkToPoint
// nocedit 0x0042ca70
// nocturne 0x00428c00
// bw1 0x00432240
// bw2 0x004287f0
// bw3 0x00431660
int CCharacter::processWalking(float /*delta_time*/) {
    if (walk_to_target_ == nullptr) {
        return 0;
    }
    quitNotPorted("CCharacter", "processWalking");
}

} // namespace nocturne::core
