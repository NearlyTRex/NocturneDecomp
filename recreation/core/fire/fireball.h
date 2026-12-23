#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/particle/particle.h"

namespace nocturne::core {

class CFireball : public CParticle {
public:
    CFireball();
    ~CFireball() override;

    void process(CActor &classes) override;
    void render(const SActorRenderOwners &owners) override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;

    void setupRenderState();
};

} // namespace nocturne::core
