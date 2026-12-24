#include "common/error/fatalerror.h"
#include "common/math/vector3i.h"
#include "core/actor/demonactor.h"
#include "core/bodypart/bodypart.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/box/box.h"
#include "core/gore/bloodtype.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testbodypart.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testsavearchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

// A triangle about its middle, its face saved with its texture and corners.
constexpr std::string_view kGeometry = "3 // vertexCount\n1 // triCount\n1 // textureCount\n"
                                       "\t-128,-256,0\n\t128,-256,0\n\t-128,256,0\n"
                                       "\t0, 0,1,2, 1,3,4, 2,5,6\n\t\"SKIN.RAW\"\n";
constexpr std::string_view kPhysics =
    "{ // simBox\nv\n1\ns\n1,2,3\n0,0,0\n1,1,1\n5\n0,0,0\n0,0,0\n0\n}\n\"Mob\" // carriedByActor\n";

class CBodyPartArchiveTest : public ::testing::Test {
protected:
    void read(int version, const std::string &fields) {
        CTestFieldsArchive archive(part_, CBodyPart::kType, version, fields);
        carrier_.setActorName("Mob");
        archive.addActor(carrier_);
        part_.archive(archive.get());
        EXPECT_TRUE(archive.isFinished());
    }

    // The face, as version 1 fields of three vertices and a texture.
    static std::string withFace(std::string_view face) {
        return "3\n1\n1\n\t0,0,0\n\t256,0,0\n\t0,512,0\n\t" + std::string(face) +
               "\n\t\"SKIN.RAW\"\n";
    }

    CTestClasses classes_;
    CBodyPart part_{classes_.get()};
    CTestActor carrier_{kTestBaseType};
};

TEST_F(CBodyPartArchiveTest, AnOldPartIsItsGeometry) {
    part_.setBackground(EBodyPartBackground::kNotDrawn);
    read(1, std::string(kGeometry));
    ASSERT_EQ(part_.getVertices().size(), 3U);
    EXPECT_EQ(part_.getVertices()[2], (common::CVector3i{.x = -128, .y = 256}));
    ASSERT_EQ(part_.getFaces().size(), 1U);
    EXPECT_EQ(part_.getFaces()[0].vertices[1].vertex_index, 1);
    EXPECT_EQ(part_.getFaces()[0].vertices[2].texture_u, 5);
    EXPECT_EQ(part_.getFaces()[0].vertices[2].texture_v, 6);
    EXPECT_EQ(part_.getTextures()[0].texture_name, "SKIN.RAW");
    EXPECT_EQ(part_.getNormals().size(), 3U);
    // Set falling again from where it was.
    EXPECT_EQ(part_.getPhysicsBox().getValidity(), 1);
    EXPECT_EQ(part_.getCarrier(), nullptr);
}

TEST_F(CBodyPartArchiveTest, EachVersionReadsItsOwnFields) {
    const std::string geometry(kGeometry);
    const std::string physics(kPhysics);
    read(2, geometry + physics);
    EXPECT_EQ(part_.getPhysicsBox().getPosition().y, 2.0F);
    EXPECT_EQ(part_.getPhysicsBox().getValidity(), 0);
    EXPECT_EQ(part_.getCarrier(), &carrier_);

    read(3, geometry + physics + "2 // bloodType\n1 // dontUseNormals\n1\n");
    EXPECT_EQ(part_.getBloodType(), toBloodType(2));
    part_.setup();
    EXPECT_TRUE(part_.isTransparent());

    read(4, geometry + physics + "0\n0\n0\n2 // renderInBackground\n");
    EXPECT_EQ(part_.getBackground(), EBodyPartBackground::kDrawn);

    read(5, geometry + physics + "0\n0\n0\n0\n1 // dontPickMeUp\n");
    EXPECT_EQ(part_.canPickup(nullptr), 0);
}

TEST_F(CBodyPartArchiveTest, OneSavedWithoutATriangleIsDestroyed) {
    read(1, "-1\n0\n0\n");
    EXPECT_EQ(part_.getLifecycleState(), EActorLifecycleState::kDestroyed);
}

TEST_F(CBodyPartArchiveTest, AFaceOfWhatItDoesntHoldIsFatal) {
    part_.setActorName("arm");
    for (const std::string_view face : {"1, 0,0,0, 1,0,0, 2,0,0", "-1, 0,0,0, 1,0,0, 2,0,0",
                                        "0, 0,0,0, 1,0,0, 3,0,0", "0, 0,0,0, -1,0,0, 2,0,0"}) {
        EXPECT_THAT([&] { read(1, withFace(face)); },
                    ::testing::ThrowsMessage<common::CFatalError>(
                        "Body part \"arm\" doesn't hold all of its face 0"))
            << face;
    }
}

TEST_F(CBodyPartArchiveTest, ItIsReadBackAsItWasWritten) {
    addTriangle(part_, "SKIN.RAW");
    addTriangle(part_, "FACE.RAW", {.y = 1024});
    part_.finalizeGeometry();
    part_.setBloodType(EBloodType::kIchor);
    part_.setBackground(EBodyPartBackground::kWaiting);
    CTestSaveArchive save(part_);
    part_.archive(save.get());

    // Its own fields follow CDemonActor's, its counts first.
    const std::string &text = save.getText();
    const std::size_t counts = text.find("\n6\n2\n2\n");
    ASSERT_NE(counts, std::string::npos);
    const std::string own = text.substr(counts + 1);
    CBodyPart other(classes_.get());
    CTestFieldsArchive archive(other, CBodyPart::kType, 5, own);
    other.archive(archive.get());
    EXPECT_TRUE(archive.isFinished());
    EXPECT_THAT(other.getFaceTextures(), ::testing::ElementsAre(0, 1));
    ASSERT_EQ(other.getVertices().size(), part_.getVertices().size());
    EXPECT_THAT(other.getVertices(), ::testing::ElementsAreArray(part_.getVertices()));
    EXPECT_EQ(other.getFaces()[1].vertices[2].vertex_index, 5);
    EXPECT_EQ(other.getTextures()[1].texture_name, "FACE.RAW");
    EXPECT_EQ(other.getBloodType(), EBloodType::kIchor);
    EXPECT_EQ(other.getBackground(), EBodyPartBackground::kWaiting);
}

} // namespace
} // namespace nocturne::core
