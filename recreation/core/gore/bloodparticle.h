#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/particle/particle.h"

namespace nocturne::core {

class CBloodParticle : public CParticle {
public:
    using CParticle::setup;

    CBloodParticle();
    ~CBloodParticle() override;

    void render(const SActorRenderOwners &owners) override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;

    void setup(common::CVector3f *position, common::CVector3f *velocity, EBloodType blood_type);
    void setupRenderState();
};

} // namespace nocturne::core
