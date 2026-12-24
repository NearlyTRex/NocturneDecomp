#pragma once

#include "common/fwd.h"
#include "core/actor/demonactor.h"
#include "core/ammo/ammotype.h"
#include "core/box/box.h"
#include "core/dglobe/demonglobe.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fwd.h"
#include "core/weapon/weaponstate.h"
#include "core/weapon/weapontype.h"

#include <string_view>

namespace nocturne::core {

// Something a hero fires: its model, who carries it, and its ammunition. The virtual functions
// not ported yet quit when called.
class CWeapon : public CDemonActor {
public:
    // Abstract: missions can't hold one.
    static const CDemonActorType kType;
    // The rounds a weapon holds until told otherwise.
    static constexpr int kStartingAmmo = 20;

    // Its model is found among those the classes hold.
    explicit CWeapon(CActor &classes);
    ~CWeapon() override;
    CWeapon(const CWeapon &) = delete;
    CWeapon &operator=(const CWeapon &) = delete;
    CWeapon(CWeapon &&) = delete;
    CWeapon &operator=(CWeapon &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    void onPickup(CDemonActor *owner) override;
    int canPickup(CDemonActor *picker) override;
    void pickup(CDemonActor *carrier) override;
    void onDropped(common::CVector3f *drop_position) override;
    // Null when nothing carries it.
    CDemonActor *getCarrier() override;
    void archive(CActorArchive &actor_archive) override;
    // What a weapon does as a hero works it after firing; most do nothing.
    virtual void onFired();
    // Callers give the state's number.
    virtual void setWeaponState(int weapon_state);
    // Where its shots leave from, in its own space: its model's top front.
    virtual common::CVector3f *getMuzzlePoint(common::CVector3f *out_point);
    // A round spent, nonzero, or none left to spend.
    virtual int fire();
    // Not until the time before it can fire again has run out.
    virtual int isReadyToFire();
    // What a hit from it takes; a weapon of no kind of its own does no harm.
    virtual float getDamage();
    virtual void renderAimBeam();
    // The flashlight on, at its muzzle, aimed along it tipped down a little, reaching the game's
    // flashlight range, its beam's intensity from its carrier's battery: dimming below a charge
    // of 15 when a hero carries it. While the local hero's flashlight is on, its lens globe glows.
    virtual void updateLighting();

    [[nodiscard]] const CKeyFramedModelInstance &getModel() const;
    // To draw it.
    [[nodiscard]] CKeyFramedModelInstance &getModel();
    [[nodiscard]] EWeaponState getWeaponState() const;
    [[nodiscard]] int getAmmoCount() const;
    [[nodiscard]] EAmmoType getAmmoType() const;
    // Seconds of the weapon's own clock.
    [[nodiscard]] float getSimTimer() const;
    [[nodiscard]] const CBox &getPhysicsBox() const;
    [[nodiscard]] float getWeight() const;
    // Whether the hero's flashlight can be lit on it.
    [[nodiscard]] bool canAttachLight() const;
    // The glow at its muzzle while it carries the lit flashlight.
    [[nodiscard]] const CDemonGlobe &getLensGlobe() const;
    [[nodiscard]] EWeaponType getWeaponType() const;
    [[nodiscard]] EFireMode getFireMode() const;
    // Whether its shot goes on through the first character it hits.
    [[nodiscard]] bool canPenetrate() const;
    // In units a second: how far its shot reaches in one.
    [[nodiscard]] float getBoltVelocity() const;
    // Seconds before it can fire again.
    [[nodiscard]] float getFireCooldownTimer() const;
    // A hero's own weapon is given its rounds.
    void setAmmoCount(int ammo_count);

protected:
    void setModelName(std::string_view filename);
    void setWeight(float weight);
    void setCanAttachLight(bool can_attach_light);
    void setWeaponType(EWeaponType weapon_type);
    void setFireMode(EFireMode fire_mode);
    void setCanPenetrate(bool can_penetrate);
    void setBoltVelocity(float bolt_velocity);
    void setFireCooldownTimer(float seconds);
    [[nodiscard]] CActor &getClasses() const;
    // For the physics step, which moves it.
    [[nodiscard]] CBox &getPhysicsBox();

private:
    static constexpr float kDefaultWeight = 5.0F;
    static constexpr float kDefaultBoltVelocity = 200.0F;

    // Put into the physics where the model's first frame sits.
    void setupPhysicsBox();

    CActor &classes_;
    CKeyFramedModelInstance model_;
    CBox physics_box_;
    CDemonGlobe lens_globe_;
    float weight_ = kDefaultWeight;
    bool can_attach_light_ = true;
    CDemonActor *carried_by_actor_ = nullptr;
    EWeaponState weapon_state_ = EWeaponState::kLyingAround;
    int ammo_count_ = kStartingAmmo;
    EAmmoType ammo_type_ = EAmmoType::kGeneric;
    float sim_timer_ = 0.0F;
    EWeaponType weapon_type_ = EWeaponType::kGun;
    EFireMode fire_mode_ = EFireMode::kAutomatic;
    bool can_penetrate_ = false;
    float bolt_velocity_ = kDefaultBoltVelocity;
    float fire_cooldown_timer_ = 0.0F;
};

} // namespace nocturne::core
