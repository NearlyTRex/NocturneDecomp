#include "common/error/fatalerror.h"
#include "common/render/renderstate.h"
#include "core/cloth/cloth.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrglprimitivequad.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/mockkeyframedmodels.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <span>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

// A polygon the hardware renderer was handed: its first corner, its flags, and the colour its
// pinned first point had then.
struct SDrawnPolygon {
    int first_corner = 0;
    int flags = 0;
    int pin_red = 0;
};

// A square of cloth a unit ahead, its first corner pinned, on a disk with the default body, drawn
// by the hardware renderer, which records each polygon; the renderer's buffer is unlit.
class CClothRenderTest : public CActorRenderFixtureOn<CDeformableModelFixture> {
protected:
    static constexpr int kUnlit = 12345;
    // The body's colours, past any lighting's.
    static constexpr int kBodyRed = 100000;
    // The body's level as its size picks, and every flag.
    static constexpr int kPickedLod = -1;
    static constexpr std::uint32_t kAllFlags = 0xffffffffU;
    // The square's corners each way round, the screen's y running down: the first faces the eye.
    static constexpr std::string_view kFacing = "0,4, 3,0,0, 2,0,0, 1,0,0, 0,0,0\n";
    static constexpr std::string_view kFacingAway = "0,4, 0,0,0, 1,0,0, 2,0,0, 3,0,0\n";
    static constexpr int kFacingFirstCorner = 3;
    static constexpr auto kSeeThroughFlags = static_cast<int>(
        common::kRenderTextured | common::kRenderBlend | common::kRenderSmooth |
        common::kRenderSourceAlpha | common::kRenderDepthTest | common::kRenderVertexColor);

    CClothRenderTest() {
        ON_CALL(keyframed_models_, loadOwnedModel)
            .WillByDefault([](CKeyFramedModel &model, std::string_view name) { model.load(name); });
        ON_CALL(renderer_, drawPolyList(_, _, _, _))
            .WillByDefault([this](platform::SRenderVertex *buffer,
                                  const platform::SMRGLPrimitiveQuad *const *polygons, int count,
                                  int flags) {
                for (const platform::SMRGLPrimitiveQuad *polygon :
                     std::span(polygons, static_cast<std::size_t>(count))) {
                    drawn_.push_back({.first_corner = polygon->vertices.front().vertex_index,
                                      .flags = flags,
                                      .pin_red = buffer->r});
                }
                return 1;
            });
        startRenderer();
        givenTexture("CLOTH.RAW");
        givenModel("test.dfm", SDfmFile{});
        body_.init("test.dfm");
        body_.preCache();
        for (platform::SRenderVertex &vertex : vertex_buffer_) {
            vertex.r = kUnlit;
            vertex.g = kUnlit;
            vertex.b = kUnlit;
        }
    }

    // The square of the polygons, textured or not, as transparent and as double-sided as given.
    void givenCloth(float transparency, bool double_sided, std::string_view polygons,
                    bool textured = true) {
        const auto poly_count = std::ranges::count(polygons, '\n');
        givenFile("models\\square.kfm",
                  std::format("/\n5\n;\n4,{},{},0,1\n;\n0\n;\n-32,-32,256\n32,-32,256\n"
                              "32,32,256\n-32,32,256\n;\n{};\n{};\n",
                              poly_count, textured ? 1 : 0, polygons,
                              textured ? "CLOTH.RAW\n" : ""));
        givenFile("models\\square.cth",
                  std::format("//\n3\n//\nsquare.kfm\n//\n0.1,32,0.9,0.1,0.5,0.5,0.1,0.1\n//\n{}\n"
                              "//\n{}\n//\n1\n//\n0\n//\n0\n",
                              transparency, double_sided ? 1 : 0));
        cloth_.load("square.cth");
    }

    // Drawn, the body's vertices coloured each by its index.
    void drawBody() {
        body_.renderWithOptions(kPickedLod, kAllFlags, true, false, render_owners_);
        for (std::size_t i = 0; i < vertex_buffer_.size(); ++i) {
            vertex_buffer_[i].r = kBodyRed + static_cast<int>(i);
            vertex_buffer_[i].g = kBodyRed + static_cast<int>(i) + 1;
            vertex_buffer_[i].b = kBodyRed + static_cast<int>(i) + 2;
        }
        drawn_.clear();
    }

    std::vector<SDrawnPolygon> drawn_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    CDeformableModelInstance body_{models_};
    CCloth cloth_{dosio_, keyframed_models_};
};

// The pin's vertex at the level the body was drawn at.
TEST_F(CClothRenderTest, EachPinKeepsTheBodysColourAtItsVertex) {
    givenCloth(1.0F, false, kFacing);
    cloth_.setup({}, {}, &body_);
    drawBody();
    const int lod = body_.getCachedSkinnedLodIndex();
    ASSERT_GE(lod, 0);
    EXPECT_EQ(cloth_.saveJoinedLight(body_, demon_renderer_), 1);
    const SClothJoin &join = cloth_.getJoins()[0];
    const int vertex = join.body_vertex.at(static_cast<std::size_t>(lod));
    EXPECT_EQ(join.r, kBodyRed + vertex);
    EXPECT_EQ(join.g, kBodyRed + vertex + 1);
    EXPECT_EQ(join.b, kBodyRed + vertex + 2);
}

TEST_F(CClothRenderTest, ABodyNotDrawnHasNoColourToKeep) {
    givenCloth(1.0F, false, kFacing);
    EXPECT_THAT(
        [this] { static_cast<void>(cloth_.saveJoinedLight(body_, demon_renderer_)); },
        ThrowsMessage<common::CFatalError>(StrEq("CCloth::saveJoinedLight - Model wasn't drawn")));
}

// A hundredth opaque is 655 of 65535, under 1000; culling is left on.
TEST_F(CClothRenderTest, NearlyClearClothIsNotDrawn) {
    givenCloth(0.01F, false, std::format("{}{}", kFacing, kFacingAway));
    cloth_.render(false, render_owners_);
    EXPECT_EQ(vertex_buffer_[0].r, kUnlit);
    EXPECT_TRUE(drawn_.empty());
    EXPECT_EQ(three_d_.getCurrentAlphaValue(), 255);
    EXPECT_EQ(three_d_.getCullingMode(), 1);
}

// Half opaque is 32768 of 65535, its top byte 128. Culling is turned off after.
TEST_F(CClothRenderTest, SeeThroughClothIsDrawnAsTransparentAsItIs) {
    givenCloth(0.5F, false, std::format("{}{}", kFacing, kFacingAway));
    cloth_.render(false, render_owners_);
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_EQ(drawn_[0].flags, kSeeThroughFlags);
    EXPECT_EQ(three_d_.getCurrentAlphaValue(), 128);
    EXPECT_EQ(three_d_.getCullingMode(), 0);
}

// 0.99 opaque is 64880 of 65535, past 63000.
TEST_F(CClothRenderTest, ClothAlmostOpaqueIsDrawnOpaque) {
    givenCloth(0.99F, false, std::format("{}{}", kFacing, kFacingAway));
    cloth_.render(false, render_owners_);
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_EQ(drawn_[0].flags, engine::CDemonRenderer::kDefaultTexturedFlags);
    EXPECT_EQ(three_d_.getCurrentAlphaValue(), 255);
}

// Single-sided, the file's second half is the backs; facing away, the front is culled.
TEST_F(CClothRenderTest, SingleSidedClothShowsTheFileHalfThatFacesTheEye) {
    givenCloth(1.0F, false, std::format("{}{}", kFacingAway, kFacing));
    cloth_.render(false, render_owners_);
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_EQ(drawn_[0].first_corner, kFacingFirstCorner);
    drawn_.clear();
    givenCloth(1.0F, false, std::format("{}{}", kFacingAway, kFacingAway));
    cloth_.render(false, render_owners_);
    EXPECT_TRUE(drawn_.empty());
}

// The back is the polygon's corners the other way round, so one way or the other, one is drawn.
TEST_F(CClothRenderTest, DoubleSidedClothShowsWhicheverSideFacesTheEye) {
    for (const std::string_view polygon : {kFacing, kFacingAway}) {
        givenCloth(1.0F, true, polygon);
        cloth_.render(false, render_owners_);
        ASSERT_EQ(drawn_.size(), 1U);
        EXPECT_EQ(drawn_[0].first_corner, kFacingFirstCorner);
        drawn_.clear();
    }
}

TEST_F(CClothRenderTest, ClothWithNoTextureIsDrawnWithNone) {
    givenCloth(1.0F, true, kFacing, false);
    cloth_.render(false, render_owners_);
    EXPECT_EQ(drawn_.size(), 1U);
}

// The fronts are drawn with the pin in the body's colour; the backs, lit again, aren't.
TEST_F(CClothRenderTest, JoinedToTheBodyThePinsFrontsAreDrawnInItsColour) {
    for (const bool double_sided : {false, true}) {
        const std::string_view back = double_sided ? kFacingAway : kFacing;
        givenCloth(1.0F, double_sided, std::format("{}{}", kFacing, back));
        cloth_.setup({}, {}, &body_);
        drawBody();
        static_cast<void>(cloth_.saveJoinedLight(body_, demon_renderer_));
        cloth_.render(false, render_owners_);
        ASSERT_FALSE(drawn_.empty());
        EXPECT_LT(drawn_[0].pin_red, kBodyRed);
        drawn_.clear();
        cloth_.render(true, render_owners_);
        ASSERT_FALSE(drawn_.empty());
        EXPECT_EQ(drawn_[0].pin_red, cloth_.getJoins()[0].r);
        EXPECT_LT(vertex_buffer_[0].r, kBodyRed);
    }
}

// A list of the square, as a character's.
class CClothListRenderTest : public CClothRenderTest {
protected:
    CClothListRenderTest() {
        givenCloth(1.0F, false, std::format("{}{}", kFacing, kFacingAway));
        cloth_list_.setFilenames({"square.cth"});
        cloth_list_.load();
    }

    CClothList cloth_list_{dosio_, keyframed_models_};
};

TEST_F(CClothListRenderTest, WithNoBodyEachPieceIsDrawnUnjoined) {
    cloth_list_.render(nullptr, render_owners_);
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_LT(drawn_[0].pin_red, kBodyRed);
}

// Keeping the colour of a body not drawn is fatal.
TEST_F(CClothListRenderTest, OnABodyEachPieceIsDrawnInItsColour) {
    EXPECT_THAT(
        [this] { cloth_list_.render(&body_, render_owners_); },
        ThrowsMessage<common::CFatalError>(StrEq("CCloth::saveJoinedLight - Model wasn't drawn")));
    cloth_list_.setup({}, {}, &body_);
    drawBody();
    cloth_list_.render(&body_, render_owners_);
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_GE(drawn_[0].pin_red, kBodyRed);
}

} // namespace
} // namespace nocturne::core
