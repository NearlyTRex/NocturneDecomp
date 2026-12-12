#pragma once

#include "common/fwd.h"
#include "core/actor/demonactor.h"
#include "core/fwd.h"

namespace nocturne::core {

class CStairs : public CDemonActor {
public:
    static const CDemonActorType kType;

    CStairs();
    ~CStairs() override;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    EGroundType getGroundType() override;
    float customRayIntersect(common::CVector3f *ray_origin, common::CVector3f *ray_direction,
                             common::CVector3f *out_normal) override;
    void customIntersectCylinderXZ(SIntersectXZCylinder *cylinder) override;
    int customGetFloorHeight(common::CVector3f *position, float search_radius,
                             float *out_floor_height) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    void buildCollision();
};

} // namespace nocturne::core
