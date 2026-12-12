#include "common/error/fatalerror.h"
#include "common/math/matrix3x4f.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "core/xform/xform.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

TEST(CoreXformFunctions, PublicInterface) {
    static_assert(std::is_same_v<decltype(&transformVector3x4),
                                 common::CVector3f (*)(const common::CVector3f &,
                                                       const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&transformVector3x4InPlace),
                                 void (*)(common::CVector3f &, const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&transformVector3x3),
                                 common::CVector3f (*)(const common::CMatrix3x4f &,
                                                       const common::CVector3f &)>);
    static_assert(std::is_same_v<decltype(&multiplyMatrix3x4),
                                 common::CMatrix3x4f (*)(const common::CMatrix3x4f &,
                                                         const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&multiplyMatrix3x4InPlace),
                                 void (*)(common::CMatrix3x4f &, const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&setIdentityMatrix3x4), void (*)(common::CMatrix3x4f &)>);
    static_assert(
        std::is_same_v<decltype(&setRotationScaleIdentity), void (*)(common::CMatrix3x4f *)>);
    static_assert(std::is_same_v<decltype(&normalizeMatrix), void (*)(common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&clearTranslation), void (*)(common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&buildMatrixFromEulerAndPosition),
                                 common::CMatrix3x4f (*)(const common::CVector3f &,
                                                         const common::CVector3f &)>);
    static_assert(std::is_same_v<decltype(&buildMatrixFromEulerAndPositionDirect),
                                 common::CMatrix3x4f (*)(const common::CVector3f &,
                                                         const common::CVector3f &)>);
    static_assert(std::is_same_v<decltype(&matrixToEulerAngles),
                                 common::CVector3f (*)(const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&matrixToEulerAnglesZYX),
                                 common::CVector3f (*)(const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&getTranslation),
                                 common::CVector3f (*)(const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&invertAndGetTranslation),
                                 common::CVector3f (*)(const common::CMatrix3x4f &)>);
    static_assert(
        std::is_same_v<decltype(&inverse), common::CMatrix3x4f (*)(const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&inverseInPlace), void (*)(common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&determinant), double (*)(const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&computeOrthogonalityError),
                                 float (*)(const common::CMatrix3x4f &)>);
    static_assert(
        std::is_same_v<decltype(&orthonormalizeMatrix3x4), void (*)(common::CMatrix3x4f &, bool)>);
    static_assert(
        std::is_same_v<decltype(&hasNegativeDeterminant), bool (*)(const common::CMatrix3x4f &)>);
    using AngleBuilder = common::CMatrix3x4f (*)(float);
    static_assert(std::is_same_v<decltype(&buildRotationX), AngleBuilder>);
    static_assert(std::is_same_v<decltype(&buildRotationY), AngleBuilder>);
    static_assert(std::is_same_v<decltype(&buildRotationZ), AngleBuilder>);
    static_assert(std::is_same_v<decltype(&buildUniformScaleMatrix), AngleBuilder>);
    static_assert(std::is_same_v<decltype(&buildXFlipMatrix), AngleBuilder>);
    static_assert(std::is_same_v<decltype(&buildYFlipMatrix), AngleBuilder>);
    static_assert(std::is_same_v<decltype(&buildZFlipMatrix), AngleBuilder>);
    using VectorBuilder = common::CMatrix3x4f (*)(const common::CVector3f &);
    static_assert(std::is_same_v<decltype(&buildTranslationMatrix), VectorBuilder>);
    static_assert(std::is_same_v<decltype(&buildScaleMatrix), VectorBuilder>);
    static_assert(std::is_same_v<decltype(&buildMirrorTransform),
                                 common::CMatrix3x4f (*)(const common::CVector3f &, float)>);
    static_assert(std::is_same_v<decltype(&lerpMatrix3x4),
                                 common::CMatrix3x4f (*)(const common::CMatrix3x4f &,
                                                         const common::CMatrix3x4f &, float)>);
    static_assert(std::is_same_v<decltype(&matrixToQuaternion),
                                 common::CQuaternion4f (*)(const common::CMatrix3x4f &)>);
    static_assert(std::is_same_v<decltype(&quaternionToMatrix3x3),
                                 void (*)(common::CMatrix3x4f &, const common::CQuaternion4f &)>);
    static_assert(std::is_same_v<decltype(&quaternionToMatrix3x4),
                                 common::CMatrix3x4f (*)(const common::CQuaternion4f &)>);
    static_assert(std::is_same_v<decltype(&negateFirstComponent),
                                 common::CQuaternion4f (*)(const common::CQuaternion4f &)>);
    static_assert(
        std::is_same_v<decltype(&setIdentityQuaternion), void (*)(common::CQuaternion4f &)>);
    static_assert(std::is_same_v<decltype(&multiplyQuaternion),
                                 common::CQuaternion4f (*)(const common::CQuaternion4f &,
                                                           const common::CQuaternion4f &)>);
    static_assert(std::is_same_v<decltype(&multiplyQuaternionInPlace),
                                 void (*)(common::CQuaternion4f &, const common::CQuaternion4f &)>);
    static_assert(std::is_same_v<decltype(&quaternionToAxisAngle),
                                 SAxisAngle (*)(const common::CQuaternion4f &)>);
    static_assert(std::is_same_v<decltype(&slerpQuaternion),
                                 common::CQuaternion4f (*)(const common::CQuaternion4f &,
                                                           const common::CQuaternion4f &, float)>);
    using AngleQuaternion = common::CQuaternion4f (*)(float);
    static_assert(std::is_same_v<decltype(&quaternionFromAngleX), AngleQuaternion>);
    static_assert(std::is_same_v<decltype(&quaternionFromAngleY), AngleQuaternion>);
    static_assert(std::is_same_v<decltype(&quaternionFromAngleZ), AngleQuaternion>);
    static_assert(std::is_same_v<decltype(&quaternionFromAxisAngle),
                                 common::CQuaternion4f (*)(float, const common::CVector3f &)>);
    using QuaternionAngles = common::CVector3f (*)(const common::CQuaternion4f &);
    static_assert(std::is_same_v<decltype(&quaternionToEulerAngles), QuaternionAngles>);
    static_assert(std::is_same_v<decltype(&quaternionToEulerAnglesZYX), QuaternionAngles>);
    using AnglesQuaternion = common::CQuaternion4f (*)(const common::CVector3f &);
    static_assert(std::is_same_v<decltype(&eulerToQuaternion), AnglesQuaternion>);
    static_assert(std::is_same_v<decltype(&eulerToQuaternionIndirect), AnglesQuaternion>);
    using PlaneInterpolator =
        void (*)(const platform::SRenderVertex &, const platform::SRenderVertex &, std::uint32_t,
                 platform::SRenderVertex &);
    static_assert(std::is_same_v<decltype(&clipInterpolateRightPlane), PlaneInterpolator>);
    static_assert(std::is_same_v<decltype(&clipInterpolateLeftPlane), PlaneInterpolator>);
    static_assert(std::is_same_v<decltype(&clipInterpolateTopPlane), PlaneInterpolator>);
    static_assert(std::is_same_v<decltype(&clipInterpolateBottomPlane), PlaneInterpolator>);
    static_assert(
        std::is_same_v<decltype(&transformAndClipGeometry),
                       void (*)(std::span<const platform::SRenderVertex>, std::span<const int>,
                                std::uint32_t, std::vector<platform::SRenderVertex> &)>);
}

constexpr float kHalfPi = 1.5707964F;
constexpr float kRootHalf = 0.70710677F;

common::CMatrix3x4f rows(std::array<float, 4> a, std::array<float, 4> b, std::array<float, 4> c) {
    return {.m = {a, b, c}};
}

void expectNear(const common::CQuaternion4f &actual, const common::CQuaternion4f &expected) {
    EXPECT_NEAR(actual.w, expected.w, 1e-6F);
    EXPECT_NEAR(actual.x, expected.x, 1e-6F);
    EXPECT_NEAR(actual.y, expected.y, 1e-6F);
    EXPECT_NEAR(actual.z, expected.z, 1e-6F);
}

TEST(CoreXformFunctions, APointTransformsByRowAndTakesTheTranslation) {
    const common::CMatrix3x4f matrix = rows({1, 2, 3, 10}, {4, 5, 6, 20}, {7, 8, 9, 30});
    const common::CVector3f point = transformVector3x4({.x = 1, .y = 1, .z = 1}, matrix);
    EXPECT_EQ(point.x, 16.0F);
    EXPECT_EQ(point.y, 35.0F);
    EXPECT_EQ(point.z, 54.0F);
}

// Summed y and x first, the small y term is lost before the z term cancels the x term.
TEST(CoreXformFunctions, APointSumsTheYAndXTermsFirst) {
    const common::CMatrix3x4f matrix = rows({1, 0x1p-30F, -1, 0}, {}, {});
    EXPECT_EQ(transformVector3x4({.x = 1, .y = 0x1p-30F, .z = 1}, matrix).x, 0.0F);
}

TEST(CoreXformFunctions, ClearingTheTranslationLeavesTheRotation) {
    common::CMatrix3x4f matrix = rows({1, 2, 3, 10}, {4, 5, 6, 20}, {7, 8, 9, 30});
    clearTranslation(matrix);
    EXPECT_EQ(matrix, rows({1, 2, 3, 0}, {4, 5, 6, 0}, {7, 8, 9, 0}));
}

TEST(CoreXformFunctions, ARotationScaleIdentityKeepsItsTranslation) {
    common::CMatrix3x4f matrix = rows({2, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12});
    setRotationScaleIdentity(&matrix);
    EXPECT_EQ(matrix, rows({1, 0, 0, 4}, {0, 1, 0, 8}, {0, 0, 1, 12}));
}

TEST(CoreXformFunctions, AQuarterTurnAboutZBecomesItsRotationMatrix) {
    const common::CMatrix3x4f matrix = quaternionToMatrix3x4({.w = kRootHalf, .z = kRootHalf});
    const common::CMatrix3x4f expected = rows({0, -1, 0, 0}, {1, 0, 0, 0}, {0, 0, 1, 0});
    for (std::size_t r = 0; r < 3; ++r) {
        for (std::size_t c = 0; c < 4; ++c) {
            EXPECT_NEAR(matrix.m[r][c], expected.m[r][c], 1e-6F) << r << "," << c;
        }
    }
}

TEST(CoreXformFunctions, AQuaternionNeedNotBeUnitLength) {
    EXPECT_EQ(quaternionToMatrix3x4({.w = 2}), rows({1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}));
}

TEST(CoreXformFunctions, TheRotationAloneLeavesTheTranslation) {
    common::CMatrix3x4f matrix = rows({9, 9, 9, 10}, {9, 9, 9, 20}, {9, 9, 9, 30});
    quaternionToMatrix3x3(matrix, {.w = 1});
    EXPECT_EQ(matrix, rows({1, 0, 0, 10}, {0, 1, 0, 20}, {0, 0, 1, 30}));
}

TEST(CoreXformFunctions, EulerAnglesIgnoreEachRowsScale) {
    const common::CVector3f angles =
        matrixToEulerAngles(rows({0, -2, 0, 5}, {3, 0, 0, 5}, {0, 0, 4, 5}));
    EXPECT_EQ(angles.x, 0.0F);
    EXPECT_EQ(angles.y, 0.0F);
    EXPECT_NEAR(angles.z, kHalfPi, 1e-6F);
}

TEST(CoreXformFunctions, StraightUpTheYAngleTakesTheWholeTurn) {
    const common::CVector3f angles =
        matrixToEulerAngles(rows({1, 0, 0, 0}, {0, 0, -1, 0}, {0, 1, 0, 0}));
    EXPECT_EQ(angles.x, kHalfPi);
    EXPECT_EQ(angles.y, 0.0F);
    EXPECT_EQ(angles.z, 0.0F);
}

// From nocedit's own code on the same matrix: the rows are scaled in double, not stored first.
TEST(CoreXformFunctions, EulerAnglesMatchTheOriginal) {
    const common::CVector3f angles =
        matrixToEulerAngles(rows({-0.810802758F, -0.0525450148F, 0.459605277F, -99.6680984F},
                                 {-0.828570902F, -5.77843761F, -2.12233353F, -75.1044159F},
                                 {2.28515124F, -1.73543298F, 3.83289456F, 31.5388451F}));
    EXPECT_EQ(angles.x, 0.348709226F);
    EXPECT_EQ(angles.y, 0.551403224F);
    EXPECT_EQ(angles.z, -2.9991734F);
}

TEST(CoreXformFunctions, AZeroRotationReadsAsNoAngle) {
    const common::CVector3f angles = matrixToEulerAngles({});
    EXPECT_EQ(angles.x, 0.0F);
}

TEST(CoreXformFunctions, TheTranslationIsEachRowsLastColumn) {
    common::CMatrix3x4f matrix{};
    matrix.m = {{{1.0F, 2.0F, 3.0F, 4.0F}, {5.0F, 6.0F, 7.0F, 8.0F}, {9.0F, 1.0F, 2.0F, 3.0F}}};
    EXPECT_TRUE(getTranslation(matrix).equals({.x = 4.0F, .y = 8.0F, .z = 3.0F}));
}

TEST(CoreXformFunctions, TheIdentityQuaternionIsNoTurn) {
    common::CQuaternion4f quaternion{.w = 0.5F, .x = 1.0F, .y = 2.0F, .z = 3.0F};
    setIdentityQuaternion(quaternion);
    EXPECT_EQ(quaternion, (common::CQuaternion4f{.w = 1.0F}));
}

TEST(CoreXformFunctions, NegatingTheFirstComponentTurnsBack) {
    EXPECT_EQ(negateFirstComponent({.w = 0.5F, .x = 1.0F, .y = -2.0F, .z = 3.0F}),
              (common::CQuaternion4f{.w = -0.5F, .x = 1.0F, .y = -2.0F, .z = 3.0F}));
}

// i then j: Hamilton's j times i, which is -k.
TEST(CoreXformFunctions, TheProductIsTheSecondTimesTheFirst) {
    EXPECT_EQ(multiplyQuaternion({.x = 1.0F}, {.y = 1.0F}), (common::CQuaternion4f{.z = -1.0F}));
    const common::CQuaternion4f turn{.w = 0.5F, .x = 0.5F, .y = 0.5F, .z = 0.5F};
    EXPECT_EQ(multiplyQuaternion({.w = 1.0F}, turn), turn);
    EXPECT_EQ(multiplyQuaternion(turn, {.w = 1.0F}), turn);
}

TEST(CoreXformFunctions, TheProductMatchesTheOriginal) {
    EXPECT_EQ(
        multiplyQuaternion({.w = 0.3F, .x = 0.1F, .y = 0.9F, .z = 0.3F},
                           {.w = 0.7F, .x = 0.1F, .y = 0.7F, .z = 0.1F}),
        (common::CQuaternion4f{
            .w = -0x1.d70a3cp-2F, .x = 0x1.c28f5ep-3F, .y = 0x1.a3d70ap-1F, .z = 0x1.0a3d72p-2F}));
}

TEST(CoreXformFunctions, SlerpHoldsItsEndsOutsideZeroToOne) {
    const common::CQuaternion4f a{.w = 1};
    const common::CQuaternion4f b{.w = kRootHalf, .z = kRootHalf};
    EXPECT_EQ(slerpQuaternion(a, b, 0.0F), a);
    EXPECT_EQ(slerpQuaternion(a, b, -1.0F), a);
    EXPECT_EQ(slerpQuaternion(a, b, 1.0F), b);
}

// The original's compares are unordered for NaN.
TEST(CoreXformFunctions, ANaNTGivesTheSecondRotationAndANaNCosineTakesTheArc) {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const common::CQuaternion4f a{.w = 1};
    const common::CQuaternion4f b{.w = kRootHalf, .z = kRootHalf};
    EXPECT_EQ(slerpQuaternion(a, b, nan), b);
    EXPECT_TRUE(std::isnan(slerpQuaternion({.w = nan, .x = 1}, {.x = 1}, 0.5F).x));
}

// From nocedit's own code: the weights stay double and are scaled by the sine's reciprocal.
TEST(CoreXformFunctions, SlerpMatchesTheOriginal) {
    EXPECT_EQ(slerpQuaternion(
                  {.w = -0.919103861F, .x = -0.721148968F, .y = 0.820266604F, .z = 0.541486859F},
                  {.w = -0.813401341F, .x = -0.0545834303F, .y = 0.149333239F, .z = -0.595329046F},
                  0.907675803F),
              (common::CQuaternion4f{
                  .w = -0.857763946F, .x = -0.128420323F, .y = 0.227484062F, .z = -0.497335166F}));
    EXPECT_EQ(slerpQuaternion(
                  {.w = 0.496625423F, .x = 0.635461688F, .y = -0.776204228F, .z = -0.00804424286F},
                  {.w = -0.496634185F, .x = -0.635457397F, .y = 0.776173711F, .z = 0.00804414973F},
                  0.00742555875F),
              (common::CQuaternion4f{
                  .w = 0.496625483F, .x = 0.635461628F, .y = -0.77620399F, .z = -0.00804424193F}));
}

TEST(CoreXformFunctions, HalfwaySlerpIsHalfTheTurn) {
    expectNear(slerpQuaternion({.w = 1}, {.w = kRootHalf, .z = kRootHalf}, 0.5F),
               {.w = 0.9238795F, .z = 0.38268343F});
}

TEST(CoreXformFunctions, SlerpTakesTheShorterArc) {
    expectNear(slerpQuaternion({.w = 1}, {.w = -kRootHalf, .z = -kRootHalf}, 0.5F),
               {.w = 0.9238795F, .z = 0.38268343F});
}

TEST(CoreXformFunctions, NearlyEqualRotationsBlendLinearly) {
    const common::CQuaternion4f a{.w = 1};
    const common::CQuaternion4f b{.w = 0.999999F, .x = 0.001F};
    expectNear(slerpQuaternion(a, b, 0.25F), {.w = 0.99999976F, .x = 0.00025F});
}

// Unturned, the frame at a point only moves points back by it.
TEST(CoreXformFunctions, AnUnturnedFrameAtAPointTakesThePointToTheOrigin) {
    const common::CMatrix3x4f frame = buildMatrixFromEulerAndPosition({.x = 1.0F, .y = 2.0F}, {});
    const common::CMatrix3x4f expected{
        .m = {{{1.0F, 0.0F, 0.0F, -1.0F}, {0.0F, 1.0F, 0.0F, -2.0F}, {0.0F, 0.0F, 1.0F, -0.0F}}}};
    EXPECT_EQ(frame, expected);
    EXPECT_EQ(determinant(frame), 1.0);
}

// Out of the frame the other builder takes points into: its turn transposed, and the position as
// the move.
TEST(CoreXformFunctions, TheDirectFrameIsTheFramesTurnTransposedAndMovedToItsPosition) {
    const common::CVector3f position{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    const common::CVector3f euler{.x = 0.3F, .y = -1.2F, .z = 0.7F};
    const common::CMatrix3x4f into = buildMatrixFromEulerAndPosition(position, euler);
    const common::CMatrix3x4f out = buildMatrixFromEulerAndPositionDirect(position, euler);
    for (std::size_t r = 0; r < 3; ++r) {
        for (std::size_t c = 0; c < 3; ++c) {
            EXPECT_EQ(out.m.at(r).at(c), into.m.at(c).at(r));
        }
    }
    EXPECT_EQ(out.m[0][3], 1.0F);
    EXPECT_EQ(out.m[1][3], 2.0F);
    EXPECT_EQ(out.m[2][3], 3.0F);
}

// A point taken through the product goes through the first, then the second.
TEST(CoreXformFunctions, AProductTakesAPointThroughTheFirstThenTheSecond) {
    const common::CMatrix3x4f move = buildMatrixFromEulerAndPosition({.x = -1.0F}, {});
    const common::CMatrix3x4f double_x{
        .m = {{{2.0F, 0.0F, 0.0F, 0.0F}, {0.0F, 1.0F, 0.0F, 0.0F}, {0.0F, 0.0F, 1.0F, 0.0F}}}};
    const common::CVector3f moved =
        transformVector3x4({.x = 1.0F}, multiplyMatrix3x4(move, double_x));
    EXPECT_EQ(moved.x, 4.0F);
}

TEST(CoreXformFunctions, AnInverseUndoesItsMatrixAndASingularOneIsFatal) {
    const common::CMatrix3x4f frame =
        buildMatrixFromEulerAndPosition({.x = 1.0F, .y = 2.0F, .z = 3.0F}, {.y = 0.5F});
    const common::CVector3f back = transformVector3x4(
        transformVector3x4({.x = 4.0F, .y = 5.0F, .z = 6.0F}, frame), inverse(frame));
    EXPECT_NEAR(back.x, 4.0F, 1e-5F);
    EXPECT_NEAR(back.y, 5.0F, 1e-5F);
    EXPECT_NEAR(back.z, 6.0F, 1e-5F);
    EXPECT_THAT([] { static_cast<void>(inverse({})); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("inverse() - Singular matrix")));
}

// The expected values in the tests below are what nocedit's own code gives for the same input.

TEST(CoreXformFunctions, InPlaceAPointSumsAtTheX87sPrecision) {
    common::CVector3f point{.x = 26.9904022F, .y = 32.6055679F, .z = -27.0732231F};
    transformVector3x4InPlace(point,
                              rows({0.570667028F, 0.816951036F, -0.0832477659F, -12.3229141F},
                                   {0.820503235F, -0.563138604F, 0.0982321054F, -67.4533615F},
                                   {0.0333707854F, -0.124362886F, -0.991675615F, 7.64864349F}));
    EXPECT_TRUE(point.equals({.x = 31.9705563F, .y = -66.3285599F, .z = 31.342268F}));
}

TEST(CoreXformFunctions, TheRotationAloneTurnsAPointWithoutTheTranslation) {
    const common::CVector3f turned =
        transformVector3x3(rows({0.262666285F, -0.834652305F, -0.178493798F, 64.2957764F},
                                {0.442005932F, -0.21831657F, 1.67131054F, -60.5738754F},
                                {-0.491720796F, -0.177594572F, 0.106845312F, 6.37039948F}),
                           {.x = 19.8122635F, .y = -20.5630188F, .z = -43.35746F});
    EXPECT_TRUE(turned.equals({.x = 30.1060219F, .y = -59.2173958F, .z = -10.7227631F}));
}

TEST(CoreXformFunctions, InPlaceAProductReplacesTheFirst) {
    const common::CMatrix3x4f move = buildMatrixFromEulerAndPosition({.x = -1.0F}, {});
    common::CMatrix3x4f matrix = move;
    multiplyMatrix3x4InPlace(matrix, buildUniformScaleMatrix(2.0F));
    EXPECT_EQ(matrix, multiplyMatrix3x4(move, buildUniformScaleMatrix(2.0F)));
}

TEST(CoreXformFunctions, TheIdentityClearsTheTranslationToo) {
    common::CMatrix3x4f matrix = rows({2, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12});
    setIdentityMatrix3x4(matrix);
    EXPECT_EQ(matrix, rows({1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}));
}

TEST(CoreXformFunctions, NormalizingLeavesZeroAndUnitRowsAndTheTranslation) {
    common::CMatrix3x4f matrix = rows({0, 0, 0, 1}, {0, 1, 0, 2}, {0, 3, 4, 5});
    normalizeMatrix(matrix);
    EXPECT_EQ(matrix, rows({0, 0, 0, 1}, {0, 1, 0, 2}, {0, 0.6F, 0.8F, 5}));
    common::CMatrix3x4f scaled = rows({0.312256843F, 1.25115657F, -1.22189999F, -11.5878448F},
                                      {-0.753814697F, -0.745879591F, -0.956376135F, -75.2319336F},
                                      {-0.939243436F, 0.54346925F, 0.316457987F, 15.2282028F});
    normalizeMatrix(scaled);
    EXPECT_EQ(scaled, rows({0.175771236F, 0.704283535F, -0.687814832F, -11.5878448F},
                           {-0.527875721F, -0.522318959F, -0.669723928F, -75.2319336F},
                           {-0.830934227F, 0.4807989F, 0.27996552F, 15.2282028F}));
}

TEST(CoreXformFunctions, TheZYXAnglesAreThoseTheFrameWasBuiltFrom) {
    const common::CVector3f euler{.x = 0.3F, .y = -1.2F, .z = 0.7F};
    const common::CVector3f angles =
        matrixToEulerAnglesZYX(buildMatrixFromEulerAndPosition({}, euler));
    EXPECT_NEAR(angles.x, euler.x, 1e-6F);
    EXPECT_NEAR(angles.y, euler.y, 1e-6F);
    EXPECT_NEAR(angles.z, euler.z, 1e-6F);
    const common::CVector3f scaled =
        matrixToEulerAnglesZYX(rows({1.28354144F, -1.82703948F, -0.148879766F, 0.624452353F},
                                    {0.566549301F, -1.9123807F, 1.99292469F, 1.49277568F},
                                    {0.343418121F, -1.08776212F, -0.604578257F, 1.96709943F}));
    EXPECT_TRUE(scaled.equals({.x = 1.00204515F, .y = 2.62501287F, .z = -3.14159274F}));
}

TEST(CoreXformFunctions, InvertingInPlaceAndTheInversesTranslation) {
    const common::CMatrix3x4f frame =
        buildMatrixFromEulerAndPosition({.x = 1.0F, .y = 2.0F, .z = 3.0F}, {.y = 0.5F});
    common::CMatrix3x4f matrix = frame;
    inverseInPlace(matrix);
    EXPECT_EQ(matrix, inverse(frame));
    EXPECT_TRUE(invertAndGetTranslation(frame).equals(getTranslation(inverse(frame))));
}

// The first and third rows here are 89 degrees apart; the second is square to both.
TEST(CoreXformFunctions, TheOrthogonalityErrorSumsTheSquaredCosines) {
    EXPECT_EQ(computeOrthogonalityError(rows({2, 0, 0, 0}, {0, 3, 0, 0}, {0, 0, 4, 0})), 0.0F);
    EXPECT_EQ(computeOrthogonalityError(
                  rows({0.803164244F, 0.15046303F, 0.576444328F, 84.8062592F}, {0, 0, 0, 0},
                       {-0.587738454F, 0.358336389F, 0.725367844F, -4.58222961F})),
              2.20122052e-15F);
    EXPECT_EQ(computeOrthogonalityError(
                  rows({1.17182362F, -1.21506023F, -0.175762326F, -27.8980408F},
                       {0.060246516F, -0.205491737F, 1.82225168F, 44.4573364F},
                       {-0.897370696F, -0.855770886F, -0.0668351054F, 51.4518738F})),
              2.18730101e-15F);
}

TEST(CoreXformFunctions, OrthonormalizingRemakesTheFirstRowFromTheOthers) {
    common::CMatrix3x4f matrix =
        rows({0, 0, 0, 52.2646942F}, {-0.0355949327F, 0.255104601F, -0.957358599F, -51.8901482F},
             {0.366769969F, -0.884710193F, -0.287693262F, 17.2409439F});
    orthonormalizeMatrix3x4(matrix, false);
    EXPECT_EQ(matrix, rows({-0.928993464F, -0.364754021F, -0.0626546517F, 52.2646942F},
                           {-0.0427124798F, 0.273828536F, -0.960829616F, -51.8901482F},
                           {0.36762318F, -0.889928877F, -0.269962668F, 17.2409439F}));
}

TEST(CoreXformFunctions, OrthonormalizingCanKeepEachRowsLength) {
    common::CMatrix3x4f matrix = rows({-0.58883673F, 0.195846692F, 0.431404948F, -34.9680557F},
                                      {0.168239489F, -0.57461518F, 0.490495175F, -94.3399582F},
                                      {0.765682161F, 0.804521918F, 0.679868937F, 28.9103088F});
    orthonormalizeMatrix3x4(matrix, true);
    EXPECT_EQ(matrix, rows({-0.58883673F, 0.195846677F, 0.431404948F, -34.9680557F},
                           {0.168239504F, -0.57461518F, 0.490495205F, -94.3399582F},
                           {0.765682161F, 0.804521859F, 0.679868996F, 28.9103088F}));
}

TEST(CoreXformFunctions, AMirroringRotationHasANegativeDeterminant) {
    EXPECT_TRUE(hasNegativeDeterminant(buildXFlipMatrix(0.0F)));
    EXPECT_FALSE(hasNegativeDeterminant(buildRotationZ(1.0F)));
}

TEST(CoreXformFunctions, TheRotationsTurnByTheirAngle) {
    EXPECT_EQ(buildRotationY(-2.53530407F), rows({-0.821768522F, 0, -0.569821477F, 0}, {0, 1, 0, 0},
                                                 {0.569821477F, 0, -0.821768522F, 0}));
    const common::CVector3f y_to_z = transformVector3x4({.y = 1.0F}, buildRotationX(kHalfPi));
    EXPECT_NEAR(y_to_z.z, 1.0F, 1e-6F);
    const common::CVector3f x_to_y = transformVector3x4({.x = 1.0F}, buildRotationZ(kHalfPi));
    EXPECT_NEAR(x_to_y.y, 1.0F, 1e-6F);
}

TEST(CoreXformFunctions, TheMoveAndScaleBuilders) {
    EXPECT_EQ(buildTranslationMatrix({.x = 1, .y = 2, .z = 3}),
              rows({1, 0, 0, 1}, {0, 1, 0, 2}, {0, 0, 1, 3}));
    EXPECT_EQ(buildUniformScaleMatrix(2), rows({2, 0, 0, 0}, {0, 2, 0, 0}, {0, 0, 2, 0}));
    EXPECT_EQ(buildScaleMatrix({.x = 1, .y = 2, .z = 3}),
              rows({1, 0, 0, 0}, {0, 2, 0, 0}, {0, 0, 3, 0}));
}

TEST(CoreXformFunctions, EachFlipMirrorsInThePlaneAtItsOffset) {
    EXPECT_EQ(buildXFlipMatrix(1.5F), rows({-1, 0, 0, 3}, {0, 1, 0, 0}, {0, 0, 1, 0}));
    EXPECT_EQ(buildYFlipMatrix(1.5F), rows({1, 0, 0, 0}, {0, -1, 0, 3}, {0, 0, 1, 0}));
    EXPECT_EQ(buildZFlipMatrix(1.5F), rows({1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, -1, 3}));
}

TEST(CoreXformFunctions, AMirrorReflectsInThePlaneSquareToItsAxis) {
    EXPECT_EQ(
        buildMirrorTransform({.x = 1.30362916F, .y = 1.24501395F, .z = 1.2208569F}, -7.7423687F),
        rows({0.282932937F, -0.68482548F, -0.671537757F, -4.25872469F},
             {-0.68482548F, 0.345966429F, -0.641343355F, -4.06723881F},
             {-0.671537757F, -0.641343355F, 0.371100634F, -3.98832226F}));
}

TEST(CoreXformFunctions, ABlendHoldsItsEndsAndANaNGivesTheSecond) {
    const common::CMatrix3x4f a = buildTranslationMatrix({.x = 1});
    const common::CMatrix3x4f b = buildRotationZ(1.0F);
    EXPECT_EQ(lerpMatrix3x4(a, b, 0.0F), a);
    EXPECT_EQ(lerpMatrix3x4(a, b, 1.0F), b);
    EXPECT_EQ(lerpMatrix3x4(a, b, std::numeric_limits<float>::quiet_NaN()), b);
}

TEST(CoreXformFunctions, ABlendSlerpsTheTurnAndLerpsTheMove) {
    EXPECT_EQ(lerpMatrix3x4(rows({-0.3636204F, -0.129098356F, 0.922558308F, -90.1493683F},
                                 {-0.195498437F, -0.957720518F, -0.21107322F, 8.54736328F},
                                 {0.910802126F, -0.257109225F, 0.32300818F, 95.6471558F}),
                            rows({0.407898307F, 0.775723577F, 0.481530637F, -11.524025F},
                                 {0.758086205F, 0.0061827898F, -0.652124941F, 15.1760559F},
                                 {-0.508845925F, 0.631042421F, -0.585543394F, 87.9861298F}),
                            0.15087676F),
              rows({-0.119006857F, -0.13953957F, 0.9830392F, -78.2866287F},
                   {0.074816905F, -0.988520682F, -0.131260306F, 9.54747868F},
                   {0.990070581F, 0.0579270758F, 0.128080651F, 94.4912872F}));
}

// Each branch is taken by the largest of the trace and the diagonal.
TEST(CoreXformFunctions, AQuaternionIsReadFromTheLargestOfTheTraceAndDiagonal) {
    EXPECT_EQ(matrixToQuaternion(rows({1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0})),
              (common::CQuaternion4f{.w = 1}));
    EXPECT_EQ(matrixToQuaternion(rows({1.0F, 1.42748296F, 0.886565566F, -34.4981308F},
                                      {0.865767181F, -1.0F, 0.149239138F, -80.8853607F},
                                      {0.0380658172F, 0.294759929F, -1.0F, -71.4108353F})),
              (common::CQuaternion4f{
                  .w = 0.0363801979F, .x = 1.0F, .y = 0.573312521F, .z = 0.231157839F}));
    EXPECT_EQ(matrixToQuaternion(rows({-1.0F, 1.50549936F, 1.01929116F, -1.4492116F},
                                      {-1.22950554F, 1.0F, -0.83613658F, -0.421602964F},
                                      {0.459146738F, 1.03434587F, -1.0F, -0.590830326F})),
              (common::CQuaternion4f{
                  .w = 0.140036106F, .x = 0.068998456F, .y = 1.0F, .z = 0.0495523214F}));
    EXPECT_EQ(matrixToQuaternion(rows({-1.0F, 0.221292496F, 1.48554587F, 1.59810114F},
                                      {1.69474792F, -1.0F, 0.481495142F, -1.61827636F},
                                      {-0.158433676F, 0.71353364F, 1.0F, 0.0969171524F})),
              (common::CQuaternion4f{
                  .w = 0.368363857F, .x = 0.331778049F, .y = 0.298757195F, .z = 1.0F}));
    // x above y, but z above x: the z branch.
    expectNear(matrixToQuaternion(rows({0, 0, 0, 0}, {0, -1, 0, 0}, {0, 0, 0.5F, 0})),
               {.z = 0.790569425F});
}

TEST(CoreXformFunctions, InPlaceAQuaternionProductReplacesTheFirst) {
    common::CQuaternion4f quaternion{.x = 1.0F};
    multiplyQuaternionInPlace(quaternion, {.y = 1.0F});
    EXPECT_EQ(quaternion, (common::CQuaternion4f{.z = -1.0F}));
}

TEST(CoreXformFunctions, AnAxisAngleReadsTheTurnAndItsAxis) {
    const SAxisAngle turn = quaternionToAxisAngle(
        {.w = -0.94846499F, .x = -0.878923416F, .y = 0.612928391F, .z = -0.379433274F});
    EXPECT_EQ(turn.angle, 5.63830471F);
    EXPECT_TRUE(turn.axis.equals({.x = -2.77366209F, .y = 1.93424845F, .z = -1.1973964F}));
}

TEST(CoreXformFunctions, AnAxisAngleAtTheEndsOfW) {
    const SAxisAngle none = quaternionToAxisAngle({.w = 1.5F, .x = 0.4F});
    EXPECT_EQ(none.angle, 0.0F);
    EXPECT_TRUE(none.axis.equals({}));
    const SAxisAngle whole = quaternionToAxisAngle({.w = -1.0F, .x = 0.6F});
    EXPECT_EQ(whole.angle, 6.28318548F);
    EXPECT_TRUE(whole.axis.equals({}));
    EXPECT_EQ(quaternionToAxisAngle({.w = std::numeric_limits<float>::quiet_NaN()}).angle,
              6.28318548F);
}

TEST(CoreXformFunctions, AQuaternionTurnsAboutEachAxisByHalfItsAngle) {
    EXPECT_EQ(quaternionFromAngleX(-5.98266602F),
              (common::CQuaternion4f{.w = -0.988732219F, .x = -0.14969486F}));
    expectNear(quaternionFromAngleY(kHalfPi), {.w = kRootHalf, .y = kRootHalf});
    expectNear(quaternionFromAngleZ(kHalfPi), {.w = kRootHalf, .z = kRootHalf});
    EXPECT_EQ(quaternionFromAxisAngle(4.4029541F,
                                      {.x = 0.936638117F, .y = -0.0444427729F, .z = -0.917749882F}),
              (common::CQuaternion4f{
                  .w = -0.589694679F, .x = 0.756453574F, .y = -0.0358931497F, .z = -0.741198897F}));
}

TEST(CoreXformFunctions, EulerAnglesToAQuaternionAndBack) {
    const common::CVector3f euler{.x = 0.467639923F, .y = -1.45262337F, .z = 0.445749283F};
    EXPECT_EQ(eulerToQuaternion(euler),
              (common::CQuaternion4f{
                  .w = 0.675285101F, .x = 0.0261396356F, .y = -0.668353736F, .z = 0.310821503F}));
    EXPECT_EQ(eulerToQuaternionIndirect(euler),
              (common::CQuaternion4f{
                  .w = 0.675285101F, .x = -0.0261396356F, .y = 0.668353736F, .z = -0.310821503F}));
    EXPECT_TRUE(quaternionToEulerAnglesZYX(
                    {.w = 0.105427742F, .x = -0.312724948F, .y = -0.547425747F, .z = -0.173363686F})
                    .equals({.x = -0.286283791F, .y = 2.58063674F, .z = 1.12103558F}));
}

TEST(CoreXformFunctions, ATurnAboutYIsReadBackAsItsAngle) {
    const common::CQuaternion4f turn{.w = std::cos(0.25F), .y = std::sin(0.25F)};
    const common::CVector3f angles = quaternionToEulerAngles(turn);
    EXPECT_NEAR(std::abs(angles.y), 0.5F, 1e-6F);
    EXPECT_NEAR(angles.x, 0.0F, 1e-6F);
    EXPECT_NEAR(angles.z, 0.0F, 1e-6F);
}

} // namespace
} // namespace nocturne::core
