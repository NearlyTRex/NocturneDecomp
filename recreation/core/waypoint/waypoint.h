#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"
#include "core/trigger/trigger.h"

#include <memory>
#include <span>
#include <vector>

namespace nocturne::core {

// A point on the paths characters walk, with the waypoints it leads straight to. The virtual
// functions not ported yet quit when called.
class CWayPoint : public CTrigger {
public:
    static const CDemonActorType kType;

    explicit CWayPoint(CActor &classes);
    ~CWayPoint() override;
    CWayPoint(const CWayPoint &) = delete;
    CWayPoint &operator=(const CWayPoint &) = delete;
    CWayPoint(CWayPoint &&) = delete;
    CWayPoint &operator=(CWayPoint &&) = delete;

    void setup() override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    // Whether a walker at the place can find its way here: no more than 30 off across, along
    // either axis, and 10 above or below, or held tight 25 and 8, with the path map here finding
    // a way from it.
    [[nodiscard]] bool isReachable(const common::CVector3f &walker_position, bool tight);
    // The waypoint a walker at the place heads for on its way here: this one when it can reach
    // it, otherwise, of the waypoints this one leads to along the others, the nearest to it that
    // way that the walker can reach; null for none, or when this one leads nowhere.
    [[nodiscard]] CWayPoint *findNearestReachable(const common::CVector3f &walker_position);

    // The waypoints the file names as reachable from this one; a name no actor has is null.
    [[nodiscard]] std::span<CDemonActor *const> getAdjacentWaypoints() const;

private:
    // A waypoint this one leads to, and how far off it is.
    struct SAdjacentWaypoint {
        CWayPoint *waypoint = nullptr;
        float distance = 0.0F;
    };

    static std::unique_ptr<CDemonActor> create(CActor &classes);

    CActor &classes_;
    std::vector<CDemonActor *> adjacent_waypoints_;
    // Those, set up; one that isn't a waypoint is fatal then.
    std::vector<SAdjacentWaypoint> adjacency_;
    // How far along the waypoints the last search for the nearest reachable one found it.
    float search_distance_ = 0.0F;
};

} // namespace nocturne::core
