#include "common/math/vector3f.h"
#include "common/text/wildcard.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/charactr/character.h"
#include "core/waypoint/waypoint.h"

#include <cstddef>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

// Near enough to a waypoint to have come to it, and far enough from one to set out for it.
constexpr float kArrivedDistance = 4.0F;
constexpr float kLeastWanderDistance = 20.0F;
constexpr int kMostPicks = 10;

// The seconds until it looks for its way again.
struct SWanderWait {
    float shortest = 0.0F;
    float longest = 0.0F;
};
constexpr SWanderWait kWaitUnderWay{.shortest = 1.0F, .longest = 2.0F};
constexpr SWanderWait kWaitWithNoWay{.shortest = 4.0F, .longest = 10.0F};

float getDistance(const common::CVector3f &from, const common::CVector3f &to) {
    return common::CVector3f{.x = to.x - from.x, .y = to.y - from.y, .z = to.z - from.z}.length();
}

} // namespace

// The original gave up on a walk with no way, which a path map never answers.
// deferred: BW1-3's walker setting out for the first waypoint on the way to the one picked, and
//   BW1's and BW3's picking one within 40 units rather than 20 or more off
//   (pickRandomNamedWaypoint, findNearestReachableWaypoint), with BW's characters
// nocedit 0x0042e050
// nocturne 0x0042a1e0
// bw1 0x00433f10
// bw2 0x00429f20
// bw3 0x004333e0
bool CCharacter::updateWanderToWaypoint(float delta_time, std::string_view pattern) {
    if (pattern.empty()) {
        wander_nearest_waypoint_ = nullptr;
        wander_target_ = nullptr;
        wander_cooldown_ = 0.0F;
        return false;
    }
    wander_cooldown_ -= delta_time;
    if (wander_cooldown_ <= 0.0F) {
        const common::CVector3f &here = getLocation().position;
        const bool on_the_way =
            wander_target_ != nullptr && wander_nearest_waypoint_ != nullptr &&
            getDistance(here, wander_target_->getLocation().position) >= kArrivedDistance;
        if (on_the_way) {
            wander_nearest_waypoint_ = wander_target_->findNearestReachable(here);
        } else {
            pickWanderTarget(pattern);
        }
        const SWanderWait wait =
            wander_nearest_waypoint_ == nullptr ? kWaitWithNoWay : kWaitUnderWay;
        wander_cooldown_ = classes_.getRandomFloatFromRange(wait.shortest, wait.longest);
    }
    if (wander_nearest_waypoint_ == nullptr) {
        return false;
    }
    common::CVector3f stop = wander_nearest_waypoint_->getLocation().position;
    common::CVector3f no_direction;
    return walkToPoint(&stop, wander_nearest_waypoint_->getPathMap(), &no_direction, 0.0F, 0.0F) ==
           0;
}

// Drawn ten times at most, one it can't find its way to drawn again to no end.
void CCharacter::pickWanderTarget(std::string_view pattern) {
    wander_target_ = nullptr;
    wander_nearest_waypoint_ = nullptr;
    const common::CVector3f &here = getLocation().position;
    std::vector<CWayPoint *> choices;
    for (CWayPoint *waypoint : classes_.getSet().getWaypoints()) {
        if (common::matchesWildcard(pattern, waypoint->getActorName()) &&
            getDistance(here, waypoint->getLocation().position) >= kLeastWanderDistance) {
            choices.push_back(waypoint);
        }
    }
    if (choices.empty()) {
        return;
    }
    const int last = static_cast<int>(choices.size()) - 1;
    for (int pick = 0; pick < kMostPicks; ++pick) {
        CWayPoint *&choice = choices[static_cast<std::size_t>(classes_.getRandomInt(0, last))];
        if (choice == nullptr) {
            continue;
        }
        wander_nearest_waypoint_ = choice->findNearestReachable(here);
        if (wander_nearest_waypoint_ != nullptr) {
            wander_target_ = choice;
            return;
        }
        choice = nullptr;
    }
}

} // namespace nocturne::core
