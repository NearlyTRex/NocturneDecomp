#pragma once

#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactortype.h"
#include "core/weapon/weapon.h"
#include "core/weapon/weapontype.h"

#include <functional>

namespace nocturne::core {

inline constexpr CDemonActorType kKindWeaponType =
    makeActorType("CKindWeapon", &CWeapon::kType, nullptr, 1);

// A weapon of the kind and class the test says, drawn only as the test says. It counts its
// shots, ready or not and firing or not as the test says.
class CKindWeapon : public CWeapon {
public:
    explicit CKindWeapon(CActor &classes, EWeaponType kind = EWeaponType::kGun,
                         const CDemonActorType &type = kKindWeaponType)
        : CWeapon(classes), type_(type) {
        setWeaponType(kind);
    }

    using CWeapon::setFireMode;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return type_;
    }

    int renderOpaque(const SActorRenderOwners & /*owners*/) override {
        return on_render_opaque ? on_render_opaque() : 0;
    }

    int renderTransparent(const SActorRenderOwners & /*owners*/) override {
        return on_render_transparent ? on_render_transparent() : 0;
    }

    int fire() override {
        ++shots;
        if (on_fire) {
            on_fire();
        }
        return fires;
    }

    int isReadyToFire() override {
        return ready;
    }

    int getAllowedMeleeAttackTypes() override {
        return melee_attacks;
    }

    std::function<int()> on_render_opaque;
    std::function<int()> on_render_transparent;
    std::function<void()> on_fire;
    int shots = 0;
    int fires = 1;
    int ready = 1;
    int melee_attacks = 0;

private:
    const CDemonActorType &type_;
};

} // namespace nocturne::core
