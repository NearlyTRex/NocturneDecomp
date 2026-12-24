#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/particle/particle.h"

namespace nocturne::core {

class CRock : public CParticle {
public:
    using CParticle::setup;

    CRock();
    ~CRock() override;

    void process(CActor &classes) override;
    void render(const SActorRenderOwners &owners) override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;

    void setup(common::CVector3f *position, common::CVector3f *velocity,
               CKeyFramedModel *model_ptr);
};

} // namespace nocturne::core
