#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/particle/particle.h"

namespace nocturne::core {

class CPopcorn : public CParticle {
public:
    CPopcorn();
    ~CPopcorn() override;

    void render(const SActorRenderOwners &owners) override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;
};

} // namespace nocturne::core
