#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actorrayhit.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/bodypart/bodypart.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/gore/bloodtype.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/damagefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;

constexpr int kArm = 0;
constexpr int kBody = 1;
constexpr std::array<std::string_view, 1> kBones = {"Bip01 Arm"};
constexpr std::array<std::string_view, 2> kParts = {"arm", "body"};

class CCuttableCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;
    using CCharacter::hasDamageDecalIn;
    using CCharacter::hasDamageDecals;
    using CCharacter::setCarryPart;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

// A character five units along x, turned to face along x, of an arm on the root and a body whose
// bone is the arm's.
class CCharacterDismemberTest : public CDamageFixture {
protected:
    CCharacterDismemberTest() {
        ON_CALL(keyframed_models_, loadModel).WillByDefault(::testing::ReturnRef(stake_));
        bone_origins_["Bip01 Arm"] = "0,1,0";
        use(kParts);
        character_.setLocation({.position = {.x = 5.0F}, .area_id = 2});
        character_.setOrientation({.y = 1.0F});
        character_.updateOrientationMatrix();
    }

    void use(std::span<const std::string_view> parts, std::string_view model = "mob.dfm") {
        givenCuttableModel(model, kBones, parts);
        character_.getModel().init(model);
        character_.getModel().preCache();
    }

    // The set's last ray, going along z, met the character there.
    void shoot(int part, int bone = SActorRayHit::kNone, float length = 10.0F) {
        actor_set_ = CFakeActorSet();
        actor_set_.setRayResults({{.impact = kImpact, .part = part, .bone = bone}});
        static_cast<void>(actor_set_.raycast({.x = 5.0F, .y = 1.0F, .z = -5.0F},
                                             {.x = 5.0F, .y = 1.0F, .z = -5.0F + length}));
    }

    void stake(int part, int bone = SActorRayHit::kNone) {
        shoot(part, bone);
        character_.addDamageDecal();
    }

    [[nodiscard]] std::size_t countParts() const {
        return actor_mission_.getAddedActors().size();
    }

    [[nodiscard]] CBodyPart &getBodyPart(std::size_t index) const {
        return dynamic_cast<CBodyPart &>(*actor_mission_.getAddedActors()[index]);
    }

    // Where the stake in the last part taken off is in the world.
    [[nodiscard]] common::CVector3f getStakePlace() const {
        CBodyPart &part = getBodyPart(countParts() - 1);
        common::CVector3f offset = part.getAttachedModels().front().position_offset;
        common::CVector3f place;
        part.localToWorldPoint(&place, &offset);
        return place;
    }

    static constexpr common::CVector3f kImpact{.x = 5.0F, .y = 1.0F, .z = -0.5F};
    CKeyFramedModel stake_{dosio_};
    CCuttableCharacter character_{classes_};
};

TEST_F(CCharacterDismemberTest, APartsDominantBoneIsItsModels) {
    EXPECT_EQ(character_.getPartDominantBone(kArm), 0);
    EXPECT_EQ(character_.getPartDominantBone(kBody), 1);
}

TEST_F(CCharacterDismemberTest, APartComesOffOnce) {
    const common::CVector3f thrown{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    character_.detachBodyPart(kArm, thrown, EBodyPartBackground::kWaiting);
    character_.detachBodyPart(kArm, thrown, EBodyPartBackground::kWaiting);
    ASSERT_EQ(countParts(), 1U);
    const CBodyPart &part = getBodyPart(0);
    EXPECT_EQ(part.getFaces().size(), 1U);
    EXPECT_EQ(part.getNormals().size(), 3U);
    EXPECT_EQ(part.getLocation().area_id, 2);
    EXPECT_TRUE(part.getInitialVelocity().equals(thrown));
    EXPECT_EQ(part.getBackground(), EBodyPartBackground::kWaiting);
    EXPECT_EQ(part.getBloodType(), character_.getBloodType());
    EXPECT_EQ(character_.getModel().getPartVisibility(kArm), EPartVisibility::kHidden);
    EXPECT_EQ(character_.getModel().getPartVisibility(kBody), EPartVisibility::kShown);
}

TEST_F(CCharacterDismemberTest, PartsTakenOffTogetherAreOneBodyPart) {
    character_.detachBodyPart(kArm, std::nullopt, EBodyPartBackground::kNotDrawn);
    use(kParts);
    character_.detachTogether(std::array{kArm, kBody, kArm}, std::nullopt);
    ASSERT_EQ(countParts(), 2U);
    EXPECT_EQ(getBodyPart(1).getFaces().size(), 2U);
}

TEST_F(CCharacterDismemberTest, WithoutAModelNothingComesOff) {
    CCuttableCharacter bodiless(classes_);
    bodiless.getModel().init("");
    bodiless.detachBodyPart(kArm, std::nullopt, EBodyPartBackground::kNotDrawn);
    bodiless.dismember(std::nullopt, 1.0F, EBodyPartBackground::kNotDrawn);
    EXPECT_EQ(countParts(), 0U);
    EXPECT_EQ(bodiless.getLifecycleState(), EActorLifecycleState::kDestroyed);
}

// Each part flies as fast as the blow, but its own way.
TEST_F(CCharacterDismemberTest, FallingApartThrowsItsPartsAboutTheBlowsWay) {
    CBoundingBox3D box;
    common::CVector3f middle = character_.getBoundingBox(&box)->getCentre();
    common::CVector3f centre;
    character_.localToWorldPoint(&centre, &middle);
    const auto at_centre = ::testing::Truly(
        [centre](const common::CVector3f &position) { return position.equals(centre); });
    EXPECT_CALL(actor_sounds_, killSound);
    EXPECT_CALL(gore_effects_,
                spawnBloodBurst(at_centre, ::testing::Ne(std::nullopt), 100, EBloodType::kRed));
    const common::CVector3f impact{.z = 8.0F};
    SDamageInfo blow;
    blow.damage_amount = 1.0F;
    blow.damage_type = EDamageType::kFallApart;
    blow.impact_point = impact;
    character_.processDamage(&blow);
    ASSERT_EQ(countParts(), 2U);
    for (const std::size_t part : {0U, 1U}) {
        const common::CVector3f &thrown = getBodyPart(part).getInitialVelocity();
        EXPECT_NEAR(thrown.length(), 8.0F, 0.001F);
        EXPECT_FALSE(thrown.equals(impact));
    }
    EXPECT_FALSE(getBodyPart(0).getInitialVelocity().equals(getBodyPart(1).getInitialVelocity()));
    EXPECT_EQ(character_.getLifecycleState(), EActorLifecycleState::kDestroyed);
}

TEST_F(CCharacterDismemberTest, ChoppedByABlowThatGoesNoWayItsPartsFlyAtRandom) {
    EXPECT_CALL(gore_effects_, spawnBloodBurst(_, ::testing::Eq(std::nullopt), 100, _));
    strike(character_, 1.0F, EDamageType::kChopped);
    ASSERT_EQ(countParts(), 2U);
    EXPECT_NEAR(getBodyPart(0).getInitialVelocity().length(), 10.0F, 0.001F);
}

// Below none, the force is the usual 20, which spreads them.
TEST_F(CCharacterDismemberTest, WithNoForceEveryPartGoesTheBlowsWay) {
    const common::CVector3f impact{.z = 8.0F};
    character_.dismember(impact, 0.0F, EBodyPartBackground::kNotDrawn);
    ASSERT_EQ(countParts(), 2U);
    EXPECT_TRUE(getBodyPart(1).getInitialVelocity().equals(impact));
    use(kParts);
    character_.getModel().showAllParts();
    character_.dismember(impact, -1.0F, EBodyPartBackground::kNotDrawn);
    ASSERT_EQ(countParts(), 4U);
    EXPECT_FALSE(getBodyPart(3).getInitialVelocity().equals(impact));
}

TEST_F(CCharacterDismemberTest, AModelOfOnePartLeavesNone) {
    use(kOnePart, "blob.dfm");
    character_.dismember(std::nullopt, 1.0F, EBodyPartBackground::kNotDrawn);
    EXPECT_EQ(countParts(), 0U);
    EXPECT_EQ(character_.getLifecycleState(), EActorLifecycleState::kDestroyed);
}

TEST_F(CCharacterDismemberTest, LosingThePartAHandIsOnDropsWhatItHolds) {
    CTestActor crate(kTestBaseType);
    crate.setActorName("Crate");
    CTestFieldsArchive archive(character_, CCharacter::kType, 2, "50\n1\n1\n\"Crate\"\n");
    archive.addActor(crate);
    character_.archive(archive.get());
    ASSERT_EQ(character_.getCarriedActor(1), &crate);
    character_.setCarryPart(1, kArm);
    character_.detachBodyPart(kBody, std::nullopt, EBodyPartBackground::kNotDrawn);
    EXPECT_EQ(character_.getCarriedActor(1), &crate);
    character_.detachBodyPart(kArm, std::nullopt, EBodyPartBackground::kNotDrawn);
    EXPECT_EQ(character_.getCarriedActor(1), nullptr);
}

// Sunk back 0.3 to 0.6 the way it came, on the part that met it.
TEST_F(CCharacterDismemberTest, AStakeGoesWithThePartItIsIn) {
    shoot(kArm);
    strike(character_, 1.0F, EDamageType::kAttackStake);
    character_.detachBodyPart(kBody, std::nullopt, EBodyPartBackground::kNotDrawn);
    EXPECT_TRUE(getBodyPart(0).getAttachedModels().empty());
    character_.detachBodyPart(kArm, std::nullopt, EBodyPartBackground::kNotDrawn);
    ASSERT_EQ(getBodyPart(1).getAttachedModels().size(), 1U);
    EXPECT_EQ(getBodyPart(1).getAttachedModels().front().model.getModelName(), "stake_b.kfm");
    const common::CVector3f place = getStakePlace();
    EXPECT_NEAR(place.x, kImpact.x, 0.02F);
    EXPECT_NEAR(place.y, kImpact.y, 0.02F);
    EXPECT_GT(place.z, kImpact.z - 0.62F);
    EXPECT_LT(place.z, kImpact.z - 0.28F);
}

// It moves with the bone the ray met, or without one its part's dominant bone.
TEST_F(CCharacterDismemberTest, AStakeMovesWithItsBone) {
    for (const int bone : {0, 1, SActorRayHit::kNone}) {
        use(kParts);
        character_.getModel().showAllParts();
        character_.setup();
        stake(kBody, bone);
        character_.getModel().setBoneRotation(1, {.w = 0.0F, .x = 0.0F, .y = 1.0F, .z = 0.0F});
        character_.getModel().computeBoneTransforms();
        character_.detachBodyPart(kBody, std::nullopt, EBodyPartBackground::kNotDrawn);
        const bool stayed = std::abs(getStakePlace().z - (kImpact.z - 0.45F)) < 0.2F;
        EXPECT_EQ(stayed, bone == 0) << bone;
    }
}

TEST_F(CCharacterDismemberTest, ARayThatMetNoPartLeavesNoStake) {
    stake(SActorRayHit::kNone);
    EXPECT_CALL(gore_effects_, spawnBloodParticles).Times(0);
    for (int frame = 0; frame < 100; ++frame) {
        character_.processDamageDecals();
    }
}

// A frame in ten each, to its side; the sixth isn't left, and one on a lost part doesn't bleed.
TEST_F(CCharacterDismemberTest, UpToFiveStakesBleed) {
    constexpr int kFrames = 1000;
    for (int i = 0; i < 6; ++i) {
        stake(kArm);
    }
    int drops = 0;
    ON_CALL(gore_effects_, spawnBloodParticles)
        .WillByDefault([&](const common::CVector3f &position,
                           const std::optional<common::CVector3f> &velocity, EBloodType) {
            ++drops;
            EXPECT_NEAR(position.y, kImpact.y, 0.05F);
            EXPECT_NEAR(common::required(velocity).length(), 3.0F, 0.001F);
            EXPECT_NEAR(common::required(velocity).y, 0.0F, 0.001F);
        });
    for (int frame = 0; frame < kFrames; ++frame) {
        character_.processDamageDecals();
    }
    EXPECT_GT(drops, kFrames * 42 / 100);
    EXPECT_LT(drops, kFrames * 57 / 100);
    character_.detachBodyPart(kArm, std::nullopt, EBodyPartBackground::kNotDrawn);
    drops = 0;
    for (int frame = 0; frame < kFrames; ++frame) {
        character_.processDamageDecals();
    }
    EXPECT_EQ(drops, 0);
}

TEST_F(CCharacterDismemberTest, APartKnowsTheStakesInIt) {
    EXPECT_FALSE(character_.hasDamageDecals());
    stake(kArm);
    EXPECT_TRUE(character_.hasDamageDecals());
    EXPECT_TRUE(character_.hasDamageDecalIn(kArm));
    EXPECT_FALSE(character_.hasDamageDecalIn(kBody));
}

TEST_F(CCharacterDismemberTest, ABoneIsWhereTheCharacterStands) {
    EXPECT_TRUE(
        common::isSameVector(character_.getBoneWorldPosition(CCharacter::kRootBone), {.x = 5.0F}));
    EXPECT_TRUE(common::isSameVector(character_.getBoneWorldPosition(1), {.x = 5.0F, .y = 1.0F}));
}

// To its own side, turned with it, or up, from the bone; nothing while the part is there.
TEST_F(CCharacterDismemberTest, WhereAPartWasItBleedsAsOftenAsTheChance) {
    constexpr int kFrames = 1000;
    character_.getModel().updateAnimation();
    std::vector<common::CVector3f> drops;
    ON_CALL(gore_effects_, spawnBloodParticles)
        .WillByDefault([&](const common::CVector3f &position,
                           const std::optional<common::CVector3f> &velocity, EBloodType type) {
            EXPECT_TRUE(common::isSameVector(position, {.x = 5.0F, .y = 1.0F}));
            EXPECT_EQ(type, EBloodType::kRed);
            drops.push_back(common::required(velocity));
        });
    character_.spawnGoreAtBone(kArm, 1, 1.0F);
    character_.spawnBloodAtBone(kArm, 1, 1.0F);
    EXPECT_TRUE(drops.empty());
    character_.getModel().setPartVisibility(kArm, EPartVisibility::kHidden);
    character_.spawnGoreAtBone(kArm, 1, 1.0F);
    character_.spawnBloodAtBone(kArm, 1, 1.0F);
    ASSERT_EQ(drops.size(), 2U);
    common::CVector3f aside{.x = -3.0F};
    common::CVector3f way;
    character_.transformVector(&way, &aside);
    EXPECT_TRUE(common::isSameVector(drops[0], way));
    EXPECT_NEAR(drops[1].y, 7.0F, 1e-5F);
    drops.clear();
    for (int frame = 0; frame < kFrames; ++frame) {
        character_.spawnGoreAtBone(kArm, 1, 0.2F);
    }
    EXPECT_NEAR(static_cast<double>(drops.size()), kFrames * 0.2, kFrames * 0.06);
}

TEST_F(CCharacterDismemberTest, AStakeFromNowhereIsLeftWhereItMet) {
    shoot(kArm, SActorRayHit::kNone, 0.0F);
    character_.addDamageDecal();
    character_.detachBodyPart(kArm, std::nullopt, EBodyPartBackground::kNotDrawn);
    EXPECT_NEAR(getStakePlace().z, kImpact.z, 0.02F);
}

TEST_F(CCharacterDismemberTest, ASoundWithACooldownWaitsATenthOfASecond) {
    actor_set_.setGround(0.0F, nullptr, {.y = 1.0F});
    expectSound(character_, "limb?.wav", 2);
    character_.playSoundWithCooldown("limb?.wav");
    character_.playSoundWithCooldown("limb?.wav");
    static_cast<void>(character_.processCharacter(0.05F));
    character_.playSoundWithCooldown("limb?.wav");
    static_cast<void>(character_.processCharacter(0.06F));
    character_.playSoundWithCooldown("limb?.wav");
}

} // namespace
} // namespace nocturne::core
