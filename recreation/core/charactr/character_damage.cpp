#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actormission.h"
#include "core/actor/actorsounds.h"
#include "core/actor/notported.h"
#include "core/ammo/ammotype.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/charactr/healthbarmode.h"
#include "core/game/game.h"
#include "core/gore/goreeffects.h"
#include "core/hero/hero.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

// More than any character has.
constexpr float kFatalDamage = 9999.0F;

// None for a blow that goes no way at all.
std::optional<common::CVector3f> getWayBlowGoes(const SDamageInfo &blow) {
    if (0.0F < blow.impact_point.length()) {
        return blow.impact_point;
    }
    return std::nullopt;
}

} // namespace

// nocedit 0x00428ee0
// nocturne 0x00424ff0
// bw1 0x0042d6a0
// bw2 0x004239b0
// bw3 0x0042c180
void CCharacter::applyDamage(EDamageType damage_type, float damage_amount) {
    if (getDeathState() > EDeathState::DEATH_STATE_ALIVE) {
        return;
    }
    SDamageInfo damage;
    damage.damage_amount = damage_amount;
    damage.damage_type = damage_type;
    processDamage(&damage);
}

// deferred: its burning's loop sound stopped, with CCharacter::igniteBone
// nocedit 0x00428e30
// nocturne 0x00424f40
// bw1 0x0042d5f0
// bw2 0x00423900
// bw3 0x0042c0d0
void CCharacter::kill(EDamageType damage_type, const common::CVector3f *damage_direction,
                      float impact_force) {
    if (getDeathState() > EDeathState::DEATH_STATE_ALIVE) {
        return;
    }
    SDamageInfo damage;
    damage.damage_amount = kFatalDamage;
    damage.damage_type = damage_type;
    if (damage_direction != nullptr) {
        damage.impact_point = *damage_direction;
    }
    if (impact_force >= 0.0F) {
        damage.impact_force = impact_force;
    }
    processDamage(&damage);
    dropAllCarriedObjects();
}

// nocedit 0x0042cfe0
// nocturne 0x00429170
// bw1 0x00432820
// bw2 0x00428d60
// bw3 0x00431c40
void CCharacter::dropCarriedObject(int hand_index, common::CVector3f *drop_direction) {
    CDemonActor *&carried = carried_actors_.at(static_cast<std::size_t>(hand_index));
    if (carried == nullptr) {
        return;
    }
    common::CVector3f thrown;
    if (drop_direction != nullptr) {
        transformVector(&thrown, drop_direction);
    }
    carried->onDropped(drop_direction != nullptr ? &thrown : nullptr);
    carried = nullptr;
}

// nocedit 0x0042d060
// nocturne 0x004291f0
// bw1 0x004328c0
// bw2 0x00428e00
// bw3 0x00431ce0
void CCharacter::dropAllCarriedObjects() {
    for (int hand = 0; std::cmp_less(hand, kCarryHands); ++hand) {
        dropCarriedObject(hand, nullptr);
    }
}

// deferred: none while it burns, with CCharacter::igniteBone
// nocedit 0x0042df90
// nocturne 0x0042a120
// bw1 0x00433e50
// bw2 0x00429e60
// bw3 0x00433320
void CCharacter::spawnFlies(int fly_count, float flies_per_minute) {
    CDemonActor::spawnFlies(fly_count, flies_per_minute);
}

bool CCharacter::isInEitherState(int first, int second) {
    const int state = model_.getCurrentMotion().state_index;
    return state == first || state == second;
}

void CCharacter::cryOut(std::string_view sound_name) {
    if (!classes_.getSounds().isSoundPlaying(cry_sound_)) {
        std::string sound(sound_name);
        cry_sound_ = playSound(sound.data());
    }
}

void CCharacter::cryOutOver(std::string_view sound_name) {
    silenceCry();
    std::string sound(sound_name);
    cry_sound_ = playSound(sound.data());
}

void CCharacter::silenceCry() {
    classes_.getSounds().killSound(cry_sound_);
}

// What a blow does to a character, beyond the hit points its class takes off: its kind's harm,
// and a character whose bar shows when hurt, but for the hero this machine plays, shows it for
// five seconds. One at no hit points drops all it carries. A blow that deals nothing does nothing.
// deferred: an explosion blowing it apart, the way the blow goes, and shattering, the quits naming
//   them until then, with CCharacter::explode and CCharacter::shatter
// deferred: electrocution staggering it 2 (3 in BW1), and BW1's and BW3's stagger ammo 0.5, with
//   what reads the stagger
// deferred: flaming ammo igniting the part hit, the quit naming it until then, with
//   CCharacter::igniteBone
// deferred: BW1-3's invulnerable character running the ShotInvulnerable event instead, with the
//   invulnerableFlag CCharacter::archive reads from BW1-3's files and the events the actor classes
//   reach
// deferred: a hero's bar recorded at its most hit points (the decomp's status_bar.h,
//   NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH), with CGame::renderOverlay's bar widths
// deferred: a hero's blow on another hero in a network game zeroed (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), and the blow traced for
//   desync hunts (the decomp's NOCTURNE_AUTHENTIC_NETPLAY, nocturne_sim_trace_damage), with
//   CNetGame's sessions
// nocedit 0x0042c3c0
// nocturne 0x00428510
// bw1 0x004319e0
// bw2 0x00427fb0
// bw3 0x00430d60
void CCharacter::processDamage(SDamageInfo *damage_info) {
    // How long a hurt character's bar shows.
    constexpr float kHurtBarTime = 5.0F;
    if (damage_info->damage_amount <= 0.0F) {
        return;
    }
    switch (damage_info->damage_type) {
    case EDamageType::kExplode:
        quitNotPorted("CCharacter", "explode");
    case EDamageType::kFallApart:
    case EDamageType::kChopped:
        dismember(getWayBlowGoes(*damage_info), damage_info->impact_force,
                  EBodyPartBackground::kNotDrawn);
        break;
    case EDamageType::kShatter:
        quitNotPorted("CCharacter", "shatter");
    case EDamageType::kAttackStake:
        addDamageDecal();
        break;
    default:
        break;
    }
    if (damage_info->ammo_type == EAmmoType::kFlaming) {
        quitNotPorted("CCharacter", "igniteBone");
    }
    if (0.0F < damage_info->gore_multiplier) {
        // The blow's direction is the place it lands, in the character's space, and its point the
        // way it goes.
        common::CVector3f at;
        localToWorldPoint(&at, &damage_info->impact_direction);
        const int drops = common::truncateToInt(static_cast<double>(damage_info->damage_amount) *
                                                static_cast<double>(damage_info->gore_multiplier)) +
                          1;
        classes_.getGoreEffects().spawnBloodBurst(at, damage_info->impact_point, drops,
                                                  blood_type_);
    }
    if (health_bar_mode_ == EHealthBarMode::kWhenHurt &&
        static_cast<CCharacter *>(classes_.getMission().getLocalHero()) != this) {
        classes_.getGame().setStatusDisplay(descriptive_name_, hit_points_ / max_hit_points_,
                                            kHurtBarTime);
    }
    if (!(0.0F < hit_points_)) {
        dropAllCarriedObjects();
    }
}

// A line in the world that meets the character's cylinder strikes it where it meets it, and draws
// blood the way the line goes; one that misses is left doing no damage.
// deferred: BW1-3's invulnerable character, never hit, with the invulnerableFlag
//   CCharacter::archive reads from BW1-3's files
// nocedit 0x0042c180
// nocturne 0x004282d0
// bw1 0x004316b0
// bw2 0x00427c80
// bw3 0x00430a30
int CCharacter::testDamageLine(common::CVector3f *start, common::CVector3f *end,
                               SDamageInfo *damage_info, common::CVector3f *out_hit) {
    constexpr double kDropsPerHarm = 0.4;
    constexpr float kBloodSpeed = 10.0F;
    constexpr float kHalf = 0.5F;
    common::CVector3f from;
    common::CVector3f to;
    worldToLocalPoint(&from, start);
    worldToLocalPoint(&to, end);
    common::CVector3f met;
    if (testLineIntersection(&from, &to, &met) == 0) {
        damage_info->damage_amount = 0.0F;
        return 0;
    }
    common::CVector3f at;
    localToWorldPoint(&at, &met);
    if (out_hit != nullptr) {
        *out_hit = at;
    }
    if (0.0F < damage_info->damage_amount) {
        const common::CVector3f line{
            .x = end->x - start->x, .y = end->y - start->y, .z = end->z - start->z};
        const common::CVector3f way = line.normalised();
        const int drops =
            common::truncateToInt(static_cast<double>(damage_info->damage_amount) * kDropsPerHarm) +
            1;
        classes_.getGoreEffects().spawnBloodBurst(at,
                                                  common::CVector3f{.x = way.x * kBloodSpeed,
                                                                    .y = way.y * kBloodSpeed,
                                                                    .z = way.z * kBloodSpeed},
                                                  drops, blood_type_);
    }
    // The blow's direction is the place it lands, in the character's space: the line's middle.
    damage_info->impact_direction = {
        .x = (from.x + to.x) * kHalf, .y = (from.y + to.y) * kHalf, .z = (from.z + to.z) * kHalf};
    processDamage(damage_info);
    return 1;
}

} // namespace nocturne::core
