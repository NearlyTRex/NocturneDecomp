#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorrayhit.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/box/boundingbox3d.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/dmodel/keyframedmodelmanager.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/raymodel.h"
#include "tests/mocks/core/testactor.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <numbers>
#include <optional>

namespace nocturne::core {
namespace {

using common::CVector3f;
using common::isSameVector;
using common::required;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

// A cylinder from y 1 to 5, of radius 2.
constexpr SCollisionInfo kCylinder{
    .cylinder_bottom_y = 1.0F, .cylinder_top_y = 5.0F, .cylinder_radius = 2.0F};

struct SCylinderCase {
    const char *name = "";
    CVector3f origin{};
    CVector3f direction{};
    float along = 0.0F;
    CVector3f normal{};
};

TEST(CoreActorFunctions, ARayMeetsACylinderWhereItEntersIt) {
    for (const SCylinderCase &test : {
             SCylinderCase{.name = "within it",
                           .origin = {.y = 2.0F},
                           .direction = {.z = 4.0F},
                           .along = 0.0F,
                           .normal = {.z = -1.0F}},
             SCylinderCase{.name = "within it, not moving", .origin = {.y = 2.0F}},
             SCylinderCase{.name = "its side",
                           .origin = {.x = -6.0F, .y = 3.0F},
                           .direction = {.x = 8.0F},
                           .along = 0.5F,
                           .normal = {.x = -1.0F}},
             SCylinderCase{.name = "its bottom, from under it",
                           .direction = {.y = 4.0F},
                           .along = 0.25F,
                           .normal = {.y = -1.0F}},
             SCylinderCase{.name = "its top, from over it",
                           .origin = {.x = 1.0F, .y = 9.0F},
                           .direction = {.y = -8.0F},
                           .along = 0.5F,
                           .normal = {.y = 1.0F}},
             SCylinderCase{.name = "its bottom's rim",
                           .origin = {.x = 2.0F},
                           .direction = {.y = 4.0F},
                           .along = 0.25F,
                           .normal = {.y = -1.0F}},
             SCylinderCase{.name = "its top, passing over its side",
                           .origin = {.x = -4.0F, .y = 9.0F},
                           .direction = {.x = 8.0F, .y = -8.0F},
                           .along = 0.5F,
                           .normal = {.y = 1.0F}},
             SCylinderCase{.name = "its bottom, passing under its side",
                           .origin = {.x = -4.0F, .y = -3.0F},
                           .direction = {.x = 8.0F, .y = 8.0F},
                           .along = 0.5F,
                           .normal = {.y = -1.0F}},
         }) {
        const std::optional<SActorRayHit> hit =
            rayCylinderIntersect(kCylinder, test.origin, test.direction);
        ASSERT_TRUE(hit.has_value()) << test.name;
        EXPECT_FLOAT_EQ(required(hit).along, test.along) << test.name;
        EXPECT_TRUE(required(hit).normal.equals(test.normal)) << test.name;
        EXPECT_EQ(required(hit).part_index, SActorRayHit::kNone) << test.name;
        EXPECT_EQ(required(hit).bone_index, SActorRayHit::kNone) << test.name;
    }
}

TEST(CoreActorFunctions, ARayThatEntersNoPartOfACylinderMeetsNothing) {
    for (const SCylinderCase &test : {
             SCylinderCase{.name = "down from under it", .direction = {.y = -4.0F}},
             SCylinderCase{.name = "short of its bottom", .direction = {.y = 0.5F}},
             SCylinderCase{
                 .name = "up from over it", .origin = {.y = 9.0F}, .direction = {.y = 4.0F}},
             SCylinderCase{
                 .name = "short of its top", .origin = {.y = 9.0F}, .direction = {.y = -2.0F}},
             SCylinderCase{.name = "out from under it before its bottom",
                           .origin = {.x = 1.0F},
                           .direction = {.x = 10.0F, .y = 2.0F}},
             SCylinderCase{.name = "up beside it", .origin = {.x = 3.0F}, .direction = {.y = 9.0F}},
             SCylinderCase{.name = "away from it",
                           .origin = {.x = 3.0F, .y = 3.0F},
                           .direction = {.x = 4.0F}},
             SCylinderCase{.name = "past its side",
                           .origin = {.x = -6.0F, .y = 3.0F, .z = 3.0F},
                           .direction = {.x = 12.0F}},
             SCylinderCase{.name = "short of its side",
                           .origin = {.x = -6.0F, .y = 3.0F},
                           .direction = {.x = 3.0F}},
         }) {
        EXPECT_FALSE(rayCylinderIntersect(kCylinder, test.origin, test.direction).has_value())
            << test.name;
    }
}

// An actor at the origin, unturned.
class CDemonActorRayTest : public CDeformableModelFixture {
protected:
    CDemonActorRayTest() {
        actor_.updateOrientationMatrix();
    }

    [[nodiscard]] std::optional<SActorRayHit>
    cast(const CVector3f &origin, const CVector3f &direction, bool skip_exact_collisions = false) {
        CBoundingBox3D box{.min = origin, .max = origin};
        box.expand({.x = origin.x + direction.x,
                    .y = origin.y + direction.y,
                    .z = origin.z + direction.z});
        return actor_.rayIntersect(origin, direction, box, actor_.collision, actor_.collision_type,
                                   skip_exact_collisions);
    }

    CTestActor actor_{kTestLeafType};
};

// Its box is four either side of it.
TEST_F(CDemonActorRayTest, AMeshActorIsMetByItsBox) {
    actor_.collision_type = ECollisionType::kMesh;
    actor_.setLocation({.position = {.x = 10.0F}});
    const std::optional<SActorRayHit> hit = cast({.y = 2.0F}, {.x = 12.0F});
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(required(hit).along, 0.5F);
    EXPECT_TRUE(isSameVector(required(hit).normal, {.x = -1.0F}));
    EXPECT_EQ(required(hit).part_index, SActorRayHit::kNone);
    EXPECT_EQ(required(hit).bone_index, SActorRayHit::kNone);
}

TEST_F(CDemonActorRayTest, AnActorOfNoCollisionOutOfReachOrPassedByIsNotMet) {
    EXPECT_FALSE(cast({.x = -8.0F, .y = 2.0F}, {.x = 12.0F}).has_value());
    actor_.collision_type = ECollisionType::kMesh;
    EXPECT_FALSE(cast({.x = -8.0F, .y = 2.0F}, {.x = 2.0F}).has_value());
    // The ray's own box reaches the actor's, but the ray passes its corner.
    EXPECT_FALSE(cast({.x = -8.0F, .y = 2.0F}, {.x = 8.0F, .z = 9.0F}).has_value());
}

TEST_F(CDemonActorRayTest, ACylinderActorIsMetFromItsPlace) {
    actor_.collision_type = ECollisionType::kCylinder;
    actor_.collision = kCylinder;
    actor_.setLocation({.position = {.y = 10.0F}});
    const std::optional<SActorRayHit> hit = cast({.x = -6.0F, .y = 13.0F}, {.x = 8.0F});
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(required(hit).along, 0.5F);
    EXPECT_FALSE(cast({.x = -6.0F, .y = 10.5F}, {.x = 8.0F}).has_value());
}

// Six long along its z, turned a quarter it is six long along x, and faces the ray in the world.
TEST_F(CDemonActorRayTest, ATurnedActorIsMetAsItIsTurned) {
    actor_.collision_type = ECollisionType::kMesh;
    actor_.bounds = {.min = {.x = -1.0F, .y = 0.0F, .z = -3.0F},
                     .max = {.x = 1.0F, .y = 4.0F, .z = 3.0F}};
    actor_.setOrientation({.y = std::numbers::pi_v<float> / 2.0F});
    actor_.updateOrientationMatrix();
    const std::optional<SActorRayHit> hit = cast({.x = -10.0F, .y = 2.0F}, {.x = 10.0F});
    ASSERT_TRUE(hit.has_value());
    EXPECT_NEAR(required(hit).along, 0.7F, 1e-5F);
    EXPECT_NEAR(required(hit).normal.x, -1.0F, 1e-5F);
    EXPECT_NEAR(required(hit).normal.z, 0.0F, 1e-5F);
}

TEST_F(CDemonActorRayTest, AnActorOfItsOwnShapeIsMetWhereItSays) {
    actor_.collision_type = ECollisionType::kCustom;
    actor_.custom_hit = SActorRayHit{.along = 0.25F, .normal = {.y = 1.0F}};
    const std::optional<SActorRayHit> hit = cast({.y = 9.0F}, {.y = -4.0F});
    ASSERT_TRUE(hit.has_value());
    EXPECT_EQ(required(hit).along, 0.25F);
    EXPECT_TRUE(isSameVector(required(hit).normal, {.y = 1.0F}));
    for (const float along : {-1.0F, 1.5F}) {
        actor_.custom_hit = SActorRayHit{.along = along};
        EXPECT_FALSE(cast({.y = 9.0F}, {.y = -4.0F}).has_value()) << along;
    }
}

TEST_F(CDemonActorRayTest, AnActorWithNoShapeOfItsOwnAskedForItIsFatal) {
    actor_.collision_type = ECollisionType::kCustom;
    EXPECT_THAT([this] { static_cast<void>(cast({.y = 9.0F}, {.y = -4.0F})); },
                ThrowsMessage<common::CFatalError>(StrEq(
                    "CDemonActor::customRayIntersect should not be called for this base class")));
}

// The box from z 0 to 10 is met first, then the body's triangle at z 4, on the child bone.
TEST_F(CDemonActorRayTest, AnActorsSkinnedModelIsMetExactlyUnlessSkipped) {
    givenFile("data\\RAY.SKL", raySkeletonFile());
    givenModel("ray.dfm", rayModelFile());
    CDeformableModelInstance model{models_};
    model.init("ray.dfm");
    model.preCache();
    actor_.collision_type = ECollisionType::kMesh;
    actor_.bounds = {.min = {}, .max = {.x = 10.0F, .y = 10.0F, .z = 10.0F}};
    actor_.collision.deformable_model = &model;
    const CVector3f way{.z = 20.0F};
    const std::optional<SActorRayHit> hit = cast({.x = 1.0F, .y = 1.0F, .z = -10.0F}, way);
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(required(hit).along, 0.7F);
    EXPECT_TRUE(isSameVector(required(hit).normal, {.z = -1.0F}));
    EXPECT_EQ(required(hit).part_index, 1);
    EXPECT_EQ(required(hit).bone_index, 1);
    EXPECT_FALSE(cast({.x = 3.0F, .y = 3.0F, .z = -10.0F}, way).has_value());
    const std::optional<SActorRayHit> box = cast({.x = 3.0F, .y = 3.0F, .z = -10.0F}, way, true);
    EXPECT_FLOAT_EQ(required(box).along, 0.5F);
    EXPECT_EQ(required(box).part_index, SActorRayHit::kNone);
}

// The box down to z 0 from 10 is met first, then the square at z 2.
TEST_F(CDemonActorRayTest, AnActorsKeyframedModelIsMetExactlyUnlessSkipped) {
    givenFile("models\\square.kfm", kSquareModel);
    CKeyFramedModelManager keyframed_models{dosio_, demon_renderer_};
    CKeyFramedModelInstance model{keyframed_models};
    model.setModelName("square.kfm");
    static_cast<void>(model.preCache());
    actor_.collision_type = ECollisionType::kMesh;
    actor_.bounds = {.min = {}, .max = {.x = 10.0F, .y = 10.0F, .z = 10.0F}};
    actor_.collision.keyframed_model = &model;
    const CVector3f way{.z = -20.0F};
    const std::optional<SActorRayHit> hit = cast({.x = 1.0F, .y = 1.0F, .z = 12.0F}, way);
    ASSERT_TRUE(hit.has_value());
    EXPECT_FLOAT_EQ(required(hit).along, 0.5F);
    EXPECT_TRUE(isSameVector(required(hit).normal, {.z = 1.0F}));
    EXPECT_EQ(required(hit).part_index, SActorRayHit::kNone);
    EXPECT_FALSE(cast({.x = 6.0F, .y = 6.0F, .z = 12.0F}, way).has_value());
    EXPECT_FLOAT_EQ(required(cast({.x = 6.0F, .y = 6.0F, .z = 12.0F}, way, true)).along, 0.1F);
}

} // namespace
} // namespace nocturne::core
