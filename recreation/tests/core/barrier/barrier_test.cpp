#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/barrier/barrier.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CBarrier, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CBarrier>);
}

TEST(CBarrier, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CBarrier>);
}

TEST(CBarrier, IsConcrete) {
    static_assert(!std::is_abstract_v<CBarrier>);
}

TEST(CBarrier, Constructors) {
    static_assert(std::is_constructible_v<CBarrier, CActor &>);
    static_assert(!std::is_convertible_v<CActor &, CBarrier>);
}

TEST(CBarrier, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CBarrier::setup), void (CBarrier::*)()>);
    static_assert(std::is_same_v<decltype(&CBarrier::renderTransparent),
                                 int (CBarrier::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBarrier::getBoundingBox),
                                 CBoundingBox3D *(CBarrier::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CBarrier::getCollisionType),
                                 ECollisionType (CBarrier::*)(SCollisionInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CBarrier::updateCollisionData), void (CBarrier::*)(CDemonSet &)>);
    static_assert(std::is_same_v<decltype(&CBarrier::getActorType),
                                 const CDemonActorType &(CBarrier::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CBarrier::archive), void (CBarrier::*)(CActorArchive &)>);
}

TEST(CBarrier, ItsRecordIsVersion2UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CBarrier::kType.class_name, "CBarrier");
    EXPECT_EQ(CBarrier::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CBarrier::kType.latest_version, 2);
    ASSERT_NE(CBarrier::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CBarrier::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CBarrier::kType);
}

class CBarrierTest : public ::testing::Test {
protected:
    // A barrier stopping only the classes given, as its file says.
    void stopOnly(std::string_view classes) {
        CTestFieldsArchive archive(barrier_, CBarrier::kType, 2,
                                   std::format("1,2,3\n\"{}\"\n1\n", classes));
        barrier_.archive(archive.get());
    }

    [[nodiscard]] ECollisionType collisionFor(ERayType ray_type) {
        SCollisionInfo collision_info;
        collision_info.ray_type = ray_type;
        return barrier_.getCollisionType(&collision_info);
    }

    CTestClasses classes_;
    CBarrier barrier_{classes_.get()};
};

TEST_F(CBarrierTest, ABarrierIsAFiveUnitCubeThatStopsEveryClassAndPaths) {
    EXPECT_EQ(barrier_.getSize().x, 5.0F);
    EXPECT_EQ(barrier_.getSize().y, 5.0F);
    EXPECT_EQ(barrier_.getSize().z, 5.0F);
    EXPECT_EQ(barrier_.getEffectClassNameList(), "");
    EXPECT_TRUE(barrier_.isAddedToPathGrid());
}

TEST_F(CBarrierTest, ABarrierIsReadWithTheClassesItStops) {
    CTestFieldsArchive archive(barrier_, CBarrier::kType, 2,
                               "1,2,3 // size\n\"CImp CBat\"\n0 // addToPathGrid\n");
    barrier_.archive(archive.get());
    EXPECT_EQ(barrier_.getLocation().area_id, CTestFieldsArchive::kArea);
    EXPECT_EQ(barrier_.getSize().y, 2.0F);
    EXPECT_EQ(barrier_.getEffectClassNameList(), "CImp CBat");
    EXPECT_FALSE(barrier_.isAddedToPathGrid());
    EXPECT_TRUE(archive.isFinished());
}

TEST_F(CBarrierTest, AVersionOneBarrierHasOnlyItsSize) {
    CTestFieldsArchive archive(barrier_, CBarrier::kType, 1, "1,2,3\n");
    barrier_.archive(archive.get());
    EXPECT_EQ(barrier_.getSize().z, 3.0F);
    EXPECT_TRUE(barrier_.isAddedToPathGrid());
    EXPECT_TRUE(archive.isFinished());
}

TEST_F(CBarrierTest, ABarrierStoppingEveryClassMeetsBodiesAsItsBox) {
    EXPECT_EQ(collisionFor(ERayType::kBody), ECollisionType::kMesh);
}

TEST_F(CBarrierTest, ShotsSightAndLasersPassThroughABarrier) {
    EXPECT_EQ(collisionFor(ERayType::kShot), ECollisionType::kNone);
    EXPECT_EQ(collisionFor(ERayType::kSight), ECollisionType::kNone);
    EXPECT_EQ(collisionFor(ERayType::kLaser), ECollisionType::kNone);
}

TEST_F(CBarrierTest, ABarrierStopsTheActorMovingWhenItIsOfAClassItStops) {
    stopOnly("CBarrier");
    CBarrier mover{classes_.get()};
    classes_.getSet().setProcessingActor(&mover);
    EXPECT_EQ(collisionFor(ERayType::kBody), ECollisionType::kMesh);
}

TEST_F(CBarrierTest, ABarrierLetsThroughAnActorOfAnotherClass) {
    stopOnly("CDoor");
    CBarrier mover{classes_.get()};
    classes_.getSet().setProcessingActor(&mover);
    EXPECT_EQ(collisionFor(ERayType::kBody), ECollisionType::kNone);
}

TEST_F(CBarrierTest, ABarrierStoppingSomeClassesLetsThroughWhenNoActorIsMoving) {
    stopOnly("CBarrier");
    EXPECT_EQ(collisionFor(ERayType::kBody), ECollisionType::kNone);
}

TEST_F(CBarrierTest, ABarrierDrawsNothingWithTheTransparentActors) {
    EXPECT_EQ(barrier_.renderTransparent(CRenderOwnersStandIn().get()), 0);
}

// Outside the editor a barrier isn't drawn as transparent either.
TEST_F(CBarrierTest, SettingUpLeavesItUndrawn) {
    barrier_.setTransparent(true);
    barrier_.setup();
    EXPECT_FALSE(barrier_.isRenderable());
    EXPECT_FALSE(barrier_.isTransparent());
    EXPECT_FALSE(barrier_.isCollisionDisabled());
}

} // namespace
} // namespace nocturne::core
