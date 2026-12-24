#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/bodypart/bodypart.h"
#include "core/bodypart/bodypartattachments.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/box/box.h"
#include "core/charactr/damageinfo.h"
#include "core/flame/flame.h"
#include "core/gore/bloodtype.h"
#include "platform/mrglprimitivequad.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testbodypart.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;

TEST(CBodyPart, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CBodyPart>);
}

TEST(CBodyPart, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CBodyPart>);
}

TEST(CBodyPart, IsConcrete) {
    static_assert(!std::is_abstract_v<CBodyPart>);
}

TEST(CBodyPart, Constructors) {
    static_assert(std::is_constructible_v<CBodyPart, CActor &>);
}

TEST(CBodyPart, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CBodyPart::setup), void (CBodyPart::*)()>);
    static_assert(std::is_same_v<decltype(&CBodyPart::process), void (CBodyPart::*)(float)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::renderOpaque),
                                 int (CBodyPart::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::renderTransparent),
                                 int (CBodyPart::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::renderBackground),
                                 void (CBodyPart::*)(int, const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::getBoundingBox),
                                 CBoundingBox3D *(CBodyPart::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::getCollisionType),
                                 ECollisionType (CBodyPart::*)(SCollisionInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CBodyPart::getAllowedMeleeAttackTypes), int (CBodyPart::*)()>);
    static_assert(std::is_same_v<decltype(&CBodyPart::fillAttackDamageInfo),
                                 void (CBodyPart::*)(int, SDamageInfo *, CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CBodyPart::canPickup), int (CBodyPart::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::pickup), void (CBodyPart::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CBodyPart::onDropped), void (CBodyPart::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::getCarrier), CDemonActor *(CBodyPart::*)()>);
    static_assert(std::is_same_v<decltype(&CBodyPart::getActorType),
                                 const CDemonActorType &(CBodyPart::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CBodyPart::archive), void (CBodyPart::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::addVertex),
                                 int (CBodyPart::*)(const common::CVector3i &)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::addFace),
                                 void (CBodyPart::*)(const platform::SMRGLPrimitiveQuad &, int)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::finalizeGeometry), void (CBodyPart::*)()>);
    static_assert(std::is_same_v<decltype(&CBodyPart::addAttachedModel),
                                 void (CBodyPart::*)(std::string_view, const common::CVector3f &,
                                                     const common::CVector3f &)>);
    static_assert(std::is_same_v<decltype(&CBodyPart::addFire),
                                 void (CBodyPart::*)(const common::CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&CBodyPart::addTexture), int (CBodyPart::*)(std::string_view)>);
}

TEST(CBodyPart, ItsRecordIsVersion5UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CBodyPart::kType.class_name, "CBodyPart");
    EXPECT_EQ(CBodyPart::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CBodyPart::kType.latest_version, 5);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = classes.get().createActorByName("CBodyPart");
    EXPECT_EQ(&actor->getActorType(), &CBodyPart::kType);
}

// A triangle ten units up, finished and thrown.
class CBodyPartTest : public ::testing::Test {
protected:
    void throwIt(const common::CVector3f &velocity = {}) {
        part_.setLocation({.position = {.y = 10.0F}, .area_id = 2});
        part_.setInitialVelocity(velocity);
        addTriangle(part_);
        part_.finalizeGeometry();
    }

    CTestClasses classes_;
    CBodyPart part_{classes_.get()};
};

TEST_F(CBodyPartTest, OneWithNoTriangleIsDestroyed) {
    part_.finalizeGeometry();
    EXPECT_EQ(part_.getLifecycleState(), EActorLifecycleState::kDestroyed);

    CBodyPart points{classes_.get()};
    for (int i = 0; i < 3; ++i) {
        points.addVertex({.x = i});
    }
    points.process(0.1F);
    EXPECT_EQ(points.getLifecycleState(), EActorLifecycleState::kDestroyed);
    EXPECT_TRUE(points.getVertices().empty());
}

TEST_F(CBodyPartTest, NothingMeetsIt) {
    EXPECT_EQ(part_.getCollisionType(nullptr), ECollisionType::kNone);
}

TEST_F(CBodyPartTest, ItFallsWhereItIsThrownTurningAsItGoes) {
    throwIt({.x = 10.0F});
    EXPECT_NE(part_.getLifecycleState(), EActorLifecycleState::kDestroyed);
    const common::CVector3f was = part_.getLocation().position;
    const float heading = part_.getOrientation().y;
    part_.process(0.25F);
    EXPECT_NEAR(part_.getLocation().position.x, was.x + 2.5F, 0.1F);
    EXPECT_LT(part_.getLocation().position.y, was.y);
    EXPECT_NE(part_.getOrientation().y, heading);
    EXPECT_EQ(part_.getLocation().area_id, 2);
}

// Five seconds after it is thrown it is stopped where it is.
TEST_F(CBodyPartTest, ItStopsWhenItsTimeIsUp) {
    throwIt();
    part_.process(5.1F);
    const common::CVector3f stopped = part_.getLocation().position;
    EXPECT_EQ(part_.getPhysicsBox().getValidity(), 0);
    part_.process(0.1F);
    EXPECT_TRUE(part_.getLocation().position.equals(stopped));
}

TEST_F(CBodyPartTest, FlyingFastItHarmsWhatLiesInItsWay) {
    throwIt({.x = 10.0F});
    const common::CVector3f was = part_.getLocation().position;
    part_.process(0.1F);
    ASSERT_EQ(classes_.getSet().getBlows().size(), 1U);
    const SFakeBlow &blow = classes_.getSet().getBlows().front();
    EXPECT_TRUE(blow.start.equals(was));
    EXPECT_TRUE(blow.end.equals(part_.getLocation().position));
    EXPECT_GE(blow.damage_info.damage_amount, 10.0F);
    EXPECT_LE(blow.damage_info.damage_amount, 15.0F);
    EXPECT_EQ(blow.damage_info.attacker, &part_);
    EXPECT_EQ(blow.damage_info.wielder, &part_);
}

TEST_F(CBodyPartTest, SlowItHarmsNothing) {
    throwIt();
    part_.process(0.01F);
    EXPECT_TRUE(classes_.getSet().getBlows().empty());
}

TEST_F(CBodyPartTest, TheMissionCanStopItsHarm) {
    throwIt({.x = 10.0F});
    EXPECT_CALL(classes_.getEvents(), evaluateCondition(std::string_view("disableBodyPartDamage")))
        .WillOnce(Return(true));
    part_.process(0.1F);
    EXPECT_TRUE(classes_.getSet().getBlows().empty());
}

// Eight frames in a hundred, whether it falls or is carried.
TEST_F(CBodyPartTest, ItBleedsNowAndThenWhileItMoves) {
    constexpr int kFrames = 1000;
    throwIt();
    part_.setBloodType(EBloodType::kIchor);
    EXPECT_CALL(classes_.getGoreEffects(), spawnBloodParticles(_, _, EBloodType::kIchor))
        .Times(::testing::Between(kFrames * 4 / 100, kFrames * 13 / 100));
    for (int frame = 0; frame < kFrames; ++frame) {
        part_.process(0.001F);
    }
}

TEST_F(CBodyPartTest, LyingStillItNeitherBleedsNorMoves) {
    constexpr int kFrames = 200;
    throwIt();
    part_.process(5.1F);
    EXPECT_CALL(classes_.getGoreEffects(), spawnBloodParticles).Times(0);
    for (int frame = 0; frame < kFrames; ++frame) {
        part_.process(0.1F);
    }
}

TEST_F(CBodyPartTest, CarriedItBleedsButDoesntFall) {
    constexpr int kFrames = 200;
    CTestActor carrier(kTestBaseType);
    throwIt();
    part_.process(5.1F);
    part_.pickup(&carrier);
    EXPECT_EQ(part_.getCarrier(), &carrier);
    const common::CVector3f held = part_.getLocation().position;
    EXPECT_CALL(classes_.getGoreEffects(), spawnBloodParticles).Times(::testing::AtLeast(1));
    for (int frame = 0; frame < kFrames; ++frame) {
        part_.process(0.1F);
    }
    EXPECT_TRUE(part_.getLocation().position.equals(held));
}

// Bound for the backdrop, it finishes falling first.
TEST_F(CBodyPartTest, InTheBackdropItOnlyFinishesFalling) {
    throwIt();
    part_.setBackground(EBodyPartBackground::kDrawn);
    const common::CVector3f was = part_.getLocation().position;
    part_.process(0.1F);
    EXPECT_LT(part_.getLocation().position.y, was.y);
    part_.process(5.1F);
    EXPECT_EQ(part_.getPhysicsBox().getValidity(), 0);
    EXPECT_CALL(classes_.getGoreEffects(), spawnBloodParticles).Times(0);
    part_.process(0.1F);
}

TEST_F(CBodyPartTest, DroppedItFallsAgainTurningHeadOverHeels) {
    CTestActor carrier(kTestBaseType);
    throwIt();
    part_.process(5.1F);
    part_.pickup(&carrier);
    common::CVector3f thrown{.z = 4.0F};
    part_.onDropped(&thrown);
    EXPECT_EQ(part_.getCarrier(), nullptr);
    EXPECT_EQ(part_.getPhysicsBox().getValidity(), 1);
    EXPECT_FLOAT_EQ(part_.getPhysicsBox().getLinearVelocity().z, 4.0F);
    EXPECT_NEAR(part_.getPhysicsBox().getAngularVelocity().x, 9.42F, 0.01F);
    // Longer than one just cut off.
    part_.process(9.0F);
    EXPECT_NE(part_.getPhysicsBox().getPosition().z, 0.0F);

    part_.onDropped(nullptr);
    EXPECT_EQ(part_.getPhysicsBox().getLinearVelocity().z, 0.0F);
}

TEST_F(CBodyPartTest, DroppedWithoutATriangleItIsDestroyed) {
    part_.onDropped(nullptr);
    EXPECT_EQ(part_.getLifecycleState(), EActorLifecycleState::kDestroyed);
    EXPECT_EQ(part_.getPhysicsBox().getValidity(), 0);
}

TEST_F(CBodyPartTest, ItIsCarriedUnlessItIsInTheBackdrop) {
    throwIt();
    EXPECT_EQ(part_.canPickup(nullptr), 3);
    part_.setBackground(EBodyPartBackground::kWaiting);
    EXPECT_EQ(part_.canPickup(nullptr), 0);
}

// As any actor of its shape can, unless it is in the backdrop.
TEST_F(CBodyPartTest, ALongSlenderOneCanStrike) {
    addSliver(part_);
    part_.finalizeGeometry();
    EXPECT_NE(part_.getAllowedMeleeAttackTypes(), 0);
    part_.setBackground(EBodyPartBackground::kWaiting);
    EXPECT_EQ(part_.getAllowedMeleeAttackTypes(), 0);
}

TEST_F(CBodyPartTest, ABlowWithOneHurtsAndMayCut) {
    CTestActor carrier(kTestBaseType);
    part_.pickup(&carrier);
    SDamageInfo blow;
    part_.fillAttackDamageInfo(0, &blow, nullptr);
    EXPECT_GE(blow.damage_amount, 5.0F);
    EXPECT_LE(blow.damage_amount, 15.0F);
    EXPECT_EQ(blow.dismember_prob, 0.02F);
    EXPECT_EQ(blow.attacker, &part_);
    EXPECT_EQ(blow.wielder, &carrier);
}

TEST_F(CBodyPartTest, OnFireItIsCharredAndSeeThrough) {
    addTriangle(part_, "SKIN.RAW");
    addTriangle(part_, "FACE.RAW");
    part_.updateOrientationMatrix();
    part_.addFire({.x = 1.0F});
    ASSERT_EQ(part_.getTextures().size(), 1U);
    EXPECT_EQ(part_.getTextures().front().texture_name, "CHAR2.RAW");
    EXPECT_THAT(part_.getFaceTextures(), ::testing::ElementsAre(0, 0));
    part_.setup();
    EXPECT_TRUE(part_.isTransparent());
    ASSERT_EQ(part_.getFires().size(), 1U);
    const SBodyPartFire &fire = part_.getFires().front();
    const CFlame &flame = *fire.flame;
    EXPECT_TRUE(flame.getFlameSize().equals({.x = 1.5F, .y = 3.0F, .z = 1.5F}));
    EXPECT_EQ(flame.getGlobeScalar(), 0.0F);
    EXPECT_TRUE(flame.getLocation().position.equals({.x = 1.0F}));
}

TEST_F(CBodyPartTest, ItIsSolidWithoutAFire) {
    addTriangle(part_);
    part_.setup();
    EXPECT_FALSE(part_.isTransparent());
}

TEST_F(CBodyPartTest, ItHasTwoFiresAtMost) {
    for (int fire = 0; fire < 3; ++fire) {
        part_.addFire({});
    }
    EXPECT_EQ(part_.getFires().size(), 2U);
}

// They burn for 12 to 20 seconds, dying down over the last five, and move with it.
TEST_F(CBodyPartTest, ItsFiresDieDownAndGoOut) {
    addTriangle(part_);
    part_.addFire({});
    part_.finalizeGeometry();
    part_.process(6.0F);
    ASSERT_EQ(part_.getFires().size(), 1U);
    EXPECT_FLOAT_EQ(part_.getFires().front().flame->getFlameSize().y, 3.0F);
    float height = 3.0F;
    float burned = 6.0F;
    while (!part_.getFires().empty() && burned < 21.0F) {
        height = part_.getFires().front().flame->getFlameSize().y;
        part_.process(0.25F);
        burned += 0.25F;
    }
    EXPECT_TRUE(part_.getFires().empty());
    EXPECT_GE(burned, 12.0F);
    EXPECT_LT(height, 0.3F);
}

} // namespace
} // namespace nocturne::core
