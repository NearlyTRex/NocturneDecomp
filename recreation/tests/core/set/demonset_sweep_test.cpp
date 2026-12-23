#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/dcamera/demoncamera.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/dtrace/demonraytrace.h"
#include "core/dtrace/dtrace.h"
#include "core/set/demonset.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/raymodel.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/testactor.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <optional>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

using common::CVector3f;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

constexpr float kNothingMet = SIntersectXZCylinder::kNothingMet;

// A wall across x 5 in the first cube, from z 2 to 22, facing along x as a sweep meets a wall's
// back face.
SGeoCube wallCube() {
    SGeoCube cube;
    cube.vertex_count = 3;
    cube.vertices = {
        {.x = 5, .y = -5, .z = 2}, {.x = 5, .y = -5, .z = 22}, {.x = 5, .y = 15, .z = 12}};
    cube.triangle_count = 1;
    cube.triangles = {{.indices = {0, 1, 2},
                       .normal = {.x = 1, .y = 0, .z = 0},
                       .plane_distance = 5.0F,
                       .dominant_axis = 0}};
    return cube;
}

// An actor met as its type says: a cylinder of radius 1 from its foot to 4 up, exactly by the
// model given, or as its own shape, which meets the sweep where the test says.
class CSweptActor : public CTestActor {
public:
    explicit CSweptActor(ECollisionType type) : CTestActor(kTestBaseType) {
        collision_type = type;
    }

    ECollisionType getCollisionType(SCollisionInfo *collision_info) override {
        collision_info->cylinder_radius = 1.0F;
        collision_info->cylinder_bottom_y = 0.0F;
        collision_info->cylinder_top_y = 4.0F;
        collision_info->keyframed_model = exact_model;
        return collision_type;
    }

    void customIntersectCylinderXZ(SIntersectXZCylinder *cylinder) override {
        custom_asked = *cylinder;
        if (custom_met) {
            cylinder->closest_t = *custom_met;
            cylinder->push_normal = {.z = 1.0F};
        }
    }

    CKeyFramedModelInstance *exact_model = nullptr;
    std::optional<float> custom_met;
    std::optional<SIntersectXZCylinder> custom_asked;
};

// A set over a grid of two cubes along x, the first walled, the second empty, among actors
// standing in the second.
class CDemonSetSweepTest : public CSetFileFixture {
protected:
    CDemonSetSweepTest() {
        givenFile("data\\set.geo", geoFile(4, {.x = 2, .y = 1, .z = 1}, {wallCube(), {}}));
        EXPECT_TRUE(set_parts_.raytrace.loadAndSyncWithGeoFile("set.geo"));
    }

    // The actors, unturned, at the places given, among the set's.
    void place(const std::vector<std::pair<CTestActor *, CVector3f>> &actors) {
        std::vector<CDemonActor *> list;
        for (const auto &[actor, at] : actors) {
            actor->setLocation({.position = at});
            actor->updateOrientationMatrix();
            list.push_back(actor);
        }
        set_.setActors(std::move(list));
        set_.buildCollidableActorList();
    }

    // From the start, swept along the way, of radius 1 from 1 up to 3 unless given.
    float sweep(float x, float z, float dir_x, float dir_z, float radius = 1.0F,
                float bottom = 1.0F, float top = 3.0F) {
        return set_.testCylinderCollision(x, z, dir_x, dir_z, radius, bottom, top);
    }

    void expectPushedBack(const CVector3f &normal) const {
        EXPECT_NEAR(set_.getCollisionNormal().x, normal.x, 1e-5F);
        EXPECT_NEAR(set_.getCollisionNormal().y, normal.y, 1e-5F);
        EXPECT_NEAR(set_.getCollisionNormal().z, normal.z, 1e-5F);
    }
};

// The wall is met where the cylinder's rim reaches it, 3 along a sweep of 10; the push back is of
// length 1, the ground of the body's type, and no actor met.
TEST_F(CDemonSetSweepTest, TheGeometryIsMetWhereTheRimReachesIt) {
    EXPECT_FLOAT_EQ(sweep(1.0F, 12.0F, 10.0F, 0.0F), 0.3F);
    expectPushedBack({.x = -1.0F});
    EXPECT_EQ(set_.getCollisionGroundType(), 1);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// A cylinder that doesn't move meets nothing, and the push back is left as it was.
TEST_F(CDemonSetSweepTest, ACylinderThatDoesntMoveMeetsNothing) {
    EXPECT_FLOAT_EQ(sweep(1.0F, 12.0F, 10.0F, 0.0F), 0.3F);
    EXPECT_EQ(sweep(4.5F, 12.0F, 0.0F, 0.0F), kNothingMet);
    expectPushedBack({.x = -1.0F});
}

// A box from x 10 to 18 is met by its face at 10, 1 along a sweep of 5 from 8.
TEST_F(CDemonSetSweepTest, AMeshActorIsMetByItsBoxesFaces) {
    CSweptActor box(ECollisionType::kMesh);
    place({{&box, {.x = 14.0F, .z = 12.0F}}});
    EXPECT_FLOAT_EQ(sweep(8.0F, 12.0F, 5.0F, 0.0F), 0.2F);
    EXPECT_EQ(set_.getCollisionActor(), &box);
    expectPushedBack({.x = -1.0F});
}

// An actor is asked what it is met as by the ray the set was told of.
TEST_F(CDemonSetSweepTest, AnActorIsAskedForTheSetsRayType) {
    CTestActor asked(kTestBaseType);
    place({{&asked, {.x = 14.0F, .z = 12.0F}}});
    set_.setRayType(ERayType::kSight);
    EXPECT_EQ(sweep(8.0F, 12.0F, 5.0F, 0.0F), kNothingMet);
    EXPECT_EQ(asked.asked_ray_type, ERayType::kSight);
}

// Its box in reach of the sweep, but swept away from, it isn't met.
TEST_F(CDemonSetSweepTest, AMeshActorSweptAwayFromIsNotMet) {
    CSweptActor box(ECollisionType::kMesh);
    place({{&box, {.x = 14.0F, .z = 12.0F}}});
    EXPECT_EQ(sweep(8.5F, 12.0F, -1.0F, 0.0F, 1.6F), kNothingMet);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// One ignored, one of no collision, one out of the sweep's reach, and all while rays pass through
// actors, aren't met.
TEST_F(CDemonSetSweepTest, ActorsPassedByAreNotMet) {
    CSweptActor ignored(ECollisionType::kMesh);
    CSweptActor nothing(ECollisionType::kNone);
    CSweptActor far(ECollisionType::kMesh);
    place({{&ignored, {.x = 14.0F, .z = 12.0F}},
           {&nothing, {.x = 14.0F, .z = 12.0F}},
           {&far, {.x = 14.0F, .z = 2.0F}}});
    set_.ignore(&ignored);
    EXPECT_EQ(sweep(8.0F, 20.0F, 5.0F, -0.5F), kNothingMet);
    set_.init();
    set_.disableIgnore();
    EXPECT_EQ(sweep(8.0F, 12.0F, 5.0F, 0.0F), kNothingMet);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// The cylinders first touch with their middles 2 apart: 3 along a sweep of 10 from 9 toward one
// at 14, and halfway along one of 10 from z 2 toward one at z 14.
TEST_F(CDemonSetSweepTest, ACylinderActorIsMetWhereTheCylindersFirstTouch) {
    CSweptActor cylinder(ECollisionType::kCylinder);
    place({{&cylinder, {.x = 14.0F, .z = 12.0F}}});
    EXPECT_FLOAT_EQ(sweep(9.0F, 12.0F, 10.0F, 0.0F), 0.3F);
    EXPECT_EQ(set_.getCollisionActor(), &cylinder);
    expectPushedBack({.x = -1.0F});
    EXPECT_FLOAT_EQ(sweep(14.0F, 0.0F, 0.0F, 10.0F), 1.0F);
    EXPECT_FLOAT_EQ(sweep(14.0F, 2.0F, 0.0F, 10.0F), 0.8F);
    expectPushedBack({.z = -1.0F});
}

// A cylinder already within it is pushed straight out by how far within it is, at least a
// little; one at its middle has no way out.
TEST_F(CDemonSetSweepTest, ACylinderWithinACylinderActorIsPushedOut) {
    CSweptActor cylinder(ECollisionType::kCylinder);
    place({{&cylinder, {.x = 14.0F, .z = 12.0F}}});
    EXPECT_FLOAT_EQ(sweep(13.5F, 12.0F, 1.0F, 0.0F), -1.5F);
    EXPECT_EQ(set_.getCollisionActor(), &cylinder);
    expectPushedBack({.x = -1.0F});
    EXPECT_FLOAT_EQ(sweep(14.0F, 12.0F, 1.0F, 0.0F), -2.0F);
    expectPushedBack({});
    EXPECT_FLOAT_EQ(sweep(12.0F, 12.0F, 1.0F, 0.0F, 1.0F + 1e-4F), -0.001F);
}

// Of two it is within, the one it is further within pushes it out.
TEST_F(CDemonSetSweepTest, TheCylinderActorItIsFurthestWithinPushesItOut) {
    CSweptActor deep(ECollisionType::kCylinder);
    CSweptActor shallow(ECollisionType::kCylinder);
    place({{&deep, {.x = 14.0F, .z = 12.0F}}, {&shallow, {.x = 15.5F, .z = 12.0F}}});
    EXPECT_FLOAT_EQ(sweep(14.0F, 12.0F, 1.0F, 0.0F), -2.0F);
    EXPECT_EQ(set_.getCollisionActor(), &deep);
}

// Below its foot or above its top, behind the sweep, passed to the side, or met only past the
// sweep's end, a cylinder actor isn't met.
TEST_F(CDemonSetSweepTest, ACylinderActorOutOfTheSweepsWayIsNotMet) {
    CSweptActor cylinder(ECollisionType::kCylinder);
    place({{&cylinder, {.x = 14.0F, .z = 12.0F}}});
    EXPECT_EQ(sweep(9.0F, 12.0F, 10.0F, 0.0F, 1.0F, 4.0F, 6.0F), kNothingMet);
    EXPECT_EQ(sweep(9.0F, 12.0F, 10.0F, 0.0F, 1.0F, -2.0F, 0.0F), kNothingMet);
    place({{&cylinder, {.x = 14.0F, .z = 10.0F}}});
    EXPECT_EQ(sweep(12.0F, 12.0F, 0.0F, 5.0F, 1.5F), kNothingMet);
    place({{&cylinder, {.x = 13.5F, .z = 5.5F}}});
    EXPECT_EQ(sweep(9.0F, 4.0F, 5.0F, 5.0F, 0.5F), kNothingMet);
    place({{&cylinder, {.x = 13.338F, .z = 13.5F}}});
    EXPECT_EQ(sweep(9.0F, 12.0F, 3.0F, 0.0F), kNothingMet);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// Just short of touching, where the circles first touch rounds to just behind the sweep's start.
TEST_F(CDemonSetSweepTest, ACylinderActorMetBehindTheStartIsNotMet) {
    CSweptActor cylinder(ECollisionType::kCylinder);
    place({{&cylinder, {.x = 10.249332427978516F, .z = 9.966973304748535F}}});
    EXPECT_EQ(sweep(9.196335792541504F, 8.898704528808594F, 1.9899513721466064F,
                    -1.0947109460830688F, 0.5F),
              kNothingMet);
}

// Met nearer by the wall first, a cylinder actor behind it isn't met.
TEST_F(CDemonSetSweepTest, ACylinderActorBehindWhatWasMetIsNotMet) {
    CSweptActor cylinder(ECollisionType::kCylinder);
    place({{&cylinder, {.x = 9.0F, .z = 12.0F}}});
    EXPECT_FLOAT_EQ(sweep(1.0F, 12.0F, 10.0F, 0.0F), 0.3F);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// An actor of its own shape is asked in its own frame, from its foot, and its push back turned
// into the world's.
TEST_F(CDemonSetSweepTest, AnActorOfItsOwnShapeIsMetWhereItSays) {
    CSweptActor custom(ECollisionType::kCustom);
    custom.custom_met = 0.25F;
    place({{&custom, {.x = 14.0F, .y = 1.0F, .z = 12.0F}}});
    EXPECT_FLOAT_EQ(sweep(10.0F, 10.0F, 2.0F, 0.0F), 0.25F);
    ASSERT_TRUE(custom.custom_asked.has_value());
    EXPECT_FLOAT_EQ(custom.custom_asked->center_x, -4.0F);
    EXPECT_FLOAT_EQ(custom.custom_asked->center_z, -2.0F);
    EXPECT_FLOAT_EQ(custom.custom_asked->dir_x, 2.0F);
    EXPECT_FLOAT_EQ(custom.custom_asked->bottom_y, 0.0F);
    EXPECT_FLOAT_EQ(custom.custom_asked->top_y, 2.0F);
    EXPECT_EQ(custom.custom_asked->closest_t, kNothingMet);
    EXPECT_EQ(set_.getCollisionActor(), &custom);
    expectPushedBack({.z = 1.0F});
}

TEST_F(CDemonSetSweepTest, AnActorOfItsOwnShapeThatSaysNothingIsNotMet) {
    CSweptActor custom(ECollisionType::kCustom);
    place({{&custom, {.x = 14.0F, .z = 12.0F}}});
    EXPECT_EQ(sweep(10.0F, 10.0F, 2.0F, 0.0F), kNothingMet);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// The actors' footsteps are heard from the scene's camera.
TEST_F(CDemonSetSweepTest, TheCameraIsWhereTheSceneCameraIs) {
    set_parts_.camera->setPosition({.x = 1.0F, .y = 2.0F, .z = 3.0F});
    EXPECT_THAT(set_.getCameraPosition(), ::testing::FieldsAre(1.0F, 2.0F, 3.0F));
}

// An actor met exactly, by a model whose square is at z 2 from its foot.
class CDemonSetExactSweepTest : public CDemonSetSweepTest {
protected:
    void useModel(const std::string &contents) {
        givenFile("models\\square.kfm", contents);
        set_parts_.classes.getKeyFramedModel().load("square.kfm");
        model_.setModelName("square.kfm");
        static_cast<void>(model_.preCache());
        actor_.exact_model = &model_;
        place({{&actor_, {.x = 12.0F, .z = 4.0F}}});
    }

    CSweptActor actor_{ECollisionType::kMesh};
    CKeyFramedModelInstance model_{set_parts_.classes.getKeyFramedModels()};
};

// The square, at z 6 in the world, is met 1 along a sweep of 10 from z 9 toward it.
TEST_F(CDemonSetExactSweepTest, AnActorWithExactCollisionIsMetByItsModel) {
    useModel(kSquareModel);
    EXPECT_FLOAT_EQ(sweep(14.0F, 9.0F, 0.0F, -10.0F), 0.2F);
    EXPECT_EQ(set_.getCollisionActor(), &actor_);
    expectPushedBack({.z = 1.0F});
}

TEST_F(CDemonSetExactSweepTest, BesideAnActorsModelNothingIsMet) {
    useModel(kSquareModel);
    EXPECT_EQ(sweep(10.0F, 9.0F, 0.0F, -10.0F, 0.5F), kNothingMet);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

TEST_F(CDemonSetExactSweepTest, AnActorMetExactlyByAModelWithoutTrianglesIsFatal) {
    useModel(
        "/\n5\n;\n3,1,0,0,1\n;\n0\n;\n0,0,0\n1024,0,0\n0,0,1024\n;\n0,3, 0,0,0, 1,0,0, 2,0,0\n");
    EXPECT_THAT([this] { static_cast<void>(sweep(14.0F, 9.0F, 0.0F, -10.0F)); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("info.keyFramedModelInstancePtr != NULL, but square.kfm doesn't have "
                          "exact collision")));
}

} // namespace
} // namespace nocturne::core
