#pragma once

#include "core/actor/demonactor.h"
#include "core/ammo/ammotype.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fwd.h"

#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {

// Rounds for a weapon class: its model, the class it loads, and how many of which kind. The
// virtual functions not ported yet quit when called.
class CAmmo : public CDemonActor {
public:
    static const CDemonActorType kType;
    // The rounds it holds until told otherwise.
    static constexpr int kStartingAmmo = 20;

    // Its model is found among those the classes hold.
    explicit CAmmo(CActor &classes);
    ~CAmmo() override;
    CAmmo(const CAmmo &) = delete;
    CAmmo &operator=(const CAmmo &) = delete;
    CAmmo(CAmmo &&) = delete;
    CAmmo &operator=(CAmmo &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    int canPickup(CDemonActor *picker) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    // The rounds take the model the class's rounds have, by their kind for a pistol's, and the
    // model is loaded; a class with none keeps the model it had.
    void setWeaponClass(std::string_view weapon_class_name);
    void setAmmoCount(int ammo_count);
    void setAmmoType(EAmmoType ammo_type);

    [[nodiscard]] const CKeyFramedModelInstance &getModel() const;
    // To draw it.
    [[nodiscard]] CKeyFramedModelInstance &getModel();
    // The weapon class the rounds are for.
    [[nodiscard]] const std::string &getWeaponClassName() const;
    [[nodiscard]] int getAmmoCount() const;
    [[nodiscard]] EAmmoType getAmmoType() const;

private:
    static std::unique_ptr<CDemonActor> create(CActor &classes);

    CKeyFramedModelInstance model_;
    std::string weapon_class_name_ = "CGun";
    int ammo_count_ = kStartingAmmo;
    EAmmoType ammo_type_ = EAmmoType::kGeneric;
};

} // namespace nocturne::core
