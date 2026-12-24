#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3i.h"
#include "common/random/watcomrandom.h"
#include "core/color3i.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/dcamera/fog.h"
#include "core/dcamera/foggrid.h"
#include "core/dstrender/dstrender.h"
#include "core/rect.h"
#include "engine/matrix/matrix.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <numeric>
#include <span>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

TEST(CDemonCamera, DerivesFromCCameraView) {
    static_assert(std::is_base_of_v<CCameraView, CDemonCamera>);
}

TEST(CDemonCamera, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CDemonCamera>);
}

TEST(CDemonCamera, IsConcrete) {
    static_assert(!std::is_abstract_v<CDemonCamera>);
}

TEST(CDemonCamera, Constructors) {
    static_assert(std::is_constructible_v<CDemonCamera, const SDemonCameraOwners &>);
    static_assert(!std::is_default_constructible_v<CDemonCamera>);
}

TEST(CDemonCamera, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::setupPerspectiveAndFog),
                       void (CDemonCamera::*)(common::CVector3f *, platform::SProjectedVertex *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::getFogValueAtPosition),
                       int (CDemonCamera::*)(common::CVector3i *, platform::SProjectedVertex *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::saveAlphaTransform), void (CDemonCamera::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::initLookupTable), void (CDemonCamera::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::init), void (CDemonCamera::*)(int)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::free), void (CDemonCamera::*)()>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::setSceneCamera), void (CDemonCamera::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::resetSceneCamera), void (CDemonCamera::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::beginScene), void (CDemonCamera::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::pushRect), void (CDemonCamera::*)(const CRect &)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::restoreZBufferRectArray), void (CDemonCamera::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::endScene), void (CDemonCamera::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::beginBackgroundScene), void (CDemonCamera::*)()>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::endBackgroundScene), void (CDemonCamera::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::updateTransformMatrices), void (CDemonCamera::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::screenToWorldCoord),
                                 int (CDemonCamera::*)(int, int, common::CVector3i *)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::screenToWorldTransform),
                                 common::CVector3i *(CDemonCamera::*)(common::CVector3i *,
                                                                      common::CVector3i *)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::worldToScreenWithFrustumCull),
                                 common::CVector3i *(CDemonCamera::*)(common::CVector3i *,
                                                                      common::CVector3i *)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::precomputeLight),
                                 void (CDemonCamera::*)(CDemonLight &, const CRect &)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::precomputeNormals), void (CDemonCamera::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::renderLightCoronas),
                                 void (CDemonCamera::*)(CDemonLight &)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::addLightmapToCorona),
                                 void (CDemonCamera::*)(const CDemonLight &)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::isCoronaSufficientlyVisible),
                                 int (CDemonCamera::*)(CDemonLight *)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::computeLightExtentBounds),
                                 CRect *(CDemonCamera::*)(CDemonLight *, CRect *)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::processCorona), void (CDemonCamera::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::lockAndRenderToBuffer),
                                 void (CDemonCamera::*)(int)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::renderGlobeCoronas),
                                 void (CDemonCamera::*)(const CDemonGlobe &, bool)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::isSphereVisible),
                                 bool (CDemonCamera::*)(const common::CVector3f &, float) const>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::setEffectIntensity), void (CDemonCamera::*)(float)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::initCameraFog),
                                 void (CDemonCamera::*)(const SFog &)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::generateGammaPalette), void (CDemonCamera::*)(int)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::clearFramebufferAndWorkBuffers),
                                 void (CDemonCamera::*)(int)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::sampleFramebufferPixel),
                                 void (CDemonCamera::*)(platform::SRenderVertex &) const>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::initCameraShake),
                                 void (CDemonCamera::*)(float, float, float, float)>);
    static_assert(std::is_same_v<decltype(&CDemonCamera::computeVisibleFrustumBounds),
                                 common::CVector3f *(CDemonCamera::*)(common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::saveZBufferScanlines), void (CDemonCamera::*)()>);
    static_assert(
        std::is_same_v<decltype(&CDemonCamera::restoreZBufferScanlines), void (CDemonCamera::*)()>);
}

using ::testing::_;
using ::testing::Each;
using ::testing::Return;

// The level each palette entry repeats in all four bytes.
std::vector<int> paletteLevels(const SCameraTables &tables) {
    std::vector<int> levels;
    for (const std::uint32_t entry : tables.lightmap_palette) {
        EXPECT_EQ(entry, (entry & 0xffU) * 0x01010101U);
        levels.push_back(static_cast<int>(entry & 0xffU));
    }
    return levels;
}

class CDemonCameraTest : public engine::CDemonRendererFixture {
protected:
    // Every density the same, at full strength.
    void fogEverywhere(std::uint8_t density) {
        for (SFogGrid::Plane &plane : tables_.fog_grid.planes) {
            for (SFogGrid::Row &row : plane) {
                row.fill(density);
            }
        }
        tables_.fog_grid.density_multiplier = 0x10000;
    }

    SCameraTables tables_;
    common::CWatcomRandom crt_;
    CDemonCamera camera_{{.tables = tables_,
                          .screen = screen_,
                          .special = special_,
                          .crt_random = crt_,
                          .renderer = demon_renderer_,
                          .dosio = dosio_,
                          .matrix = matrix_,
                          .two_d = two_d_}};
};

TEST_F(CDemonCameraTest, ACameraStartsWithNoBuffersAndItsLens) {
    EXPECT_EQ(camera_.getFocalLength(), 28.0F);
    EXPECT_EQ(camera_.getFixedPointScale(), 256.0F);
    EXPECT_EQ(camera_.getMaxDistance(), 999.9F);
    EXPECT_EQ(camera_.getCameraName(), "");
    EXPECT_TRUE(camera_.getFramebuffer().empty());
    EXPECT_EQ(camera_.getCoronaBlendFactor(), 0);
    EXPECT_EQ(tables_.fog_color_index, (CColor3i{.r = 0x40, .g = 0x40, .b = 0x40}));
}

// Four thirds of the height wide, no taller than 480, the display halved until 320 wide.
TEST_F(CDemonCameraTest, ATallScreenGetsAFrameOf480LinesDrawnAtHalfSize) {
    camera_.init(600);
    EXPECT_EQ(tables_.screen_width, 800);
    EXPECT_EQ(tables_.screen_height, 600);
    EXPECT_EQ(camera_.getFramebufferWidth(), 640);
    EXPECT_EQ(camera_.getFramebufferHeight(), 480);
    EXPECT_EQ(camera_.getDisplayWidth(), 320);
    EXPECT_EQ(camera_.getDisplayHeight(), 240);
    EXPECT_EQ(camera_.getScaleFactor(), 2);
    EXPECT_EQ(tables_.downscale_iterations, 1);
    EXPECT_EQ(camera_.getFramebuffer().size(), 640U * 480U);
    EXPECT_EQ(camera_.getZBuffer().size(), 640U * 480U);
    EXPECT_TRUE(std::ranges::all_of(camera_.getFramebuffer(), [](auto p) { return p == 0; }));
}

TEST_F(CDemonCameraTest, AScreen240LinesTallIsDrawnAtFullSize) {
    camera_.init(600);
    camera_.init(240);
    EXPECT_EQ(camera_.getFramebufferWidth(), 320);
    EXPECT_EQ(camera_.getDisplayWidth(), 320);
    EXPECT_EQ(camera_.getScaleFactor(), 1);
    EXPECT_EQ(tables_.downscale_iterations, 0);
    EXPECT_EQ(camera_.getFramebuffer().size(), 320U * 240U);
    camera_.free();
    EXPECT_TRUE(camera_.getFramebuffer().empty());
    EXPECT_TRUE(camera_.getZBuffer().empty());
}

// A gamma of one is the identity, where the original's chopped pow moved some levels by one.
TEST_F(CDemonCameraTest, TheLookupTableSetsAGammaOfOneBuffersAFogGridAndProducts) {
    ON_CALL(screen_, getWindowHeight()).WillByDefault(Return(480));
    camera_.initLookupTable();
    std::vector<int> identity(256);
    std::ranges::iota(identity, 0);
    EXPECT_EQ(paletteLevels(tables_), identity);
    EXPECT_EQ(camera_.getFramebufferHeight(), 480);
    EXPECT_EQ(tables_.lookup_table[0], 0);
    EXPECT_EQ(tables_.lookup_table[(63 * 64) + 63], 62);
    EXPECT_EQ(tables_.lookup_table[(8 * 64) + 8], 1);
    EXPECT_EQ(tables_.lookup_table[(7 * 64) + 9], 0);
}

// The levels nocedit's own code gives at a gamma of a half.
TEST_F(CDemonCameraTest, AGammaOfAHalfBrightensEachLevelAsTheOriginalDoes) {
    camera_.generateGammaPalette(0x8000);
    const std::vector<int> expected = {
        0,   15,  22,  27,  31,  35,  39,  42,  45,  47,  50,  52,  55,  57,  59,  61,  63,  65,
        67,  69,  71,  73,  74,  76,  78,  79,  81,  82,  84,  85,  87,  88,  90,  91,  93,  94,
        95,  97,  98,  99,  100, 102, 103, 104, 105, 107, 108, 109, 110, 111, 112, 114, 115, 116,
        117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134,
        135, 136, 137, 138, 139, 140, 141, 141, 142, 143, 144, 145, 146, 147, 148, 148, 149, 150,
        151, 152, 153, 153, 154, 155, 156, 157, 158, 158, 159, 160, 161, 162, 162, 163, 164, 165,
        165, 166, 167, 168, 168, 169, 170, 171, 171, 172, 173, 174, 174, 175, 176, 177, 177, 178,
        179, 179, 180, 181, 182, 182, 183, 184, 184, 185, 186, 186, 187, 188, 188, 189, 190, 190,
        191, 192, 192, 193, 194, 194, 195, 196, 196, 197, 198, 198, 199, 200, 200, 201, 201, 202,
        203, 203, 204, 205, 205, 206, 206, 207, 208, 208, 209, 210, 210, 211, 211, 212, 213, 213,
        214, 214, 215, 216, 216, 217, 217, 218, 218, 219, 220, 220, 221, 221, 222, 222, 223, 224,
        224, 225, 225, 226, 226, 227, 228, 228, 229, 229, 230, 230, 231, 231, 232, 233, 233, 234,
        234, 235, 235, 236, 236, 237, 237, 238, 238, 239, 240, 240, 241, 241, 242, 242, 243, 243,
        244, 244, 245, 245, 246, 246, 247, 247, 248, 248, 249, 249, 250, 250, 251, 251, 252, 252,
        253, 253, 254, 255};
    EXPECT_EQ(paletteLevels(tables_), expected);
}

// The fog's palette levels go to the running renderer, after each new palette too.
TEST_F(CDemonCameraTest, TheFogColourIsTheGammaCorrectedLevelsOfItsIndices) {
    startRenderer();
    camera_.generateGammaPalette(0xc000);
    SFog fog;
    fog.color_index = {.r = 1, .g = 2, .b = 255};
    EXPECT_CALL(renderer_, setFogColor(3, 6, 255));
    camera_.initCameraFog(fog);
    EXPECT_CALL(renderer_, setFogColor(1, 2, 255));
    camera_.generateGammaPalette(0x10000);
    fog.color_index = {.r = -1, .g = 0, .b = 300};
    EXPECT_CALL(renderer_, setFogColor(0, 0, 255));
    camera_.initCameraFog(fog);
}

// The drift is 16.16, the thinning height 24.8 and the density 16.16, each chopped.
TEST_F(CDemonCameraTest, TheFogsMovementIsHeldInFixedPoint) {
    SFog fog;
    fog.scroll = {.x = 1.5F, .y = -0.25F, .z = 0.00001F};
    fog.height_threshold = 2.999F;
    fog.density_multiplier = 0.5F;
    camera_.initCameraFog(fog);
    const SFogGrid &grid = tables_.fog_grid;
    EXPECT_EQ(grid.scroll_vector.x, 0x18000);
    EXPECT_EQ(grid.scroll_vector.y, -0x4000);
    EXPECT_EQ(grid.scroll_vector.z, 0);
    EXPECT_EQ(grid.height_threshold, 767);
    EXPECT_EQ(grid.density_multiplier, 0x8000);
}

TEST_F(CDemonCameraTest, TheEffectIntensityIsChoppedTo65535ths) {
    camera_.setEffectIntensity(1.0F);
    EXPECT_EQ(camera_.getCoronaBlendFactor(), 0xffff);
    camera_.setEffectIntensity(0.3F);
    EXPECT_EQ(camera_.getCoronaBlendFactor(), 19660);
}

// FNV-1a over the densities, plane by plane, row by row.
std::uint64_t hashOf(const SFogGrid &grid) {
    std::uint64_t hash = 1469598103934665603ULL;
    for (const SFogGrid::Plane &plane : grid.planes) {
        for (const SFogGrid::Row &row : plane) {
            for (const std::uint8_t density : row) {
                hash = (hash ^ density) * 1099511628211ULL;
            }
        }
    }
    return hash;
}

// From the CRT stream seeded with 12345, the grid nocedit's own code makes: its hash and some
// densities; the sampling offset starts at the origin.
TEST_F(CDemonCameraTest, TheFogGridIsTheOriginalsSmoothingOfTheCrtStream) {
    ON_CALL(screen_, getWindowHeight()).WillByDefault(Return(240));
    tables_.fog_grid.sampling_offset = {.x = 5, .y = 5, .z = 5};
    crt_.srand(12345);
    camera_.initLookupTable();
    const SFogGrid &grid = tables_.fog_grid;
    EXPECT_EQ(hashOf(grid), 5462439094239740714ULL);
    EXPECT_EQ(grid.planes[0][0][0], 132);
    EXPECT_EQ(grid.planes[0][0][1], 128);
    EXPECT_EQ(grid.planes[1][0][0], 80);
    EXPECT_EQ(grid.planes[15][15][15], 141);
    EXPECT_EQ(grid.sampling_offset, (common::CVector3i{}));
}

TEST_F(CDemonCameraTest, ANameAndRangeCanBeGiven) {
    camera_.setCameraName("Flashlight");
    camera_.setMaxDistance(64.0F);
    camera_.setFocalLength(35.0F);
    camera_.setPosition({.x = 1.0F});
    common::CMatrix3x3f turned;
    turned.m[0].x = 2.0F;
    camera_.setRotationMatrix(turned);
    EXPECT_EQ(camera_.getCameraName(), "Flashlight");
    EXPECT_EQ(camera_.getMaxDistance(), 64.0F);
    EXPECT_EQ(camera_.getFocalLength(), 35.0F);
    EXPECT_EQ(camera_.getPosition().x, 1.0F);
    EXPECT_EQ(camera_.getRotationMatrix().m[0].x, 2.0F);
}

TEST_F(CDemonCameraTest, TheOverridesNotPortedYetQuit) {
    const NotPortedCalls calls = {
        {"saveAlphaTransform", [&] { camera_.saveAlphaTransform(0); }},
    };
    expectEachQuitsNotPorted("CDemonCamera", calls);
}

// With no place, or in a background scene, nothing is fogged; anywhere else the fog is sampled
// at the place.
TEST_F(CDemonCameraTest, ThePerspectiveFogIsNoneWithoutAPlaceOrInABackgroundScene) {
    common::CVector3f place{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    tables_.perspective_reciprocal = 9;
    camera_.setupPerspectiveAndFog(nullptr, nullptr);
    EXPECT_EQ(tables_.perspective_reciprocal, 0);
    tables_.perspective_reciprocal = 9;
    tables_.background_scene_depth = 1;
    camera_.setupPerspectiveAndFog(&place, nullptr);
    EXPECT_EQ(tables_.perspective_reciprocal, 0);
    tables_.background_scene_depth = 0;
    fogEverywhere(64);
    place = {.x = 3.0F, .y = 4.0F};
    camera_.setupPerspectiveAndFog(&place, nullptr);
    EXPECT_EQ(tables_.perspective_reciprocal, 0x400);
}

// From the camera, a sample of each world unit of the way, 2.14 gathered times 255 a level.
TEST_F(CDemonCameraTest, TheFogAtAPlaceIsWhatTheRayFromTheCameraGathers) {
    fogEverywhere(100);
    common::CVector3i ten_ahead{.x = 10 * 256};
    // 1000 gathered, level 15.
    EXPECT_EQ(camera_.getFogValueAtPosition(&ten_ahead, nullptr), 15 << 8);
    // 5 samples of 64 is 320, level 4 when chopped from 4.98.
    common::CVector3i five_away{.x = 3 * 256, .y = 4 * 256};
    fogEverywhere(64);
    EXPECT_EQ(camera_.getFogValueAtPosition(&five_away, nullptr), 4 << 8);
    common::CVector3i here{};
    EXPECT_EQ(camera_.getFogValueAtPosition(&here, nullptr), 0);
}

// From 8 along, a place 10 along is 2 samples of 200 away, level 6; from the origin it'd be 31.
TEST_F(CDemonCameraTest, TheRayStartsAtTheCamera) {
    fogEverywhere(200);
    demon_renderer_.setCameraOrigin({.x = 8 * 256});
    camera_.updateTransformMatrices();
    common::CVector3i ten_ahead{.x = 10 * 256};
    EXPECT_EQ(camera_.getFogValueAtPosition(&ten_ahead, nullptr), 6 << 8);
}

// Thick enough, the ray gathers all it can, level 255.
TEST_F(CDemonCameraTest, AThickFogIsAllLevel255) {
    fogEverywhere(255);
    tables_.fog_grid.density_multiplier = 0x1000000;
    common::CVector3i ten_ahead{.x = 10 * 256};
    EXPECT_EQ(camera_.getFogValueAtPosition(&ten_ahead, nullptr), 255 << 8);
}

// A scene's camera is the scene camera until the scene ends.
TEST_F(CDemonCameraTest, AnOpenScenesCameraIsTheSceneCamera) {
    camera_.init(48);
    EXPECT_EQ(tables_.scene_camera, nullptr);
    camera_.beginScene(1);
    EXPECT_EQ(tables_.scene_camera, &camera_);
    camera_.endScene(1);
    EXPECT_EQ(tables_.scene_camera, nullptr);
}

// The renderer takes the camera's place in 24.8 and its lens, 18 being the unit scale; a second
// scene before the first ends is fatal.
TEST_F(CDemonCameraTest, BeginningASceneSetsTheRendererToTheCamera) {
    camera_.init(48);
    camera_.setPosition({.x = 1.0F, .y = 2.0F, .z = 3.0F});
    camera_.setFocalLength(18.0F);
    EXPECT_FALSE(camera_.isSceneOpen());
    camera_.beginScene(1);
    EXPECT_TRUE(camera_.isSceneOpen());
    EXPECT_EQ(matrix_.getCameraOrigin(), (common::CVector3i{.x = 256, .y = 512, .z = 768}));
    EXPECT_EQ(matrix_.getProjectionScale(), 0x10000);
    EXPECT_THAT([this] { camera_.beginScene(1); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CDemonCamera::beginScene - Scene already open!")));
}

// Through the hardware renderer, its scene begins and it is cleared, by clearScreen and again,
// with its depths; asked to skip the clearing, nothing is.
TEST_F(CDemonCameraTest, ASceneClearsTheHardwareRendererUnlessToldNotTo) {
    std::array<std::uint32_t, 64> depth_row{};
    std::array<std::uint32_t *, 48> depth_rows{};
    depth_rows.fill(depth_row.data());
    ON_CALL(screen_, getZBufferRows())
        .WillByDefault(Return(std::span<std::uint32_t *>(depth_rows)));
    startRenderer();
    camera_.init(48);
    EXPECT_CALL(renderer_, beginScene());
    EXPECT_CALL(renderer_, clear()).Times(2);
    EXPECT_CALL(renderer_, clearZBuffer());
    camera_.beginScene(0);
    ::testing::Mock::VerifyAndClearExpectations(&renderer_);
    CDemonCamera skipping{{.tables = tables_,
                           .screen = screen_,
                           .special = special_,
                           .crt_random = crt_,
                           .renderer = demon_renderer_,
                           .dosio = dosio_,
                           .matrix = matrix_,
                           .two_d = two_d_}};
    skipping.init(48);
    EXPECT_CALL(renderer_, beginScene()).Times(0);
    EXPECT_CALL(renderer_, clear()).Times(0);
    skipping.beginScene(1);
}

// A camera of a 64 by 48 frame over 48 screen rows and depth rows, the depths all 7.
class CDemonCameraSceneTest : public CDemonCameraTest {
protected:
    CDemonCameraSceneTest() {
        camera_.init(48);
        rows_.fill(screen_row_.data());
        depth_row_.fill(7);
        depth_rows_.fill(depth_row_.data());
        ON_CALL(screen_, getScreenRows()).WillByDefault(Return(std::span<void *>(rows_)));
        ON_CALL(screen_, getZBufferRows())
            .WillByDefault(Return(std::span<std::uint32_t *>(depth_rows_)));
        ON_CALL(screen_, getBitsPerPixel()).WillByDefault(Return(16));
    }

    std::array<void *, 48> rows_{};
    std::array<std::uint32_t, 64> depth_row_{};
    std::array<std::uint32_t *, 48> depth_rows_{};
};

// Closing takes the screen's depths into the camera's; a scene that skipped its clearing, or a
// close told to skip the copy, keeps the camera's.
TEST_F(CDemonCameraSceneTest, EndingASceneKeepsTheScreensDepths) {
    camera_.beginScene(1);
    camera_.endScene(0);
    EXPECT_FALSE(camera_.isSceneOpen());
    EXPECT_EQ(camera_.getZBuffer()[0], 0U);
    camera_.beginScene(0);
    camera_.endScene(1);
    EXPECT_EQ(camera_.getZBuffer()[0], 0U);
    depth_row_.fill(7);
    camera_.beginScene(0);
    camera_.endScene(0);
    EXPECT_EQ(camera_.getZBuffer()[0], 7U);
    EXPECT_EQ(camera_.getZBuffer()[(64 * 48) - 1], 7U);
    EXPECT_THAT([this] { camera_.endScene(0); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CDemonCamera::endScene - Scene not open!")));
}

// Through the hardware renderer its scene ends and its depths are kept too.
TEST_F(CDemonCameraSceneTest, EndingASceneEndsTheHardwareRenderersToo) {
    startRenderer();
    camera_.beginScene(0);
    EXPECT_CALL(renderer_, endScene());
    EXPECT_CALL(renderer_, masterZBuffer(0));
    camera_.endScene(0);
}

// The first background scene draws into the frame's rows at 32 bits, 8-8-8, in software; a second
// inside it changes nothing, and the last to end puts the screen back.
TEST_F(CDemonCameraSceneTest, ABackgroundSceneDrawsIntoTheCamerasFrame) {
    startRenderer();
    void *const first_row = rows_[0];
    channels_.red.bit_position = 11;
    camera_.beginScene(1);
    EXPECT_CALL(screen_, setBitsPerPixel(32));
    camera_.beginBackgroundScene();
    ::testing::Mock::VerifyAndClearExpectations(&screen_);
    EXPECT_FALSE(special_.getUseExternalRenderer());
    EXPECT_EQ(rows_[0], camera_.getFramebuffer().data());
    EXPECT_EQ(rows_[1], camera_.getFramebuffer().data() + 64);
    EXPECT_EQ(channels_.red.bit_position, 16);
    EXPECT_EQ(channels_.green.bit_position, 8);
    EXPECT_EQ(channels_.blue.bit_position, 0);
    EXPECT_EQ(tables_.background_scene_depth, 1);
    camera_.beginBackgroundScene();
    camera_.endBackgroundScene(0);
    EXPECT_EQ(rows_[0], camera_.getFramebuffer().data());
    EXPECT_CALL(screen_, setBitsPerPixel(16));
    camera_.endBackgroundScene(0);
    EXPECT_EQ(tables_.background_scene_depth, 0);
    EXPECT_EQ(rows_[0], first_row);
    EXPECT_EQ(channels_.red.bit_position, 11);
    EXPECT_TRUE(special_.getUseExternalRenderer());
}

// The camera keeps a copy of the screen's depths that drawing over them leaves alone, and puts it
// back.
TEST_F(CDemonCameraSceneTest, TheScreensDepthsAreSavedAndRestored) {
    camera_.saveZBufferScanlines();
    depth_row_.fill(9);
    EXPECT_EQ(camera_.getZBuffer()[0], 7U);
    EXPECT_EQ(camera_.getZBuffer()[(64 * 48) - 1], 7U);
    camera_.restoreZBufferScanlines();
    EXPECT_EQ(depth_row_[0], 7U);
    EXPECT_EQ(depth_row_[63], 7U);
}

TEST_F(CDemonCameraSceneTest, ABackgroundSceneNeedsTheSceneOpen) {
    EXPECT_THAT([this] { camera_.beginBackgroundScene(); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CDemonCamera::beginBackgroundScene - Scene not open")));
}

// A camera of a 64 by 48 frame whose depths are 100 a row plus the column, kept from the screen,
// which then holds 0 everywhere.
class CDemonCameraDirtyRectTest : public CDemonCameraTest {
protected:
    static constexpr int kWidth = 64;
    static constexpr int kHeight = 48;

    CDemonCameraDirtyRectTest() {
        camera_.init(kHeight);
        for (std::size_t row = 0; row < depth_rows_.size(); ++row) {
            for (std::size_t column = 0; column < kWidth; ++column) {
                depths_.at(row).at(column) = static_cast<std::uint32_t>((row * 100) + column);
            }
            depth_rows_.at(row) = depths_.at(row).data();
        }
        ON_CALL(screen_, getZBufferRows())
            .WillByDefault(Return(std::span<std::uint32_t *>(depth_rows_)));
        camera_.saveZBufferScanlines();
        for (auto &row : depths_) {
            row.fill(0);
        }
    }

    [[nodiscard]] std::uint32_t depthAt(int x, int y) const {
        return depths_.at(static_cast<std::size_t>(y)).at(static_cast<std::size_t>(x));
    }

    // How many of the screen's depths are back.
    [[nodiscard]] int restoredCount() const {
        int count = 0;
        for (const auto &row : depths_) {
            count += static_cast<int>(
                std::ranges::count_if(row, [](std::uint32_t depth) { return depth != 0; }));
        }
        return count;
    }

    std::array<std::array<std::uint32_t, kWidth>, kHeight> depths_{};
    std::array<std::uint32_t *, kHeight> depth_rows_{};
};

// Each rectangle's depths come back, every edge inclusive, and nothing else.
TEST_F(CDemonCameraDirtyRectTest, TheMarkedRectanglesDepthsComeBack) {
    camera_.pushRect({.x_min = 2, .x_max = 4, .y_min = 1, .y_max = 2});
    camera_.pushRect({.x_min = 3, .x_max = 6, .y_min = 2, .y_max = 3});
    EXPECT_THAT(camera_.getDirtyRects(),
                ::testing::ElementsAre(CRect{.x_min = 2, .x_max = 4, .y_min = 1, .y_max = 2},
                                       CRect{.x_min = 3, .x_max = 6, .y_min = 2, .y_max = 3}));
    camera_.restoreZBufferRectArray();
    EXPECT_EQ(depthAt(2, 1), 102U);
    EXPECT_EQ(depthAt(4, 1), 104U);
    EXPECT_EQ(depthAt(6, 2), 206U);
    EXPECT_EQ(depthAt(3, 3), 303U);
    // 3 + 3, then the second row's 2 to 6, then 4.
    EXPECT_EQ(restoredCount(), 3 + 5 + 4);
}

// A rectangle reaching past the frame is kept to it; one wholly past its right, or a box no
// vertex widened, brings nothing back.
TEST_F(CDemonCameraDirtyRectTest, ARectanglePastTheFrameIsKeptToIt) {
    camera_.pushRect({.x_min = -5, .x_max = 1, .y_min = kHeight - 1, .y_max = kHeight + 9});
    camera_.pushRect({.x_min = kWidth + 2, .x_max = kWidth + 9, .y_min = 0, .y_max = 0});
    camera_.pushRect({.x_min = kWidth, .x_max = 0, .y_min = kHeight, .y_max = 0});
    camera_.restoreZBufferRectArray();
    EXPECT_EQ(depthAt(0, kHeight - 1), 4700U);
    EXPECT_EQ(depthAt(1, kHeight - 1), 4701U);
    EXPECT_EQ(restoredCount(), 2);
}

// Past 256 rectangles none are kept, and the whole frame's depths come back.
TEST_F(CDemonCameraDirtyRectTest, PastTheirLimitTheWholeFrameComesBack) {
    for (std::size_t index = 0; index < CDemonCamera::kMaxDirtyRects; ++index) {
        camera_.pushRect({.x_min = 0, .x_max = 0, .y_min = 0, .y_max = 0});
    }
    EXPECT_FALSE(camera_.getDirtyRectsOverflowed());
    camera_.pushRect({.x_min = 1, .x_max = 1, .y_min = 1, .y_max = 1});
    EXPECT_TRUE(camera_.getDirtyRectsOverflowed());
    EXPECT_EQ(camera_.getDirtyRects().size(), CDemonCamera::kMaxDirtyRects);
    camera_.restoreZBufferRectArray();
    EXPECT_EQ(depthAt(kWidth - 1, kHeight - 1), 4763U);
    // All but the first, whose depth is 0.
    EXPECT_EQ(restoredCount(), (kWidth * kHeight) - 1);
}

// A scene's beginning, and freeing the camera, forget the rectangles.
TEST_F(CDemonCameraDirtyRectTest, ASceneBeginsWithNoRectangles) {
    for (std::size_t index = 0; index <= CDemonCamera::kMaxDirtyRects; ++index) {
        camera_.pushRect({.x_min = 1, .x_max = 1, .y_min = 1, .y_max = 1});
    }
    camera_.beginScene(1);
    EXPECT_TRUE(camera_.getDirtyRects().empty());
    EXPECT_FALSE(camera_.getDirtyRectsOverflowed());
    camera_.endScene(1);
    camera_.pushRect({.x_min = 1, .x_max = 1, .y_min = 1, .y_max = 1});
    camera_.free();
    EXPECT_TRUE(camera_.getDirtyRects().empty());
}

// Through the hardware renderer its master depths come back over the whole window instead.
TEST_F(CDemonCameraDirtyRectTest, InHardwareTheRenderersDepthsComeBackOverTheWindow) {
    startRenderer();
    ON_CALL(screen_, getWindowWidth()).WillByDefault(Return(800));
    ON_CALL(screen_, getWindowHeight()).WillByDefault(Return(600));
    camera_.pushRect({.x_min = 1, .x_max = 1, .y_min = 1, .y_max = 1});
    EXPECT_CALL(renderer_, restoreZBuffer(0, 0, 0, 799, 599));
    camera_.restoreZBufferRectArray();
    EXPECT_EQ(restoredCount(), 0);
}

// A scene that keeps its buffers makes its camera the one the vertices drawn mark rectangles on;
// one that clears them, and the scene's end, leave none.
TEST_F(CDemonCameraTest, AScenesKeptBuffersMakeItsCameraTheMarkedOne) {
    camera_.init(48);
    camera_.beginScene(1);
    EXPECT_EQ(tables_.kept_camera, &camera_);
    camera_.endScene(1);
    EXPECT_EQ(tables_.kept_camera, nullptr);
    camera_.setSceneCamera(1);
    camera_.setSceneCamera(0);
    EXPECT_EQ(tables_.kept_camera, nullptr);
    EXPECT_EQ(tables_.scene_camera, &camera_);
}

// A camera framing screen_height lines over a 32-bit screen of its frame's size, the screen's
// pixels all kUntouched, with a backdrop of the pattern given, a gamma of one, the coronas'
// light all 40 and the fog row by row from 3 up.
class CDemonCameraCompositeTest : public CDemonCameraTest {
protected:
    static constexpr std::uint32_t kUntouched = 0x12345678;

    void frame(int screen_height, int bits_per_pixel = 32) {
        ON_CALL(screen_, getWindowHeight()).WillByDefault(Return(screen_height));
        camera_.init(screen_height);
        camera_.initLookupTable();
        width_ = static_cast<std::size_t>(camera_.getFramebufferWidth());
        height_ = static_cast<std::size_t>(camera_.getFramebufferHeight());
        pixels_.assign(width_ * height_, kUntouched);
        rows_.clear();
        for (std::size_t row = 0; row < height_; ++row) {
            rows_.push_back(pixels_.data() + (row * width_));
        }
        bits_per_pixel_ = bits_per_pixel;
        ON_CALL(screen_, getScreenRows()).WillByDefault([this] { return std::span(rows_); });
        ON_CALL(screen_, getBitsPerPixel()).WillByDefault([this] { return bits_per_pixel_; });
        ON_CALL(screen_, setBitsPerPixel(_)).WillByDefault([this](int bits) {
            bits_per_pixel_ = bits;
        });
        ON_CALL(screen_, getColorMasks()).WillByDefault(::testing::ReturnRef(masks_));
        ON_CALL(screen_, getWindowHeight()).WillByDefault(Return(screen_height));
        camera_.beginScene(1);
        camera_.beginBackgroundScene();
        for (std::size_t row = 0; row < height_; ++row) {
            for (std::size_t column = 0; column < width_; ++column) {
                static_cast<std::uint32_t *>(rows_[row])[column] =
                    static_cast<std::uint32_t>((row * 0x10101) ^ (column * 0x30507));
            }
        }
        camera_.endBackgroundScene(0);
        camera_.endScene(1);
        std::ranges::fill(tables_.corona_light, 40);
        for (std::size_t at = 0; at < tables_.fog_mix.size(); ++at) {
            tables_.fog_mix[at] =
                static_cast<std::uint8_t>(3 + (at / SCameraTables::kFogPlaneWidth));
        }
    }

    [[nodiscard]] SLightmapLook look() const {
        return {.palette = tables_.lightmap_palette, .fog_color = fogColor()};
    }

    // The fog's palette levels, as the screen places a 32-bit pixel's channels.
    [[nodiscard]] std::uint32_t fogColor() const {
        const auto level = [this](int index) {
            return tables_.lightmap_palette.at(static_cast<std::size_t>(index)) & 0xffU;
        };
        if (bits_per_pixel_ != 32) {
            return (level(tables_.fog_color_index.r) << 16U) |
                   (level(tables_.fog_color_index.g) << 8U) | level(tables_.fog_color_index.b);
        }
        return (level(tables_.fog_color_index.r)
                << static_cast<unsigned>(channels_.red.bit_position)) |
               (level(tables_.fog_color_index.g)
                << static_cast<unsigned>(channels_.green.bit_position)) |
               (level(tables_.fog_color_index.b)
                << static_cast<unsigned>(channels_.blue.bit_position));
    }

    [[nodiscard]] std::span<const std::uint32_t> backdropRow(std::size_t row) const {
        return camera_.getFramebuffer().subspan(row * width_, width_);
    }

    [[nodiscard]] static std::span<const std::uint8_t>
    displayRow(const std::vector<std::uint8_t> &plane, std::size_t row) {
        return std::span(plane).subspan(row * SCameraTables::kFogPlaneWidth);
    }

    [[nodiscard]] std::span<const std::uint32_t> screenRow(std::size_t row) const {
        return std::span(pixels_).subspan(row * width_, width_);
    }

    [[nodiscard]] std::span<const std::uint16_t> screenRow16(std::size_t row) const {
        return {static_cast<const std::uint16_t *>(rows_[row]), width_};
    }

    engine::SColorMasks masks_{.red_mask32 = 0xf80000,
                               .green_mask32 = 0xfc00,
                               .blue_mask32 = 0xf8,
                               .blue_bit_shift = 3,
                               .total_dither_shift = 8,
                               .green_blue_dither_shift = 5};
    int bits_per_pixel_ = 32;
    std::size_t width_ = 0;
    std::size_t height_ = 0;
    std::vector<std::uint32_t> pixels_;
    std::vector<void *> rows_;
};

// At a scale of one each row of the frame but the first and last is blended onto the screen, the
// even rows with their dither and the odd with theirs, by the coronas' light blurred dark at the
// display's edges and the fog's row.
// Each place an actor is fogged at, solid-alpha scanlines mix toward the fog's colour, as the
// screen packs it; without a place the last colour stays.
TEST_F(CDemonCameraCompositeTest, ThePerspectiveFogSetsTheSolidColour) {
    for (const int bits : {32, 16}) {
        frame(240, bits);
        tables_.fog_color_index = {.r = 1, .g = 2, .b = 3};
        tables_.lightmap_palette[1] = 0x11;
        tables_.lightmap_palette[2] = 0x22;
        tables_.lightmap_palette[3] = 0x33;
        common::CVector3f place{.x = 1.0F};
        camera_.setupPerspectiveAndFog(&place, nullptr);
        EXPECT_EQ(special_.getSolidColor(), fogColor());
        tables_.lightmap_palette[1] = 0x44;
        camera_.setupPerspectiveAndFog(nullptr, nullptr);
        EXPECT_NE(special_.getSolidColor(), fogColor());
    }
}

TEST_F(CDemonCameraCompositeTest, TheBackdropIsLitAndFoggedOntoTheScreen) {
    frame(48);
    camera_.lockAndRenderToBuffer(0);
    EXPECT_THAT(screenRow(0), Each(kUntouched));
    EXPECT_THAT(screenRow(height_ - 1), Each(kUntouched));
    const std::vector<std::uint8_t> &light = tables_.blurred_light;
    EXPECT_EQ(light[0], 0);
    EXPECT_EQ(light[SCameraTables::kFogPlaneWidth + 1], 40);
    EXPECT_EQ(light[SCameraTables::kFogPlaneWidth + width_ - 1], 0);
    EXPECT_EQ(light[(SCameraTables::kFogPlaneWidth * (height_ - 1)) + 1], 0);
    for (std::size_t row = 1; row + 1 < height_; ++row) {
        std::vector<std::uint32_t> expected(width_);
        if (row % 2 == 0) {
            blendLightRow32Even(expected, backdropRow(row), displayRow(light, row),
                                displayRow(tables_.fog_mix, row), look());
        } else {
            blendLightRow32Odd(expected, backdropRow(row), displayRow(light, row),
                               displayRow(tables_.fog_mix, row), look());
        }
        EXPECT_THAT(screenRow(row), ::testing::ElementsAreArray(expected)) << "row " << row;
    }
}

// At a scale of two the frame's rows share the display's pixels: an odd row is also blended with
// the display row below.
TEST_F(CDemonCameraCompositeTest, AtAScaleOfTwoTheDisplaysPixelsAreShared) {
    frame(480);
    camera_.lockAndRenderToBuffer(0);
    const std::vector<std::uint8_t> &light = tables_.blurred_light;
    std::vector<std::uint32_t> even(width_);
    blendHalfLightRow32Even(even, backdropRow(2), displayRow(light, 1),
                            displayRow(tables_.fog_mix, 1), look());
    EXPECT_THAT(screenRow(2), ::testing::ElementsAreArray(even));
    std::vector<std::uint32_t> odd(width_);
    blendHalfLightRow32Odd(odd, backdropRow(5), displayRow(light, 2), displayRow(light, 3),
                           displayRow(tables_.fog_mix, 2), look());
    EXPECT_THAT(screenRow(5), ::testing::ElementsAreArray(odd));
}

// A 16-bit screen takes 16-bit pixels, by its masks, the fog's colour 8-8-8 red highest.
TEST_F(CDemonCameraCompositeTest, ASixteenBitScreenTakesItsOwnPixels) {
    frame(48, 16);
    camera_.lockAndRenderToBuffer(0);
    const std::vector<std::uint8_t> &light = tables_.blurred_light;
    std::vector<std::uint16_t> even(width_);
    blendLightRow16Even(even, backdropRow(2), displayRow(light, 2), displayRow(tables_.fog_mix, 2),
                        look(), masks_);
    EXPECT_THAT(screenRow16(2), ::testing::ElementsAreArray(even));
    std::vector<std::uint16_t> odd(width_);
    blendLightRow16Odd(odd, backdropRow(3), displayRow(light, 3), displayRow(tables_.fog_mix, 3),
                       look(), masks_);
    EXPECT_THAT(screenRow16(3), ::testing::ElementsAreArray(odd));
}

TEST_F(CDemonCameraCompositeTest, ASixteenBitScreenAtAScaleOfTwoSharesTheDisplaysPixels) {
    frame(480, 16);
    camera_.lockAndRenderToBuffer(0);
    const std::vector<std::uint8_t> &light = tables_.blurred_light;
    std::vector<std::uint16_t> even(width_);
    blendHalfLightRow16Even(even, backdropRow(2), displayRow(light, 1),
                            displayRow(tables_.fog_mix, 1), look(), masks_);
    EXPECT_THAT(screenRow16(2), ::testing::ElementsAreArray(even));
    std::vector<std::uint16_t> odd(width_);
    blendHalfLightRow16Odd(odd, backdropRow(5), displayRow(light, 2), displayRow(light, 3),
                           displayRow(tables_.fog_mix, 2), look(), masks_);
    EXPECT_THAT(screenRow16(5), ::testing::ElementsAreArray(odd));
}

// After its row, each backdrop edge's pixel is blended again by its display pixel's light and fog,
// without the row's dither; the rest of the row is as the row's blend left it.
TEST_F(CDemonCameraCompositeTest, EachEdgesPixelIsLitByTheDisplayPixelItTakes) {
    for (const int bits : {32, 16}) {
        frame(480, bits);
        for (std::size_t at = 0; at < tables_.corona_light.size(); ++at) {
            tables_.corona_light[at] = static_cast<std::uint8_t>(at * 7);
        }
        tables_.backdrop_edges[0] = {.x = 101, .y = 51, .offset = 1};
        tables_.backdrop_edges[1] = {.x = 103, .y = 51, .offset = -320};
        tables_.backdrop_edges[2] = {.x = 7, .y = 52, .offset = -1};
        tables_.backdrop_edge_count = 3;
        camera_.lockAndRenderToBuffer(0);
        const std::vector<std::uint8_t> &light = tables_.blurred_light;
        const auto expected = [&](std::size_t x, std::size_t y, std::size_t at) -> std::uint32_t {
            const std::uint32_t backdrop = backdropRow(y)[x];
            if (bits == 16) {
                return blendLightPixel16(backdrop, light[at], tables_.fog_mix[at], look(), masks_);
            }
            return blendLightPixel32(backdrop, light[at], tables_.fog_mix[at], look());
        };
        const auto shown = [&](std::size_t x, std::size_t y) -> std::uint32_t {
            return bits == 16 ? screenRow16(y)[x] : screenRow(y)[x];
        };
        EXPECT_EQ(shown(101, 51), expected(101, 51, (25 * 320) + 51));
        EXPECT_EQ(shown(103, 51), expected(103, 51, (24 * 320) + 51));
        EXPECT_EQ(shown(7, 52), expected(7, 52, (26 * 320) + 2));
        std::vector<std::uint32_t> row(width_);
        blendHalfLightRow32Odd(row, backdropRow(51), displayRow(light, 25), displayRow(light, 26),
                               displayRow(tables_.fog_mix, 25), look());
        if (bits == 32) {
            EXPECT_EQ(shown(102, 51), row[102]);
        }
        tables_.backdrop_edge_count = 0;
    }
}

// The fog drifts four planes a second, in 65536ths of a plane, past the last plane to the first.
TEST_F(CDemonCameraCompositeTest, TheFogDriftsOnByTheFramesTime) {
    frame(48);
    tables_.fog_drift_plane = 15;
    tables_.fog_drift_fraction = 0xfff0;
    camera_.lockAndRenderToBuffer(4);
    EXPECT_EQ(tables_.fog_drift_fraction, 0x10000);
    EXPECT_EQ(tables_.fog_drift_plane, 15);
    camera_.lockAndRenderToBuffer(1);
    EXPECT_EQ(tables_.fog_drift_fraction, 4);
    EXPECT_EQ(tables_.fog_drift_plane, 0);
    camera_.lockAndRenderToBuffer(0x4000);
    EXPECT_EQ(tables_.fog_drift_plane, 1);
}

// Only on to a new plane does the grid move: plane 1 and 8/65536 on is 256 in 24.8, back along the
// drift of a unit along x and two down y.
TEST_F(CDemonCameraCompositeTest, AsTheFogDriftsOnAPlaneTheGridMovesBackAlongIt) {
    frame(48);
    tables_.fog_grid.scroll_vector = {.x = 0x10000, .y = -0x20000, .z = 0};
    tables_.fog_grid.sampling_offset = {.x = 7};
    tables_.fog_drift_fraction = 4;
    camera_.lockAndRenderToBuffer(1);
    EXPECT_EQ(tables_.fog_grid.sampling_offset, (common::CVector3i{.x = 7}));
    camera_.lockAndRenderToBuffer(0x4000);
    EXPECT_EQ(tables_.fog_drift_plane, 1);
    EXPECT_EQ(tables_.fog_grid.sampling_offset, (common::CVector3i{.x = -256, .y = 512, .z = 0}));
}

// Through the hardware renderer the frame is locked around the composite, and its scene begun.
TEST_F(CDemonCameraCompositeTest, TheFrameIsLockedAroundTheComposite) {
    frame(48);
    startRenderer();
    const ::testing::InSequence order;
    EXPECT_CALL(renderer_, lockFrame());
    EXPECT_CALL(renderer_, unlockFrame());
    EXPECT_CALL(renderer_, beginScene());
    camera_.lockAndRenderToBuffer(0);
}

// Past 480 lines the renderer's hold buffer takes the composite; without one the game can't go
// on.
TEST_F(CDemonCameraCompositeTest, PastFourHundredAndEightyLinesTheHoldBufferIsLocked) {
    frame(480);
    ON_CALL(screen_, getWindowHeight()).WillByDefault(Return(600));
    EXPECT_THAT([this] { camera_.lockAndRenderToBuffer(0); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                    "Unable to lock hold buffer.   Please set 640x480 as your resolution.")));
    startRenderer();
    const ::testing::InSequence order;
    EXPECT_CALL(renderer_, lockHoldBuffer()).WillOnce(Return(1));
    EXPECT_CALL(renderer_, unlockHoldBuffer());
    EXPECT_CALL(renderer_, lockFrame()).Times(0);
    camera_.lockAndRenderToBuffer(0);
}

// The coronas start at the effect's level over 1024, and a drifting fog over the display is mixed
// from its plane and the next as far as it has drifted, a whole plane's drift as the next's.
TEST_F(CDemonCameraCompositeTest, TheCoronasStartAtTheEffectsLevelAndTheFogIsMixed) {
    frame(48);
    camera_.setEffectIntensity(0.5F);
    tables_.fog_plane_count = 16;
    const auto plane = [this](std::size_t index) {
        return std::span(tables_.fog_planes).subspan(index * SCameraTables::kFogPlaneSize);
    };
    std::ranges::fill(plane(3).first(SCameraTables::kFogPlaneSize), 10);
    std::ranges::fill(plane(4).first(SCameraTables::kFogPlaneSize), 200);
    tables_.fog_drift_plane = 3;
    tables_.fog_drift_fraction = 0x8000;
    camera_.processCorona();
    EXPECT_THAT(tables_.corona_light, Each(31));
    EXPECT_EQ(tables_.fog_mix[0], 104);
    EXPECT_EQ(tables_.fog_mix[(SCameraTables::kFogPlaneWidth * (height_ - 1)) + width_ - 1], 104);
    EXPECT_EQ(tables_.fog_mix[width_], 3);
    EXPECT_EQ(tables_.fog_mix[SCameraTables::kFogPlaneWidth * height_], 3 + height_);
    tables_.fog_drift_fraction = 0x10000;
    camera_.processCorona();
    EXPECT_EQ(tables_.fog_mix[0], 199);
}

// A still fog's plane isn't mixed.
TEST_F(CDemonCameraCompositeTest, AStillFogIsLeftAsItWas) {
    frame(48);
    tables_.fog_plane_count = 1;
    camera_.processCorona();
    EXPECT_EQ(tables_.fog_mix[0], 3);
}

} // namespace
} // namespace nocturne::core
