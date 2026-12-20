#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/fwd.h"

namespace nocturne::core {

// The way from one actor to another.
[[nodiscard]] common::CVector3f towards(const CDemonActor &from, const CDemonActor &to);
// Its squares summed at the x87's precision, and the length kept there or stored as a float.
[[nodiscard]] common::CExtendedFloat extendedLengthOf(const common::CVector3f &vector);
[[nodiscard]] float lengthOf(const common::CVector3f &vector);
// How far apart two points are as the heroes' AI measures it: the distance across stored as a
// float, the height and depth held at the x87's precision, each squared by itself stored as one.
[[nodiscard]] float distanceApart(const common::CVector3f &here, const common::CVector3f &there);
// A hero's controls' turn toward the angle from where it faces: four times the angle over pi, at
// most a quarter each way.
[[nodiscard]] float steeringToward(float angle, float facing);
// A hero's head's turn after turning toward the way from where it faces: at most an eighth of a
// turn either side, half a turn a second.
[[nodiscard]] float headTurnToward(float head_turn, const common::CVector3f &way, float facing,
                                   float delta_time);
// A hero's controls along the way from it to the middle of the path map given, or, with none, of
// the one the path maps keep at the target's place: steered toward the way's heading, and
// walking, running too when told to. The original also leaves the controls alone for no way at
// all, which a path map never gives.
void followPath(CHero &follower, CPathMap *path_map, CPathMaps &path_maps,
                const CDemonActor &target, bool run);

} // namespace nocturne::core
