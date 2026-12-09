#pragma once

#include "common/math/vector3f.h"
#include "core/ammo/ammotype.h"
#include "core/charactr/damagetype.h"
#include "core/fwd.h"

namespace nocturne::core {

// A blow: how hard, where and which way it lands, what dealt it and who with.
struct SDamageInfo {
    // How hard a blow strikes when nothing says otherwise.
    static constexpr float kDefaultImpactForce = 20.0F;
    // The part it lands on, none yet.
    static constexpr int kNoPart = -1;

    // The original left the amount unset, for whoever deals the blow to give.
    // nocedit 0x00427db0
    SDamageInfo() = default;

    int hit_part_index = kNoPart;
    float damage_amount = 0.0F;
    float gore_multiplier = 0.0F;
    common::CVector3f impact_point;
    float impact_force = kDefaultImpactForce;
    common::CVector3f impact_direction;
    EAmmoType ammo_type = EAmmoType::kGeneric;
    float dismember_prob = 0.0F;
    EDamageType damage_type = EDamageType::kAttackGeneric;
    // What struck, and who dealt it: the bullet and its gun's carrier, or a falling box twice.
    CDemonActor *attacker = nullptr;
    CDemonActor *wielder = nullptr;
};

} // namespace nocturne::core
