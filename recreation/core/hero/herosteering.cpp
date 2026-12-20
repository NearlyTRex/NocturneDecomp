#include "core/hero/herosteering.h"

#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/hero/hero.h"
#include "core/location.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "core/playerinput.h"
#include "core/vecdir/vecdir.h"

#include <algorithm>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

constexpr float kMostSteer = 0.25F;
constexpr double kInversePi = 0.31830988619288902;
constexpr double kSteerGain = 4.0;
constexpr float kMostHeadTurn = 0.7853982F;
constexpr double kHeadTurnRate = 3.1415926535;

} // namespace

common::CVector3f towards(const CDemonActor &from, const CDemonActor &to) {
    const common::CVector3f &here = from.getLocation().position;
    const common::CVector3f &there = to.getLocation().position;
    return {.x = there.x - here.x, .y = there.y - here.y, .z = there.z - here.z};
}

CExtendedFloat extendedLengthOf(const common::CVector3f &vector) {
    return ((CExtendedFloat(vector.y) * CExtendedFloat(vector.y)) +
            (CExtendedFloat(vector.x) * CExtendedFloat(vector.x)) +
            (CExtendedFloat(vector.z) * CExtendedFloat(vector.z)))
        .sqrt();
}

float lengthOf(const common::CVector3f &vector) {
    return extendedLengthOf(vector).toFloat();
}

float distanceApart(const common::CVector3f &here, const common::CVector3f &there) {
    const auto across =
        CExtendedFloat((CExtendedFloat(here.x) - CExtendedFloat(there.x)).toFloat());
    const CExtendedFloat height = CExtendedFloat(here.y) - CExtendedFloat(there.y);
    const CExtendedFloat depth = CExtendedFloat(here.z) - CExtendedFloat(there.z);
    return ((height * CExtendedFloat(height.toFloat())) + (across * across) +
            (depth * CExtendedFloat(depth.toFloat())))
        .sqrt()
        .toFloat();
}

float steeringToward(float angle, float facing) {
    const float turn = normalizeAngleToPi(angle - facing);
    const CExtendedFloat steer =
        CExtendedFloat(turn) * CExtendedFloat(kInversePi) * CExtendedFloat(kSteerGain);
    float turn_speed = steer.toFloat();
    if (!(steer >= CExtendedFloat(-kMostSteer))) {
        turn_speed = -kMostSteer;
    }
    return std::min(turn_speed, kMostSteer);
}

float headTurnToward(float head_turn, const common::CVector3f &way, float facing,
                     float delta_time) {
    float angle = normalizeAngleToPi(convertDirectionVectorToEulerAngles(way).y - facing);
    angle = std::min(angle, kMostHeadTurn);
    if (!(angle >= -kMostHeadTurn)) {
        angle = -kMostHeadTurn;
    }
    const CExtendedFloat step = CExtendedFloat(angle) - CExtendedFloat(head_turn);
    float turned = step.toFloat();
    const double most = (CExtendedFloat(delta_time) * CExtendedFloat(kHeadTurnRate)).toDouble();
    if (step > CExtendedFloat(most)) {
        turned = static_cast<float>(most);
    }
    const double least = (CExtendedFloat(delta_time) * CExtendedFloat(-kHeadTurnRate)).toDouble();
    if (!(static_cast<double>(turned) >= least)) {
        turned = static_cast<float>(least);
    }
    return head_turn + turned;
}

void followPath(CHero &follower, CPathMap *path_map, CPathMaps &path_maps,
                const CDemonActor &target, bool run) {
    if (path_map == nullptr) {
        path_map = path_maps.getPathMap(target.getLocation());
    }
    common::CVector3f heading;
    static_cast<void>(path_map->findPathWithRetry(follower.getLocation().position, &heading,
                                                  follower.getListIndex()));
    SPlayerInput &input = follower.getPlayerInput();
    input.turn_speed = steeringToward(heading.y, follower.getOrientation().y);
    input.action_state.walk = true;
    if (run) {
        input.action_state.run = true;
    }
}

} // namespace nocturne::core
