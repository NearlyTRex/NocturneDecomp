#include "core/ammo/ammotype.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"

#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

// A blow lands on no part yet, with the default force, from a generic attack by nobody.
TEST(SDamageInfo, ABlowStartsAsAGenericAttackOnNoPart) {
    const SDamageInfo blow;
    EXPECT_EQ(blow.hit_part_index, SDamageInfo::kNoPart);
    EXPECT_EQ(blow.damage_amount, 0.0F);
    EXPECT_EQ(blow.gore_multiplier, 0.0F);
    EXPECT_EQ(blow.impact_force, 20.0F);
    EXPECT_EQ(blow.ammo_type, EAmmoType::kGeneric);
    EXPECT_EQ(blow.dismember_prob, 0.0F);
    EXPECT_EQ(blow.damage_type, EDamageType::kAttackGeneric);
    EXPECT_EQ(blow.attacker, nullptr);
    EXPECT_EQ(blow.wielder, nullptr);
}

} // namespace
} // namespace nocturne::core
