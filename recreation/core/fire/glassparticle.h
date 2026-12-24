#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/particle/particle.h"
#include "platform/fwd.h"

namespace nocturne::core {

class CGlassParticle : public CParticle {
public:
    CGlassParticle();
    ~CGlassParticle() override;

    void process(CActor &classes) override;
    void render(const SActorRenderOwners &owners) override;
    bool onCollision(const common::CVector3f &collision_normal, CActor &classes) override;

    void init(STriangleVertices *triangle_vertices, common::CVector3i *uv_u_per_vertex,
              common::CVector3i *uv_v_per_vertex, platform::SMRGLTextureBasic *texture,
              int lifetime);
};

} // namespace nocturne::core
