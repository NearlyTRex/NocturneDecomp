#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/actor/groundtype.h"
#include "core/charactr/character.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/dtrace/demonraytrace.h"
#include "core/set/demonset.h"
#include "core/spike/spike.h"
#include "tests/mocks/core/geofile.h"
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

// A class of character, so passed by with the characters.
inline constexpr CDemonActorType kCharacterLikeType =
    makeActorType("CCharacterLike", &CCharacter::kType, nullptr, 1);

// A floor at y 0 under the first cube, from the origin 8 along x and 24 along z, its ground type
// unset.
SGeoCube unsetFloorCube() {
    SGeoCube cube;
    cube.vertex_count = 3;
    cube.vertices = {{.x = 0, .y = 0, .z = 0}, {.x = 8, .y = 0, .z = 0}, {.x = 0, .y = 0, .z = 24}};
    cube.triangle_count = 1;
    cube.triangles = {{.indices = {0, 1, 2},
                       .normal = {.x = 0, .y = -1, .z = 0},
                       .plane_distance = 0.0F,
                       .dominant_axis = 1,
                       .ground_type = 0}};
    return cube;
}

// A triangle level at y 0, from the origin 4 along x and 4 along z, wound both ways.
constexpr const char *kLevelFloorModel = "/\n5\n;\n3,2,0,0,1\n;\n1\n;\n0,0,0\n1024,0,0\n0,0,1024\n"
                                         ";\n0,3, 0,0,0, 1,0,0, 2,0,0\n0,3, 0,0,0, 2,0,0, 1,0,0\n";

// An actor on wood, met exactly by the model given, or else as its type says, which may find its
// own floor.
class CFloorActor : public CTestActor {
public:
    CFloorActor() : CTestActor(kTestBaseType) {
        collision_type = ECollisionType::kMesh;
    }

    ECollisionType getCollisionType(SCollisionInfo *collision_info) override {
        collision_info->keyframed_model = exact_model;
        return collision_type;
    }

    EGroundType getGroundType() override {
        return EGroundType::kWood;
    }

    int customGetFloorHeight(CVector3f *position, float /*search_radius*/,
                             float *out_floor_height) override {
        custom_asked_at = *position;
        if (!custom_floor) {
            return 0;
        }
        *out_floor_height = *custom_floor;
        return 1;
    }

    CKeyFramedModelInstance *exact_model = nullptr;
    std::optional<float> custom_floor;
    std::optional<CVector3f> custom_asked_at;
};

// A set over a grid of two cubes along x, the first floored at y 0, the second empty, among
// actors standing in the second.
class CDemonSetGroundTest : public CSetFileFixture {
protected:
    CDemonSetGroundTest() {
        givenFile("data\\set.geo", geoFile(4, {.x = 2, .y = 1, .z = 1}, {unsetFloorCube(), {}}));
        EXPECT_TRUE(set_parts_.raytrace.loadAndSyncWithGeoFile("set.geo"));
    }

    void givenActors(std::vector<CDemonActor *> actors) {
        set_.setActors(std::move(actors));
        set_.buildCollidableActorList();
    }

    // The actor, its eight-unit box on its feet, at the place given, unturned, among the set's.
    void place(CTestActor &actor, const CVector3f &at) {
        actor.setLocation({.position = at});
        actor.updateOrientationMatrix();
        givenActors({&actor});
    }

    // Over the second cube, ten below which nothing stands: -1.
    [[nodiscard]] float overTheEmptyCube(float y = 9.0F) {
        return set_.processCollisionTypes({.x = 12.0F, .y = y, .z = 4.0F}, 0.5F);
    }

    void expectNoActorMet() const {
        EXPECT_EQ(set_.getCollisionActor(), nullptr);
        EXPECT_TRUE(set_.getCollisionNormal().equals({.x = 0, .y = 1, .z = 0}));
    }

    CFloorActor floor_actor_;
};

TEST_F(CDemonSetGroundTest, TheGroundUnderACylinderIsTheGeometrysWithTheSetsTypeForAnUnsetOne) {
    EXPECT_EQ(set_.processCollisionTypes({.x = 2, .y = 1, .z = 4}, 0.5F), 0.0F);
    EXPECT_EQ(set_.getCollisionGroundType(), set_.getDefaultGroundType());
    expectNoActorMet();
}

TEST_F(CDemonSetGroundTest, WithNoRadiusTheGroundIsFoundStraightDown) {
    EXPECT_FLOAT_EQ(set_.processCollisionTypes({.x = 2, .y = 1, .z = 4}, 0.0F), 0.0F);
    EXPECT_EQ(set_.getCollisionGroundType(), set_.getDefaultGroundType());
}

TEST_F(CDemonSetGroundTest, WhereTheGeometryHasNoFloorTheGroundIsTenBelowItsSearch) {
    EXPECT_EQ(overTheEmptyCube(), -1.0F);
    EXPECT_EQ(set_.getCollisionGroundType(), 1);
    expectNoActorMet();
}

// Its box's top, 8 up, is stood on, facing up.
TEST_F(CDemonSetGroundTest, AnActorMetAsItsBoxIsStoodOnOfItsGroundType) {
    place(floor_actor_, {.x = 12, .y = 0, .z = 4});
    EXPECT_EQ(overTheEmptyCube(), 8.0F);
    EXPECT_EQ(set_.getCollisionActor(), &floor_actor_);
    EXPECT_TRUE(set_.getCollisionNormal().equals({.x = 0, .y = 1, .z = 0}));
    EXPECT_EQ(set_.getCollisionGroundType(), static_cast<int>(EGroundType::kWood));
}

// From 2 above the point, 7, its box's top at 8 is above the cylinder.
TEST_F(CDemonSetGroundTest, AnActorWhoseBoxRisesAboveTheCylinderIsNotStoodOn) {
    place(floor_actor_, {.x = 12, .y = 0, .z = 4});
    EXPECT_EQ(overTheEmptyCube(5.0F), -5.0F);
    expectNoActorMet();
}

TEST_F(CDemonSetGroundTest, AnActorOutOfTheSearchsReachIsPassedBy) {
    place(floor_actor_, {.x = 12, .y = -20, .z = 4});
    EXPECT_EQ(overTheEmptyCube(), -1.0F);
    expectNoActorMet();
}

TEST_F(CDemonSetGroundTest, AnActorMetAsNothingOrAsACylinderIsNotStoodOn) {
    floor_actor_.collision_type = ECollisionType::kNone;
    place(floor_actor_, {.x = 12, .y = 0, .z = 4});
    EXPECT_EQ(overTheEmptyCube(), -1.0F);
    // The cylinder's box is the point it stands at, on the search's line.
    floor_actor_.collision_type = ECollisionType::kCylinder;
    place(floor_actor_, {.x = 12.5F, .y = 5, .z = 4.5F});
    EXPECT_EQ(overTheEmptyCube(), -1.0F);
    expectNoActorMet();
}

TEST_F(CDemonSetGroundTest, ASpikeIsPassedBy) {
    CTestActor spike(CSpike::kType);
    spike.collision_type = ECollisionType::kMesh;
    place(spike, {.x = 12, .y = 0, .z = 4});
    EXPECT_EQ(overTheEmptyCube(), -1.0F);
}

TEST_F(CDemonSetGroundTest, AnIgnoredActorIsPassedBy) {
    place(floor_actor_, {.x = 12, .y = 0, .z = 4});
    set_.ignore(nullptr);
    set_.ignore(&floor_actor_);
    EXPECT_EQ(overTheEmptyCube(), -1.0F);
}

// The character's box tops out at 8, the other actor's at 6.
TEST_F(CDemonSetGroundTest, WithCollisionEnabledCharactersArePassedBy) {
    CTestActor character(kCharacterLikeType);
    character.collision_type = ECollisionType::kMesh;
    character.setLocation({.position = {.x = 12, .y = 0, .z = 4}});
    character.updateOrientationMatrix();
    floor_actor_.setLocation({.position = {.x = 12, .y = -2, .z = 4}});
    floor_actor_.updateOrientationMatrix();
    givenActors({&character, &floor_actor_});
    EXPECT_EQ(overTheEmptyCube(), 8.0F);
    EXPECT_EQ(set_.getCollisionActor(), &character);
    set_.enableCollision();
    EXPECT_EQ(overTheEmptyCube(), 6.0F);
    EXPECT_EQ(set_.getCollisionActor(), &floor_actor_);
}

// Once rays pass through actors, none can be ignored, so no list fills.
TEST_F(CDemonSetGroundTest, WhileRaysPassThroughActorsOnlyTheGeometryIsStoodOn) {
    place(floor_actor_, {.x = 12, .y = 0, .z = 4});
    set_.disableIgnore();
    for (int i = 0; i < 11; ++i) {
        set_.ignore(&floor_actor_);
    }
    EXPECT_EQ(overTheEmptyCube(), -1.0F);
}

TEST_F(CDemonSetGroundTest, IgnoringAnEleventhActorIsFatal) {
    for (int i = 0; i < 10; ++i) {
        set_.ignore(&floor_actor_);
    }
    EXPECT_THAT(
        [this] { set_.ignore(&floor_actor_); },
        ThrowsMessage<common::CFatalError>(StrEq("CDemonSet::ignore - ignore list is full")));
}

// What was ignored and passed by before the push is so again after the pop.
TEST_F(CDemonSetGroundTest, PoppingTheRaytraceStatePutsBackThePushedOne) {
    place(floor_actor_, {.x = 12, .y = 0, .z = 4});
    set_.pushRaytraceState();
    set_.ignore(&floor_actor_);
    EXPECT_EQ(overTheEmptyCube(), -1.0F);
    set_.popRaytraceState();
    EXPECT_EQ(overTheEmptyCube(), 8.0F);
}

TEST_F(CDemonSetGroundTest, ASixthPushOrAPopOfNothingIsFatal) {
    EXPECT_THAT(
        [this] { set_.popRaytraceState(); },
        ThrowsMessage<common::CFatalError>(StrEq("CDemonSet::popRaytraceState - stack empty")));
    for (int i = 0; i < 5; ++i) {
        set_.pushRaytraceState();
    }
    EXPECT_THAT(
        [this] { set_.pushRaytraceState(); },
        ThrowsMessage<common::CFatalError>(StrEq("CDemonSet::pushRaytraceState - stack full")));
}

// The actor is met exactly by a model floored at its foot.
class CDemonSetExactGroundTest : public CDemonSetGroundTest {
protected:
    void useModel(const std::string &contents) {
        givenFile("models\\floor.kfm", contents);
        set_parts_.classes.getKeyFramedModel().load("floor.kfm");
        model_.setModelName("floor.kfm");
        static_cast<void>(model_.preCache());
        floor_actor_.exact_model = &model_;
        place(floor_actor_, {.x = 12, .y = 3, .z = 1});
    }

    CKeyFramedModelInstance model_{set_parts_.classes.getKeyFramedModels()};
};

TEST_F(CDemonSetExactGroundTest, AnActorWithExactCollisionIsStoodOnByItsModel) {
    useModel(kLevelFloorModel);
    EXPECT_EQ(set_.processCollisionTypes({.x = 13, .y = 5, .z = 2}, 0.25F), 3.0F);
    EXPECT_EQ(set_.getCollisionActor(), &floor_actor_);
    EXPECT_TRUE(set_.getCollisionNormal().equals({.x = 0, .y = 1, .z = 0}));
}

TEST_F(CDemonSetExactGroundTest, BesideAnActorsModelNothingIsStoodOn) {
    useModel(kLevelFloorModel);
    EXPECT_EQ(set_.processCollisionTypes({.x = 9, .y = 5, .z = 4}, 0.25F), -5.0F);
    expectNoActorMet();
}

// Skipping exact collision, its box's top, 8 above its foot at 3, is stood on.
TEST_F(CDemonSetExactGroundTest, SkippingExactCollisionTheActorIsMetAsItsBox) {
    useModel(kLevelFloorModel);
    set_.skipExactCollisions();
    EXPECT_EQ(set_.processCollisionTypes({.x = 13, .y = 12, .z = 2}, 0.25F), 11.0F);
}

TEST_F(CDemonSetExactGroundTest, AnActorMetExactlyByAModelWithoutTrianglesIsFatal) {
    useModel(
        "/\n5\n;\n3,1,0,0,1\n;\n0\n;\n0,0,0\n1024,0,0\n0,0,1024\n;\n0,3, 0,0,0, 1,0,0, 2,0,0\n");
    EXPECT_THAT(
        [this] { static_cast<void>(set_.processCollisionTypes({.x = 13, .y = 5, .z = 2}, 0.25F)); },
        ThrowsMessage<common::CFatalError>(StrEq(
            "info.keyFramedModelInstancePtr != NULL, but floor.kfm doesn't have exact collision")));
}

// Asked 2 above the search's point, from its foot.
TEST_F(CDemonSetGroundTest, AnActorOfItsOwnShapeIsStoodOnWhereItSays) {
    floor_actor_.collision_type = ECollisionType::kCustom;
    floor_actor_.custom_floor = 2.0F;
    place(floor_actor_, {.x = 12, .y = 3, .z = 1});
    EXPECT_EQ(set_.processCollisionTypes({.x = 13, .y = 5, .z = 2}, 0.25F), 5.0F);
    ASSERT_TRUE(floor_actor_.custom_asked_at.has_value());
    EXPECT_TRUE(floor_actor_.custom_asked_at->equals({.x = 1, .y = 4, .z = 1}));
    EXPECT_EQ(set_.getCollisionActor(), &floor_actor_);
    EXPECT_TRUE(set_.getCollisionNormal().equals({.x = 0, .y = 1, .z = 0}));
}

TEST_F(CDemonSetGroundTest, AnActorOfItsOwnShapeWithNoFloorThereIsNotStoodOn) {
    floor_actor_.collision_type = ECollisionType::kCustom;
    place(floor_actor_, {.x = 12, .y = 3, .z = 1});
    EXPECT_EQ(set_.processCollisionTypes({.x = 13, .y = 5, .z = 2}, 0.25F), -5.0F);
    expectNoActorMet();
}

TEST_F(CDemonSetGroundTest, NoActorIsProcessingOutsideTheActorsTurns) {
    EXPECT_EQ(set_.getProcessingActor(), nullptr);
}

} // namespace
} // namespace nocturne::core
