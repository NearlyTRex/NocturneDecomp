#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/cloth/cloth.h"
#include "core/cloth/cloth_functions.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "tests/mocks/core/clothfixture.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/mockkeyframedmodels.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <format>
#include <numbers>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::StrEq;
using ::testing::ThrowsMessage;

// The default model but for bone five, half a unit along z, so the root's farthest child is bone
// one, a unit up, and bone two's is bone three, 2 up; and a cloth of points around them, the
// first pinned.
class CClothModelTest : public CDeformableModelFixture {
protected:
    CClothModelTest() {
        ON_CALL(keyframed_models_, loadOwnedModel)
            .WillByDefault([](CKeyFramedModel &model, std::string_view name) { model.load(name); });
        givenFile("data\\TEST.SKL",
                  "// v\n3\n// counts\n6,1\n// bones\n\"root\",-1\n\"one\",0\n\"two\",1\n"
                  "\"three\",2\n\"four\",3\n\"five\",0\n// angles\n1,0,0,0\n1,0,0,0\n1,0,0,0\n"
                  "1,0,0,0\n1,0,0,0\n1,0,0,0\n// roots\n0,0,0\n// canceled\n0,0,0\n"
                  "// motion list version\n2\n// states\n1\nS\n// motions\n1\n// m\n"
                  "\"stand\",30,0,0,1\n// exit\n1,0,0\n// cmd\n1,0,0\n// back\n0,0\n"
                  "// transitions\n0\n// signals\n0\n// markers\n0\n// origins\n0,0,0\n0,0,0\n"
                  "0,0,0\n0,0,0\n0,0,0\n0,0,0\n");
        givenModel("test.dfm", {.origins = "0,0,0\n0,1,0\n0,0,0\n0,2,0\n0,1,1\n0,0,0.5\n"});
        std::string vertices;
        for (const int y : {64, 512, -256}) {
            for (const int z : {32, 128, 512, -256}) {
                vertices += std::format("0,{},{}\n", y, z);
            }
        }
        givenFile("models\\around.kfm",
                  std::format("/\n5\n;\n12,1,0,0,1\n;\n0\n;\n{};\n0,3, 0,0,0, 1,0,0, 4,0,0\n;\n",
                              vertices));
        model_.init("test.dfm");
        model_.preCache();
    }

    // Pinned at the point, the first unless given.
    void givenCloth(std::string_view bones, int pin = 0) {
        givenFile("models\\around.cth",
                  std::format("//\n3\n//\naround.kfm\n//\n0.1,32,0.9,0.1,0.5,0.5,0.1,0.1\n//\n1\n"
                              "//\n0\n//\n1\n//\n{}\n//\n{}",
                              pin, bones));
        cloth_.load("around.cth");
    }

    // Every bone turned all the way.
    static float wholly(int /*bone*/, int /*bone_index*/, float weight, int /*distance*/,
                        CDeformableModelInstance & /*model*/) {
        return weight;
    }

    // How far the point is inside the bone: from where it is in the bone's own frame to where the
    // bone would push it.
    [[nodiscard]] static float depthInside(const SClothBone &bone, const SClothVertex &point) {
        const common::CMatrix3x3f &m = bone.local_matrix;
        const common::CVector3f r = {.x = point.position.x - bone.position_offset.x,
                                     .y = point.position.y - bone.position_offset.y,
                                     .z = point.position.z - bone.position_offset.z};
        const common::CVector3f local = {
            .x = (r.x * m.m[0].x) + (r.y * m.m[1].x) + (r.z * m.m[2].x),
            .y = (r.x * m.m[0].y) + (r.y * m.m[1].y) + (r.z * m.m[2].y),
            .z = (r.x * m.m[0].z) + (r.y * m.m[1].z) + (r.z * m.m[2].z)};
        const std::optional<common::CVector3f> out = pushOutOfBone(bone, local);
        if (!out) {
            return 0.0F;
        }
        return std::hypot(out->x - local.x, out->y - local.y, out->z - local.z);
    }

    // How far a point may be left inside a bone: rounding.
    static constexpr float kHair = 1e-4F;

    // A quarter turn about y.
    static constexpr common::CQuaternion4f kQuarterTurn{.w = std::numbers::sqrt2_v<float> / 2.0F,
                                                        .y = std::numbers::sqrt2_v<float> / 2.0F};

    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    CDeformableModelInstance model_{models_};
    CCloth cloth_{dosio_, keyframed_models_};
};

// The pin takes the bones of the model's nearest vertex, its first, which follows the root alone.
TEST_F(CClothModelTest, ThePinsFollowTheNearestVertexsBonesAndTheBonesRunToTheirFarthestChild) {
    givenCloth("2\n\"root\",100,100, 0,0,0, 0,0,0, 0\n\"two\",0.001,0.001, 0,0,0, 0,0,0, 7\n");
    cloth_.setup({}, {}, &model_);
    const SClothVertex &pin = cloth_.getVertices()[0];
    EXPECT_EQ(pin.position.x, 0.5F);
    EXPECT_EQ(pin.position.y, 0.5F);
    EXPECT_EQ(pin.bone_influence_count, 1);
    EXPECT_EQ(pin.bone_index[0], 0);
    EXPECT_EQ(pin.bone_weights[0], 1.0F);
    EXPECT_EQ(pin.bone_positions[0].z, 0.125F);
    const SClothBone &root = cloth_.getCollideBones()[0];
    EXPECT_EQ(root.parent_bone_index, 0);
    EXPECT_EQ(root.child_distance, 1.0F);
    EXPECT_EQ(root.inv_radius1, 0.01F);
    EXPECT_EQ(cloth_.getCollideBones()[1].child_distance, 7.0F);
}

// The seventh point, at (0.5, 2.25, 2) with the bias, is nearest the first level's second vertex,
// and the second level has but one.
TEST_F(CClothModelTest, EachPinIsJoinedToTheNearestVertexAtEachLevel) {
    givenCloth("0\n", 6);
    cloth_.setup({}, {}, &model_);
    ASSERT_EQ(cloth_.getJoins().size(), 1U);
    EXPECT_THAT(cloth_.getJoins()[0].body_vertex, ::testing::ElementsAre(1, 0, 0, 0, 0));
}

// Set up on a body, the model's vertices are the points with its bias, in 24.8. Once it has come
// to rest, a whole step's time leaves none over, so the free points are drawn where they were
// before the step, a step behind; the pin is drawn where its bone has it.
TEST_F(CClothModelTest, TheModelsVerticesAreWhereThePointsAre) {
    givenCloth("0\n");
    const auto expectModelAtPoints = [this] {
        const std::span<const common::CVector3i> model_vertices =
            cloth_.getModel().getFrameVertices(0);
        ASSERT_EQ(model_vertices.size(), cloth_.getVertices().size());
        for (std::size_t i = 0; i < model_vertices.size(); ++i) {
            EXPECT_EQ(model_vertices[i], cloth_.getVertices()[i].position.toFixed8());
        }
    };
    cloth_.setup({}, {}, &model_);
    EXPECT_EQ(cloth_.getModel().getFrameVertices(0)[0],
              (common::CVector3i{.x = 128, .y = 128, .z = 32}));
    expectModelAtPoints();
    cloth_.process({}, {}, 0.0F, 9999.0F, &model_, {});
    std::vector<common::CVector3i> rested;
    for (const SClothVertex &point : cloth_.getVertices()) {
        rested.push_back(point.position.toFixed8());
    }
    cloth_.process({}, {}, CCloth::kStepTime, 9999.0F, &model_, {});
    const std::span<const common::CVector3i> after = cloth_.getModel().getFrameVertices(0);
    EXPECT_EQ(after[0], cloth_.getVertices()[0].position.toFixed8());
    EXPECT_THAT(after.subspan(1), ::testing::ElementsAreArray(std::span(rested).subspan(1)));
}

// The time left over past the last step puts the free points that far between where they were
// before it and where it left them; the pin is where its bone now has it, even with no step.
TEST_F(CClothModelTest, TheModelIsDrawnBetweenTheLastTwoSteps) {
    givenCloth("0\n");
    cloth_.setup({}, {}, &model_);
    cloth_.process({}, {}, CCloth::kStepTime, 9999.0F, &model_, {});
    const std::vector<SClothVertex> before(cloth_.getVertices().begin(),
                                           cloth_.getVertices().end());
    const auto expectModelBetween = [this, &before](float along) {
        const std::span<const common::CVector3i> model_vertices =
            cloth_.getModel().getFrameVertices(0);
        EXPECT_EQ(model_vertices[0], cloth_.getVertices()[0].position.toFixed8());
        for (std::size_t i = 1; i < model_vertices.size(); ++i) {
            const common::CVector3f &from = before[i].position;
            const common::CVector3f &to = cloth_.getVertices()[i].position;
            const common::CVector3f between = {.x = from.x + ((to.x - from.x) * along),
                                               .y = from.y + ((to.y - from.y) * along),
                                               .z = from.z + ((to.z - from.z) * along)};
            EXPECT_EQ(model_vertices[i], between.toFixed8()) << "point " << i;
        }
    };
    cloth_.process({}, {}, CCloth::kStepTime * 1.25F, 9999.0F, &model_, {});
    EXPECT_NE(cloth_.getVertices()[1].position.y, before[1].position.y);
    expectModelBetween(0.25F);
    const common::CVector3f pinned = cloth_.getVertices()[0].position;
    model_.blendBoneRotations(kQuarterTurn, 1.0F, 0, wholly);
    model_.computeBoneTransforms();
    cloth_.process({}, {}, CCloth::kStepTime * 0.5F, 9999.0F, &model_, {});
    EXPECT_NE(cloth_.getVertices()[0].position.toFixed8(), pinned.toFixed8());
    expectModelBetween(0.75F);
}

// Unseen over half a second on a body posed as it was, or its pin a quarter of a foot off, the
// cloth steps on when next drawn; with its pin feet off, it comes to rest.
TEST_F(CClothModelTest, AClothUnseenWhileTheBodyChangedPoseComesToRest) {
    constexpr float kUnseenFrame = 0.3F;
    // The point two feet up and two out along z, turned an eighth of a radian about the root:
    // a quarter of a foot.
    constexpr int kFarPoint = 6;
    constexpr float kSwayHalfAngle = 0.0625F;
    const common::CQuaternion4f sway{.w = std::cos(kSwayHalfAngle), .y = std::sin(kSwayHalfAngle)};
    givenCloth("0\n", kFarPoint);
    CCloth seen{dosio_, keyframed_models_};
    seen.load("around.cth");
    for (CCloth *cloth : {&cloth_, &seen}) {
        cloth->setup({}, {}, &model_);
        cloth->process({}, {}, 0.0F, 9999.0F, &model_, {});
    }
    const auto same = [&seen, this] {
        for (std::size_t i = 0; i < seen.getVertices().size(); ++i) {
            if (seen.getVertices()[i].position.toFixed8() !=
                cloth_.getVertices()[i].position.toFixed8()) {
                return false;
            }
        }
        return true;
    };
    const auto unseen = [this] {
        cloth_.follow({}, {}, kUnseenFrame, 9999.0F, {});
        cloth_.follow({}, {}, kUnseenFrame, 9999.0F, {});
        cloth_.catchUp(&model_);
    };
    unseen();
    seen.process({}, {}, kUnseenFrame + kUnseenFrame, 9999.0F, &model_, {});
    EXPECT_TRUE(same());
    model_.blendBoneRotations(sway, 1.0F, 0, wholly);
    model_.computeBoneTransforms();
    unseen();
    seen.process({}, {}, kUnseenFrame + kUnseenFrame, 9999.0F, &model_, {});
    EXPECT_TRUE(same());
    model_.blendBoneRotations(kQuarterTurn, 1.0F, 0, wholly);
    model_.computeBoneTransforms();
    unseen();
    seen.process({}, {}, kUnseenFrame + kUnseenFrame, 9999.0F, &model_, {});
    EXPECT_FALSE(same());
}

// A cloth on no body has its pins drawn where they are.
TEST_F(CClothModelTest, AClothOnNoBodyHasItsPinsDrawnWhereTheyAre) {
    givenCloth("0\n");
    cloth_.setup({}, {}, nullptr);
    cloth_.process({}, {}, CCloth::kStepTime * 0.5F, 9999.0F, nullptr, {});
    const std::span<const common::CVector3i> model_vertices = cloth_.getModel().getFrameVertices(0);
    int pins = 0;
    for (std::size_t i = 0; i < model_vertices.size(); ++i) {
        if (cloth_.getVertices()[i].locked) {
            EXPECT_EQ(model_vertices[i], cloth_.getVertices()[i].position.toFixed8());
            ++pins;
        }
    }
    EXPECT_GT(pins, 0);
}

TEST_F(CClothModelTest, ABoneWithNoChildIsFatal) {
    givenCloth("1\n\"four\",1,1, 0,0,0, 0,0,0, 0\n");
    EXPECT_THAT([this] { cloth_.setup({}, {}, &model_); },
                ThrowsMessage<common::CFatalError>(StrEq("Can't orient bone with no children!")));
}

// Set up inside the wide root bone, the points are pushed out of it as the cloth comes to rest;
// the pin stays where it is.
TEST_F(CClothModelTest, ABoneThePointsHaveGoneIntoPushesThemOut) {
    givenCloth("2\n\"root\",100,100, 0,0,0, 0,0,0, 0\n\"two\",0.001,0.001, 0,0,0, 0,0,0, 7\n");
    cloth_.setup({}, {}, &model_);
    const SClothBone &root = cloth_.getCollideBones()[0];
    const auto deepest = [this, &root] {
        float depth = 0.0F;
        for (const SClothVertex &point : cloth_.getVertices()) {
            if (!point.locked) {
                depth = std::max(depth, depthInside(root, point));
            }
        }
        return depth;
    };
    EXPECT_GT(deepest(), kHair);
    cloth_.process({}, {}, 0.0F, 9999.0F, &model_, {});
    EXPECT_LT(deepest(), kHair);
    EXPECT_EQ(cloth_.getVertices()[0].position.x, 0.5F);
}

// A tube of cloth, sixteen points round and eleven rows down, as wide as the root bone it hangs
// around from its top row: the coat pressed against a leg that the original never let rest.
class CClothTubeTest : public CClothModelTest {
protected:
    static constexpr int kAround = 16;
    static constexpr int kRows = 11;
    // Half a unit, the bone's radius, in 24.8; the model's bias takes x half a unit over.
    static constexpr double kRadius = 128.0;
    static constexpr int kTop = 160;
    static constexpr int kRowSpacing = 16;

    CClothTubeTest() {
        std::string vertices;
        for (int row = 0; row < kRows; ++row) {
            for (int k = 0; k < kAround; ++k) {
                const double angle = 2.0 * std::numbers::pi * k / kAround;
                vertices +=
                    std::format("{},{},{}\n", std::lround((std::cos(angle) - 1.0) * kRadius),
                                kTop - (row * kRowSpacing), std::lround(std::sin(angle) * kRadius));
            }
        }
        std::string polygons;
        for (int row = 0; row + 1 < kRows; ++row) {
            for (int k = 0; k < kAround; ++k) {
                const int a = (row * kAround) + k;
                const int b = (row * kAround) + ((k + 1) % kAround);
                polygons += std::format("0,3, {},0,0, {},0,0, {},0,0\n", a, b, a + kAround);
                polygons +=
                    std::format("0,3, {},0,0, {},0,0, {},0,0\n", b, b + kAround, a + kAround);
            }
        }
        givenFile("models\\tube.kfm",
                  clothModelText(vertices, kRows * kAround, polygons, 2 * (kRows - 1) * kAround));
        std::string pins;
        for (int k = 0; k < kAround; ++k) {
            pins += std::format("{}\n", k);
        }
        givenFile("models\\tube.cth",
                  clothText("tube.kfm", kPhysics, std::format("{}\n{}", kAround, pins),
                            "1\n\"root\",0.5,0.5, 0,0,0, 0,0,0, 0\n"));
        cloth_.load("tube.cth");
        cloth_.setup({}, {}, &model_);
    }

    void stepOnce() {
        cloth_.process({}, {}, kStep, kNoFloor, &model_, {});
    }

    [[nodiscard]] float deepestInside() const {
        float deepest = 0.0F;
        for (const SClothVertex &point : cloth_.getVertices()) {
            for (const SClothBone &bone : cloth_.getCollideBones()) {
                deepest = std::max(deepest, depthInside(bone, point));
            }
        }
        return deepest;
    }

    static constexpr float kNoFloor = 9999.0F;
    // A step's time each, as many to the second as the cloth steps.
    static constexpr int kStepsPerSecond = static_cast<int>(CCloth::kStepsPerSecond);
    static constexpr float kStep = CCloth::kStepTime;
    // The most a point moves a step once the cloth has all but come to rest: a hundredth of a
    // foot, under three of the model's units.
    static constexpr float kStillEnough = 0.01F;
    static constexpr std::string_view kPhysics = "0.5,32,0.95,0.0025,0.5,0.5,0.05,0.15";
};

// Every step leaves no point inside the bone, and after twenty seconds against it the cloth has
// all but come to rest, some of it still touching. The cloth bunched below the bone keeps a slow
// whirl, its slack ties' one-sided spring pushing it round; with no spring it comes wholly to rest.
TEST_F(CClothTubeTest, ClothPressedAgainstABoneComesToRestOutsideIt) {
    constexpr int kSettleSteps = 20 * kStepsPerSecond;
    for (int i = 0; i < kSettleSteps; ++i) {
        stepOnce();
        ASSERT_LT(deepestInside(), kHair) << "after step " << i;
    }
    float largest_move = 0.0F;
    for (int i = 0; i < kStepsPerSecond; ++i) {
        const std::vector<SClothVertex> last(cloth_.getVertices().begin(),
                                             cloth_.getVertices().end());
        stepOnce();
        for (std::size_t p = 0; p < last.size(); ++p) {
            const common::CVector3f &was = last[p].position;
            const common::CVector3f &now = cloth_.getVertices()[p].position;
            largest_move =
                std::max(largest_move, std::hypot(now.x - was.x, now.y - was.y, now.z - was.z));
        }
    }
    EXPECT_LT(largest_move, kStillEnough);
    const auto touching = std::ranges::count_if(
        cloth_.getVertices(), [](const SClothVertex &point) { return point.body_collision; });
    EXPECT_GT(touching, 0);
}

// A model of no vertices, at no level or at one, has none for the pin to follow.
TEST_F(CClothModelTest, APinOnAModelWithNoVerticesFollowsNoBones) {
    for (const char *counts : {"0,1,1,6,0\n", "1,1,1,6,0\n"}) {
        givenModel("empty.dfm", {.counts = counts,
                                 .lods = counts[0] == '0' ? "" : "0,0,0,100,0\n",
                                 .parts = "",
                                 .vertices = "",
                                 .tris = "",
                                 .caps = "",
                                 .textures = "SKIN.RAW\n",
                                 .bone_parts = "0\n0\n0\n0\n0\n0\n"});
        CDeformableModelInstance empty{models_};
        empty.init("empty.dfm");
        empty.preCache();
        givenCloth("0\n");
        cloth_.setup({}, {}, &empty);
        EXPECT_EQ(cloth_.getVertices()[0].bone_influence_count, 0);
        // With no body to keep off, the step moves the points as the ties and the bones do.
        cloth_.process({}, {}, 0.05F, 9999.0F, &empty, {});
        EXPECT_NE(cloth_.getVertices()[1].position.y, 0.5F);
        models_.freeAllModels();
    }
}

// A floor of body on the root bone, at half a unit up where the cloth's second row hangs: the
// points of the row that fall into it over a step are put just outside it, no longer moving in;
// the pinned one stays where its bone has it.
TEST_F(CClothModelTest, ThePointsAreKeptJustOutsideTheBody) {
    givenModel("floor.dfm", {.vertices = "1\n0,1,-10,0.5,-10\n1\n0,1,-10,0.5,30\n"
                                         "1\n0,1,30,0.5,-10\n1\n5,1,9,9,9\n",
                             .tris = "1,0,0,0,1,0,0,2,0,0\n0,2,0,0,1,0,0,0,0,0\n"
                                     "0,0,0,0,0,0,0,0,0,0\n"});
    CDeformableModelInstance floor{models_};
    floor.init("floor.dfm");
    floor.preCache();
    givenCloth("1\n\"root\",0.001,0.001, 0,0,0, 0,0,0, 0\n", 4);
    cloth_.setup({}, {}, &floor);
    cloth_.process({}, {}, 0.05F, 9999.0F, &floor, {});
    for (std::size_t i = 0; i < 4; ++i) {
        const SClothVertex &point = cloth_.getVertices()[i];
        EXPECT_NEAR(point.position.y, 0.5F + CCloth::kBodyClearance, 1e-5F) << "point " << i;
        EXPECT_GE(point.secondary_velocity.y, 0.0F) << "point " << i;
    }
}

// Held by bone two's end, seven along it, a point stays there as the rest fall; let go, it falls
// too.
TEST_F(CClothModelTest, APointHeldByABonesEndStaysThere) {
    givenCloth("2\n\"root\",0.001,0.001, 0,0,0, 0,0,0, 0\n\"two\",0.001,0.001, 0,0,0, 0,0,0, 7\n");
    cloth_.setup({}, {}, &model_);
    cloth_.grabCloth("two", 5);
    cloth_.process({}, {}, 0.05F, 9999.0F, &model_, {});
    const SClothBone &two = cloth_.getCollideBones()[1];
    const common::CVector3f end = two.local_matrix.transformVector({.z = two.child_distance});
    const SClothVertex &held = cloth_.getVertices()[5];
    EXPECT_TRUE(held.locked);
    EXPECT_EQ(held.collide_bone_index, 1);
    EXPECT_EQ(held.position.x, two.position_offset.x + end.x);
    EXPECT_EQ(held.position.y, two.position_offset.y + end.y);
    EXPECT_EQ(held.position.z, two.position_offset.z + end.z);
    const float held_y = held.position.y;
    cloth_.resetState(5);
    EXPECT_FALSE(held.locked);
    EXPECT_EQ(held.collide_bone_index, -1);
    cloth_.process({}, {}, 0.05F, 9999.0F, &model_, {});
    EXPECT_LT(held.position.y, held_y);
}

// Set up again, nothing is held.
TEST_F(CClothModelTest, SetUpTheClothLetsGoOfWhatTheBonesHeld) {
    givenCloth("1\n\"two\",0.001,0.001, 0,0,0, 0,0,0, 7\n");
    cloth_.setup({}, {}, &model_);
    cloth_.grabCloth("two", 5);
    cloth_.setup({}, {}, &model_);
    EXPECT_EQ(cloth_.getVertices()[5].collide_bone_index, -1);
}

// The name is matched as it is written.
TEST_F(CClothModelTest, GrabbingWithABoneItDoesntCollideWithIsFatal) {
    givenCloth("1\n\"two\",0.001,0.001, 0,0,0, 0,0,0, 7\n");
    cloth_.setup({}, {}, &model_);
    EXPECT_THAT(
        [this] { cloth_.grabCloth("Two", 5); },
        ThrowsMessage<common::CFatalError>(StrEq("CCloth::grabCloth - Can't find bone Two")));
}

} // namespace
} // namespace nocturne::core
