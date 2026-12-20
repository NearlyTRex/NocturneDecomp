#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/box/boundingbox3d.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfilter/demonfilter.h"
#include "core/dfilter/filtercache.h"
#include "core/dlight/demonlight.h"
#include "core/dlight/lightmappixel.h"
#include "core/rect.h"
#include "engine/matrix/matrix.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/lightparts.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

// The depth every pixel of the scene is at, 32 world units in 24.8, and a pixel's colour for a
// surface facing back down the view, as the background scene draws it.
constexpr int kDepth = 0x2000;
constexpr std::uint32_t kFacingBack = 0x0000007f;
constexpr std::uint32_t kFacingAway = 0x00000081;
constexpr common::CMatrix3x3f kIdentity{.m = {common::CVector3f{.x = 1.0F},
                                              common::CVector3f{.y = 1.0F},
                                              common::CVector3f{.z = 1.0F}}};

// A camera and a 256 by 256 light at the origin looking down z over a screen of the camera's
// frame, every pixel at kDepth facing back, and rows to spare for the light's map.
class CDemonCameraLightTest : public engine::CDemonRendererFixture {
protected:
    void frame(int screen_height) {
        camera_.init(screen_height);
        width_ = static_cast<std::size_t>(camera_.getFramebufferWidth());
        height_ = static_cast<std::size_t>(camera_.getFramebufferHeight());
        pixels_.assign(width_ * height_, kFacingBack);
        depths_.assign(width_ * height_, static_cast<std::uint32_t>(0x7fffffff / kDepth));
        rows_.assign(std::max<std::size_t>(height_, kLightRows), nullptr);
        depth_rows_.clear();
        for (std::size_t row = 0; row < height_; ++row) {
            rows_[row] = pixels_.data() + (row * width_);
            depth_rows_.push_back(depths_.data() + (row * width_));
        }
        ON_CALL(screen_, getScreenRows()).WillByDefault([this] { return std::span(rows_); });
        ON_CALL(screen_, getZBufferRows()).WillByDefault([this] { return std::span(depth_rows_); });
        camera_.setRotationMatrix(kIdentity);
        light_.setRotationMatrix(kIdentity);
        camera_.beginScene(1);
        camera_.endScene(1);
        light_.init();
        light_.setShadowBoundsMode(0);
        light_.beginScene(0);
        light_.endScene(0);
    }

    std::uint32_t &pixel(std::size_t x, std::size_t y) {
        return pixels_.at((y * width_) + x);
    }

    [[nodiscard]] const SLightMapPixel &mapAt(std::size_t x, std::size_t y) const {
        return light_.getLightMap()[(y * 320) + x];
    }

    static constexpr std::size_t kLightRows = 256;
    CLightParts parts_;
    SDemonLightOwners owners_ =
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_);
    CDemonCamera camera_{owners_.camera};
    CDemonLight light_{owners_, 256, 256};
    CFilterCache cache_{dosio_};
    std::size_t width_ = 0;
    std::size_t height_ = 0;
    std::vector<std::uint32_t> pixels_;
    std::vector<std::uint32_t> depths_;
    std::vector<void *> rows_;
    std::vector<std::uint32_t *> depth_rows_;
};

// Each display pixel but the first row's and column's takes its world position through the
// scene's inverse projection, its depth, and its normal from its colour's signed bytes in 127ths;
// the farthest depth drawn is the camera's reach. The fog's drift and the grid's place in it start
// over, a drifting fog taking every plane.
TEST_F(CDemonCameraLightTest, NormalsAndPositionsAreTakenFromWhatWasDrawn) {
    frame(48);
    pixel(3, 2) = 0x00817f00;
    depths_.at((5 * width_) + 5) = 0;
    parts_.tables.fog_drift_plane = 5;
    parts_.tables.fog_drift_fraction = 9;
    parts_.tables.fog_grid.scroll_vector = {.x = 1, .y = 0, .z = 0};
    parts_.tables.fog_grid.sampling_offset = {.x = 7, .y = 8, .z = 9};
    camera_.precomputeNormals();
    EXPECT_EQ(parts_.tables.fog_grid.sampling_offset, (common::CVector3i{}));
    const std::size_t at = (2 * 320) + 3;
    common::CVector3i point;
    static_cast<void>(camera_.screenToWorldCoord(3, 2, &point));
    common::CVector3i world;
    camera_.screenToWorldTransform(&point, &world);
    EXPECT_EQ(camera_.getPrecomputedWorldPositions()[at], world);
    EXPECT_EQ(camera_.getPrecomputedDepths()[at], kDepth);
    EXPECT_TRUE(common::isSameVector(camera_.getPrecomputedNormals()[at],
                                     {.x = -1.0F, .y = 1.0F, .z = 0.0F}));
    EXPECT_TRUE(common::isSameVector(camera_.getPrecomputedNormals()[(4 * 320) + 4],
                                     {.x = 0.0F, .y = 0.0F, .z = 1.0F}));
    EXPECT_EQ(camera_.getPrecomputedDepths()[std::size_t{2} * 320], 0);
    EXPECT_EQ(camera_.getMaxDistance(), 32.0F);
    EXPECT_EQ(parts_.tables.fog_drift_plane, 0);
    EXPECT_EQ(parts_.tables.fog_drift_fraction, 0);
    EXPECT_EQ(parts_.tables.fog_plane_count, 16);
    parts_.tables.fog_grid.scroll_vector = {};
    camera_.precomputeNormals();
    EXPECT_EQ(parts_.tables.fog_plane_count, 1);
    for (const common::CVector3i &drift : {common::CVector3i{.y = 1}, common::CVector3i{.z = 1}}) {
        parts_.tables.fog_grid.scroll_vector = drift;
        camera_.precomputeNormals();
        EXPECT_EQ(parts_.tables.fog_plane_count, 16);
    }
}

// A pixel in the light's view takes its depth there less the bias, its shadow map entry and its
// beam texel; the frame's edge pixels and those facing away get none; each row's extents are its
// first and last lit pixels.
TEST_F(CDemonCameraLightTest, EachPixelInTheLightsViewIsFoundInIt) {
    frame(48);
    pixel(20, 10) = kFacingAway;
    camera_.precomputeNormals();
    camera_.precomputeLight(light_, {.x_min = 0, .x_max = 63, .y_min = 0, .y_max = 47});
    common::CVector3i world = camera_.getPrecomputedWorldPositions()[(10 * 320) + 10];
    common::CVector3i screen;
    light_.worldToScreenWithFrustumCull(&world, &screen);
    ASSERT_GT(screen.z, 0);
    const std::optional<std::size_t> entry =
        light_.projectLightAndMarkVisibility(screen, false, false);
    ASSERT_TRUE(entry.has_value());
    const unsigned mask = light_.getTextureCoordMask();
    const unsigned texel = ((static_cast<unsigned>(screen.y >> light_.getShadowYShift()) & mask)
                            << static_cast<unsigned>(light_.getTextureRowShift())) +
                           (static_cast<unsigned>(screen.x >> light_.getShadowXShift()) & mask);
    EXPECT_EQ(mapAt(10, 10), (SLightMapPixel{.depth = screen.z - 0x80,
                                             .shadow_entry = static_cast<std::uint32_t>(*entry),
                                             .texel = texel}));
    EXPECT_EQ(mapAt(20, 10), SLightMapPixel{});
    EXPECT_EQ(mapAt(0, 10), SLightMapPixel{});
    EXPECT_EQ(mapAt(10, 0), SLightMapPixel{});
    EXPECT_EQ(mapAt(63, 10), SLightMapPixel{});
    EXPECT_EQ(mapAt(10, 47), SLightMapPixel{});
    EXPECT_NE(mapAt(30, 30).depth, 0);
    int first = CDemonLight::kNoLeftExtent;
    int last = 0;
    for (std::size_t x = 0; x < 64; ++x) {
        if (mapAt(x, 10).depth != 0) {
            first = std::min(first, static_cast<int>(x));
            last = static_cast<int>(x);
        }
    }
    EXPECT_LE(first, 10);
    EXPECT_EQ(light_.getLeftExtents()[10], first);
    EXPECT_EQ(light_.getRightExtents()[10], last);
    EXPECT_EQ(light_.getLeftExtents()[0], CDemonLight::kNoLeftExtent);
    EXPECT_EQ(light_.getRightExtents()[0], 0);
}

// The moving screen's light lights what faces away too, its depths taken further.
TEST_F(CDemonCameraLightTest, TheMovingScreensLightIgnoresFacingAndTakesMoreBias) {
    givenFile("art\\movscrn.raw", std::string(std::size_t{64} * 64, '\x10'));
    frame(48);
    pixel(20, 10) = kFacingAway;
    camera_.precomputeNormals();
    camera_.precomputeLight(light_, {.x_min = 0, .x_max = 63, .y_min = 0, .y_max = 47});
    const int plain = mapAt(20, 11).depth;
    camera_.precomputeNormals();
    light_.applyFilter(*cache_.getFilter("movscrn.raw", 0), 0, 0, 0);
    camera_.precomputeLight(light_, {.x_min = 0, .x_max = 63, .y_min = 0, .y_max = 47});
    EXPECT_NE(mapAt(20, 10).depth, 0);
    EXPECT_EQ(mapAt(20, 11).depth, plain - 0x80);
}

// A point the light doesn't see is out of it: the moving screen's, which faces any way.
TEST_F(CDemonCameraLightTest, APointBehindTheLightIsOutOfIt) {
    givenFile("art\\movscrn.raw", std::string(std::size_t{64} * 64, '\x10'));
    frame(48);
    light_.applyFilter(*cache_.getFilter("movscrn.raw", 0), 0, 0, 0);
    camera_.precomputeNormals();
    light_.setRotationMatrix({.m = {common::CVector3f{.x = -1.0F}, common::CVector3f{.y = 1.0F},
                                    common::CVector3f{.z = -1.0F}}});
    light_.beginScene(0);
    light_.endScene(0);
    camera_.precomputeLight(light_, {.x_min = 0, .x_max = 63, .y_min = 0, .y_max = 47});
    EXPECT_EQ(mapAt(10, 10), SLightMapPixel{});
    EXPECT_EQ(light_.getLeftExtents()[10], CDemonLight::kNoLeftExtent);
}

// For a circular shadow a point in the corner of the light's view, off its circle, is out of it.
TEST_F(CDemonCameraLightTest, APointOffTheLightsCircleIsOutOfIt) {
    frame(48);
    camera_.precomputeNormals();
    light_.setShadowBoundsMode(1);
    camera_.precomputeLight(light_, {.x_min = 0, .x_max = 63, .y_min = 0, .y_max = 47});
    EXPECT_EQ(mapAt(1, 1), SLightMapPixel{});
    EXPECT_NE(mapAt(32, 24).depth, 0);
}

// On a 480-line frame only the rectangle's pixels are found, the rows outside it lit by none.
TEST_F(CDemonCameraLightTest, OnAFullFrameOnlyTheRectangleIsFound) {
    frame(480);
    camera_.precomputeNormals();
    camera_.precomputeLight(light_, {.x_min = 5, .x_max = 200, .y_min = 10, .y_max = 20});
    EXPECT_EQ(light_.getLeftExtents()[9], CDemonLight::kNoLeftExtent);
    EXPECT_EQ(light_.getRightExtents()[21], 0);
    EXPECT_EQ(light_.getLeftExtents()[10], 5);
    EXPECT_EQ(light_.getRightExtents()[10], 200);
}

// Each precomputed light takes the next of eight maps; a ninth is fatal, naming the camera.
TEST_F(CDemonCameraLightTest, NoMoreThanEightLightsArePrecomputed) {
    frame(48);
    camera_.setCameraName("hall");
    camera_.precomputeNormals();
    const CRect all{.x_min = 0, .x_max = 63, .y_min = 0, .y_max = 47};
    camera_.precomputeLight(light_, all);
    const SLightMapPixel *first = light_.getLightMap().data();
    camera_.precomputeLight(light_, all);
    EXPECT_EQ(light_.getLightMap().data(), first + (std::ptrdiff_t{320} * 240));
    for (int light = 2; light < CDemonCamera::kMaxPrecomputedLights; ++light) {
        camera_.precomputeLight(light_, all);
    }
    EXPECT_THAT([&] { camera_.precomputeLight(light_, all); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                    "CDemonCamera::precomputeLight - Too many lights visible from camera hall")));
    camera_.precomputeNormals();
    camera_.precomputeLight(light_, all);
    EXPECT_EQ(light_.getLightMap().data(), first);
}

// Each lit pixel in front of the light's shadow map adds the beam's level to the coronas' light,
// wrapping; a pixel the light doesn't reach, or one behind the map, adds nothing.
TEST_F(CDemonCameraLightTest, TheLightsBeamIsAddedWhereItReaches) {
    frame(48);
    const std::span<const std::uint8_t> beam = light_.getPrecomputedLightingTextures();
    const auto texel = static_cast<std::uint32_t>(std::ranges::max_element(beam) - beam.begin());
    std::vector<SLightMapPixel> map(std::size_t{320} * 240);
    map[(3 * 320) + 4] = {.depth = 5, .shadow_entry = 0, .texel = texel};
    map[(3 * 320) + 5] = {.depth = 0, .shadow_entry = 0, .texel = texel};
    map[(3 * 320) + 6] = {.depth = -1, .shadow_entry = 0, .texel = texel};
    map[(3 * 320) + 9] = {.depth = 5, .shadow_entry = 0, .texel = texel};
    light_.setLightMap(map);
    light_.getLeftExtents()[3] = 4;
    light_.getRightExtents()[3] = 8;
    light_.getLeftExtents()[4] = CDemonLight::kNoLeftExtent;
    light_.getRightExtents()[4] = 0;
    std::vector<std::uint8_t> &corona = parts_.tables.corona_light;
    std::ranges::fill(corona, 250);
    const std::uint8_t level = beam[texel];
    ASSERT_GT(level, 6);
    camera_.addLightmapToCorona(light_);
    EXPECT_EQ(corona[(3 * 320) + 4], static_cast<std::uint8_t>(250 + level));
    EXPECT_EQ(corona[(3 * 320) + 5], 250);
    EXPECT_EQ(corona[(3 * 320) + 6], 250);
    EXPECT_EQ(corona[(3 * 320) + 9], 250);
    EXPECT_EQ(corona[(4 * 320) + 4], 250);
}

// The light through a filter of 16 everywhere, which its intensity of a quarter makes a beam of
// 4, 4 << 10 being a sixteenth of full.
class CDemonCameraSpatialTest : public CDemonCameraLightTest {
protected:
    // Two thirds of a sixteenth, and a sixteenth: one sample's level unfaced, and facing
    // squarely.
    static constexpr int kUnfacedSample = 2730;
    static constexpr int kFacingSample = 4096;
    // 32 world units ahead of the light, in 24.8.
    static constexpr common::CVector3i kAhead{.x = 0, .y = 0, .z = kDepth};
    // The light's map is this many pixels each way.
    static constexpr int kMapSize = 256;

    CDemonCameraSpatialTest() {
        givenFile("art\\flat.raw", std::string(std::size_t{64} * 64, '\x10'));
        frame(48);
        light_.applyFilter(*cache_.getFilter("flat.raw", 0), 0, 0, 0);
    }

    [[nodiscard]] common::CVector3i screenOf(common::CVector3i world) {
        common::CVector3i screen;
        light_.worldToScreenWithFrustumCull(&world, &screen);
        return screen;
    }

    // The light's map at the point's own pixel brought to the depth.
    void setShadowDepthAt(const common::CVector3i &world, std::uint16_t depth) {
        const common::CVector3i screen = screenOf(world);
        light_.beginScene(1);
        static_cast<std::uint16_t *>(rows_.at(static_cast<std::size_t>(
            screen.y >> 16)))[static_cast<std::size_t>(screen.x >> 16)] = depth;
        light_.endScene(0);
    }

    // The light's view through a viewport other than its map's, whose projection reaches no
    // further than a pixel inside each edge: a larger one, or one starting above the map, lets a
    // point sit on the map's edge pixels. The scene ends on the map's own viewport, and beginning
    // the light's scene takes the view back to the map's.
    void viewThrough(int left, int top, int right, int bottom) {
        light_.beginScene(1);
        two_d_.setupViewportAndClipping(left, top, right, bottom);
        light_.updateTransformMatrices();
        two_d_.setupViewportAndClipping(0, 0, kMapSize - 1, kMapSize - 1);
        light_.endScene(0);
    }

    // A point kDepth ahead, moved along one axis in 24.8 until its map pixel along that axis is
    // the one asked for.
    [[nodiscard]] common::CVector3i pointAtPixel(int common::CVector3i::*axis, int pixel) {
        for (int offset = -kDepth; offset <= kDepth; ++offset) {
            common::CVector3i world = kAhead;
            world.*axis = offset;
            const common::CVector3i screen = screenOf(world);
            if (screen.z > 0 && (screen.*axis >> 16) == pixel) {
                return world;
            }
        }
        ADD_FAILURE() << "no point at pixel " << pixel;
        return kAhead;
    }
};

// Unfaced, the point takes two thirds of the beam, averaged over its pixel and the four beside
// it; a pixel the light's map hides past the bias adds nothing but still counts.
TEST_F(CDemonCameraSpatialTest, TheBeamIsAveragedOverThePointAndItsNeighbours) {
    EXPECT_EQ(CDemonCamera::sampleLightingAntialiased(kAhead, light_, 0xaaaa), kUnfacedSample);
    const int depth = screenOf(kAhead).z;
    setShadowDepthAt(kAhead, static_cast<std::uint16_t>(depth - 0x90 + 1));
    EXPECT_EQ(CDemonCamera::sampleLightingAntialiased(kAhead, light_, 0xaaaa), kUnfacedSample);
    setShadowDepthAt(kAhead, static_cast<std::uint16_t>(depth - 0x90));
    EXPECT_EQ(CDemonCamera::sampleLightingAntialiased(kAhead, light_, 0xaaaa),
              (4 * kUnfacedSample) / 5);
}

// At the map's edges the neighbours past it aren't counted, here the column left of the second.
// With the point's own pixel hidden, three lit of four counted is three quarters.
TEST_F(CDemonCameraSpatialTest, NeighboursPastTheMapsEdgesAreLeftOut) {
    const common::CVector3i world = pointAtPixel(&common::CVector3i::x, 1);
    setShadowDepthAt(world, 0);
    EXPECT_EQ(CDemonCamera::sampleLightingAntialiased(world, light_, 0xaaaa),
              (3 * kUnfacedSample) / 4);
}

// A view larger than the map reaches its last column and row, and one starting above it its first
// row: the neighbours past each are left out too.
TEST_F(CDemonCameraSpatialTest, NeighboursPastTheMapsOtherEdgesAreLeftOut) {
    constexpr int kLast = kMapSize - 1;
    constexpr int kWide = (2 * kMapSize) - 1;
    const auto threeOfFour = [this](const std::array<int, 4> &viewport,
                                    int common::CVector3i::*axis, int pixel) {
        const auto [left, top, right, bottom] = viewport;
        viewThrough(left, top, right, bottom);
        const common::CVector3i world = pointAtPixel(axis, pixel);
        setShadowDepthAt(world, 0);
        viewThrough(left, top, right, bottom);
        return CDemonCamera::sampleLightingAntialiased(world, light_, 0xaaaa);
    };
    EXPECT_EQ(threeOfFour({0, 0, kWide, kLast}, &common::CVector3i::x, kLast),
              (3 * kUnfacedSample) / 4);
    EXPECT_EQ(threeOfFour({0, 0, kLast, kWide}, &common::CVector3i::y, kLast),
              (3 * kUnfacedSample) / 4);
    EXPECT_EQ(threeOfFour({0, -kMapSize, kLast, kLast}, &common::CVector3i::y, 0),
              (3 * kUnfacedSample) / 4);
}

TEST_F(CDemonCameraSpatialTest, APointOutOfTheLightsViewIsUnlit) {
    EXPECT_EQ(CDemonCamera::sampleLightingAntialiased({.z = -kDepth}, light_, 0xaaaa), 0);
}

// A normal facing the light squarely takes all of it, one side on or facing away none.
TEST_F(CDemonCameraSpatialTest, TheLightIsAsStrongAsTheNormalFacesIt) {
    EXPECT_EQ(CDemonCamera::calculateAttenuatedDirectionalLight(kAhead, light_, std::nullopt),
              kUnfacedSample);
    EXPECT_EQ(CDemonCamera::calculateAttenuatedDirectionalLight(kAhead, light_,
                                                                common::CVector3i{.z = -0x10000}),
              kFacingSample);
    EXPECT_EQ(CDemonCamera::calculateAttenuatedDirectionalLight(kAhead, light_,
                                                                common::CVector3i{.x = 0x10000}),
              0);
    EXPECT_EQ(CDemonCamera::calculateAttenuatedDirectionalLight(kAhead, light_,
                                                                common::CVector3i{.z = 0x10000}),
              0);
}

// A box is seen unless all its corners are past one side of the light's view, placed and turned
// by the actor's place and turn; the renderer's transform is left as it was.
TEST_F(CDemonCameraSpatialTest, ABoxIsSeenUnlessItsCornersAreAllPastOneSide) {
    const CBoundingBox3D ahead{.min = {.x = -1.0F, .y = -1.0F, .z = 10.0F},
                               .max = {.x = 1.0F, .y = 1.0F, .z = 12.0F}};
    const CBoundingBox3D around{.min = {.x = -1.0F, .y = -1.0F, .z = -1.0F},
                                .max = {.x = 1.0F, .y = 1.0F, .z = 1.0F}};
    const CBoundingBox3D across{.min = {.x = -100.0F, .y = -1.0F, .z = 10.0F},
                                .max = {.x = 100.0F, .y = 1.0F, .z = 12.0F}};
    const CBoundingBox3D right{.min = {.x = 100.0F, .y = -1.0F, .z = 10.0F},
                               .max = {.x = 101.0F, .y = 1.0F, .z = 12.0F}};
    matrix_.setRelativeOrigin({.x = 5});
    const common::CMatrix3x3i transform = matrix_.getTransformMatrix();
    EXPECT_TRUE(light_.isBoundingBoxVisible({}, {}, ahead));
    EXPECT_FALSE(light_.isBoundingBoxVisible({}, {.y = 3.14159265F}, ahead));
    EXPECT_TRUE(light_.isBoundingBoxVisible({.z = 20.0F}, {}, around));
    EXPECT_FALSE(light_.isBoundingBoxVisible({.z = -20.0F}, {}, around));
    EXPECT_TRUE(light_.isBoundingBoxVisible({}, {}, across));
    EXPECT_FALSE(light_.isBoundingBoxVisible({}, {}, right));
    EXPECT_EQ(matrix_.getRelativeOrigin(), (common::CVector3i{.x = 5}));
    EXPECT_EQ(matrix_.getTransformMatrix(), transform);
}

} // namespace
} // namespace nocturne::core
