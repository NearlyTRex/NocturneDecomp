#include "core/actor/actor.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/charactr/damageinfo.h"
#include "core/enemy/enemy.h"
#include "core/game/game.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"

#include <array>
#include <cstddef>
#include <vector>

namespace nocturne::core {

void CEnemy::chooseHitPart(SDamageInfo &damage_info, const SLimbs &limbs) {
    if (!(0.0F < damage_info.dismember_prob) ||
        damage_info.hit_part_index != SDamageInfo::kNoPart) {
        return;
    }
    const std::array<int, 6> choices = {limbs.left_arm,      limbs.left_forearm, limbs.right_arm,
                                        limbs.right_forearm, limbs.head,         limbs.torso};
    damage_info.hit_part_index =
        choices.at(static_cast<std::size_t>(classes_.getSimRand()) % choices.size());
}

bool CEnemy::loseHitPart(SDamageInfo &damage_info, const SLimbs &limbs, float torso_chance) {
    constexpr float kHeadChance = 0.05F;
    constexpr float kHeadlessDamage = 9999.0F;
    constexpr float kMoreGore = 7.0F;
    const int part = damage_info.hit_part_index;
    float chance = damage_info.dismember_prob;
    std::vector<int> together = {part};
    if (part == limbs.left_arm) {
        together.push_back(limbs.left_forearm);
    } else if (part == limbs.right_arm) {
        together.push_back(limbs.right_forearm);
    } else if (part == limbs.head) {
        chance = kHeadChance;
    } else if (part == limbs.torso) {
        chance = torso_chance;
    } else if (part != limbs.left_forearm && part != limbs.right_forearm) {
        return false;
    }
    if (classes_.getGame().blood_flag == 0) {
        chance = 0.0F;
    }
    if (classes_.randomChance(chance) == 0) {
        return false;
    }
    detachTogether(together, damage_info.impact_point);
    if (part == limbs.torso) {
        for (const int held : {limbs.right_arm, limbs.right_forearm, limbs.left_arm,
                               limbs.left_forearm, limbs.head}) {
            detachBodyPart(held, damage_info.impact_point, EBodyPartBackground::kNotDrawn);
        }
    }
    playSoundWithCooldown("limb?.wav");
    if (getModel().getPartVisibility(static_cast<std::size_t>(limbs.head)) ==
        EPartVisibility::kHidden) {
        damage_info.damage_amount = kHeadlessDamage;
    }
    damage_info.gore_multiplier *= kMoreGore;
    return true;
}

void CEnemy::weighHitPart(SDamageInfo &damage_info, const SLimbs &limbs) {
    constexpr float kHeadHarm = 2.5F;
    constexpr float kLimbHarm = 0.5F;
    const int part = damage_info.hit_part_index;
    if (part == limbs.head) {
        damage_info.damage_amount *= kHeadHarm;
    } else if (part != limbs.waist && part != limbs.torso) {
        damage_info.damage_amount *= kLimbHarm;
    }
}

} // namespace nocturne::core
