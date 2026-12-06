#include "common/render/renderstate.h"
#include "core/box/boundingbox3d.h"
#include "engine/texture/currenttexture.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/actorrenderfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Contains;

// A unit box a unit ahead, drawn by the hardware renderer, which records each face's corners and
// flags.
class CBoundingBox3DRenderTest : public CActorRenderFixture {
protected:
    static constexpr int kHalf = 0x7fff;
    static constexpr int kUntouched = 5;
    static constexpr auto kFaceFlags =
        static_cast<int>(common::kRenderSmooth | common::kRenderDepthTest |
                         common::kRenderDepthWrite | common::kRenderVertexColor);

    void SetUp() override {
        ON_CALL(renderer_, drawPolygon2(_, _, _))
            .WillByDefault([this](platform::SRenderVertex **corners, int count, int flags) {
                std::vector<std::ptrdiff_t> face;
                for (platform::SRenderVertex *corner :
                     std::span(corners, static_cast<std::size_t>(count))) {
                    face.push_back(corner - vertex_buffer_.data());
                }
                faces_.push_back(face);
                flags_.push_back(flags);
                return 1;
            });
        startRenderer();
        for (platform::SRenderVertex &vertex : vertex_buffer_) {
            vertex.r = kUntouched;
        }
        texture_.data = texels_;
        texture_.opacity = texels_;
    }

    CBoundingBox3D box_{.min = {.x = -0.5F, .y = -0.5F, .z = 1.0F},
                        .max = {.x = 0.5F, .y = 0.5F, .z = 2.0F}};
    std::array<std::uint8_t, 4> texels_{};
    std::vector<std::vector<std::ptrdiff_t>> faces_;
    std::vector<int> flags_;
};

// Its near face, facing the eye, is drawn untextured, each corner its own colour, unculled.
TEST_F(CBoundingBox3DRenderTest, OutsideTheShadowPassEachCornerIsItsOwnColour) {
    box_.render(render_owners_);
    EXPECT_THAT(faces_, Contains(std::vector<std::ptrdiff_t>{0, 2, 3, 1}));
    EXPECT_THAT(flags_, ::testing::Each(kFaceFlags));
    EXPECT_TRUE(texture_.data.empty());
    EXPECT_TRUE(texture_.opacity.empty());
    EXPECT_EQ(three_d_.getCullingMode(), 0);
    const std::array<std::array<int, 3>, 8> colours{{{kHalf, 0, 0},
                                                     {0, kHalf, 0},
                                                     {0, 0, kHalf},
                                                     {kHalf, kHalf, 0},
                                                     {0, kHalf, kHalf},
                                                     {kHalf, 0, kHalf},
                                                     {kHalf, kHalf, kHalf},
                                                     {0, 0, 0}}};
    for (std::size_t i = 0; i < colours.size(); ++i) {
        EXPECT_EQ(vertex_buffer_[i].r, colours.at(i)[0]);
        EXPECT_EQ(vertex_buffer_[i].g, colours.at(i)[1]);
        EXPECT_EQ(vertex_buffer_[i].b, colours.at(i)[2]);
    }
}

// The far face faces away, and is culled by its plane.
TEST_F(CBoundingBox3DRenderTest, AFaceFacingAwayIsCulledByItsPlane) {
    box_.render(render_owners_);
    EXPECT_THAT(faces_, ::testing::Not(Contains(std::vector<std::ptrdiff_t>{4, 5, 7, 6})));
}

TEST_F(CBoundingBox3DRenderTest, InTheShadowPassTheColoursAndTextureAreLeft) {
    demon_renderer_.setShadowPass(1);
    box_.render(render_owners_);
    EXPECT_EQ(vertex_buffer_[0].r, kUntouched);
    EXPECT_FALSE(texture_.data.empty());
}

} // namespace
} // namespace nocturne::core
