#include "common/math/vector3f.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/raymodel.h"

#include <gtest/gtest.h>

#include <optional>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr int kMetLevel = 1;

// The ray model posed, its rays going up along z from z 0 to 10.
class CDeformableModelRayTest : public CDeformableModelFixture {
protected:
    CDeformableModelRayTest() {
        givenFile("data\\RAY.SKL", raySkeletonFile());
        use("ray.dfm", rayModelFile());
    }

    void use(std::string_view name, const SDfmFile &file) {
        givenModel(name, file);
        model_.init(name);
        model_.preCache();
    }

    [[nodiscard]] std::optional<SModelRayHit> cast(float x = 1.0F, float y = 1.0F) {
        return model_.rayIntersect({.x = x, .y = y, .z = 0.0F}, {.x = 0.0F, .y = 0.0F, .z = 10.0F});
    }

    CDeformableModelInstance model_{models_};
};

TEST_F(CDeformableModelRayTest, TheNearestTriangleIsMetFacingBackAlongTheRay) {
    const std::optional<SModelRayHit> hit = cast();
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(common::required(hit).along, 0.4F);
    EXPECT_TRUE(common::isSameVector(common::required(hit).normal, {.z = -1.0F}));
    EXPECT_EQ(common::required(hit).part_index, 1);
    EXPECT_EQ(common::required(hit).lod_index, kMetLevel);
    EXPECT_EQ(common::required(hit).triangle_index, 2);
}

TEST_F(CDeformableModelRayTest, BesideEveryTriangleNothingIsMet) {
    EXPECT_FALSE(cast(3.0F, 3.0F).has_value());
}

TEST_F(CDeformableModelRayTest, APartNotShownIsPassedThrough) {
    model_.setPartVisibility(1, EPartVisibility::kHidden);
    const std::optional<SModelRayHit> hit = cast();
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(common::required(hit).along, 0.6F);
    EXPECT_EQ(common::required(hit).part_index, 0);
    EXPECT_EQ(common::required(hit).triangle_index, 0);
}

// The body's triangles follow the head's, shown or not.
TEST_F(CDeformableModelRayTest, APartNotShownStillCountsItsTriangles) {
    model_.setPartVisibility(0, EPartVisibility::kHidden);
    const std::optional<SModelRayHit> hit = cast();
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(common::required(hit).along, 0.4F);
    EXPECT_EQ(common::required(hit).triangle_index, 2);
}

// Whichever level was skinned last, the one next to the coarsest is met.
TEST_F(CDeformableModelRayTest, TheLevelNextToTheCoarsestIsSkinnedWhenItIsnt) {
    model_.skinVerticesForLOD(0);
    EXPECT_FLOAT_EQ(common::required(cast()).along, 0.4F);
    EXPECT_EQ(model_.getCachedSkinnedLodIndex(), kMetLevel);
    EXPECT_FLOAT_EQ(common::required(cast()).along, 0.4F);
}

// The second level has nine vertices to the first's three, which alone, all at z 1, make the box.
TEST_F(CDeformableModelRayTest, ThereIsRoomForALevelLargerThanTheFirst) {
    EXPECT_EQ(model_.getSkinnedVertices().size(), 9U);
    EXPECT_EQ(model_.getBoundingBox().min.z, 1.0F);
    EXPECT_EQ(model_.getBoundingBox().max.z, 1.0F);
}

TEST_F(CDeformableModelRayTest, AModelOfOneLevelIsMetByIt) {
    use("one.dfm", oneLevelRayModelFile());
    const std::optional<SModelRayHit> hit = cast();
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(common::required(hit).along, 0.1F);
    EXPECT_EQ(common::required(hit).lod_index, 0);
}

// The corners' weights are added up: the last triangle follows the child by 1.75 of 3.
TEST_F(CDeformableModelRayTest, ATrianglesBoneIsTheOneItsCornersFollowTheMost) {
    const CDeformableModel &model = common::required(model_.getModelPtr());
    EXPECT_EQ(model.findMaxWeightBone(kMetLevel, 0), 0);
    EXPECT_EQ(model.findMaxWeightBone(kMetLevel, 2), 1);
}

} // namespace
} // namespace nocturne::core
