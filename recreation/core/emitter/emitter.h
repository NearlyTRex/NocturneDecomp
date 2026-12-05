#pragma once

#include "core/actor/demonactor.h"
#include "core/fwd.h"

namespace nocturne::core {

class CEmitter : public CDemonActor {
public:
    static const CDemonActorType kType;

    CEmitter();
    ~CEmitter() override;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    void launchFireballAtHero();
};

} // namespace nocturne::core
