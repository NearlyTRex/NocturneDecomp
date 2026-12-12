#pragma once

#include "core/dest/actordestination.h"
#include "core/fwd.h"

namespace nocturne::core {

class CFilmProjector : public CActorDestination {
public:
    static const CDemonActorType kType;

    CFilmProjector();
    ~CFilmProjector() override;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
};

} // namespace nocturne::core
