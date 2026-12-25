#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "common/text/wildcard.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/enemy/enemy.h"
#include "core/ghoul/ghoul.h"
#include "core/ghoul/ghoulstates.h"
#include "core/hero/herosteering.h"
#include "core/waypoint/waypoint.h"

#include <algorithm>
#include <string_view>

namespace nocturne::core {

namespace {

// The waypoints it may hide at.
constexpr std::string_view kDarkPattern = "darkPoint*";

} // namespace

// The last of those there are.
// dropped: asking the path map at the waypoint for a way there, as it always gives one
// nocedit 0x004e63d0
// nocturne 0x004a9040
// bw1 0x004de100
// bw2 0x004c1980
// bw3 0x004c6c80
void CGhoul::findDarkWayPoint(float delta_time) {
    constexpr float kSoonestLook = 1.0F;
    constexpr float kLatestLook = 2.0F;
    if (berserk_) {
        return;
    }
    heal_timer_ -= delta_time;
    if (0.0F < heal_timer_) {
        return;
    }
    heal_timer_ += classes_.getRandomFloatFromRange(kSoonestLook, kLatestLook);
    const auto is_taken = [this](const CWayPoint *waypoint) {
        return std::ranges::any_of(classes_.getSet().getEnemies(), [&](CEnemy *enemy) {
            const auto *const other = castToClass<CGhoul>(enemy);
            return other != nullptr && other != this && other->dark_waypoint_ == waypoint;
        });
    };
    for (CDemonActor *actor : classes_.getSet().getActors()) {
        auto *const waypoint = castToClass<CWayPoint>(actor);
        if (waypoint != nullptr &&
            common::matchesWildcard(kDarkPattern, waypoint->getActorName()) &&
            !is_taken(waypoint)) {
            dark_waypoint_ = waypoint;
        }
    }
}

// It runs there, and once there hides for a while.
void CGhoul::goToDark(int state) {
    constexpr float kNearEnough = 3.0F;
    constexpr float kShortestHide = 10.0F;
    constexpr float kLongestHide = 30.0F;
    common::CVector3f there = dark_waypoint_->getLocation().position;
    common::CVector3f on_it;
    if (walkToPoint(&there, dark_waypoint_->getPathMap(), &on_it, kNearEnough, 0.0F) > 0) {
        sendTo(ghoul::kStandState);
        heal_timer_ = classes_.getRandomFloatFromRange(kShortestHide, kLongestHide);
    }
    if (state == ghoul::kWalkState) {
        sendTo(ghoul::kRunState);
    }
}

// Beside the waypoint it heals a point a second, until it has hidden long enough.
void CGhoul::hide(float delta_time) {
    constexpr float kBeside = 4.0F;
    constexpr float kHealthy = 100.0F;
    if (extendedLengthOf(towards(*this, *dark_waypoint_)) >= common::CExtendedFloat(kBeside)) {
        return;
    }
    setHitPoints(std::min(getHitPoints() + delta_time, kHealthy));
    heal_timer_ -= delta_time;
    if (heal_timer_ < 0.0F) {
        heal_timer_ = 0.0F;
        dark_waypoint_ = nullptr;
    }
}

void CGhoul::leaveDark() {
    constexpr float kHideAgainSeconds = 30.0F;
    heal_timer_ = kHideAgainSeconds;
    dark_waypoint_ = nullptr;
}

} // namespace nocturne::core
