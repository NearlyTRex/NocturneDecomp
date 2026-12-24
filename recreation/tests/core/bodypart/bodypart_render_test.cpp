#include "core/bodypart/bodypart.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/box/box.h"
#include "engine/console/console.h"
#include "engine/drender/demonrenderer.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testbodypart.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;

// Body parts whose first triangle is in view, facing the camera.
class CBodyPartRenderTest : public CFireRenderFixture {
protected:
    CBodyPartRenderTest() {
        for (const char *texture : {"SKIN.RAW", "FACE.RAW", "CHAR2.RAW"}) {
            givenTexture(texture);
        }
        placeWhole(part_);
    }

    // Two units in front of the eye, a triangle's middle on the way it looks, all of it in view.
    static void placeWhole(CBodyPart &part) {
        part.setLocation({.position = {.x = -0.5F, .y = -1.0F, .z = 2.0F}});
    }

    // Too thick to swing, and lying where it was made.
    void givenStump() {
        addTriangle(part_);
        addTriangle(part_, "SKIN.RAW", {.x = 512, .z = 512});
        part_.finalizeGeometry();
        lieStill();
    }

    // Its time up before it moves.
    void lieStill() {
        part_.process(5.1F);
        ASSERT_EQ(part_.getPhysicsBox().getValidity(), 0);
    }

    // Whether, drawn in the shadow pass, it leaves its depths in the light's map.
    [[nodiscard]] bool castsShadow() {
        constexpr std::uint32_t kEmpty = 0xffffffff;
        pixels_.fill(kEmpty);
        demon_renderer_.setShadowPass(1);
        part_.renderOpaque(render_owners_);
        demon_renderer_.setShadowPass(0);
        return std::ranges::any_of(pixels_, [](std::uint32_t pixel) { return pixel != kEmpty; });
    }

    [[nodiscard]] std::vector<std::string> getDrawnTextures() const {
        std::vector<std::string> textures;
        textures.reserve(drawn_.size());
        for (const SDrawnPolygon &polygon : drawn_) {
            textures.push_back(polygon.texture);
        }
        return textures;
    }

    CBodyPart part_{classes_.get()};
};

TEST_F(CBodyPartRenderTest, ItsTrianglesAreDrawnWithTheirTextures) {
    addTriangle(part_, "SKIN.RAW");
    part_.finalizeGeometry();
    EXPECT_EQ(part_.renderOpaque(render_owners_), 1);
    EXPECT_THAT(getDrawnTextures(), ElementsAre("SKIN.RAW"));
    drawn_.clear();
    CBodyPart striped{classes_.get()};
    placeWhole(striped);
    addTriangle(striped, "SKIN.RAW");
    addTriangle(striped, "FACE.RAW");
    addTriangle(striped, "FACE.RAW");
    striped.finalizeGeometry();
    EXPECT_EQ(striped.renderOpaque(render_owners_), 1);
    EXPECT_THAT(getDrawnTextures(), ElementsAre("SKIN.RAW", "FACE.RAW", "FACE.RAW"));
}

TEST_F(CBodyPartRenderTest, OutOfViewNothingIsDrawn) {
    part_.setLocation({.position = {.z = -20.0F}});
    addTriangle(part_);
    part_.finalizeGeometry();
    EXPECT_EQ(part_.renderOpaque(render_owners_), 0);
    EXPECT_EQ(part_.renderTransparent(render_owners_), 0);
    EXPECT_TRUE(drawn_.empty());
}

TEST_F(CBodyPartRenderTest, TheModelsStuckInItAreDrawnWithIt) {
    addTriangle(part_);
    part_.addAttachedModel("facing.kfm", {}, {});
    part_.finalizeGeometry();
    part_.renderOpaque(render_owners_);
    EXPECT_EQ(drawn_.size(), 2U);
}

TEST_F(CBodyPartRenderTest, ItCastsItsShadowWithoutATexture) {
    addTriangle(part_);
    part_.finalizeGeometry();
    EXPECT_TRUE(castsShadow());
    EXPECT_TRUE(texture_name_.empty());
}

// Then it is drawn with the actors no more.
TEST_F(CBodyPartRenderTest, LyingStillItGoesIntoTheBackdrop) {
    givenStump();
    part_.addAttachedModel("facing.kfm", {}, {});
    part_.setActorName("stump");
    part_.renderBackground(1, render_owners_);
    EXPECT_EQ(part_.getBackground(), EBodyPartBackground::kDrawn);
    const std::size_t drawn = drawn_.size();
    EXPECT_GE(drawn, 1U);
    EXPECT_LE(drawn, 2U);
    EXPECT_EQ(part_.renderOpaque(render_owners_), 0);
    EXPECT_EQ(part_.renderTransparent(render_owners_), 0);
    EXPECT_EQ(drawn_.size(), drawn);
    // The next camera's backdrop has it too.
    part_.renderBackground(1, render_owners_);
    EXPECT_EQ(drawn_.size(), drawn * 2);
}

TEST_F(CBodyPartRenderTest, APartialPassTakesNoneIntoTheBackdrop) {
    givenStump();
    part_.renderBackground(0, render_owners_);
    EXPECT_EQ(part_.getBackground(), EBodyPartBackground::kNotDrawn);
    part_.setBackground(EBodyPartBackground::kWaiting);
    part_.renderBackground(0, render_owners_);
    EXPECT_EQ(part_.getBackground(), EBodyPartBackground::kWaiting);
    EXPECT_TRUE(drawn_.empty());
}

TEST_F(CBodyPartRenderTest, FallingOrFitToStrikeWithItStaysOut) {
    addSliver(part_);
    part_.finalizeGeometry();
    part_.renderBackground(1, render_owners_);
    EXPECT_EQ(part_.getBackground(), EBodyPartBackground::kNotDrawn) << "falling";
    lieStill();
    part_.renderBackground(1, render_owners_);
    EXPECT_EQ(part_.getBackground(), EBodyPartBackground::kNotDrawn) << "slender";
}

TEST_F(CBodyPartRenderTest, CarriedItStaysOut) {
    givenStump();
    CTestActor carrier(kTestBaseType);
    part_.pickup(&carrier);
    part_.renderBackground(1, render_owners_);
    EXPECT_EQ(part_.getBackground(), EBodyPartBackground::kNotDrawn);
}

// In the backdrop it is asked for only while it burns, to draw its flames.
TEST_F(CBodyPartRenderTest, ItsFlamesAreDrawnOverTheBackdrop) {
    givenStump();
    part_.addFire({.x = 0.5F, .y = 0.5F});
    part_.renderBackground(1, render_owners_);
    drawn_.clear();
    EXPECT_EQ(part_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn_.empty());
    EXPECT_EQ(part_.renderTransparent(render_owners_), 1);
}

TEST_F(CBodyPartRenderTest, InTheBackdropOutOfViewItsFlamesArentDrawn) {
    givenStump();
    part_.addFire({.x = 0.5F, .y = 0.5F});
    part_.setLocation({.position = {.z = -20.0F}});
    part_.renderBackground(1, render_owners_);
    EXPECT_EQ(part_.getBackground(), EBodyPartBackground::kDrawn);
    EXPECT_EQ(part_.renderOpaque(render_owners_), 0);
    EXPECT_EQ(part_.renderTransparent(render_owners_), 0);
}

TEST_F(CBodyPartRenderTest, SeeThroughGeometryWaitsForTheTransparentPassButCastsAShadow) {
    addTriangle(part_);
    CTestFieldsArchive archive(
        part_, CBodyPart::kType, 3,
        "3\n1\n1\n\t0,0,0\n\t0,512,0\n\t256,0,0\n\t0, 0,0,0, 1,0,0, 2,0,0\n\t\"SKIN.RAW\"\n"
        "{\nv\n1\ns\n1,2,3\n0,0,0\n1,1,1\n5\n0,0,0\n0,0,0\n0\n}\n\"(none)\"\n0\n1\n1\n");
    part_.archive(archive.get());
    part_.setLocation({.position = {.x = 0.0F, .y = 0.0F, .z = 2.0F}});
    part_.updateOrientationMatrix();
    EXPECT_EQ(part_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn_.empty());
    EXPECT_EQ(part_.renderTransparent(render_owners_), 1);
    EXPECT_THAT(getDrawnTextures(), ElementsAre("SKIN.RAW"));

    EXPECT_TRUE(castsShadow());
}

} // namespace
} // namespace nocturne::core
