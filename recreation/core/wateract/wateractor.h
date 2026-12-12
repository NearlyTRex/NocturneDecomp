#pragma once

#include "common/fwd.h"
#include "core/actor/demonactor.h"
#include "core/fwd.h"

namespace nocturne::core {

class CWaterActor : public CDemonActor {
public:
    static const CDemonActorType kType;

    CWaterActor();
    ~CWaterActor() override;

    void setup() override;
    void process(float delta_time) override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    EGroundType getGroundType() override;
    void onLaserHit(SLaserInfo *laser_info) override;
    float customRayIntersect(common::CVector3f *ray_origin, common::CVector3f *ray_direction,
                             common::CVector3f *out_normal) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
};

} // namespace nocturne::core
