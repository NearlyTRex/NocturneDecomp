#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/actorrayhit.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/groundtype.h"
#include "core/set/demonset.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/deformablemodelmanager.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/raymodel.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/testactor.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using common::CVector3f;
using common::isSameVector;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

// What a ray that meets nothing gives.
constexpr float kNothingMet = 1.01F;
constexpr int kCeilingGround = 4;

// A ceiling at y = 5 over the second cube, from x 8 to 16, met by rays going up.
SGeoCube ceilingCube(int ground_type = kCeilingGround) {
    SGeoCube cube;
    cube.vertex_count = 3;
    cube.vertices = {
        {.x = 8, .y = 5, .z = 0}, {.x = 16, .y = 5, .z = 0}, {.x = 8, .y = 5, .z = 24}};
    cube.triangle_count = 1;
    cube.triangles = {{.indices = {0, 1, 2},
                       .normal = {.x = 0, .y = 1, .z = 0},
                       .plane_distance = -5.0F,
                       .dominant_axis = 1,
                       .ground_type = static_cast<std::uint8_t>(ground_type)}};
    return cube;
}

// A set over a grid of two cubes along x, the first empty, the second under the ceiling, among
// actors met by their box, eight each way, on its feet.
class CDemonSetRayTest : public CSetFileFixture {
protected:
    CDemonSetRayTest() {
        givenGeometry(ceilingCube());
        solid_.collision_type = ECollisionType::kMesh;
        second_.collision_type = ECollisionType::kMesh;
    }

    void givenGeometry(const SGeoCube &second) {
        givenFile("data\\ceiling.geo", geoFile(4, {.x = 2, .y = 1, .z = 1}, {{}, second}));
        EXPECT_TRUE(set_parts_.raytrace.loadAndSyncWithGeoFile("ceiling.geo"));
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

    // Up through the empty cube from y 2 to 12.
    [[nodiscard]] float castUp() {
        return set_.raycast(kFrom, kTo);
    }

    static constexpr CVector3f kFrom{.x = 4.0F, .y = 2.0F, .z = 4.0F};
    static constexpr CVector3f kTo{.x = 4.0F, .y = 12.0F, .z = 4.0F};
    static constexpr CVector3f kUnderCeiling{.x = 12.0F, .y = 2.0F, .z = 4.0F};

    CTestActor solid_{kTestBaseType};
    CTestActor second_{kTestBaseType};
    CTestActor passable_{kTestBaseType};
};

// The height is where the ray from a unit below meets the ceiling, or 1.01 of the way to 150
// above when nothing is over the point.
TEST_F(CDemonSetRayTest, AHeightIsTheCeilingOverThePoint) {
    EXPECT_FLOAT_EQ(set_.rayVoxelHeightQuery(kUnderCeiling), 5.0F);
    EXPECT_EQ(set_.getCollisionGroundType(), kCeilingGround);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
    EXPECT_FLOAT_EQ(set_.rayVoxelHeightQuery(kFrom), 1.0F + (151.0F * kNothingMet));
}

TEST_F(CDemonSetRayTest, AnUnsetCeilingIsOfTheSetsGround) {
    givenGeometry(ceilingCube(0));
    EXPECT_FLOAT_EQ(set_.rayVoxelHeightQuery(kUnderCeiling), 5.0F);
    EXPECT_EQ(set_.getCollisionGroundType(), set_.getDefaultGroundType());
}

// An actor whose collision type is none is passed over.
TEST_F(CDemonSetRayTest, AHeightIsAnActorsUnderTheCeiling) {
    place({{&passable_, {.x = 12.0F, .y = 3.0F, .z = 4.0F}}});
    EXPECT_FLOAT_EQ(set_.rayVoxelHeightQuery(kUnderCeiling), 5.0F);
    place({{&passable_, {.x = 12.0F, .y = 3.0F, .z = 4.0F}},
           {&solid_, {.x = 12.0F, .y = 3.0F, .z = 4.0F}}});
    EXPECT_NEAR(set_.rayVoxelHeightQuery(kUnderCeiling), 3.0F, 1e-4F);
    EXPECT_EQ(set_.getCollisionActor(), &solid_);
}

// Rays pass through the actors once told to, until the next init.
TEST_F(CDemonSetRayTest, RaysPassThroughActorsUntilInit) {
    place({{&solid_, {.x = 4.0F, .y = 6.0F, .z = 4.0F}}});
    set_.disableIgnore();
    EXPECT_FLOAT_EQ(castUp(), kNothingMet);
    EXPECT_FALSE(set_.testLineOcclusion(kFrom, kTo));
    set_.init();
    EXPECT_FLOAT_EQ(castUp(), 0.4F);
}

TEST_F(CDemonSetRayTest, RaysPassThroughAnIgnoredActor) {
    place({{&solid_, {.x = 4.0F, .y = 6.0F, .z = 4.0F}}});
    set_.ignore(&solid_);
    EXPECT_FLOAT_EQ(castUp(), kNothingMet);
}

// A ceiling met at the ray's very start leaves nothing of the ray for an actor to stand in.
TEST_F(CDemonSetRayTest, ACeilingAtTheRaysStartLeavesNoRayForActors) {
    place({{&solid_, {.x = 12.0F, .y = 5.5F, .z = 4.0F}}});
    EXPECT_FLOAT_EQ(set_.rayVoxelHeightQuery({.x = 12, .y = 6, .z = 4}), 5.0F);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// The second cube's voxel 10 along x and 5 up is solid; actors aren't asked.
TEST_F(CDemonSetRayTest, ASolidVoxelStandsBetweenPointsItSeparates) {
    place({{&solid_, {.x = 4.0F, .y = 6.0F, .z = 4.0F}}});
    EXPECT_TRUE(set_.testVoxelRaycast({.x = 9.5F, .y = 11.0F, .z = 1.5F},
                                      {.x = 11.5F, .y = 11.0F, .z = 1.5F}));
    EXPECT_FALSE(set_.testVoxelRaycast(kFrom, kTo));
}

TEST_F(CDemonSetRayTest, TheGeometryOrAnActorStandsBetweenPointsItSeparates) {
    EXPECT_TRUE(set_.testLineOcclusion(kUnderCeiling, {.x = 12, .y = 7, .z = 4}));
    EXPECT_FALSE(set_.testLineOcclusion(kFrom, kTo));
    place({{&solid_, {.x = 4.0F, .y = 6.0F, .z = 4.0F}}});
    EXPECT_TRUE(set_.testLineOcclusion(kFrom, kTo));
    place({{&solid_, {.x = 4.0F, .y = 13.0F, .z = 4.0F}}});
    EXPECT_FALSE(set_.testLineOcclusion(kFrom, kTo));
}

// Starting in an actor's shape, a line isn't blocked by it.
TEST_F(CDemonSetRayTest, AnActorTheLineStartsWithinDoesntBlockIt) {
    place({{&solid_, {.x = 4.0F, .y = 0.0F, .z = 4.0F}}});
    EXPECT_FALSE(set_.testLineOcclusion(kFrom, kTo));
    EXPECT_FLOAT_EQ(castUp(), kNothingMet);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// The ceiling is at 0.3 of the ray.
TEST_F(CDemonSetRayTest, ARayMeetsTheGeometryAndKeepsWhere) {
    const CVector3f above{.x = 12.0F, .y = 12.0F, .z = 4.0F};
    EXPECT_FLOAT_EQ(set_.raycast(kUnderCeiling, above), 0.3F);
    EXPECT_TRUE(set_.getImpactPosition().equals({.x = 12.0F, .y = 5.0F, .z = 4.0F}));
    EXPECT_TRUE(isSameVector(set_.getRayOrigin(), kUnderCeiling));
    EXPECT_TRUE(isSameVector(set_.getRayTarget(), above));
    EXPECT_EQ(set_.getCollisionGroundType(), kCeilingGround);
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

TEST_F(CDemonSetRayTest, ARayMeetsAnActorAndKeepsHow) {
    place({{&solid_, {.x = 4.0F, .y = 6.0F, .z = 4.0F}}});
    EXPECT_FLOAT_EQ(castUp(), 0.4F);
    EXPECT_TRUE(set_.getImpactPosition().equals({.x = 4.0F, .y = 6.0F, .z = 4.0F}));
    EXPECT_EQ(set_.getCollisionActor(), &solid_);
    EXPECT_TRUE(isSameVector(set_.getCollisionNormal(), {.y = -1.0F}));
    EXPECT_EQ(set_.getCollisionGroundType(), static_cast<int>(EGroundType::kDefault));
    EXPECT_EQ(set_.getCollisionPart(), SActorRayHit::kNone);
    EXPECT_EQ(set_.getCollisionBone(), SActorRayHit::kNone);
}

// Its ends are kept; where the last ray met something is too.
TEST_F(CDemonSetRayTest, ARayThatMeetsNothingLeavesTheImpact) {
    place({{&solid_, {.x = 4.0F, .y = 6.0F, .z = 4.0F}}});
    EXPECT_FLOAT_EQ(castUp(), 0.4F);
    const CVector3f down{.x = 4.0F, .y = -8.0F, .z = 4.0F};
    EXPECT_FLOAT_EQ(set_.raycast(kFrom, down), kNothingMet);
    EXPECT_TRUE(set_.getImpactPosition().equals({.x = 4.0F, .y = 6.0F, .z = 4.0F}));
    EXPECT_TRUE(isSameVector(set_.getRayTarget(), down));
    EXPECT_EQ(set_.getCollisionActor(), nullptr);
}

// Whichever comes first in the set.
TEST_F(CDemonSetRayTest, OfTwoActorsTheNearerIsMet) {
    const CVector3f near{.x = 4.0F, .y = 4.0F, .z = 4.0F};
    const CVector3f far{.x = 4.0F, .y = 7.0F, .z = 4.0F};
    place({{&solid_, near}, {&second_, far}});
    EXPECT_FLOAT_EQ(castUp(), 0.2F);
    EXPECT_EQ(set_.getCollisionActor(), &solid_);
    place({{&second_, far}, {&solid_, near}});
    EXPECT_NEAR(castUp(), 0.2F, 1e-6F);
    EXPECT_EQ(set_.getCollisionActor(), &solid_);
}

// The second is met at the end of the ray the first shortened, no nearer than it.
TEST_F(CDemonSetRayTest, OfTwoActorsMetTogetherTheFirstIsKept) {
    solid_.collision_type = ECollisionType::kCustom;
    solid_.custom_hit = SActorRayHit{.along = 0.5F};
    second_.collision_type = ECollisionType::kCustom;
    second_.custom_hit = SActorRayHit{.along = 1.0F};
    place({{&solid_, {.x = 4.0F, .z = 4.0F}}, {&second_, {.x = 4.0F, .z = 4.0F}}});
    EXPECT_EQ(castUp(), 0.5F);
    EXPECT_EQ(set_.getCollisionActor(), &solid_);
}

// init makes the rays a body's again, and a state put back brings its own type.
TEST_F(CDemonSetRayTest, TheActorsAreAskedWhatTheRayMeets) {
    place({{&passable_, {.x = 4.0F, .y = 6.0F, .z = 4.0F}}});
    set_.setRayType(ERayType::kShot);
    EXPECT_FLOAT_EQ(castUp(), kNothingMet);
    EXPECT_EQ(passable_.asked_ray_type, ERayType::kShot);
    set_.pushRaytraceState();
    set_.init();
    EXPECT_FLOAT_EQ(castUp(), kNothingMet);
    EXPECT_EQ(passable_.asked_ray_type, ERayType::kBody);
    set_.popRaytraceState();
    EXPECT_FLOAT_EQ(castUp(), kNothingMet);
    EXPECT_EQ(passable_.asked_ray_type, ERayType::kShot);
}

TEST_F(CDemonSetRayTest, ALaserIsntSetAsARayType) {
    EXPECT_THAT(
        [this] { set_.setRayType(ERayType::kLaser); },
        ThrowsMessage<common::CFatalError>(StrEq("CDemonSet::setRayType - use setRayTypeLaser")));
}

// The ray model stands 5 along z, its body's triangle 4 further, at half of the ray.
TEST_F(CDemonSetRayTest, AnActorsPartAndBoneAreKeptUntilTheNextRay) {
    givenFile("data\\RAY.SKL", raySkeletonFile());
    SDfmFile file = rayModelFile();
    // No textures, which the fixture's screen has no palettes for.
    file.counts = "3,1,0,2,2\n";
    file.textures = "";
    givenFile("models\\ray.dfm", file.text());
    CDeformableModelManager models{dosio_, demon_renderer_};
    CDeformableModelInstance model{models};
    model.init("ray.dfm");
    model.preCache();
    solid_.collision.deformable_model = &model;
    solid_.bounds = {.min = {}, .max = {.x = 5.0F, .y = 5.0F, .z = 10.0F}};
    place({{&solid_, {.x = 1.0F, .y = 1.0F, .z = 5.0F}}});
    const CVector3f from{.x = 2.0F, .y = 2.0F, .z = 1.0F};
    const CVector3f to{.x = 2.0F, .y = 2.0F, .z = 17.0F};
    EXPECT_FLOAT_EQ(set_.raycast(from, to), 0.5F);
    EXPECT_EQ(set_.getCollisionPart(), 1);
    EXPECT_EQ(set_.getCollisionBone(), 1);
    // Beside the triangle, only the box is met.
    EXPECT_FLOAT_EQ(
        set_.raycast({.x = 5.0F, .y = 5.0F, .z = 1.0F}, {.x = 5.0F, .y = 5.0F, .z = 17.0F}),
        kNothingMet);
    EXPECT_EQ(set_.getCollisionPart(), SActorRayHit::kNone);
    EXPECT_EQ(set_.getCollisionBone(), SActorRayHit::kNone);
    set_.skipExactCollisions();
    EXPECT_FLOAT_EQ(
        set_.raycast({.x = 5.0F, .y = 5.0F, .z = 1.0F}, {.x = 5.0F, .y = 5.0F, .z = 17.0F}), 0.25F);
}

} // namespace
} // namespace nocturne::core
