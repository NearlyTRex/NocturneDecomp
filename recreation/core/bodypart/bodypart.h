#pragma once

#include "common/fwd.h"
#include "core/actor/demonactor.h"
#include "core/fwd.h"

namespace nocturne::core {

class CBodyPart : public CDemonActor {
public:
    static const CDemonActorType kType;

    CBodyPart();
    ~CBodyPart() override;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    int getAllowedMeleeAttackTypes() override;
    void fillAttackDamageInfo(int attack_flags, SDamageInfo *out_damage_info,
                              CDemonActor *victim) override;
    int canPickup(CDemonActor *picker) override;
    void pickup(CDemonActor *carrier) override;
    void onDropped(common::CVector3f *drop_position) override;
    CDemonActor *getCarrier() override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    void setCounts(int vertex_count, int tri_count);
    void finalizeGeometry();
    void addAttachedModel(char *model_name, common::CVector3f *position_offset,
                          common::CVector3f *euler_angles);
    void addFire(common::CVector3f *position);
    int addTexture(char *texture_name);
};

} // namespace nocturne::core
