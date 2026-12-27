#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/box/boundingbox3d.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/coronaoutline.h"
#include "core/dcamera/demoncamera.h"
#include "core/dfilter/demonfilter.h"
#include "core/dfilter/filtercache.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/dlight/demonlight.h"
#include "core/dlight/lightmappixel.h"
#include "core/rect.h"
#include "engine/matrix/matrix.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/lightparts.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::Each;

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

// The depth buffer's value for a depth, and for none drawn and for a depth of nothing.
constexpr std::uint32_t storedDepth(int depth) {
    return static_cast<std::uint32_t>(0x7fffffff / depth);
}
constexpr std::uint32_t kNothingDrawn = 0;
constexpr std::uint32_t kDepthOfNothing = 0x80000000U;

// On a 480-line frame, a pixel not on both an even row and an even column whose depth is more than
// 0x400 from its display pixel's is on an edge, taking the display pixel around that one nearest
// its depth, the first such from the one above clockwise. Here two pixels are near: the even one
// makes its display pixel near, so the three others sharing it are edges taking the one above,
// and the odd one is an edge taking the display pixel to its right.
TEST_F(CDemonCameraLightTest, PixelsOnTheBackdropsDepthEdgesTakeTheDisplayPixelNearestThem) {
    frame(480);
    depths_.at((51 * width_) + 101) = storedDepth(0x800);
    depths_.at((50 * width_) + 102) = storedDepth(0x800);
    camera_.precomputeNormals();
    const std::span<const SBackdropEdge> edges =
        std::span(parts_.tables.backdrop_edges).first(parts_.tables.backdrop_edge_count);
    EXPECT_THAT(edges, ::testing::ElementsAre(SBackdropEdge{.x = 103, .y = 50, .offset = -320},
                                              SBackdropEdge{.x = 101, .y = 51, .offset = 1},
                                              SBackdropEdge{.x = 102, .y = 51, .offset = -320},
                                              SBackdropEdge{.x = 103, .y = 51, .offset = -320}));
}

// A frame short of 480 lines has none.
TEST_F(CDemonCameraLightTest, AFrameShortOfFourHundredAndEightyLinesHasNoEdges) {
    frame(48);
    depths_.at((11 * width_) + 11) = storedDepth(0x800);
    parts_.tables.backdrop_edge_count = 5;
    camera_.precomputeNormals();
    EXPECT_EQ(parts_.tables.backdrop_edge_count, 0U);
}

// No more than 10000 are listed. The first takes the display pixel to its right, as the display's
// first row, above it, is left at no depth.
TEST_F(CDemonCameraLightTest, NoMoreThanTenThousandEdgesAreListed) {
    frame(480);
    for (std::size_t y = 0; y < height_; y += 2) {
        for (std::size_t x = 0; x < width_; x += 2) {
            depths_.at((y * width_) + x) = storedDepth(0x800);
        }
    }
    camera_.precomputeNormals();
    EXPECT_EQ(parts_.tables.backdrop_edge_count, SCameraTables::kMaxBackdropEdges);
    EXPECT_EQ(parts_.tables.backdrop_edges[0], (SBackdropEdge{.x = 3, .y = 2, .offset = 1}));
}

// An edge's pixel with no display pixel around it nearer its depth than the farthest apart two
// depths can be keeps its entry's last offset, and without one isn't listed: here nothing drawn
// among pixels at a depth of nothing.
TEST_F(CDemonCameraLightTest, AnEdgeWithNoNearerNeighbourKeepsItsEntrysLastOffset) {
    frame(480);
    std::ranges::fill(depths_, kDepthOfNothing);
    depths_.at((51 * width_) + 101) = kNothingDrawn;
    parts_.tables.backdrop_edges[0] = {};
    camera_.precomputeNormals();
    EXPECT_EQ(parts_.tables.backdrop_edge_count, 0U);
    parts_.tables.backdrop_edges[0] = {.x = 0, .y = 0, .offset = 7};
    camera_.precomputeNormals();
    ASSERT_EQ(parts_.tables.backdrop_edge_count, 1U);
    EXPECT_EQ(parts_.tables.backdrop_edges[0], (SBackdropEdge{.x = 101, .y = 51, .offset = 7}));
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

// A surface sloping away in the light is taken nearer still, by how far it slopes over the shadow
// map entries it is compared with.
TEST_F(CDemonCameraLightTest, ASlopingSurfaceTakesMoreBias) {
    frame(48);
    pixel(20, 10) = 0x00005a5a; // halfway down from facing back
    camera_.precomputeNormals();
    camera_.precomputeLight(light_, {.x_min = 0, .x_max = 63, .y_min = 0, .y_max = 47});
    EXPECT_GT(mapAt(20, 10).depth, 0);
    EXPECT_LT(mapAt(20, 10).depth, mapAt(21, 10).depth);
}

// Nearer the light than the bias a pixel's depth falls below 0, which nothing lights.
TEST_F(CDemonCameraLightTest, ASurfaceWithinTheBiasOfTheLightIsUnlit) {
    frame(48);
    camera_.precomputeNormals();
    const common::CVector3i world = camera_.getPrecomputedWorldPositions()[(24 * 320) + 32];
    light_.setPosition({.x = static_cast<float>(world.x) / 256.0F,
                        .y = static_cast<float>(world.y) / 256.0F,
                        .z = (static_cast<float>(world.z) / 256.0F) - 0.25F});
    light_.beginScene(0);
    light_.endScene(0);
    camera_.precomputeLight(light_, {.x_min = 0, .x_max = 63, .y_min = 0, .y_max = 47});
    EXPECT_LT(mapAt(32, 24).depth, 0);
    std::vector<std::uint8_t> &corona = parts_.tables.corona_light;
    std::ranges::fill(corona, 0);
    camera_.addLightmapToCorona(light_);
    EXPECT_EQ(corona[(24 * 320) + 32], 0);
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

// The flat beam's light one unit behind the camera, so the eye is inside its cone, over the wall
// at kDepth, the coronas' light dark. Its reach of 999.9 makes its depths' most 255974, and the
// beam's level on the wall, 4 times the 247526 short of it, 7 when shifted down by the 17 that
// reach takes; 5 where the map hides the pixel's own entry, a quarter of those round it.
class CDemonCameraBeamTest : public CDemonCameraSpatialTest {
protected:
    static constexpr std::uint8_t kUnshadowedBeam = 7;
    static constexpr std::uint8_t kPartlyShadowedBeam = 5;
    static constexpr float kReach = 999.9F;

    CDemonCameraBeamTest() {
        place(-1.0F);
        camera_.precomputeNormals();
        std::ranges::fill(parts_.tables.corona_light, 0);
    }

    // The light placed, its map cleared; the light's scene takes its reach from the map, none
    // when clear, so it is given its reach after.
    void place(float z) {
        place({.x = 0.0F, .y = 0.0F, .z = z});
    }

    void place(const common::CVector3f &position) {
        light_.setPosition(position);
        light_.beginScene(0);
        light_.endScene(0);
        light_.setMaxDistance(kReach);
    }

    void renderBeam() {
        camera_.beginScene(1);
        camera_.renderLightCoronas(light_);
        camera_.endScene(1);
    }

    [[nodiscard]] std::uint8_t lightAt(std::size_t x, std::size_t y) const {
        return parts_.tables.corona_light.at((y * 320) + x);
    }

    [[nodiscard]] common::CVector3i worldAt(std::size_t x, std::size_t y) const {
        return camera_.getPrecomputedWorldPositions()[(y * 320) + x];
    }
};

// Each pixel of the display in front of the beam's shadow map and facing the light takes the
// beam, dimmed by what the map hides round it; one facing away or behind the map takes none.
TEST_F(CDemonCameraBeamTest, InsideTheConeEachPixelTheBeamReachesTakesIt) {
    pixel(20, 24) = kFacingAway;
    camera_.precomputeNormals();
    setShadowDepthAt(worldAt(40, 24), 0x100);
    renderBeam();
    EXPECT_EQ(lightAt(32, 24), kUnshadowedBeam);
    EXPECT_EQ(lightAt(5, 5), kUnshadowedBeam);
    EXPECT_EQ(lightAt(20, 24), 0);
    EXPECT_EQ(lightAt(40, 24), kPartlyShadowedBeam);
    EXPECT_EQ(lightAt(64, 24), 0);
    light_.beginScene(1);
    for (std::size_t row = 0; row < kLightRows; ++row) {
        std::fill_n(static_cast<std::uint16_t *>(rows_.at(row)), kMapSize, std::uint16_t{0x100});
    }
    light_.endScene(0);
    light_.setMaxDistance(kReach);
    std::ranges::fill(parts_.tables.corona_light, 0);
    renderBeam();
    EXPECT_EQ(lightAt(32, 24), 0);
}

// A reach short of the map's unshadowed depth lights nothing.
TEST_F(CDemonCameraBeamTest, ABeamShortOfItsMapsDepthLightsNothing) {
    light_.setMaxDistance(100.0F);
    renderBeam();
    EXPECT_THAT(parts_.tables.corona_light, Each(0));
}

// The eye is within the beam's reach and the wall, 33 feet from the light, is past it.
TEST_F(CDemonCameraBeamTest, AWallPastTheBeamsReachTakesNone) {
    light_.setMaxDistance(20.0F);
    renderBeam();
    EXPECT_EQ(parts_.tables.corona_outline.left_extents[0], 0);
    EXPECT_THAT(parts_.tables.corona_light, Each(0));
}

// Once the beam's corona is drawn, a still fog's plane is copied over the display again, scaled
// from 320 by 240 to the display's 64 by 48; the precompute had it due too.
TEST_F(CDemonCameraBeamTest, AStillFogIsCopiedOverTheDisplayWhenDue) {
    std::vector<std::uint8_t> &planes = parts_.tables.fog_planes;
    for (std::size_t at = 0; at < SCameraTables::kFogPlaneSize; ++at) {
        planes[at] = static_cast<std::uint8_t>(at % 251);
    }
    const auto scaled = [&planes](std::size_t x, std::size_t y) {
        return planes[(y * 5 * 320) + (x * 5)];
    };
    camera_.processCorona();
    EXPECT_EQ(parts_.tables.fog_mix[(7 * 320) + 9], scaled(9, 7));
    EXPECT_EQ(parts_.tables.fog_mix[(47 * 320) + 63], scaled(63, 47));
    std::ranges::fill(parts_.tables.fog_mix, 0);
    camera_.processCorona();
    EXPECT_THAT(parts_.tables.fog_mix, Each(0));
    renderBeam();
    camera_.processCorona();
    EXPECT_EQ(parts_.tables.fog_mix[(7 * 320) + 9], scaled(9, 7));
}

// At twice the camera's focal length the light sees only the middle of the wall, though the eye is
// inside its cone: what is outside its view takes none of its beam.
TEST_F(CDemonCameraBeamTest, WhatIsOutsideTheLightsViewTakesNone) {
    light_.setFocalLength(56.0F);
    place(-1.0F);
    renderBeam();
    EXPECT_EQ(parts_.tables.corona_outline.right_extents[0], 319);
    EXPECT_EQ(lightAt(32, 24), kUnshadowedBeam);
    EXPECT_EQ(lightAt(2, 2), 0);
    EXPECT_EQ(lightAt(63, 47), 0);
}

// The eye is inside the cone only within each of its four sides and short of its reach: past any
// one, nothing outlines the beam.
TEST_F(CDemonCameraBeamTest, TheEyeIsInsideOnlyWithinTheConesSidesAndReach) {
    const SCoronaOutline &outline = parts_.tables.corona_outline;
    for (const common::CVector3f &beside :
         {common::CVector3f{.x = -100.0F, .z = -1.0F}, common::CVector3f{.x = 100.0F, .z = -1.0F},
          common::CVector3f{.y = -100.0F, .z = -1.0F}, common::CVector3f{.y = 100.0F, .z = -1.0F},
          common::CVector3f{.z = -1000.0F}}) {
        place(beside);
        renderBeam();
        EXPECT_EQ(outline.left_extents[0], camera_.getDisplayWidth());
    }
    place(-1.0F);
    renderBeam();
    EXPECT_EQ(outline.left_extents[0], 0);
}

// From outside, the beam's cone and cap outline its corona, here each face clipped to a triangle
// over the first eight rows, its first row 7 wide: the cone's sides each from the rim's next
// corner, and the cap's fan short of its last triangle. Culling is back on after.
TEST_F(CDemonCameraBeamTest, FromOutsideTheConeAndCapOutlineTheBeam) {
    place(5.0F);
    const auto corner = [](int x, int y) {
        platform::SRenderVertex vertex;
        vertex.projected_vertex = {.transformed_x = x,
                                   .transformed_y = y,
                                   .transformed_z = 0x1000,
                                   .inv_z = 9,
                                   .screen_x = x << 16,
                                   .screen_y = y << 16};
        return vertex;
    };
    clipped_ = {corner(0, 0), corner(8, 0), corner(0, 8)};
    renderBeam();
    const SCoronaOutline &outline = parts_.tables.corona_outline;
    EXPECT_EQ(outline.left_extents[0], 0);
    EXPECT_EQ(outline.right_extents[0], 7);
    EXPECT_EQ(outline.left_extents[8], camera_.getDisplayWidth());
    EXPECT_EQ(geometry_clips_.size(), 16U + 14U);
    EXPECT_THAT(geometry_clips_.front(), ::testing::ElementsAre(1, 0, 16));
    EXPECT_THAT(geometry_clips_[15], ::testing::ElementsAre(0, 15, 16));
    EXPECT_THAT(geometry_clips_.back(), ::testing::ElementsAre(0, 13, 14));
    EXPECT_EQ(three_d_.getCullingMode(), 0);
}

// A side of the cone passing the camera, whose reciprocal depth no longer fits once the rasteriser
// has shifted it, or one past the wall: the wall under it is in the light's view, and is lit.
TEST_F(CDemonCameraBeamTest, TheConesOwnDepthHidesNothing) {
    place(5.0F);
    for (const int inv_z : {0x1000000, 9}) {
        const auto corner = [inv_z](int x, int y) {
            platform::SRenderVertex vertex;
            vertex.projected_vertex = {.transformed_x = x,
                                       .transformed_y = y,
                                       .transformed_z = 0x1000,
                                       .inv_z = inv_z,
                                       .screen_x = x << 16,
                                       .screen_y = y << 16};
            return vertex;
        };
        clipped_ = {corner(0, 0), corner(60, 0), corner(0, 60)};
        std::ranges::fill(parts_.tables.corona_light, 0);
        renderBeam();
        EXPECT_EQ(lightAt(20, 20), kUnshadowedBeam) << inv_z;
    }
}

// The camera over the wall at kDepth, its coronas' light dark, and a flame's globe of radius 20,
// its light whole and its intensity 32, at 16 ahead: it takes in the eye and the middle of the
// wall.
class CDemonCameraCoronaTest : public CDemonCameraLightTest {
protected:
    CDemonCameraCoronaTest() {
        frame(48);
        camera_.precomputeNormals();
        std::ranges::fill(corona(), 0);
        place(globe_, 16.0F, EGlobeCorona::kFlame);
    }

    static void place(CDemonGlobe &globe, float ahead, EGlobeCorona mode, float radius = 20.0F) {
        globe.setPosition({.x = 0.0F, .y = 0.0F, .z = ahead});
        globe.setIntensity(32);
        globe.setIntensityMultiplier(0xffff);
        globe.precomputeAttenuation(radius);
        globe.setCoronaMode(mode);
    }

    std::vector<std::uint8_t> &corona() {
        return parts_.tables.corona_light;
    }

    static std::size_t at(std::size_t x, std::size_t y) {
        return (y * 320) + x;
    }

    // The pixel's squared distance from the globe's centre, 16.16, when within its radius.
    [[nodiscard]] std::optional<std::int64_t> reach(const CDemonGlobe &globe,
                                                    std::size_t pixel) const {
        const common::CVector3i &world = camera_.getPrecomputedWorldPositions()[pixel];
        const common::CVector3i &centre = globe.getPositionScaled();
        const std::int64_t limit = globe.getLinearRadiusScaled();
        const std::int64_t x = world.x - centre.x;
        const std::int64_t y = world.y - centre.y;
        const std::int64_t z = world.z - centre.z;
        if (std::abs(x) >= limit || std::abs(y) >= limit || std::abs(z) >= limit) {
            return std::nullopt;
        }
        const std::int64_t squared = (x * x) + (y * y) + (z * z);
        if (squared >= globe.getQuadraticRadiusScaled()) {
            return std::nullopt;
        }
        return squared;
    }

    // The light each display pixel the globe reaches takes: its falloff, or a flame's light of
    // 63 at its centre by the level in 64ths, where the first row and column, at no depth, hide
    // its centre.
    template <typename Light>
    [[nodiscard]] std::vector<std::uint8_t> lit(const CDemonGlobe &globe, Light light) const {
        std::vector<std::uint8_t> expected(std::size_t{320} * 240);
        for (std::size_t y = 0; y < 48; ++y) {
            for (std::size_t x = 0; x < 64; ++x) {
                const std::optional<std::int64_t> squared = reach(globe, at(x, y));
                if (squared.has_value()) {
                    const std::int64_t left = (globe.getQuadraticRadiusScaled() - *squared) >> 16;
                    expected[at(x, y)] = static_cast<std::uint8_t>(light(left, x, y));
                }
            }
        }
        EXPECT_GT(std::ranges::count_if(expected, [](std::uint8_t level) { return level != 0; }),
                  0);
        return expected;
    }

    [[nodiscard]] std::vector<std::uint8_t> fallingOff(const CDemonGlobe &globe) const {
        return lit(globe, [&globe](std::int64_t left, std::size_t, std::size_t) {
            return (left * globe.getFalloffValue()) >> 16;
        });
    }

    [[nodiscard]] std::vector<std::uint8_t> flameLight(const CDemonGlobe &globe,
                                                       std::int64_t level) const {
        return lit(globe, [&globe, level](std::int64_t left, std::size_t x, std::size_t y) {
            const std::int64_t light =
                x == 0 || y == 0 ? 0 : left * 63 / (globe.getQuadraticRadiusScaled() >> 16);
            return (light * level) >> 6;
        });
    }

    CDemonGlobe globe_;
};

// A globe whose corona waits for the halos is drawn only with them, and falls off from its centre.
TEST_F(CDemonCameraCoronaTest, ACoronaWaitingForTheHalosFallsOffOnlyWithThem) {
    place(globe_, 16.0F, EGlobeCorona::kWithHalos);
    camera_.renderGlobeCoronas(globe_, false);
    EXPECT_THAT(corona(), Each(0));
    camera_.renderGlobeCoronas(globe_, true);
    EXPECT_EQ(corona(), fallingOff(globe_));
}

// A flame's corona, drawn without the halos, gives 63 at its centre by its flicker. It is kept
// until the next precompute, where it was and by the flicker it then has.
TEST_F(CDemonCameraCoronaTest, AFlamesCoronaIsWorkedOutOnceUntilTheNextPrecompute) {
    camera_.renderGlobeCoronas(globe_, false);
    EXPECT_EQ(corona(), flameLight(globe_, 63));
    std::ranges::fill(corona(), 0);
    globe_.setIntensityMultiplier(0x8000);
    const std::vector<std::uint8_t> halved = flameLight(globe_, 32);
    globe_.setPosition({.x = 0.0F, .y = 0.0F, .z = 100.0F});
    camera_.renderGlobeCoronas(globe_, false);
    EXPECT_EQ(corona(), halved);
    camera_.precomputeNormals();
    std::ranges::fill(corona(), 0);
    camera_.renderGlobeCoronas(globe_, false);
    EXPECT_THAT(corona(), Each(0));
}

// Here the wall at (30, 24) is a quarter as far: (28, 24) loses the flame's light behind it on
// the way to the centre, and (36, 24) keeps it; so does a pixel with nothing drawn there since
// the precompute, at no depth. With the centre off the screen, nothing hides it.
TEST_F(CDemonCameraCoronaTest, TheBackdropBetweenAPixelAndTheFlamesCentreHidesIt) {
    depths_.at((24 * width_) + 30) = storedDepth(kDepth / 4);
    camera_.precomputeNormals();
    camera_.renderGlobeCoronas(globe_, false);
    EXPECT_EQ(corona()[at(28, 24)], 0);
    EXPECT_GT(corona()[at(36, 24)], 0);
    std::ranges::fill(corona(), 0);
    camera_.precomputeNormals();
    depths_.at((24 * width_) + 34) = kNothingDrawn;
    camera_.renderGlobeCoronas(globe_, false);
    EXPECT_EQ(corona()[at(34, 24)], 0);
    EXPECT_GT(corona()[at(36, 24)], 0);
    CDemonGlobe behind;
    place(behind, -4.0F, EGlobeCorona::kFlame, 40.0F);
    camera_.renderGlobeCoronas(behind, false);
    EXPECT_GT(corona()[at(28, 24)], 0);
}

// The ball takes in only what is within its radius each way: a pixel with nothing drawn is at no
// depth.
TEST_F(CDemonCameraCoronaTest, TheBallTakesInOnlyWhatIsWithinItEachWay) {
    depths_.at((24 * width_) + 32) = kNothingDrawn;
    camera_.precomputeNormals();
    for (const common::CVector3f &centre :
         {common::CVector3f{.z = -5.0F}, common::CVector3f{.y = 10.0F, .z = 16.0F}}) {
        place(globe_, 0.0F, EGlobeCorona::kWithHalos);
        globe_.setPosition(centre);
        std::ranges::fill(corona(), 0);
        camera_.renderGlobeCoronas(globe_, true);
        EXPECT_EQ(corona(), fallingOff(globe_));
        EXPECT_EQ(corona()[at(32, 24)], 0);
    }
}

// From outside, the ball's faces toward the eye outline its corona, here each clipped to a
// triangle over the first eight rows, its first row 7 wide: the rest of the display is left out,
// whether the corona falls off or a flame's is kept.
TEST_F(CDemonCameraCoronaTest, FromOutsideTheBallsFacesOutlineItsCorona) {
    const auto corner = [](int x, int y) {
        platform::SRenderVertex vertex;
        vertex.projected_vertex = {.transformed_x = x,
                                   .transformed_y = y,
                                   .transformed_z = 0x1000,
                                   .inv_z = 9,
                                   .screen_x = x << 16,
                                   .screen_y = y << 16};
        return vertex;
    };
    clipped_ = {corner(0, 0), corner(8, 0), corner(0, 8)};
    for (const EGlobeCorona mode : {EGlobeCorona::kWithHalos, EGlobeCorona::kFlame}) {
        place(globe_, 28.0F, mode, 2.0F);
        camera_.renderGlobeCoronas(globe_, true);
        const SCoronaOutline &outline = parts_.tables.corona_outline;
        EXPECT_EQ(outline.left_extents[0], 0);
        EXPECT_EQ(outline.right_extents[0], 7);
        EXPECT_EQ(outline.left_extents[8], camera_.getFramebufferWidth());
        camera_.renderGlobeCoronas(globe_, true);
        EXPECT_TRUE(std::ranges::all_of(std::span(corona()).subspan(std::size_t{8} * 320),
                                        [](std::uint8_t level) { return level == 0; }));
    }
}

// Past eight flames' coronas kept, another's falls off as any globe's.
TEST_F(CDemonCameraCoronaTest, PastEightFlamesAnotherFallsOff) {
    std::array<CDemonGlobe, CDemonCamera::kMaxCachedCoronas> kept;
    for (CDemonGlobe &globe : kept) {
        place(globe, 16.0F, EGlobeCorona::kFlame);
        camera_.renderGlobeCoronas(globe, false);
    }
    std::ranges::fill(corona(), 0);
    camera_.renderGlobeCoronas(globe_, false);
    EXPECT_EQ(corona(), fallingOff(globe_));
}

} // namespace
} // namespace nocturne::core
