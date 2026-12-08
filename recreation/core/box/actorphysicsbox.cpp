#include "core/box/actorphysicsbox.h"

#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/box/boundingbox3d.h"
#include "core/box/box.h"

namespace nocturne::core {

void setupPhysicsBoxAround(CBox &box, CDemonActor &actor, const CBoundingBox3D &bounds,
                           float weight) {
    common::CVector3f centre = bounds.getCentre();
    common::CVector3f position;
    actor.localToWorldPoint(&position, &centre);
    common::CVector3f orientation = actor.getOrientation();
    common::CVector3f extents = {.x = bounds.max.x - bounds.min.x,
                                 .y = bounds.max.y - bounds.min.y,
                                 .z = bounds.max.z - bounds.min.z};
    box.setupCorners(&position, &orientation, &extents, weight);
}

} // namespace nocturne::core
