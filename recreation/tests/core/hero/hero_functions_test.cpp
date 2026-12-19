#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/hero/hero_functions.h"
#include "core/location.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <span>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CoreHeroFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&closestHeroToPoint),
                                 CHero &(*)(std::span<CHero *const>, const CLocation &)>);
    static_assert(
        std::is_same_v<decltype(&isAnyHeroWithinRadius),
                       bool (*)(std::span<CHero *const>, const common::CVector3f &, float)>);
    static_assert(
        std::is_same_v<decltype(&isAnyHeroWithinCylinder),
                       bool (*)(std::span<CHero *const>, const common::CVector3f &, float, float)>);
    static_assert(std::is_same_v<decltype(&factoryFuncHeroPlaceholder), CHeroPlaceholder *(*)()>);
}

class IsAnyHeroWithinRadiusTest : public ::testing::Test {
protected:
    void SetUp() override {
        far_.setLocation({.position = {.x = 10.0F}});
        near_.setLocation({.position = {.x = 3.0F, .y = 4.0F}});
    }

    CTestClasses classes_;
    CTestHero far_{classes_.get()};
    CTestHero near_{classes_.get()};
};

TEST_F(IsAnyHeroWithinRadiusTest, AHeroWithinTheRadiusOfThePointCounts) {
    const std::array<CHero *, 2> heroes{&far_, &near_};
    EXPECT_TRUE(isAnyHeroWithinRadius(heroes, {}, 5.5F));
    EXPECT_FALSE(isAnyHeroWithinRadius(heroes, {}, 4.5F));
    EXPECT_TRUE(isAnyHeroWithinRadius(heroes, {.x = 9.0F}, 1.5F));
}

TEST_F(IsAnyHeroWithinRadiusTest, AHeroOnTheRadiusIsNotWithinIt) {
    const std::array<CHero *, 1> heroes{&near_};
    EXPECT_FALSE(isAnyHeroWithinRadius(heroes, {}, 5.0F));
}

TEST_F(IsAnyHeroWithinRadiusTest, AHeroNotMadeYetIsPassedOver) {
    const std::array<CHero *, 2> heroes{nullptr, &near_};
    EXPECT_TRUE(isAnyHeroWithinRadius(heroes, {}, 5.5F));
    EXPECT_FALSE(isAnyHeroWithinRadius({}, {}, 5.5F));
}

// 0.1's square stored as a float is just above 0.01, which the distance's square is not.
TEST_F(IsAnyHeroWithinRadiusTest, TheRadiussSquareIsStoredAsAFloat) {
    near_.setLocation({.position = {.x = 0.1F}});
    const std::array<CHero *, 1> heroes{&near_};
    EXPECT_TRUE(isAnyHeroWithinRadius(heroes, {}, 0.1F));
}

using ClosestHeroToPointTest = IsAnyHeroWithinRadiusTest;

TEST_F(ClosestHeroToPointTest, TheNearestHeroIsTheClosest) {
    const std::array<CHero *, 2> heroes{&far_, &near_};
    EXPECT_EQ(&closestHeroToPoint(heroes, {}), &near_);
    EXPECT_EQ(&closestHeroToPoint(heroes, {.position = {.x = 9.0F}}), &far_);
}

// Neither nearer, the first stays the closest.
TEST_F(ClosestHeroToPointTest, OfTwoAsNearTheFirstIsTheClosest) {
    far_.setLocation({.position = {.x = 5.0F}});
    EXPECT_EQ(&closestHeroToPoint(std::array<CHero *, 2>{&far_, &near_}, {}), &far_);
    EXPECT_EQ(&closestHeroToPoint(std::array<CHero *, 2>{&near_, &far_}, {}), &near_);
}

TEST_F(ClosestHeroToPointTest, AHeroNotMadeYetIsPassedOver) {
    EXPECT_EQ(&closestHeroToPoint(std::array<CHero *, 2>{nullptr, &far_}, {}), &far_);
}

TEST_F(ClosestHeroToPointTest, WithNoHeroMadeItIsFatal) {
    EXPECT_THAT([] { static_cast<void>(closestHeroToPoint(std::array<CHero *, 1>{}, {})); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("closestHeroToPoint - no heros!")));
}

using IsAnyHeroWithinCylinderTest = IsAnyHeroWithinRadiusTest;

// near_ is 3 across and 4 above the origin.
TEST_F(IsAnyHeroWithinCylinderTest, AHeroWithinTheRadiusAcrossAndTheToleranceUpOrDownCounts) {
    const std::array<CHero *, 2> heroes{&far_, &near_};
    EXPECT_TRUE(isAnyHeroWithinCylinder(heroes, {}, 3.5F, 4.5F));
    EXPECT_FALSE(isAnyHeroWithinCylinder(heroes, {}, 2.5F, 4.5F));
    EXPECT_FALSE(isAnyHeroWithinCylinder(heroes, {}, 3.5F, 3.5F));
    EXPECT_TRUE(isAnyHeroWithinCylinder(heroes, {.y = 8.0F}, 3.5F, 4.5F));
}

TEST_F(IsAnyHeroWithinCylinderTest, AHeroAtTheToleranceCountsButOneOnTheRadiusDoesNot) {
    const std::array<CHero *, 1> heroes{&near_};
    EXPECT_TRUE(isAnyHeroWithinCylinder(heroes, {}, 3.5F, 4.0F));
    EXPECT_FALSE(isAnyHeroWithinCylinder(heroes, {}, 3.0F, 4.5F));
}

TEST_F(IsAnyHeroWithinCylinderTest, AHeroNotMadeYetIsPassedOver) {
    const std::array<CHero *, 2> heroes{nullptr, &near_};
    EXPECT_TRUE(isAnyHeroWithinCylinder(heroes, {}, 3.5F, 4.5F));
    EXPECT_FALSE(isAnyHeroWithinCylinder({}, {}, 3.5F, 4.5F));
}

// 0.1's square stored as a float is just above 0.01, which the distance's square is not.
TEST_F(IsAnyHeroWithinCylinderTest, TheRadiussSquareIsStoredAsAFloat) {
    near_.setLocation({.position = {.z = 0.1F}});
    const std::array<CHero *, 1> heroes{&near_};
    EXPECT_TRUE(isAnyHeroWithinCylinder(heroes, {}, 0.1F, 0.0F));
}

} // namespace
} // namespace nocturne::core
