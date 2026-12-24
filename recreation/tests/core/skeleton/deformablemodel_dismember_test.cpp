#include "common/error/fatalerror.h"
#include "common/math/vector3i.h"
#include "core/bodypart/bodypart.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "platform/mrglprimitivequad.h"
#include "platform/mrglvertex.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/raymodel.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <format>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::ThrowsMessage;

constexpr int kBody = 1;

// Two levels of the parts Head and Body, in two sets of two textures. On the second the head has a
// triangle at z 6 and a cap at z 4; the body has a triangle at z 8 and a cap of two of its corners
// and one of the head's cap's.
SDfmFile twoPartModelFile() {
    SDfmFile file = rayModelFile();
    file.counts = "2,2,2,2,2\n";
    file.lods = "3,2,0,300,0\n9,2,2,200,0\n";
    file.parts = "\"Head\", 0, 0\n1,0\n1,1\n\"Body\", 1, 0\n1,0\n1,1\n";
    file.vertices = rayTriangleVertices(1) + rayTriangleVertices(6) + rayTriangleVertices(8) +
                    rayTriangleVertices(4);
    file.tris = rayFace(0) + rayFace(0) + rayFace(0) + "0,3,256,512,4,768,1024,5,65535,0\n" +
                rayFace(6) + "1,3,0,0,4,0,0,8,0,0\n";
    file.caps = "0\n1\n";
    file.textures = "SKIN.RAW\nFACE.RAW\nSKIN2.RAW\nFACE2.RAW\n";
    return file;
}

class CDeformableModelDismemberTest : public CDeformableModelFixture {
protected:
    CDeformableModelDismemberTest() {
        givenFile("data\\RAY.SKL", raySkeletonFile());
    }

    void use(const SDfmFile &file) {
        givenModel("two.dfm", file);
        model_.init("two.dfm");
        model_.preCache();
    }

    static std::vector<int> cornersOf(const platform::SMRGLPrimitiveQuad &face) {
        std::vector<int> corners;
        corners.reserve(face.vertices.size());
        for (const platform::SMRGLVertex &corner : face.vertices) {
            corners.push_back(corner.vertex_index);
        }
        return corners;
    }

    CTestClasses classes_;
    CBodyPart body_part_{classes_.get()};
    CDeformableModelInstance model_{models_};
};

// Its cap's corners are its triangle's where they are the same.
TEST_F(CDeformableModelDismemberTest, APartComesOffAtTheSecondLevelWithItsCaps) {
    use(twoPartModelFile());
    model_.dismemberPart(body_part_, kBody);
    EXPECT_THAT(body_part_.getVertices(),
                ElementsAre(common::CVector3i{.z = 2048}, common::CVector3i{.y = 1024, .z = 2048},
                            common::CVector3i{.x = 1024, .z = 2048},
                            common::CVector3i{.x = 1024, .z = 1024}));
    ASSERT_EQ(body_part_.getFaces().size(), 2U);
    EXPECT_THAT(cornersOf(body_part_.getFaces()[0]), ElementsAre(0, 1, 2));
    EXPECT_THAT(cornersOf(body_part_.getFaces()[1]), ElementsAre(0, 1, 3));
    EXPECT_EQ(model_.getPartVisibility(kBody), EPartVisibility::kHidden);
    EXPECT_EQ(model_.getPartVisibility(0), EPartVisibility::kShown);
}

TEST_F(CDeformableModelDismemberTest, ItsTexturesAreItsSetsAndTheirCoordinatesWidened) {
    use(twoPartModelFile());
    model_.setPartTextureSet(kBody, 1);
    model_.dismemberPart(body_part_, kBody);
    ASSERT_EQ(body_part_.getTextures().size(), 2U);
    EXPECT_EQ(body_part_.getTextures()[0].texture_name, "SKIN2.RAW");
    EXPECT_EQ(body_part_.getTextures()[1].texture_name, "FACE2.RAW");
    EXPECT_THAT(body_part_.getFaceTextures(), ElementsAre(0, 1));
    const std::vector<platform::SMRGLVertex> &corners = body_part_.getFaces()[0].vertices;
    // The file's, without the low byte the model drops.
    EXPECT_EQ(corners[0].texture_u, 256);
    EXPECT_EQ(corners[0].texture_v, 512);
    EXPECT_EQ(corners[2].texture_u, 0xff00);
}

TEST_F(CDeformableModelDismemberTest, ASecondPartFollowsTheFirst) {
    use(twoPartModelFile());
    model_.dismemberPart(body_part_, kBody);
    model_.dismemberPart(body_part_, 0);
    EXPECT_EQ(body_part_.getVertices().size(), 10U);
    ASSERT_EQ(body_part_.getFaces().size(), 4U);
    EXPECT_THAT(cornersOf(body_part_.getFaces()[2]), ElementsAre(4, 5, 6));
    EXPECT_THAT(cornersOf(body_part_.getFaces()[3]), ElementsAre(7, 8, 9));
    EXPECT_EQ(body_part_.getVertices()[7].z, 1024);
}

TEST_F(CDeformableModelDismemberTest, WithOnlyAShadowBelowItComesOffAtTheFirstLevel) {
    SDfmFile file = twoPartModelFile();
    file.lods = "3,2,0,300,0\n9,2,2,200,1\n";
    use(file);
    model_.dismemberPart(body_part_, kBody);
    ASSERT_EQ(body_part_.getVertices().size(), 3U);
    EXPECT_EQ(body_part_.getVertices()[0].z, 256);

    const std::vector<common::CVector3i> skinned(9);
    EXPECT_THAT(
        [&] { common::required(model_.getModelPtr()).dismember(1, body_part_, kBody, skinned, 0); },
        ThrowsMessage<common::CFatalError>(
            "CDeformableModel::dismember - can't dismember shadow LOD."));
}

TEST_F(CDeformableModelDismemberTest, AModelOfOneLevelComesApartAtIt) {
    use(oneLevelRayModelFile());
    model_.dismemberPart(body_part_, 0);
    EXPECT_EQ(body_part_.getFaces().size(), 1U);
}

TEST_F(CDeformableModelDismemberTest, MoreThanFourThousandVerticesIsFatal) {
    constexpr int kTooMany = 4001;
    SDfmFile file = oneLevelRayModelFile();
    file.lods = std::format("{},1,0,100,0\n", kTooMany);
    file.vertices.clear();
    for (int i = 0; i < kTooMany; ++i) {
        file.vertices += "1\n0,1,0,0,0\n";
    }
    use(file);
    EXPECT_THAT(
        [this] { model_.dismemberPart(body_part_, 0); },
        ThrowsMessage<common::CFatalError>("CDeformableModel::dismember - too many vertices!"));
}

} // namespace
} // namespace nocturne::core
