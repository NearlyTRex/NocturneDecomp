#pragma once

#include "common/fwd.h"
#include "core/actor/demonactor.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fwd.h"

#include <memory>

namespace nocturne::core {

// A battery the heroes carry, which charges their light gun. The virtual functions not ported yet
// quit when called.
class CBattery : public CDemonActor {
public:
    static const CDemonActorType kType;

    // Its model is found among those the classes hold.
    explicit CBattery(CActor &classes);
    ~CBattery() override;
    CBattery(const CBattery &) = delete;
    CBattery &operator=(const CBattery &) = delete;
    CBattery(CBattery &&) = delete;
    CBattery &operator=(CBattery &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    // Into the inventory, for a hero only.
    int canPickup(CDemonActor *picker) override;
    void pickup(CDemonActor *carrier) override;
    void onDropped(common::CVector3f *drop_position) override;
    CDemonActor *getCarrier() override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    [[nodiscard]] const CKeyFramedModelInstance &getModel() const;
    // The seconds the battery takes to charge a light gun, and to run down a light.
    [[nodiscard]] float getRechargeTime() const;
    [[nodiscard]] float getDischargeTime() const;

private:
    static std::unique_ptr<CDemonActor> create(CActor &classes);

    CKeyFramedModelInstance model_;
    float recharge_time_ = 30.0F;
    float discharge_time_ = 30.0F;
    CDemonActor *carrier_ = nullptr;
};

} // namespace nocturne::core
