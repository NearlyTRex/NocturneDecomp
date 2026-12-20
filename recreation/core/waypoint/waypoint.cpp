#include "core/waypoint/waypoint.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorset.h"
#include "core/actor/demonactortype.h"
#include "core/location.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <deque>
#include <format>
#include <memory>
#include <span>
#include <string>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 2;
// Version 1 held only the next waypoint, and 2 a list of them.
constexpr int kAdjacencyVersion = 2;

constexpr common::CVector3f kWayPointSize{.x = 0.5F, .y = 1.0F, .z = 0.5F};

// How far off a walker may be to reach a waypoint, across and up or down, and held tight.
constexpr float kReachAcross = 30.0F;
constexpr float kReachHeight = 10.0F;
constexpr float kTightReachAcross = 25.0F;
constexpr float kTightReachHeight = 8.0F;
// What a waypoint the search hasn't come to is at (the original's 0x7149f2ca), and what one must
// be under to be taken.
constexpr float kUnsearched = 1e30F;
constexpr float kFarthestTaken = 1e29F;

using common::CExtendedFloat;

} // namespace

// nocedit 0x005ebd10
constinit const CDemonActorType CWayPoint::kType =
    makeActorType("CWayPoint", &CTrigger::kType, &CWayPoint::create, kVersion);

// nocedit 0x005ebe70
CWayPoint::CWayPoint(CActor &classes) : CTrigger(classes), classes_(classes) {
    setTriggerSize(kWayPointSize);
}

// nocedit 0x005ec8d0
CWayPoint::~CWayPoint() = default;

// nocedit 0x005ebe60
const CDemonActorType &CWayPoint::getActorType() const {
    return kType;
}

// Waypoints are never drawn. The original drew a box at each and lines to its neighbours, with the
// selected one's path coverage, while the mission is in the editor, which the game never is.
// deferred: the editor's waypoint boxes and lines to their neighbours (drawLine2DFromIndices), and
//   the selected one's path map searched and drawn (CPathMap's setupPathSearch and
//   renderPathMap), with the editor's mission mode
// nocedit 0x005ebf70
// bw1 0x005abad0
// bw2 0x00587e90
// bw3 0x00579380
int CWayPoint::renderOpaque(const SActorRenderOwners & /*owners*/) {
    return 0;
}

// nocedit 0x005ebe30
// bw1 0x005ab990
// bw2 0x00587d40
// bw3 0x00579240
std::unique_ptr<CDemonActor> CWayPoint::create(CActor &classes) {
    return std::make_unique<CWayPoint>(classes);
}

// Each waypoint it leads to, and how far off, at the x87's precision. The original read through
// one that was none or no waypoint; here that is fatal. BW2 makes waypoints drawable, which draw
// nothing.
// nocedit 0x005ebeb0
// bw1 0x005aba00
// bw2 0x00587dc0
// bw3 0x005792b0
void CWayPoint::setup() {
    CTrigger::setup();
    adjacency_.clear();
    const common::CVector3f &here = getLocation().position;
    for (CDemonActor *actor : adjacent_waypoints_) {
        auto *waypoint = castToClass<CWayPoint>(actor);
        if (waypoint == nullptr) {
            common::displayErrorAndQuit(
                std::format("CWayPoint::setup - {} leads to no waypoint", getActorName()));
        }
        const common::CVector3f &there = waypoint->getLocation().position;
        const CExtendedFloat across = CExtendedFloat(here.x) - CExtendedFloat(there.x);
        const CExtendedFloat height = CExtendedFloat(here.y) - CExtendedFloat(there.y);
        const CExtendedFloat depth = CExtendedFloat(here.z) - CExtendedFloat(there.z);
        const CExtendedFloat squared = ((across * across) + (height * height)) + (depth * depth);
        adjacency_.push_back({.waypoint = waypoint, .distance = squared.sqrt().toFloat()});
    }
    const std::string &event = getCreateEvent();
    if (!event.empty() && !common::equalsIgnoringAsciiCase(event, "none") &&
        !common::equalsIgnoringAsciiCase(event, "true")) {
        common::displayErrorAndQuit("Can't have creation event for waypoint.");
    }
}

// Version 1's next waypoint is read and dropped. The original held 60 waypoints, which more
// overran.
// nocedit 0x005ec280
void CWayPoint::archive(CActorArchive &actor_archive) {
    CTrigger::archive(actor_archive);
    if (actor_archive.getSavedVersion(kType) < kAdjacencyVersion) {
        CDemonActor *next_waypoint = nullptr;
        actor_archive.archiveActor(next_waypoint, "nextWayPoint");
        return;
    }
    auto adjacent_count = static_cast<int>(adjacent_waypoints_.size());
    actor_archive.archiveInteger(adjacent_count, "adjCount");
    adjacent_waypoints_.resize(static_cast<std::size_t>(std::max(adjacent_count, 0)), nullptr);
    for (CDemonActor *&waypoint : adjacent_waypoints_) {
        actor_archive.archiveActor(waypoint, "");
    }
}

std::span<CDemonActor *const> CWayPoint::getAdjacentWaypoints() const {
    return adjacent_waypoints_;
}

// Unless held tight, a walker NaN off along z is in reach.
// deferred: BW1-3's reach judged by how far off alone when asked, and a walker NaN off along x or
//   up or down in reach, with BW's CCharacter::findNearestReachableWaypoint
// nocedit 0x005ebd40
bool CWayPoint::isReachable(const common::CVector3f &walker_position, bool tight) {
    const common::CVector3f &here = getLocation().position;
    const float across = (CExtendedFloat(walker_position.x) - CExtendedFloat(here.x)).toFloat();
    const float height = (CExtendedFloat(walker_position.y) - CExtendedFloat(here.y)).toFloat();
    const float depth = (CExtendedFloat(walker_position.z) - CExtendedFloat(here.z)).toFloat();
    const bool in_reach =
        tight ? std::abs(height) <= kTightReachHeight && std::abs(across) <= kTightReachAcross &&
                    std::abs(depth) <= kTightReachAcross
              : std::abs(height) <= kReachHeight && std::abs(across) <= kReachAcross &&
                    !(kReachAcross < std::abs(depth));
    common::CVector3f heading;
    return in_reach &&
           classes_.getPathMaps()
                   .getPathMap(getLocation())
                   ->findPathWithRetry(walker_position, &heading, 0) == CPathMap::kPathFound;
}

// The search runs out from here along the waypoints each leads to, and a waypoint met again
// nearer, at the x87's precision, is searched again; from those it reaches, the nearest the
// walker can reach is taken, the first of the set's in a tie. The original held 2000 waypoints
// waiting to be searched, which more overran.
// deferred: BW1-3's reach judged by how far off alone when asked, with BW's
//   CCharacter::findNearestReachableWaypoint
// nocedit 0x005ec320
CWayPoint *CWayPoint::findNearestReachable(const common::CVector3f &walker_position) {
    if (isReachable(walker_position, false)) {
        return this;
    }
    if (adjacency_.empty()) {
        return nullptr;
    }
    const std::span<CWayPoint *const> waypoints = classes_.getSet().getWaypoints();
    for (CWayPoint *waypoint : waypoints) {
        waypoint->search_distance_ = kUnsearched;
    }
    search_distance_ = 0.0F;
    std::deque<CWayPoint *> waiting{this};
    while (!waiting.empty()) {
        const CWayPoint *searched = waiting.front();
        waiting.pop_front();
        for (const SAdjacentWaypoint &next : searched->adjacency_) {
            const CExtendedFloat reached =
                CExtendedFloat(searched->search_distance_) + CExtendedFloat(next.distance);
            if (reached < CExtendedFloat(next.waypoint->search_distance_)) {
                next.waypoint->search_distance_ = reached.toFloat();
                if (!std::ranges::contains(waiting, next.waypoint)) {
                    waiting.push_back(next.waypoint);
                }
            }
        }
    }
    CWayPoint *nearest = nullptr;
    float nearest_distance = kFarthestTaken;
    for (CWayPoint *waypoint : waypoints) {
        if (waypoint->search_distance_ < nearest_distance &&
            waypoint->isReachable(walker_position, false)) {
            nearest = waypoint;
            nearest_distance = waypoint->search_distance_;
        }
    }
    return nearest;
}

} // namespace nocturne::core
