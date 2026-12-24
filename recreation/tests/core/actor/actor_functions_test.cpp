#include "core/actor/actor_functions.h"
#include "core/actor/demonactortype.h"
#include "tests/mocks/core/testactor.h"

#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CoreActorFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&deleteActor), void (*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&isOfClass), bool (*)(const CDemonActor *, std::string_view)>);
    static_assert(
        std::is_same_v<decltype(&isOfClassHash), bool (*)(const CDemonActor *, std::uint32_t)>);
    static_assert(
        std::is_same_v<decltype(&castToClassHash), CDemonActor *(*)(CDemonActor *, std::uint32_t)>);
    static_assert(std::is_same_v<decltype(&syncActorTypeIDs), void (*)()>);
    static_assert(std::is_same_v<decltype(&normalizeAngleToPi), float (*)(float)>);
    static_assert(std::is_same_v<decltype(&rayCylinderIntersect),
                                 std::optional<SActorRayHit> (*)(const SCollisionInfo &,
                                                                 const common::CVector3f &,
                                                                 const common::CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&crc32ProcessByte), void (*)(std::uint32_t *, std::uint8_t)>);
    static_assert(std::is_same_v<decltype(&crc32ProcessInt), void (*)(std::uint32_t *, int)>);
    static_assert(std::is_same_v<decltype(&crc32ProcessString), void (*)(std::uint32_t *, char *)>);
    static_assert(
        std::is_same_v<decltype(&copyVector), void (*)(common::CVector3f *, common::CVector3f *)>);
}

// A byte goes in at the top, each bit shifted out taking the polynomial away when it is set.
TEST(CoreActorFunctions, TheCrcTakesEachByteIntoTheTopOfItsState) {
    std::uint32_t crc = 0;
    crc32ProcessByte(&crc, 0x00);
    EXPECT_EQ(crc, 0U);
    crc32ProcessByte(&crc, 0x01);
    EXPECT_EQ(crc, 0x04c11db7U);
    crc32ProcessByte(&crc, 0x00);
    EXPECT_EQ(crc, 0xd219c1dcU);
}

// The hash skips anything but letters and digits, and ignores case.
TEST(CoreActorFunctions, AClassNameHashesItsLettersAndDigitsInEitherCase) {
    EXPECT_EQ(hashClassName("CTestLeaf"), hashClassName("ctestleaf"));
    EXPECT_EQ(hashClassName("CTestLeaf"), hashClassName("C_Test Leaf!"));
    EXPECT_NE(hashClassName("CTestLeaf"), hashClassName("CTestLea"));
    EXPECT_EQ(hashClassName(""), 0U);
    EXPECT_EQ(hashClassName("a"), static_cast<std::uint32_t>('a') * 0x20001U);
    EXPECT_EQ(hashClassName("ab"), (static_cast<std::uint32_t>('b') * 0x20001U) +
                                       (static_cast<std::uint32_t>('a') * 0x20001U * 0x80U));
    // Digits count; '~', past 'z', and '/', below '0', don't.
    EXPECT_EQ(hashClassName("C2~/"), hashClassName("c2"));
    EXPECT_NE(hashClassName("C2"), hashClassName("C"));
}

TEST(CoreActorFunctions, AClassRecordHashesItsName) {
    const std::string name = "CTestLeaf";
    const CDemonActorType type = makeActorType(name.c_str(), &kTestBaseType, nullptr, 3);
    EXPECT_EQ(type.class_name, "CTestLeaf");
    EXPECT_EQ(type.parent_type, &kTestBaseType);
    EXPECT_EQ(type.factory_func, nullptr);
    EXPECT_EQ(type.latest_version, 3);
    EXPECT_EQ(type.name_hash, hashClassName("ctestleaf"));
}

// The high bits fold back in, and the sum wraps as 32-bit arithmetic does.
TEST(CoreActorFunctions, ALongNameFoldsItsHighBitsBack) {
    std::uint32_t expected = 0;
    for (const char c : std::string_view("CFrankenstienMachineGenerator")) {
        const auto lowered = static_cast<std::uint32_t>(c >= 'A' && c <= 'Z' ? c + 32 : c);
        expected = (lowered * 0x20001U) + (expected << 7U) + (expected >> 25U);
    }
    EXPECT_EQ(hashClassName("CFrankenstienMachineGenerator"), expected);
}

class CoreActorClassTest : public ::testing::Test {
protected:
    CTestActor leaf_{kTestLeafType};
    CTestActor other_{kTestOtherType};
};

TEST_F(CoreActorClassTest, AnActorIsOfItsClassAndEachItDerivesFrom) {
    EXPECT_TRUE(isOfClassHash(&leaf_, kTestLeafType.name_hash));
    EXPECT_TRUE(isOfClassHash(&leaf_, kTestBaseType.name_hash));
    EXPECT_FALSE(isOfClassHash(&leaf_, kTestOtherType.name_hash));
    EXPECT_FALSE(isOfClassHash(nullptr, kTestBaseType.name_hash));
    EXPECT_EQ(castToClassHash(&leaf_, kTestMiddleType.name_hash), &leaf_);
    EXPECT_EQ(castToClassHash(&other_, kTestMiddleType.name_hash), nullptr);
    EXPECT_EQ(castToClassHash(nullptr, kTestMiddleType.name_hash), nullptr);
}

TEST_F(CoreActorClassTest, ANameMatchesItsClassAndAncestorsInEitherCase) {
    EXPECT_TRUE(isOfClass(&leaf_, "CTestLeaf"));
    EXPECT_TRUE(isOfClass(&leaf_, "  ctestbase  "));
    EXPECT_FALSE(isOfClass(&other_, "CTestBase"));
    EXPECT_FALSE(isOfClass(nullptr, "CTestBase"));
    EXPECT_FALSE(isOfClass(&leaf_, ""));
}

TEST_F(CoreActorClassTest, NotAndBracketsGroupAndNegate) {
    EXPECT_FALSE(isOfClass(&leaf_, "!CTestBase"));
    EXPECT_TRUE(isOfClass(&other_, "!CTestBase"));
    EXPECT_TRUE(isOfClass(&leaf_, "!(CTestOther)"));
    EXPECT_TRUE(isOfClass(&leaf_, "( CTestOther | CTestMiddle )"));
    EXPECT_TRUE(isOfClass(&leaf_, "!!CTestLeaf"));
}

// Left to right, '&' only able to clear the result and '|' only to set it.
TEST_F(CoreActorClassTest, AndAndOrApplyLeftToRight) {
    EXPECT_TRUE(isOfClass(&leaf_, "CTestOther | CTestLeaf"));
    EXPECT_TRUE(isOfClass(&leaf_, "CTestOther || CTestLeaf"));
    EXPECT_FALSE(isOfClass(&leaf_, "CTestLeaf & CTestOther"));
    EXPECT_FALSE(isOfClass(&leaf_, "CTestLeaf && CTestOther"));
    EXPECT_TRUE(isOfClass(&leaf_, "CTestLeaf & CTestBase"));
    EXPECT_FALSE(isOfClass(&leaf_, "CTestOther & CTestLeaf"));
    EXPECT_TRUE(isOfClass(&leaf_, "CTestLeaf & CTestOther | CTestBase"));
    EXPECT_FALSE(isOfClass(&leaf_, "CTestBase | CTestLeaf & CTestOther"));
    // A term with no operator before it sets the result as '|' does.
    EXPECT_TRUE(isOfClass(&leaf_, "CTestOther CTestLeaf"));
    EXPECT_TRUE(isOfClass(&leaf_, "CTestLeaf CTestOther"));
}

// An expression that can't be read matches nothing.
TEST_F(CoreActorClassTest, AnUnreadableExpressionMatchesNothing) {
    EXPECT_FALSE(isOfClass(&leaf_, "CTestLeaf | "));
    EXPECT_FALSE(isOfClass(&leaf_, "CTestLeaf & ?"));
    EXPECT_FALSE(isOfClass(&leaf_, "?"));
    EXPECT_FALSE(isOfClass(&leaf_, "!?"));
    EXPECT_FALSE(isOfClass(&leaf_, "(CTestLeaf"));
    EXPECT_FALSE(isOfClass(&leaf_, "(?)"));
    EXPECT_FALSE(isOfClass(&leaf_, "!"));
}

// A ')' with nothing open ends the expression, whatever follows it.
TEST_F(CoreActorClassTest, AStrayClosingBracketEndsTheExpression) {
    EXPECT_TRUE(isOfClass(&leaf_, "CTestLeaf ) & CTestOther"));
}

TEST(CoreActorFunctions, AnAngleWithinPiIsLeftAsItIs) {
    EXPECT_EQ(normalizeAngleToPi(2.6444902F), 2.6444902F);
    EXPECT_EQ(normalizeAngleToPi(-3.14159F), -3.14159F);
    EXPECT_EQ(normalizeAngleToPi(0.0F), 0.0F);
}

// The values nocedit's own code gives.
TEST(CoreActorFunctions, AnAngleIsMovedByWholeTurnsToWithinPi) {
    EXPECT_EQ(normalizeAngleToPi(93.18992614746094F), -0x1.0ecf7cp+0F);
    EXPECT_EQ(normalizeAngleToPi(-41.827919006347656F), 0x1.13c2aap+1F);
    EXPECT_EQ(normalizeAngleToPi(572007.875F), -0x1.7f7a22p-1F);
}

TEST(CoreActorFunctions, AnAngleThatIsntFiniteIsNaN) {
    EXPECT_TRUE(std::isnan(normalizeAngleToPi(std::numeric_limits<float>::infinity())));
    EXPECT_TRUE(std::isnan(normalizeAngleToPi(-std::numeric_limits<float>::infinity())));
    EXPECT_TRUE(std::isnan(normalizeAngleToPi(std::numeric_limits<float>::quiet_NaN())));
}

} // namespace
} // namespace nocturne::core
