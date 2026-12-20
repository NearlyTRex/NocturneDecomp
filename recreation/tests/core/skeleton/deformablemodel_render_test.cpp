#include "common/error/fatalerror.h"
#include "common/math/vector3i.h"
#include "core/box/boundingbox3d.h"
#include "core/set/demonset.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "engine/drender/demonrenderer.h"
#include "engine/texture/currenttexture.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/deformablemodelfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

using platform::SRenderVertex;
using ::testing::_;

constexpr int kOne = 0x10000;
constexpr int kTextured = 1;
constexpr int kFog = 77;
constexpr EPartVisibility kShown = EPartVisibility::kShown;
constexpr EPartVisibility kHidden = EPartVisibility::kHidden;

// The default model with its second level drawn too, not only cast as a shadow.
SDfmFile twoDrawnLevels() {
    return {.lods = "3,1,1,999999,0\n1,1,0,100,0\n"};
}

// The default model with its shadow-only level's triangle over the first three corners.
SDfmFile aShadowTriangle() {
    SDfmFile file;
    file.tris = "1,0,256,512,1,768,1024,2,65535,0\n0,2,0,0,1,0,0,0,0,0\n0,0,0,0,1,0,0,2,0,0\n";
    return file;
}

// One level of three vertices and one texture set of two textures, with the parts A and B. A's
// triangles take the textures 0, 0 and 1, and B's one takes 1. A's two caps join B and take 1;
// B's one joins A and takes 0.
SDfmFile runsModel() {
    return {.counts = "1,1,2,6,2\n",
            .lods = "3,4,3,100,0\n",
            .parts = "\"A\", 0, 0\n3,2\n\"B\", 0, 0\n1,1\n",
            .vertices = "1\n0,1,0,0,0\n1\n0,1,0,0,0\n1\n0,1,0,0,0\n",
            .tris = "0,0,0,0,1,0,0,2,0,0\n0,0,0,0,1,0,0,2,0,0\n1,0,0,0,1,0,0,2,0,0\n"
                    "1,0,0,0,1,0,0,2,0,0\n1,0,0,0,1,0,0,2,0,0\n1,0,0,0,1,0,0,2,0,0\n"
                    "0,0,0,0,1,0,0,2,0,0\n",
            .caps = "1\n1\n0\n",
            .textures = "SKIN.RAW\nFACE.RAW\n",
            .bone_parts = "0\n0\n0\n0\n0\n0\n"};
}

// The runs model with a single texture.
SDfmFile oneTextureModel() {
    SDfmFile file = runsModel();
    file.counts = "1,1,1,6,2\n";
    file.tris = "0,0,0,0,1,0,0,2,0,0\n0,0,0,0,1,0,0,2,0,0\n0,0,0,0,1,0,0,2,0,0\n"
                "0,0,0,0,1,0,0,2,0,0\n0,0,0,0,1,0,0,2,0,0\n0,0,0,0,1,0,0,2,0,0\n"
                "0,0,0,0,1,0,0,2,0,0\n";
    file.textures = "SKIN.RAW\n";
    return file;
}

SRenderVertex at(int x, int y) {
    SRenderVertex vertex;
    vertex.projected_vertex = {
        .transformed_z = 0x1000, .inv_z = 9, .screen_x = x << 16, .screen_y = y << 16};
    return vertex;
}

// The model loader with what an actor draws with, and the texture current as the hardware renderer
// draws each face, and its flags, kept.
class CDeformableModelRenderTest : public CActorRenderFixtureOn<CDeformableModelFixture> {
protected:
    CDeformableModelRenderTest() {
        set_parts_.tables.perspective_reciprocal = kFog;
        vertex_buffer_[0] = at(1, 1);
        // 0, 1, 2 wound to face the camera under culling by winding.
        vertex_buffer_[1] = at(5, 5);
        vertex_buffer_[2] = at(1, 5);
        ON_CALL(renderer_, drawPolyList2(_, _, _, _))
            .WillByDefault([this](SRenderVertex *, const platform::SInputFace *const *, int count,
                                  int render_flags) {
                for (int face = 0; face < count; ++face) {
                    drawn_textures_.push_back(demon_renderer_.getSelectedTexture().data.data());
                    drawn_flags_.push_back(render_flags);
                }
                return 1;
            });
    }

    void load(const SDfmFile &file) {
        givenModel("m.dfm", file);
        model_.load("m.dfm");
    }

    // Without face capture, each list of faces reaches the hardware renderer whole.
    void renderParts(int lod, const std::vector<EPartVisibility> &shown, int flags = kTextured,
                     bool skip_texture_capture = false) {
        const std::vector<int> sets(shown.size(), 0);
        demon_renderer_.enableFaceCapture(false);
        model_.renderParts(lod, shown, sets, flags, skip_texture_capture, render_owners_);
    }

    // The texels the texture of the model's set takes when made current: the cache finds it by
    // name.
    const std::uint8_t *texelsOf(std::size_t set, std::size_t texture) {
        platform::SMRGLTextureBasic named{
            .texture_name = model_.getTextureSets()[set].at(texture).texture_name};
        demon_renderer_.captureTexture(named);
        return demon_renderer_.getSelectedTexture().data.data();
    }

    SDeformableModelOwners owners_{.dosio = dosio_, .models = models_, .renderer = demon_renderer_};
    CDeformableModel model_{owners_};
    std::vector<const std::uint8_t *> drawn_textures_;
    std::vector<int> drawn_flags_;
};

// A box far down the view is a few pixels high, below the second level's 100.
const CBoundingBox3D kFarBox{.min = {.x = -1.0F, .y = -1.0F, .z = 999.0F},
                             .max = {.x = 1.0F, .y = 1.0F, .z = 1001.0F}};
// A box centred behind the eye is as big as can be.
const CBoundingBox3D kBehindBox{.min = {.x = -1.0F, .y = -1.0F, .z = -5.0F},
                                .max = {.x = 1.0F, .y = 1.0F, .z = -3.0F}};

TEST_F(CDeformableModelRenderTest, AFarBoxTakesTheSmallerLevel) {
    load(twoDrawnLevels());
    EXPECT_EQ(model_.selectLOD(kFarBox, render_owners_), 1);
    EXPECT_EQ(model_.selectLOD(kBehindBox, render_owners_), 0);
}

TEST_F(CDeformableModelRenderTest, AShadowOnlyLevelIsNeverPickedToBeSeen) {
    load({});
    EXPECT_EQ(model_.selectLOD(kFarBox, render_owners_), 0);
}

TEST_F(CDeformableModelRenderTest, TheShadowPassTakesTheLastLevel) {
    load({});
    demon_renderer_.setShadowPass(1);
    EXPECT_EQ(model_.selectLOD(kBehindBox, render_owners_), 1);
    demon_renderer_.setShadowPass(0);
}

TEST_F(CDeformableModelRenderTest, AModelOfOneLevelAlwaysTakesIt) {
    load(runsModel());
    EXPECT_EQ(model_.selectLOD(kFarBox, render_owners_), 0);
}

// The level's vertices alone are rotated into the buffer, at their place in front of the eye.
TEST_F(CDeformableModelRenderTest, RotatingPutsTheLevelsVerticesInEyeSpace) {
    load(twoDrawnLevels());
    vertex_buffer_[1].projected_vertex.transformed_z = 3;
    const std::vector<common::CVector3i> skinned{{.z = 0x400}, {.z = 0x800}};
    model_.rotateVertices(1, skinned, set_);
    EXPECT_EQ(vertex_buffer_[0].projected_vertex.transformed_z, 0x400);
    EXPECT_EQ(vertex_buffer_[1].projected_vertex.transformed_z, 3);
}

// Lit from in front, the level's corners facing it take the light; its cap doesn't count.
TEST_F(CDeformableModelRenderTest, LightingTakesTheLevelsTrianglesAlone) {
    load({});
    set_.setQuickLighting(true);
    set_.setLightDirection({.z = -kOne / 2});
    set_.setAmbientBaseQuick(100);
    vertex_buffer_[0].projected_vertex = {.transformed_x = 0, .transformed_y = 0};
    vertex_buffer_[1].projected_vertex = {.transformed_x = 0, .transformed_y = 64};
    vertex_buffer_[2].projected_vertex = {.transformed_x = 64, .transformed_y = 64};
    model_.lightVertices(0, set_);
    EXPECT_NE(vertex_buffer_[0].r, 0);
    EXPECT_EQ(vertex_buffer_[3].r, 0);
}

TEST_F(CDeformableModelRenderTest, EachVertexOfTheLevelTakesTheFog) {
    load(twoDrawnLevels());
    model_.initVertexWRecip(1, render_owners_);
    EXPECT_EQ(vertex_buffer_[0].a, kFog);
    EXPECT_NE(vertex_buffer_[1].a, kFog);
}

// A's triangles in two runs, then its caps where B is hidden, the texture made current once.
TEST_F(CDeformableModelRenderTest, EachRunOfATextureIsDrawnWithIt) {
    load(runsModel());
    startRenderer();
    const std::uint8_t *first = texelsOf(0, 0);
    const std::uint8_t *second = texelsOf(0, 1);
    ASSERT_NE(first, second);
    renderParts(0, {kShown, kHidden});
    EXPECT_EQ(drawn_textures_, (std::vector{first, first, second, second, second}));
}

// A cap is drawn only where the part it joins is hidden.
TEST_F(CDeformableModelRenderTest, ACapJoiningAShownPartIsLeftOut) {
    load(runsModel());
    startRenderer();
    const std::uint8_t *first = texelsOf(0, 0);
    const std::uint8_t *second = texelsOf(0, 1);
    renderParts(0, {kShown, kShown});
    EXPECT_EQ(drawn_textures_, (std::vector{first, first, second, second}));
    drawn_textures_.clear();
    renderParts(0, {kHidden, kShown});
    EXPECT_EQ(drawn_textures_, (std::vector{second, first}));
}

TEST_F(CDeformableModelRenderTest, AModelOfOneTextureTakesItsSetsFirst) {
    givenFile("art\\OTHER.RAW", std::string(std::size_t{32} * 32, '\x02'));
    load(oneTextureModel());
    startRenderer();
    const std::uint8_t *only = texelsOf(0, 0);
    platform::SMRGLTextureBasic other{.texture_name = "OTHER.RAW"};
    demon_renderer_.captureTexture(other);
    renderParts(0, {kShown, kHidden});
    EXPECT_EQ(drawn_textures_, std::vector<const std::uint8_t *>(5, only));
}

// Skipping capture, the part is drawn whole with whatever texture is current.
TEST_F(CDeformableModelRenderTest, SkippingCaptureLeavesTheTextureAsItWas) {
    load(runsModel());
    startRenderer();
    const std::uint8_t *second = texelsOf(0, 1);
    renderParts(0, {kShown, kHidden}, kTextured, true);
    EXPECT_EQ(drawn_textures_, std::vector<const std::uint8_t *>(5, second));
}

// A shadow-only level draws untextured.
TEST_F(CDeformableModelRenderTest, AShadowOnlyLevelDropsTheTexturedFlag) {
    load(aShadowTriangle());
    startRenderer();
    const std::uint8_t *second = texelsOf(1, 1);
    renderParts(1, {kShown, kHidden}, kTextured | 2);
    EXPECT_EQ(drawn_flags_, std::vector{2});
    EXPECT_EQ(drawn_textures_, std::vector{second});
}

// In the shadow pass no texture is made current. The corners in one place leave nothing to draw
// into the light's map.
TEST_F(CDeformableModelRenderTest, TheShadowPassCapturesNoTexture) {
    vertex_buffer_[1] = vertex_buffer_[0];
    vertex_buffer_[2] = vertex_buffer_[0];
    load(runsModel());
    const std::uint8_t *second = texelsOf(0, 1);
    demon_renderer_.setShadowPass(1);
    renderParts(0, {kShown, kHidden});
    demon_renderer_.setShadowPass(0);
    EXPECT_EQ(demon_renderer_.getSelectedTexture().data.data(), second);
}

class CDeformableModelInstanceRenderTest : public CDeformableModelRenderTest {
protected:
    CDeformableModelInstanceRenderTest() {
        givenModel("m.dfm", twoDrawnLevels());
        instance_.init("m.dfm");
        instance_.preCache();
        startRenderer();
    }

    // The first vertex's alpha after drawing at the level unlit.
    int alphaAfterRendering(std::uint32_t flags) {
        vertex_buffer_[0].a = 0;
        instance_.renderWithOptions(0, flags, false, false, render_owners_);
        return vertex_buffer_[0].a;
    }

    CDeformableModelInstance instance_{models_};
};

TEST_F(CDeformableModelInstanceRenderTest, DrawingBeforeSkinningIsFatal) {
    EXPECT_THAT([this] { instance_.renderPolygons(kTextured, false, render_owners_); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                    "CDeformableModelInstance::renderPolygons called but LOD is not set!")));
}

// Below 0 the box picks the level: the model's box, unposed, is behind the eye's place at the
// origin, so as big as can be.
TEST_F(CDeformableModelInstanceRenderTest, ALevelBelowZeroIsPickedByTheBox) {
    instance_.renderWithOptions(-1, kTextured, false, false, render_owners_);
    EXPECT_EQ(instance_.getCachedSkinnedLodIndex(),
              instance_.getModelPtr()->selectLOD(instance_.getBoundingBox(), render_owners_));
    instance_.renderWithOptions(1, kTextured, false, false, render_owners_);
    EXPECT_EQ(instance_.getCachedSkinnedLodIndex(), 1);
}

// Unlit, the alpha takes the fog unless the flags keep it with the sign clear.
TEST_F(CDeformableModelInstanceRenderTest, UnlitTheAlphaTakesTheFogUnlessKept) {
    EXPECT_EQ(alphaAfterRendering(kTextured), kFog);
    EXPECT_EQ(alphaAfterRendering(0x100), 0);
    EXPECT_EQ(alphaAfterRendering(0x80000100U), kFog);
}

// Lit, the vertices take the set's quick light and the fog.
TEST_F(CDeformableModelInstanceRenderTest, LitTheVerticesTakeTheSetsLight) {
    set_.setQuickLighting(true);
    set_.setAmbientBaseQuick(100);
    vertex_buffer_[0].a = 0;
    instance_.renderWithOptions(0, kTextured, true, false, render_owners_);
    EXPECT_EQ(vertex_buffer_[0].a, kFog);
    EXPECT_GE(vertex_buffer_[0].r, 100);
}

} // namespace
} // namespace nocturne::core
