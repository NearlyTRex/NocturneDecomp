#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/gore/bloodtype.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <numbers>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// An actor to carry, which keeps how it was dropped.
class CDroppable : public CTestActor {
public:
    CDroppable() : CTestActor(kTestBaseType) {}

    void onDropped(common::CVector3f *drop_position) override {
        ++drops;
        thrown = drop_position == nullptr ? std::nullopt : std::optional(*drop_position);
    }

    int drops = 0;
    std::optional<common::CVector3f> thrown;
};

// A character as dead as the test says, which keeps each blow.
class CHurtCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;
    using CCharacter::setCollisionCylinder;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }

    EDeathState getDeathState() override {
        return death_state;
    }

    void processDamage(SDamageInfo *damage_info) override {
        blows.push_back(*damage_info);
        CCharacter::processDamage(damage_info);
    }

    EDeathState death_state = EDeathState::DEATH_STATE_ALIVE;
    std::vector<SDamageInfo> blows;
};

class CCharacterKillTest : public ::testing::Test {
protected:
    CCharacterKillTest() {
        crate_.setActorName("Crate");
        hook_.setActorName("Hook");
    }

    // The crate in its left hand and the hook in its right.
    void givenBothCarried(int hit_points = 50) {
        CTestFieldsArchive archive(
            character_, CCharacter::kType, 6,
            std::format("{}\n2\n0\n\"Crate\"\n1\n\"Hook\"\n\"\"\n\"(none)\"\n0\n{{\n0\n}}\n1\n0\n"
                        "\"\"\n80\n",
                        hit_points));
        archive.addActor(crate_);
        archive.addActor(hook_);
        character_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        ASSERT_EQ(character_.getCarriedActor(0), &crate_);
        ASSERT_EQ(character_.getCarriedActor(1), &hook_);
    }

    CTestClasses classes_;
    CHurtCharacter character_{classes_.get()};
    CDroppable crate_;
    CDroppable hook_;
};

TEST_F(CCharacterKillTest, DamageAppliedIsABlowOfItsKind) {
    character_.applyDamage(EDamageType::kFire, 12.0F);
    ASSERT_EQ(character_.blows.size(), 1U);
    EXPECT_EQ(character_.blows[0].damage_amount, 12.0F);
    EXPECT_EQ(character_.blows[0].damage_type, EDamageType::kFire);
}

TEST_F(CCharacterKillTest, KillingIsAFatalBlowThatLeavesNothingCarried) {
    givenBothCarried();
    const common::CVector3f way{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    character_.kill(EDamageType::kCrushed, &way, 5.0F);
    ASSERT_EQ(character_.blows.size(), 1U);
    EXPECT_EQ(character_.blows[0].damage_amount, 9999.0F);
    EXPECT_EQ(character_.blows[0].damage_type, EDamageType::kCrushed);
    EXPECT_TRUE(common::isSameVector(character_.blows[0].impact_point, way));
    EXPECT_EQ(character_.blows[0].impact_force, 5.0F);
    EXPECT_FALSE(character_.isCarryingAnything());
    EXPECT_EQ(crate_.drops, 1);
    EXPECT_EQ(hook_.drops, 1);
}

TEST_F(CCharacterKillTest, KillingWithNoWayOrForceStrikesAsABlowDoes) {
    character_.kill(EDamageType::kGeneric, nullptr, -1.0F);
    ASSERT_EQ(character_.blows.size(), 1U);
    EXPECT_TRUE(common::isSameVector(character_.blows[0].impact_point, {}));
    EXPECT_EQ(character_.blows[0].impact_force, SDamageInfo::kDefaultImpactForce);
}

TEST_F(CCharacterKillTest, NothingMoreHarmsTheDead) {
    for (const EDeathState state :
         {EDeathState::DEATH_STATE_DYING, EDeathState::DEATH_STATE_DEAD}) {
        character_.death_state = state;
        character_.applyDamage(EDamageType::kFire, 12.0F);
        character_.kill(EDamageType::kCrushed, nullptr, -1.0F);
    }
    EXPECT_TRUE(character_.blows.empty());
}

TEST_F(CCharacterKillTest, WhatAHandDropsIsLetGoOnce) {
    givenBothCarried();
    character_.dropCarriedObject(1, nullptr);
    character_.dropCarriedObject(1, nullptr);
    EXPECT_EQ(hook_.drops, 1);
    EXPECT_FALSE(hook_.thrown.has_value());
    EXPECT_EQ(character_.getCarriedActor(1), nullptr);
    EXPECT_EQ(character_.getCarriedActor(0), &crate_);
}

// Ahead of a character that has turned about is behind.
TEST_F(CCharacterKillTest, WhatIsThrownGoesTheWayTheCharacterFaces) {
    givenBothCarried();
    common::CVector3f place;
    common::CVector3f turn{.y = std::numbers::pi_v<float>};
    character_.setPositionAndOrientation(&place, &turn);
    character_.updateOrientationMatrix();
    common::CVector3f ahead{.y = 1.0F, .z = 2.0F};
    character_.dropCarriedObject(0, &ahead);
    ASSERT_TRUE(crate_.thrown.has_value());
    EXPECT_NEAR(crate_.thrown->x, 0.0F, 1e-5F);
    EXPECT_NEAR(crate_.thrown->y, 1.0F, 1e-5F);
    EXPECT_NEAR(crate_.thrown->z, -2.0F, 1e-5F);
}

TEST_F(CCharacterKillTest, ABlowThatLeavesNoHitPointsDropsWhatItCarries) {
    SDamageInfo damage;
    damage.damage_amount = 10.0F;
    givenBothCarried();
    character_.processDamage(&damage);
    EXPECT_TRUE(character_.isCarryingAnything());
    givenBothCarried(0);
    character_.processDamage(&damage);
    EXPECT_FALSE(character_.isCarryingAnything());
}

// A character at 10 across, its cylinder 0.9 across and from 1.6 to 6 up, and a line down it.
class CCharacterLineTest : public CCharacterKillTest {
protected:
    CCharacterLineTest() {
        character_.setLocation({.position = {.x = 10.0F}});
        character_.updateOrientationMatrix();
        character_.setCollisionCylinder({.radius = 0.9F, .bottom = 1.6F, .top = 6.0F});
        damage_.damage_amount = 12.0F;
    }

    static ::testing::Matcher<const common::CVector3f &> at(const common::CVector3f &place) {
        return ::testing::Truly([place](const common::CVector3f &vector) {
            return static_cast<bool>(common::isSameVector(vector, place));
        });
    }

    common::CVector3f above_{.x = 10.0F, .y = 8.0F};
    common::CVector3f below_{.x = 10.0F, .y = 4.0F};
    common::CVector3f beside_{.x = 15.0F, .y = 4.0F};
    SDamageInfo damage_;
};

// It bleeds four drops for each ten of harm and one more, the way the line goes.
TEST_F(CCharacterLineTest, ALineThatMeetsItStrikesItAndDrawsBlood) {
    EXPECT_CALL(classes_.getGoreEffects(),
                spawnBloodBurst(at({.x = 10.0F, .y = 6.0F}), ::testing::Optional(at({.y = -10.0F})),
                                5, EBloodType::kRed));
    common::CVector3f hit;
    EXPECT_EQ(character_.testDamageLine(&above_, &below_, &damage_, &hit), 1);
    EXPECT_TRUE(common::isSameVector(hit, {.x = 10.0F, .y = 6.0F}));
    ASSERT_EQ(character_.blows.size(), 1U);
    EXPECT_EQ(character_.blows[0].damage_amount, 12.0F);
    EXPECT_TRUE(common::isSameVector(character_.blows[0].impact_direction, {.y = 6.0F}));
}

TEST_F(CCharacterLineTest, ALineThatMissesItDoesNoDamage) {
    EXPECT_CALL(classes_.getGoreEffects(), spawnBloodBurst).Times(0);
    EXPECT_EQ(character_.testDamageLine(&beside_, &beside_, &damage_, nullptr), 0);
    EXPECT_EQ(damage_.damage_amount, 0.0F);
    EXPECT_TRUE(character_.blows.empty());
}

TEST_F(CCharacterLineTest, ALineThatDoesNoHarmDrawsNoBlood) {
    EXPECT_CALL(classes_.getGoreEffects(), spawnBloodBurst).Times(0);
    damage_.damage_amount = 0.0F;
    EXPECT_EQ(character_.testDamageLine(&above_, &below_, &damage_, nullptr), 1);
    EXPECT_EQ(character_.blows.size(), 1U);
}

TEST_F(CCharacterKillTest, FliesComeToACharacter) {
    EXPECT_CALL(classes_.getGoreEffects(), spawnFliesOnActor(::testing::Ref(character_), 3, 20.0F));
    character_.spawnFlies(3, 20.0F);
}

TEST_F(CCharacterKillTest, ACharacterHasNoVictimToLose) {
    character_.onVictimLost(&crate_);
    EXPECT_TRUE(character_.blows.empty());
}

} // namespace
} // namespace nocturne::core
