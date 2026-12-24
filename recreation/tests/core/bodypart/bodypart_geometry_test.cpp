#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/bodypart/bodypart.h"
#include "core/box/boundingbox3d.h"
#include "core/box/box.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/flame/flame.h"
#include "platform/mrglprimitivequad.h"
#include "tests/mocks/core/testbodypart.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <format>
#include <vector>

namespace nocturne::core {
namespace {

// Coarser than the 24.8 the vertices are kept in, turned.
constexpr float kPlaced = 0.02F;

class CBodyPartGeometryTest : public ::testing::Test {
protected:
    CBodyPartGeometryTest() {
        part_.setLocation({.position = {.x = 5.0F, .y = 6.0F, .z = 7.0F}});
        part_.setOrientation({.y = 1.0F});
        part_.updateOrientationMatrix();
    }

    static void expectNear(const common::CVector3f &actual, const common::CVector3f &expected) {
        EXPECT_NEAR(actual.x, expected.x, kPlaced);
        EXPECT_NEAR(actual.y, expected.y, kPlaced);
        EXPECT_NEAR(actual.z, expected.z, kPlaced);
    }

    CTestClasses classes_;
    CBodyPart part_{classes_.get()};
};

TEST_F(CBodyPartGeometryTest, FinishingItMovesNothingInTheWorld) {
    addTriangle(part_, "SKIN.RAW", {.x = 512, .y = 256, .z = -256});
    const std::vector<common::CVector3f> were = getWorldVertices(part_);
    part_.finalizeGeometry();
    const std::vector<common::CVector3f> are = getWorldVertices(part_);
    ASSERT_EQ(are.size(), were.size());
    for (std::size_t i = 0; i < are.size(); ++i) {
        expectNear(are[i], were[i]);
    }
}

TEST_F(CBodyPartGeometryTest, ItLiesAlongItsZAboutItsMiddle) {
    addTriangle(part_, "SKIN.RAW", {.x = 512});
    part_.finalizeGeometry();
    CBoundingBox3D box;
    ASSERT_EQ(part_.getBoundingBox(&box), &box);
    const float length = box.max.z - box.min.z;
    EXPECT_GT(length, 1.5F);
    EXPECT_LT(std::max(box.max.x - box.min.x, box.max.y - box.min.y), 1.0F);
    expectNear(box.getCentre(), {});
    EXPECT_TRUE(part_.getPhysicsBox().getPosition().equals(part_.getLocation().position));
    EXPECT_FLOAT_EQ(part_.getPhysicsBox().getExtents().z, length);
}

TEST_F(CBodyPartGeometryTest, WhatIsOnItStaysWhereItIs) {
    addTriangle(part_, "SKIN.RAW", {.x = 512});
    part_.addFire({.x = 2.0F, .y = 1.0F});
    part_.addAttachedModel("stake.kfm", {.x = 2.0F, .y = 0.5F}, {.y = 0.5F});
    const common::CVector3f burned = part_.getFires().front().flame->getLocation().position;
    common::CVector3f stuck = part_.getAttachedModels().front().position_offset;
    common::CVector3f was;
    part_.localToWorldPoint(&was, &stuck);
    part_.finalizeGeometry();
    expectNear(part_.getFires().front().flame->getLocation().position, burned);
    stuck = part_.getAttachedModels().front().position_offset;
    common::CVector3f is;
    part_.localToWorldPoint(&is, &stuck);
    expectNear(is, was);
}

TEST_F(CBodyPartGeometryTest, ItIsThrownSpinning) {
    addTriangle(part_);
    part_.setInitialVelocity({.x = 1.0F, .y = 2.0F, .z = 3.0F});
    part_.finalizeGeometry();
    EXPECT_TRUE(part_.getInitialVelocity().equals({.x = 1.0F, .y = 2.0F, .z = 3.0F}));
    EXPECT_TRUE(
        part_.getPhysicsBox().getLinearVelocity().equals({.x = 1.0F, .y = 2.0F, .z = 3.0F}));
    const common::CVector3f &spin = part_.getPhysicsBox().getAngularVelocity();
    EXPECT_GT(spin.length(), 0.0F);
    EXPECT_LE(std::abs(spin.x), 3.15F);
    EXPECT_LE(std::abs(spin.y), 9.43F);
    EXPECT_LE(std::abs(spin.z), 3.15F);
}

// The flat triangle's corners all face the way it does; a vertex of no triangle faces nowhere.
TEST_F(CBodyPartGeometryTest, ItsVerticesFaceAsItsTrianglesDo) {
    addTriangle(part_);
    part_.addVertex({});
    part_.finalizeGeometry();
    ASSERT_EQ(part_.getNormals().size(), 4U);
    const common::CVector3i &first = part_.getNormals()[0];
    EXPECT_NEAR(std::hypot(first.x, first.y, first.z), 65535.0, 3.0);
    EXPECT_EQ(part_.getNormals()[1], first);
    EXPECT_EQ(part_.getNormals()[2], first);
    EXPECT_EQ(part_.getNormals()[3], common::CVector3i{});
}

TEST_F(CBodyPartGeometryTest, ATextureIsTakenOnOnceInAnyCase) {
    EXPECT_EQ(part_.addTexture("SKIN.RAW"), 0);
    EXPECT_EQ(part_.addTexture("FACE.RAW"), 1);
    EXPECT_EQ(part_.addTexture("skin.raw"), 0);
    EXPECT_EQ(part_.getTextures().size(), 2U);
}

TEST_F(CBodyPartGeometryTest, AnEleventhTextureIsFatal) {
    for (std::size_t i = 0; i < CBodyPart::kMaxTextures; ++i) {
        part_.addTexture(std::format("{}.RAW", i));
    }
    EXPECT_THAT([this] { part_.addTexture("ONEMORE.RAW"); },
                ::testing::ThrowsMessage<common::CFatalError>("Too many body part textures!"));
}

TEST_F(CBodyPartGeometryTest, ThreeModelsAtMostStickInIt) {
    for (int stake = 0; stake < 4; ++stake) {
        part_.addAttachedModel("stake.kfm", {.x = static_cast<float>(stake)}, {});
    }
    ASSERT_EQ(part_.getAttachedModels().size(), CBodyPart::kMaxAttachedModels);
    EXPECT_EQ(part_.getAttachedModels().back().position_offset.x, 2.0F);
    EXPECT_EQ(part_.getAttachedModels().back().model.getModelName(), "stake.kfm");
}

} // namespace
} // namespace nocturne::core
