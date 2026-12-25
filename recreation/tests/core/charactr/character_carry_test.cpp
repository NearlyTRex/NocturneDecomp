#include "common/error/fatalerror.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/charactr/character.h"
#include "core/game/game.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/xform/xform.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <optional>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::StrEq;
using ::testing::ThrowsMessage;

constexpr std::array<std::string_view, 2> kBones = {"Bip01 L Hand", "Bip01 R Hand"};
constexpr std::array<std::string_view, 2> kParts = {"left", "right"};
constexpr int kLeftHand = 0;
constexpr int kRightHand = 1;
constexpr int kRightBone = 2;
constexpr float kQuarterTurn = 1.5707964F;

class CCarryingCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;
    using CCharacter::setCarryBone;
    using CCharacter::setCarryPart;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }

    int canBeAttracted(common::CVector3f *out_attract_position) override {
        if (!draws_to) {
            return CCharacter::canBeAttracted(out_attract_position);
        }
        *out_attract_position = *draws_to;
        return 1;
    }

    std::optional<common::CVector3f> draws_to;
};

// Something that keeps who took it up and whether it was dropped.
class CCarried : public CTestActor {
public:
    using CTestActor::CTestActor;

    void pickup(CDemonActor *new_carrier) override {
        carrier = new_carrier;
    }

    void onDropped(common::CVector3f * /*drop_position*/) override {
        carrier = nullptr;
    }

    CDemonActor *carrier = nullptr;
};

// A character five units along x, turned to face along x, its hands two units up and a unit to
// either side, with something four units ahead of it.
class CCharacterCarryTest : public CDamageFixture {
protected:
    CCharacterCarryTest() {
        bone_origins_ = {{"Bip01 L Hand", "-1,2,0"}, {"Bip01 R Hand", "1,2,0"}};
        givenCuttableModel("mob.dfm", kBones, kParts);
        character_.getModel().init("mob.dfm");
        character_.getModel().preCache();
        character_.getModel().updateAnimation();
        character_.setLocation({.position = {.x = 5.0F}});
        character_.setOrientation({.y = kQuarterTurn});
        character_.updateOrientationMatrix();
        character_.setCarryBone(kLeftHand, 1);
        character_.setCarryBone(kRightHand, kRightBone);
        character_.setCarryPart(kRightHand, 1);
        place({.x = 9.0F});
    }

    void place(const common::CVector3f &position) {
        crate_.setLocation({.position = position, .area_id = 3});
        crate_.setOrientation({});
        crate_.updateOrientationMatrix();
    }

    void step(const common::CVector3f &by, float delta_time) {
        const common::CVector3f &from = character_.getLocation().position;
        character_.setLocation(
            {.position = {.x = from.x + by.x, .y = from.y + by.y, .z = from.z + by.z}});
        character_.updateCarriedObjects(delta_time);
    }

    static void expectAt(const common::CVector3f &actual, const common::CVector3f &expected) {
        EXPECT_NEAR(actual.x, expected.x, 1e-4F);
        EXPECT_NEAR(actual.y, expected.y, 1e-4F);
        EXPECT_NEAR(actual.z, expected.z, 1e-4F);
    }

    CCarryingCharacter character_{classes_};
    CCarried crate_{kTestBaseType};
    CCarried other_{kTestBaseType};
};

// As it was held as it was taken up, its area its own.
TEST_F(CCharacterCarryTest, WhatItTakesUpGoesWhereItsHandDoes) {
    character_.pickupObjectNow(kRightHand, &crate_, 0.0F);
    EXPECT_EQ(crate_.carrier, &character_);
    EXPECT_EQ(character_.getCarriedActor(1), &crate_);
    character_.updateCarriedObjects(0.1F);
    expectAt(crate_.getLocation().position, {.x = 9.0F});
    expectAt(crate_.getOrientation(), {});
    step({.y = 1.0F, .z = 2.0F}, 0.1F);
    expectAt(crate_.getLocation().position, {.x = 9.0F, .y = 1.0F, .z = 2.0F});
    EXPECT_EQ(crate_.getLocation().area_id, 3);
    character_.setOrientation({.y = 2.0F * kQuarterTurn});
    character_.updateCarriedObjects(0.1F);
    expectAt(crate_.getLocation().position, {.x = 5.0F, .y = 1.0F, .z = -2.0F});
    EXPECT_NEAR(crate_.getOrientation().y, kQuarterTurn, 1e-4F);
}

// Halfway there after half the time, and there from then on.
TEST_F(CCharacterCarryTest, ItIsBroughtToItsHandOverTheTime) {
    class CPalmed : public CCarryingCharacter {
    public:
        using CCarryingCharacter::CCarryingCharacter;

        // At the origin of the character's own space.
        common::CMatrix3x4f *getCarryObjToBodyXForm(int /*hand_index*/,
                                                    common::CMatrix3x4f *out_matrix) override {
            *out_matrix = buildMatrixFromEulerAndPositionDirect({}, {});
            return out_matrix;
        }
    };
    CPalmed palmed(classes_);
    palmed.getModel().init("mob.dfm");
    palmed.getModel().preCache();
    palmed.getModel().updateAnimation();
    palmed.setCarryBone(kRightHand, kRightBone);
    place({.z = 4.0F});
    palmed.pickupObjectNow(kRightHand, &crate_, 0.5F);
    palmed.updateCarriedObjects(0.25F);
    expectAt(crate_.getLocation().position, {.z = 2.0F});
    palmed.updateCarriedObjects(0.25F);
    expectAt(crate_.getLocation().position, {});
    palmed.updateCarriedObjects(0.25F);
    expectAt(crate_.getLocation().position, {});
    // A frame longer than what is left goes no farther.
    place({.z = 4.0F});
    palmed.pickupObjectNow(kRightHand, &crate_, 0.5F);
    palmed.updateCarriedObjects(0.75F);
    expectAt(crate_.getLocation().position, {});
}

TEST_F(CCharacterCarryTest, ItDropsWhatItHeldForWhatItTakes) {
    character_.pickupObjectNow(kRightHand, &crate_, 0.0F);
    character_.pickupObjectNow(kRightHand, nullptr, 0.0F);
    EXPECT_EQ(crate_.carrier, &character_);
    character_.pickupObjectNow(kRightHand, &other_, 0.0F);
    EXPECT_EQ(crate_.carrier, nullptr);
    EXPECT_EQ(character_.getCarriedActor(1), &other_);
    character_.getModel().setPartVisibility(1, EPartVisibility::kHidden);
    character_.pickupObjectNow(kRightHand, &crate_, 0.0F);
    EXPECT_EQ(other_.carrier, nullptr);
    EXPECT_EQ(crate_.carrier, nullptr);
    EXPECT_FALSE(character_.isCarryingAnything());
}

// One given no part for the hand has it always.
TEST_F(CCharacterCarryTest, ItTakesAThingInEitherHand) {
    character_.pickupObjectNow(kLeftHand, &crate_, 0.0F);
    character_.pickupObjectNow(kRightHand, &other_, 0.0F);
    EXPECT_EQ(character_.getCarriedActor(0), &crate_);
    EXPECT_EQ(character_.getCarriedActor(1), &other_);
}

TEST_F(CCharacterCarryTest, AHandItHasntOrThatHasNoBoneIsFatal) {
    const auto quits_with = [](std::string_view message) {
        return ThrowsMessage<common::CFatalError>(StrEq(message));
    };
    for (const int hand : {-1, 2}) {
        EXPECT_THAT([&] { character_.pickupObjectNow(hand, &crate_, 0.0F); },
                    quits_with("CCharacter::pickupObjectNow - invalid hand index"));
    }
    character_.setCarryBone(kLeftHand, -1);
    EXPECT_THAT([&] { character_.pickupObjectNow(kLeftHand, &crate_, 0.0F); },
                quits_with("CCharacter::pickupObjectNow - invalid bone!"));
}

// Five units a second at most, across alone.
TEST_F(CCharacterCarryTest, ItDrawsAnActorToWhereItHoldsIt) {
    constexpr float kTime = 0.1F;
    game_parts_.getGame().slamDT(kTime);
    common::CVector3f point{.z = 1.0F};
    EXPECT_EQ(character_.attractActorToward(&crate_, &point), 0);
    character_.draws_to = {.x = 9.0F, .y = 7.0F, .z = 3.0F};
    EXPECT_EQ(character_.attractActorToward(nullptr, &point), 0);
    EXPECT_EQ(character_.attractActorToward(&crate_, &point), 1);
    expectAt(crate_.getLocation().position, {.x = 9.0F, .z = 0.5F});
    place({.x = 9.1F, .y = 1.0F, .z = 2.0F});
    EXPECT_EQ(character_.attractActorToward(&crate_, &point), 1);
    expectAt(crate_.getLocation().position, {.x = 9.0F, .y = 1.0F, .z = 2.0F});
}

} // namespace
} // namespace nocturne::core
