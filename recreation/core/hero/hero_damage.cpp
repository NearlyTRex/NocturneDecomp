#include "core/actor/actor.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/game/game.h"
#include "core/gore/goreeffects.h"
#include "core/hero/hero.h"
#include "core/hero/herocontroltype.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "engine/console/console.h"

#include <algorithm>
#include <format>

namespace nocturne::core {
namespace {

// How many flies come to a dead hero a minute.
constexpr float kHeroDeathFliesPerMinute = 50.0F;

} // namespace

// deferred: no blow harming a hero in god mode, with the cheat that sets it
// nocedit 0x004f3af0
// nocturne 0x004b5e90
// bw1 0x004ec540
// bw2 0x004d02b0
// bw3 0x004d43e0
void CHero::kill(EDamageType damage_type, const common::CVector3f *damage_direction,
                 float impact_force) {
    invincibility_timer_ = 0.0F;
    CCharacter::kill(damage_type, damage_direction, impact_force);
}

// What the heroes' processDamage have in common. A blow that does no harm still leaves the hero
// invincible from now. A player's killing blow may spend a health item, as only the Stranger's did
// in the original, and any harm shows the health bar.
CHero::EBlow CHero::takeBlow(SDamageInfo &damage_info, float invincible_seconds) {
    if (isInvincible() || !classes_.getGame().allow_damage) {
        damage_info.damage_amount = 0.0F;
    }
    setInvincible(invincible_seconds);
    setHitPoints(getHitPoints() - damage_info.damage_amount);
    if (control_type_ == EHeroControlType::kPlayer) {
        spendHealthItemOn(damage_info);
    }
    if (0.0F < damage_info.damage_amount) {
        inventory_.resetInventoryDisplayTimer();
    }
    if (!(0.0F < getHitPoints())) {
        setHitPoints(0.0F);
        return EBlow::kFatal;
    }
    return 0.0F < damage_info.damage_amount ? EBlow::kHurt : EBlow::kHarmless;
}

void CHero::spendHealthItemOn(const SDamageInfo &damage_info) {
    if (classes_.getGame().auto_use_health == 0 || !isAttack(damage_info.damage_type) ||
        0.0F < getHitPoints()) {
        return;
    }
    setHitPoints(0.0F);
    engine::CConsole &console = classes_.getConsole();
    console.printf("Using auto health\n");
    inventory_.autoUseHealthItem(*this, console);
    console.printf(std::format("hit points: {:3.2f}\n", getHitPoints()));
}

void CHero::startDying(int dying_state) {
    clearGrabbedBy();
    getModel().setDesiredState(dying_state, true);
    classes_.getGoreEffects().spawnFliesOnActor(*this, kDeathFlies, kHeroDeathFliesPerMinute);
}

bool CHero::isInvincible() const {
    return 0.0F < invincibility_timer_;
}

void CHero::setInvincible(float seconds) {
    invincibility_timer_ = seconds;
}

void CHero::passInvincibility(float delta_time) {
    invincibility_timer_ = std::max(invincibility_timer_ - delta_time, 0.0F);
}

} // namespace nocturne::core
