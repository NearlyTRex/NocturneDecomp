#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/dosio/dosio.h"
#include "engine/light/light.h"
#include "engine/matrix/matrix.h"
#include "engine/special/special.h"
#include "engine/texture/currenttexture.h"
#include "platform/inputface.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/mockscreendevice.h"
#include "tests/mocks/platform/mockfilesystem.h"
#include "tests/mocks/platform/mockrenderer.h"
#include "tests/mocks/platform/mockspriterenderer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <utility>

namespace nocturne::engine {
namespace {

using ::testing::_;
using ::testing::Each;
using ::testing::InSequence;
using ::testing::NiceMock;
using ::testing::Return;
using ::testing::ReturnRef;

constexpr int kWidth = 4;
constexpr int kHeight = 2;

TEST(CSpecial, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CSpecial::getUseDirect3D), bool (CSpecial::*)() const>);
    static_assert(std::is_same_v<decltype(&CSpecial::setUseDirect3D), void (CSpecial::*)(bool)>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::getUseExternalRenderer), bool (CSpecial::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::getCurrentGraphicsBoard), int (CSpecial::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::setCurrentGraphicsBoard), void (CSpecial::*)(int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::clearScreen), void (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::clearZBufferNative), void (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::renderMMXPerspectiveScanline32),
                                 void (CSpecial::*)(const SSoftwareEdge &, const SSoftwareEdge &,
                                                    int, const SScanlineMode &)>);
    static_assert(std::is_same_v<decltype(&CSpecial::renderMMXPerspectiveScanline16),
                                 void (CSpecial::*)(const SSoftwareEdge &, const SSoftwareEdge &,
                                                    int, const SScanlineMode &)>);
    static_assert(std::is_same_v<decltype(&CSpecial::renderPerspectiveCorrectScanline32),
                                 void (CSpecial::*)(SSoftwareEdge *, SSoftwareEdge *, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::renderPerspectiveCorrectScanline16),
                                 void (CSpecial::*)(SSoftwareEdge *, SSoftwareEdge *, int)>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::renderAlphaRow32),
                       void (CSpecial::*)(std::span<std::uint32_t>, std::span<const std::uint8_t>,
                                          std::span<const std::uint8_t>, int)>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::renderAlphaRow16),
                       void (CSpecial::*)(std::span<std::uint16_t>, std::span<const std::uint8_t>,
                                          std::span<const std::uint8_t>, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::renderScanline),
                                 void (CSpecial::*)(SSoftwareEdge *, SSoftwareEdge *, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::transformAndProjectPoint),
                                 void (CSpecial::*)(platform::SProjectedVertex &,
                                                    const common::CVector3i &) const>);
    static_assert(std::is_same_v<decltype(&CSpecial::transformPoint),
                                 void (CSpecial::*)(platform::SProjectedVertex &,
                                                    const common::CVector3i &) const>);
    static_assert(std::is_same_v<decltype(&CSpecial::loadExternalRenderer), int (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::kill), int (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::lockFrame), int (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::unlockFrame), int (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::beginScene), int (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::endScene), int (CSpecial::*)()>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::selectTextureFromPalette),
                       int (CSpecial::*)(platform::SMRGLTextureBasic &, std::span<std::uint8_t>)>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::updateTextureFromPalette),
                       int (CSpecial::*)(platform::SMRGLTextureBasic &, std::span<std::uint8_t>)>);
    static_assert(std::is_same_v<decltype(&CSpecial::setResolutionAndColorTable),
                                 int (CSpecial::*)(int, int, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::restoreVideoMode), int (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::drawPolygon),
                                 int (CSpecial::*)(std::span<platform::SRenderVertex>, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::drawPolygon2),
                                 int (CSpecial::*)(std::span<platform::SRenderVertex *>, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::drawPolyList),
                                 int (CSpecial::*)(
                                     platform::SRenderVertex *,
                                     std::span<const platform::SMRGLPrimitiveQuad *const>, int)>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::drawPolyList2),
                       int (CSpecial::*)(platform::SRenderVertex *,
                                         std::span<const platform::SInputFace *const>, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::clear), int (CSpecial::*)()>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::setFogColor), int (CSpecial::*)(int, int, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::sync), int (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::clearZBuffer), int (CSpecial::*)()>);
    static_assert(
        std::is_same_v<decltype(&CSpecial::presentToExternalRenderer), void (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::masterZBuffer), int (CSpecial::*)(int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::restoreZBuffer),
                                 int (CSpecial::*)(int, int, int, int, int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::getVideoMemory),
                                 int (CSpecial::*)(int *, int *, int *)>);
    static_assert(std::is_same_v<decltype(&CSpecial::selectCard), int (CSpecial::*)(int)>);
    static_assert(std::is_same_v<decltype(&CSpecial::buildCardList),
                                 int (CSpecial::*)(int *, char **, char **, int *, int *)>);
    static_assert(std::is_same_v<decltype(&CSpecial::lockHoldBuffer), int (CSpecial::*)()>);
    static_assert(std::is_same_v<decltype(&CSpecial::unlockHoldBuffer), int (CSpecial::*)()>);
}

// A 4x2 screen whose rows are two separate buffers, at 32 bits per pixel unless a test says.
class CSpecialTest : public ::testing::Test {
protected:
    CSpecialTest() {
        rows_[0] = first_row_.data();
        rows_[1] = second_row_.data();
        ON_CALL(screen_, getWindowWidth()).WillByDefault(Return(kWidth));
        ON_CALL(screen_, getWindowHeight()).WillByDefault(Return(kHeight));
        ON_CALL(screen_, getBitsPerPixel()).WillByDefault([this] { return bits_per_pixel_; });
        ON_CALL(screen_, setBitsPerPixel(_)).WillByDefault([this](int bits) {
            bits_per_pixel_ = bits;
        });
        ON_CALL(screen_, getScreenRows()).WillByDefault(Return(std::span<void *>(rows_)));
        ON_CALL(screen_, getColorTable16())
            .WillByDefault(Return(std::span<std::uint16_t, 256>(color_table16_)));
        ON_CALL(screen_, getColorChannels()).WillByDefault(ReturnRef(channels_));
        ON_CALL(renderer_, init(_)).WillByDefault(Return(1));
        ON_CALL(renderer_, setVideoMode2(_, _, _, _)).WillByDefault(Return(1));
        ON_CALL(renderer_, lockFrame()).WillByDefault(Return(1));
        ON_CALL(renderer_, unlockFrame()).WillByDefault(Return(1));
    }

    // The renderer running at 32 bits; the setup's lock leaves the frame marked as drawn.
    void startRenderer() {
        special_.setUseDirect3D(true);
        ASSERT_EQ(special_.setResolutionAndColorTable(kWidth, kHeight, 32), 1);
    }

    int bits_per_pixel_ = 32;
    std::array<std::byte, 32> first_row_{};
    std::array<std::byte, 16> second_row_{};
    std::array<void *, 3> rows_{};
    std::array<std::uint16_t, 256> color_table16_{};
    SColorChannels channels_;
    NiceMock<platform::MockFileSystem> file_system_;
    CDosIo dosio_{file_system_};
    NiceMock<MockScreenDevice> screen_;
    NiceMock<MockRawInput> raw_input_;
    C2d two_d_{dosio_, screen_, raw_input_};
    NiceMock<platform::MockRenderer> renderer_;
    CLight light_;
    CMatrix matrix_{two_d_, light_};
    C3d three_d_{matrix_};
    SCurrentTexture current_texture_;
    CSpecial special_{renderer_, screen_, two_d_, matrix_, three_d_, current_texture_};
};

TEST_F(CSpecialTest, StartsWithTheRendererOff) {
    EXPECT_FALSE(special_.getUseDirect3D());
    EXPECT_FALSE(special_.getUseExternalRenderer());
}

TEST_F(CSpecialTest, KeepsTheGraphicsBoardTheOptionsPicked) {
    EXPECT_EQ(special_.getCurrentGraphicsBoard(), 0);
    special_.setCurrentGraphicsBoard(2);
    EXPECT_EQ(special_.getCurrentGraphicsBoard(), 2);
}

// The original cleared in 32-byte strides, past a 4-byte row's end.
TEST_F(CSpecialTest, ClearScreenZeroesEachRowAndNothingPastIt) {
    bits_per_pixel_ = 8;
    first_row_.fill(std::byte{0xff});
    second_row_.fill(std::byte{0xff});
    special_.clearScreen();
    for (std::size_t i = 0; i < first_row_.size(); ++i) {
        EXPECT_EQ(first_row_[i], i < kWidth ? std::byte{0} : std::byte{0xff}) << i;
    }
    for (std::size_t i = 0; i < second_row_.size(); ++i) {
        EXPECT_EQ(second_row_[i], i < kWidth ? std::byte{0} : std::byte{0xff}) << i;
    }
}

TEST_F(CSpecialTest, ClearScreenOfAnEmptyModeTouchesNothing) {
    ON_CALL(screen_, getWindowHeight()).WillByDefault(Return(0));
    first_row_.fill(std::byte{0xff});
    special_.clearScreen();
    EXPECT_EQ(first_row_[0], std::byte{0xff});
}

// Three depth rows a pixel wider than the screen, so a write past a row's end shows.
class CSpecialZBufferTest : public CSpecialTest {
protected:
    CSpecialZBufferTest() {
        for (std::size_t y = 0; y < z_rows_.size(); ++y) {
            z_data_[y].fill(0xffffffffU);
            z_rows_[y] = z_data_[y].data();
        }
        ON_CALL(screen_, getZBufferRows())
            .WillByDefault(Return(std::span<std::uint32_t *>(z_rows_)));
    }

    std::array<std::array<std::uint32_t, kWidth + 1>, 3> z_data_{};
    std::array<std::uint32_t *, 3> z_rows_{};
};

TEST_F(CSpecialZBufferTest, ClearZBufferNativeZeroesTheClipsRowsAcrossTheScreen) {
    two_d_.setClipRect({.left = 1, .top = 1, .right = 2, .bottom = 2});
    special_.clearZBufferNative();
    EXPECT_THAT(z_data_[0], Each(0xffffffffU));
    for (std::size_t y = 1; y < z_data_.size(); ++y) {
        EXPECT_THAT(std::span(z_data_[y]).first(kWidth), Each(0U)) << y;
        EXPECT_EQ(z_data_[y][kWidth], 0xffffffffU) << y;
    }
}

TEST_F(CSpecialZBufferTest, ClearZBufferNativeOfAnEmptyClipTouchesNothing) {
    two_d_.setClipRect({.left = 0, .top = 1, .right = 3, .bottom = 0});
    special_.clearZBufferNative();
    for (const auto &row : z_data_) {
        EXPECT_THAT(row, Each(0xffffffffU));
    }
}

TEST_F(CSpecialTest, WithTheRendererOnClearScreenClearsThroughIt) {
    startRenderer();
    first_row_.fill(std::byte{0xff});
    EXPECT_CALL(renderer_, clear()).WillOnce(Return(1));
    special_.clearScreen();
    EXPECT_EQ(first_row_[0], std::byte{0xff});
}

std::array<platform::SRenderVertex *, 3>
getCorners(std::array<platform::SRenderVertex, 3> &vertices) {
    std::array<platform::SRenderVertex *, 3> corners{};
    std::ranges::transform(vertices, corners.begin(),
                           [](platform::SRenderVertex &vertex) { return &vertex; });
    return corners;
}

TEST_F(CSpecialTest, WithoutTheRendererNoPolygonIsDrawn) {
    std::array<platform::SRenderVertex, 3> vertices{};
    std::array<platform::SRenderVertex *, 3> corners = getCorners(vertices);
    std::array<const platform::SMRGLPrimitiveQuad *, 1> polygons{};
    EXPECT_CALL(renderer_, drawPolygon(_, _, _)).Times(0);
    EXPECT_CALL(renderer_, drawPolygon2(_, _, _)).Times(0);
    EXPECT_CALL(renderer_, drawPolyList(_, _, _, _)).Times(0);
    EXPECT_CALL(renderer_, drawPolyList2(_, _, _, _)).Times(0);
    const std::array<const platform::SInputFace *, 1> faces{};
    EXPECT_EQ(special_.drawPolygon(vertices, 1), 0);
    EXPECT_EQ(special_.drawPolygon2(corners, 1), 0);
    EXPECT_EQ(special_.drawPolyList(vertices.data(), polygons, 1), 0);
    EXPECT_EQ(special_.drawPolyList2(vertices.data(), faces, 1), 0);
}

TEST_F(CSpecialTest, WithoutTheRendererThereIsNoOverlay) {
    EXPECT_CALL(renderer_, beginOverlay(_)).Times(0);
    EXPECT_CALL(renderer_, endOverlay()).Times(0);
    EXPECT_FALSE(special_.beginOverlay({}));
    special_.endOverlay();
}

TEST_F(CSpecialTest, SyncingWaitsForTheRendererOnlyWhileItDraws) {
    EXPECT_CALL(renderer_, sync()).Times(0);
    EXPECT_EQ(special_.sync(), 0);
    ::testing::Mock::VerifyAndClearExpectations(&renderer_);
    startRenderer();
    EXPECT_CALL(renderer_, sync()).WillOnce(Return(3));
    EXPECT_EQ(special_.sync(), 3);
}

TEST_F(CSpecialTest, WithTheRendererTheOverlayGoesThroughIt) {
    startRenderer();
    const platform::SOverlayPlacement placement{
        .scale_x = 1.325F, .scale_y = 1.0F, .offset_x = 0.0F, .offset_y = 0.0F};
    EXPECT_CALL(renderer_, beginOverlay(placement)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(renderer_, endOverlay());
    EXPECT_TRUE(special_.beginOverlay(placement));
    special_.endOverlay();
    EXPECT_FALSE(special_.beginOverlay(placement));
}

TEST_F(CSpecialTest, WithTheRendererPolygonsGoThroughIt) {
    startRenderer();
    std::array<platform::SRenderVertex, 3> vertices{};
    std::array<platform::SRenderVertex *, 3> corners = getCorners(vertices);
    std::array<const platform::SMRGLPrimitiveQuad *, 2> polygons{};
    EXPECT_CALL(renderer_, drawPolygon(vertices.data(), 3, 5)).WillOnce(Return(7));
    EXPECT_CALL(renderer_, drawPolygon2(corners.data(), 3, 6)).WillOnce(Return(8));
    EXPECT_CALL(renderer_, drawPolyList(vertices.data(), polygons.data(), 2, 9))
        .WillOnce(Return(10));
    EXPECT_EQ(special_.drawPolygon(vertices, 5), 7);
    EXPECT_EQ(special_.drawPolygon2(corners, 6), 8);
    EXPECT_EQ(special_.drawPolyList(vertices.data(), polygons, 9), 10);
    // The list's polygons are counted, one triangle each; its callers count the single ones.
    EXPECT_EQ(special_.getRenderedTriangleCount(), 2);
    const std::array<const platform::SInputFace *, 3> faces{};
    EXPECT_CALL(renderer_, drawPolyList2(vertices.data(), faces.data(), 3, 4)).WillOnce(Return(11));
    EXPECT_EQ(special_.drawPolyList2(vertices.data(), faces, 4), 11);
    EXPECT_EQ(special_.getRenderedTriangleCount(), 5);
}

TEST_F(CSpecialTest, TheRenderedTriangleCountIsAddedToAndSet) {
    EXPECT_EQ(special_.getRenderedTriangleCount(), 0);
    special_.addRenderedTriangles(3);
    special_.addRenderedTriangles(4);
    EXPECT_EQ(special_.getRenderedTriangleCount(), 7);
    special_.setRenderedTriangleCount(1);
    EXPECT_EQ(special_.getRenderedTriangleCount(), 1);
}

TEST_F(CSpecialTest, WithoutDirect3DTheRendererIsNotStarted) {
    EXPECT_CALL(renderer_, init(_)).Times(0);
    EXPECT_EQ(special_.loadExternalRenderer(), 0);
}

TEST_F(CSpecialTest, LoadingSharesTheColourChannelsAndSelectsTheCard) {
    special_.setUseDirect3D(true);
    platform::CExternalRendererBridge shared;
    EXPECT_CALL(renderer_, init(_)).WillOnce([&shared](platform::CExternalRendererBridge *bridge) {
        shared = *bridge;
        return 1;
    });
    EXPECT_CALL(renderer_, selectCard(0)).WillOnce(Return(1));
    EXPECT_EQ(special_.loadExternalRenderer(), 1);
    const std::array<std::pair<int *, int *>, 9> channels = {{
        {shared.red_bit_position, &channels_.red.bit_position},
        {shared.red_scale_factor, &channels_.red.scale_factor},
        {shared.red_dither_shift, &channels_.red.dither_shift},
        {shared.green_bit_position, &channels_.green.bit_position},
        {shared.green_scale_factor, &channels_.green.scale_factor},
        {shared.green_dither_shift, &channels_.green.dither_shift},
        {shared.blue_bit_position, &channels_.blue.bit_position},
        {shared.blue_scale_factor, &channels_.blue.scale_factor},
        {shared.blue_dither_shift, &channels_.blue.dither_shift},
    }};
    for (const auto &[bridged, owned] : channels) {
        EXPECT_EQ(bridged, owned);
    }
    EXPECT_EQ(shared.texture_dimension, &current_texture_.dimension);
    EXPECT_CALL(renderer_, selectCard(2)).WillOnce(Return(1));
    EXPECT_EQ(special_.selectCard(2), 1);
}

TEST_F(CSpecialTest, LoadingSharesTheBlendModeAndAlphaButNotTheLight) {
    special_.setUseDirect3D(true);
    platform::CExternalRendererBridge shared;
    EXPECT_CALL(renderer_, init(_)).WillOnce([&shared](platform::CExternalRendererBridge *bridge) {
        shared = *bridge;
        return 1;
    });
    ASSERT_EQ(special_.loadExternalRenderer(), 1);
    EXPECT_EQ(shared.blend_mode, &three_d_.getBlendMode());
    EXPECT_EQ(shared.current_alpha, &three_d_.getCurrentAlphaValue());
    EXPECT_EQ(shared.current_lighting, nullptr);
}

// As startup leaves them: depth normalised against 0x10000, bilinear filtering and the
// rendering quality on.
TEST_F(CSpecialTest, LoadingSharesTheQuadDepthTheInitialisedFlagAndTheQuality) {
    special_.setUseDirect3D(true);
    platform::CExternalRendererBridge shared;
    EXPECT_CALL(renderer_, init(_)).WillOnce([&shared](platform::CExternalRendererBridge *bridge) {
        shared = *bridge;
        return 1;
    });
    ASSERT_EQ(special_.loadExternalRenderer(), 1);
    ASSERT_NE(shared.full_screen_quad_depth, nullptr);
    ASSERT_NE(shared.system_initialized, nullptr);
    EXPECT_EQ(*shared.full_screen_quad_depth, 0x10000);
    EXPECT_EQ(*shared.system_initialized, 1);
    ASSERT_NE(shared.rendering_quality, nullptr);
    EXPECT_EQ(*shared.rendering_quality, 1);
}

// The renderer reads the blend mode as it changes.
TEST_F(CSpecialTest, TheSharedBlendModeFollowsTheSetter) {
    special_.setUseDirect3D(true);
    const int *blend_mode = nullptr;
    EXPECT_CALL(renderer_, init(_))
        .WillOnce([&blend_mode](platform::CExternalRendererBridge *bridge) {
            blend_mode = bridge->blend_mode;
            return 1;
        });
    ASSERT_EQ(special_.loadExternalRenderer(), 1);
    three_d_.setBlendMode(C3d::kAdditiveBlend);
    EXPECT_EQ(*blend_mode, C3d::kAdditiveBlend);
}

// Processor type 0: the renderer's depth is the reciprocal the software renderer writes.
TEST_F(CSpecialTest, LoadingSharesProcessorTypeZero) {
    special_.setUseDirect3D(true);
    const int *processor_type = nullptr;
    EXPECT_CALL(renderer_, init(_))
        .WillOnce([&processor_type](platform::CExternalRendererBridge *bridge) {
            processor_type = bridge->processor_type;
            return 1;
        });
    ASSERT_EQ(special_.loadExternalRenderer(), 1);
    ASSERT_NE(processor_type, nullptr);
    EXPECT_EQ(*processor_type, 0);
}

TEST_F(CSpecialTest, WithTheRendererOffTexturesAreNotHandedOver) {
    platform::SMRGLTextureBasic texture;
    EXPECT_CALL(renderer_, selectTexture).Times(0);
    EXPECT_CALL(renderer_, updateTexture).Times(0);
    EXPECT_EQ(special_.selectTextureFromPalette(texture, {}), 0);
    EXPECT_EQ(special_.updateTextureFromPalette(texture, {}), 0);
}

TEST_F(CSpecialTest, TheRendererIsHandedTheCurrentTexture) {
    startRenderer();
    std::array<std::uint8_t, 4> texels{};
    std::array<std::uint8_t, 4> opacity{};
    std::array<std::uint8_t, 768> palette{};
    current_texture_.data = texels;
    current_texture_.dimension = 2;
    platform::SMRGLTextureBasic texture;
    // Without opacity the renderer is given none.
    EXPECT_CALL(renderer_, selectTexture(&texture, 2, texels.data(), palette.data(), nullptr))
        .WillOnce(Return(3));
    EXPECT_EQ(special_.selectTextureFromPalette(texture, palette), 3);
    current_texture_.opacity = opacity;
    EXPECT_CALL(renderer_,
                updateTexture(&texture, 2, texels.data(), palette.data(), opacity.data()))
        .WillOnce(Return(4));
    EXPECT_EQ(special_.updateTextureFromPalette(texture, palette), 4);
}

// The original left the renderer marked loaded after a failed init.
TEST_F(CSpecialTest, AFailedInitTurnsDirect3DOffAndLeavesNothingLoaded) {
    special_.setUseDirect3D(true);
    EXPECT_CALL(renderer_, init(_)).WillOnce(Return(0));
    EXPECT_CALL(renderer_, selectCard(_)).Times(0);
    EXPECT_EQ(special_.loadExternalRenderer(), 0);
    EXPECT_FALSE(special_.getUseDirect3D());
    EXPECT_EQ(special_.selectCard(0), 0);
    EXPECT_CALL(renderer_, buildCardList).Times(0);
    int count = -1;
    EXPECT_EQ(special_.buildCardList(&count, nullptr, nullptr, nullptr, nullptr), 0);
    EXPECT_EQ(count, -1);
}

TEST_F(CSpecialTest, KillingTheRendererLetsGoOfItUntilTheNextLoad) {
    EXPECT_CALL(renderer_, kill).Times(0);
    EXPECT_EQ(special_.kill(), 1);
    startRenderer();
    EXPECT_TRUE(special_.getUseExternalRenderer());
    EXPECT_CALL(renderer_, kill);
    EXPECT_EQ(special_.kill(), 1);
    EXPECT_FALSE(special_.getUseExternalRenderer());
    EXPECT_EQ(special_.selectCard(0), 0);
}

// The renderer stays loaded, so the next mode set starts it again without another load.
TEST_F(CSpecialTest, RestoringTheVideoModeTurnsTheRendererOffUntilTheNextModeSet) {
    EXPECT_CALL(renderer_, restoreVideoMode()).Times(0);
    EXPECT_EQ(special_.restoreVideoMode(), 0);
    startRenderer();
    EXPECT_CALL(renderer_, restoreVideoMode()).WillOnce(Return(1));
    EXPECT_EQ(special_.restoreVideoMode(), 1);
    EXPECT_FALSE(special_.getUseExternalRenderer());
    EXPECT_CALL(renderer_, init(_)).Times(0);
    startRenderer();
    EXPECT_TRUE(special_.getUseExternalRenderer());
}

TEST_F(CSpecialTest, TheCardsAreTheRenderersOnceItIsLoaded) {
    special_.setUseDirect3D(true);
    EXPECT_CALL(renderer_, init(_)).WillOnce(Return(1));
    EXPECT_EQ(special_.loadExternalRenderer(), 1);
    int count = 0;
    EXPECT_CALL(renderer_, buildCardList(&count, nullptr, nullptr, nullptr, nullptr))
        .WillOnce(Return(1));
    EXPECT_EQ(special_.buildCardList(&count, nullptr, nullptr, nullptr, nullptr), 1);
}

TEST_F(CSpecialTest, SettingTheModeLoadsTheRendererAndHandsItTheScreen) {
    special_.setUseDirect3D(true);
    {
        const InSequence order;
        EXPECT_CALL(renderer_, init(_)).WillOnce(Return(1));
        EXPECT_CALL(renderer_, setVideoMode2(kWidth, kHeight, 32, rows_.data()))
            .WillOnce(Return(1));
        EXPECT_CALL(renderer_,
                    setColorTable16(two_d_.getSourcePaletteData().data(), color_table16_.data()))
            .WillOnce(Return(1));
        EXPECT_CALL(screen_, convertPaletteToDirectColor());
        EXPECT_CALL(renderer_, setFogColor(0, 0, 0)).WillOnce(Return(1));
        EXPECT_CALL(renderer_, lockFrame()).WillOnce(Return(1));
        EXPECT_CALL(renderer_, unlockFrame()).WillOnce(Return(1));
    }
    EXPECT_EQ(special_.setResolutionAndColorTable(kWidth, kHeight, 32), 1);
    EXPECT_TRUE(special_.getUseExternalRenderer());
    EXPECT_EQ(bits_per_pixel_, 32);
}

// With the renderer off the colour waits for its next mode set; a running one takes it now.
TEST_F(CSpecialTest, TheFogColourGoesToTheRendererWhenItRuns) {
    EXPECT_CALL(renderer_, setFogColor).Times(0);
    EXPECT_EQ(special_.setFogColor(10, 20, 30), 0);
    ::testing::Mock::VerifyAndClearExpectations(&renderer_);
    special_.setUseDirect3D(true);
    EXPECT_CALL(renderer_, setFogColor(10, 20, 30)).WillOnce(Return(1));
    ASSERT_EQ(special_.setResolutionAndColorTable(kWidth, kHeight, 32), 1);
    EXPECT_CALL(renderer_, setFogColor(1, 2, 3)).WillOnce(Return(7));
    EXPECT_EQ(special_.setFogColor(1, 2, 3), 7);
}

TEST_F(CSpecialTest, AnEightBitModeDrivesTheRendererAtSixteen) {
    special_.setUseDirect3D(true);
    EXPECT_CALL(renderer_, setVideoMode2(kWidth, kHeight, 16, _)).WillOnce(Return(1));
    bits_per_pixel_ = 8;
    ASSERT_EQ(special_.setResolutionAndColorTable(kWidth, kHeight, 8), 1);
    EXPECT_CALL(renderer_, lockFrame()).WillOnce(Return(1));
    ASSERT_EQ(special_.lockFrame(), 1);
    EXPECT_EQ(bits_per_pixel_, 16);
    special_.unlockFrame();
    EXPECT_EQ(bits_per_pixel_, 8);
}

TEST_F(CSpecialTest, SettingTheModeFailsWhenTheRendererWontLoad) {
    EXPECT_CALL(renderer_, setVideoMode2(_, _, _, _)).Times(0);
    EXPECT_EQ(special_.setResolutionAndColorTable(kWidth, kHeight, 32), 0);
    EXPECT_FALSE(special_.getUseExternalRenderer());
}

TEST_F(CSpecialTest, ARefusedModeTurnsTheRendererOff) {
    startRenderer();
    EXPECT_CALL(renderer_, init(_)).Times(0);
    EXPECT_CALL(renderer_, setVideoMode2(_, _, _, _)).WillOnce(Return(0));
    EXPECT_EQ(special_.setResolutionAndColorTable(kWidth, kHeight, 32), 0);
    EXPECT_FALSE(special_.getUseExternalRenderer());
}

TEST_F(CSpecialTest, AModeTallerThanTheRowsIsRefusedBeforeTheRendererSeesIt) {
    special_.setUseDirect3D(true);
    EXPECT_CALL(renderer_, setVideoMode2(_, _, _, _)).Times(0);
    EXPECT_EQ(special_.setResolutionAndColorTable(kWidth, 4, 32), 0);
    EXPECT_EQ(special_.setResolutionAndColorTable(kWidth, -1, 32), 0);
}

TEST_F(CSpecialTest, WithTheRendererOffTheFrameCallsDoNothing) {
    EXPECT_CALL(renderer_, lockFrame()).Times(0);
    EXPECT_CALL(renderer_, unlockFrame()).Times(0);
    EXPECT_CALL(renderer_, clear()).Times(0);
    EXPECT_CALL(renderer_, toggle()).Times(0);
    EXPECT_CALL(renderer_, beginScene()).Times(0);
    EXPECT_CALL(renderer_, clearZBuffer()).Times(0);
    EXPECT_EQ(special_.lockFrame(), 0);
    EXPECT_EQ(special_.unlockFrame(), 0);
    EXPECT_EQ(special_.clear(), 0);
    EXPECT_EQ(special_.beginScene(), 0);
    EXPECT_EQ(special_.clearZBuffer(), 0);
    EXPECT_EQ(special_.endScene(), 0);
    EXPECT_EQ(special_.masterZBuffer(0), 0);
    EXPECT_EQ(special_.restoreZBuffer(0, 0, 0, 1, 1), 0);
    EXPECT_EQ(special_.lockHoldBuffer(), 0);
    EXPECT_EQ(special_.unlockHoldBuffer(), 0);
    special_.presentToExternalRenderer();
}

TEST_F(CSpecialTest, AFailedLockLeavesTheDepthAlone) {
    startRenderer();
    bits_per_pixel_ = 8;
    EXPECT_CALL(renderer_, lockFrame()).WillOnce(Return(0));
    EXPECT_EQ(special_.lockFrame(), 0);
    EXPECT_EQ(bits_per_pixel_, 8);
}

TEST_F(CSpecialTest, ClearAndUnlockReturnTheRenderersResult) {
    startRenderer();
    EXPECT_CALL(renderer_, clear()).WillOnce(Return(7));
    EXPECT_EQ(special_.clear(), 7);
    EXPECT_CALL(renderer_, unlockFrame()).WillOnce(Return(5));
    EXPECT_EQ(special_.unlockFrame(), 5);
    EXPECT_CALL(renderer_, beginScene()).WillOnce(Return(3));
    EXPECT_EQ(special_.beginScene(), 3);
    EXPECT_CALL(renderer_, clearZBuffer()).WillOnce(Return(4));
    EXPECT_EQ(special_.clearZBuffer(), 4);
    EXPECT_CALL(renderer_, endScene()).WillOnce(Return(6));
    EXPECT_EQ(special_.endScene(), 6);
    EXPECT_CALL(renderer_, masterZBuffer(2)).WillOnce(Return(8));
    EXPECT_EQ(special_.masterZBuffer(2), 8);
    EXPECT_CALL(renderer_, restoreZBuffer(1, 2, 3, 4, 5)).WillOnce(Return(9));
    EXPECT_EQ(special_.restoreZBuffer(1, 2, 3, 4, 5), 9);
    EXPECT_CALL(renderer_, lockHoldBuffer()).WillOnce(Return(10));
    EXPECT_EQ(special_.lockHoldBuffer(), 10);
    EXPECT_CALL(renderer_, unlockHoldBuffer()).WillOnce(Return(11));
    EXPECT_EQ(special_.unlockHoldBuffer(), 11);
}

TEST_F(CSpecialTest, TheSpritesAreTheRenderersWhileItRuns) {
    platform::MockSpriteRenderer sprites;
    ON_CALL(renderer_, getSprites()).WillByDefault(Return(&sprites));
    EXPECT_EQ(special_.getSprites(), nullptr);
    startRenderer();
    EXPECT_EQ(special_.getSprites(), &sprites);
}

TEST_F(CSpecialTest, AFrameTheRendererHoldsIsPresentedWithoutACopy) {
    startRenderer();
    platform::MockSpriteRenderer sprites;
    EXPECT_CALL(renderer_, getSprites()).WillOnce(Return(&sprites));
    EXPECT_CALL(screen_, openScreenDevice()).Times(0);
    EXPECT_CALL(renderer_, toggle()).WillOnce(Return(1));
    special_.presentToExternalRenderer();
}

// What is drawn on the rows after it is copied at the present, even in a frame locked before.
TEST_F(CSpecialTest, SettlingAFrameTheRendererHoldsHasTheRowsCopiedAgain) {
    startRenderer();
    EXPECT_CALL(renderer_, settleFrame()).Times(0);
    special_.settleFrame();
    platform::MockSpriteRenderer sprites;
    EXPECT_CALL(renderer_, getSprites()).WillOnce(Return(&sprites)).WillOnce(Return(nullptr));
    EXPECT_CALL(renderer_, settleFrame());
    special_.lockFrame();
    special_.unlockFrame();
    special_.settleFrame();
    EXPECT_CALL(screen_, openScreenDevice());
    special_.presentToExternalRenderer();
}

TEST_F(CSpecialTest, AreasAreHeldByTheRendererWhileItRuns) {
    const common::SViewport area{.x = 1, .y = 2, .width = 3, .height = 4};
    ON_CALL(renderer_, holdArea(_, _)).WillByDefault(Return(true));
    ON_CALL(renderer_, returnArea(_)).WillByDefault(Return(true));
    EXPECT_FALSE(special_.holdArea(2, area));
    EXPECT_FALSE(special_.returnArea(2));
    startRenderer();
    EXPECT_CALL(renderer_, holdArea(2, area));
    EXPECT_CALL(renderer_, returnArea(2));
    EXPECT_CALL(renderer_, dropArea(2));
    EXPECT_TRUE(special_.holdArea(2, area));
    EXPECT_TRUE(special_.returnArea(2));
    special_.dropArea(2);
    EXPECT_CALL(renderer_, holdArea(3, area)).WillOnce(Return(false));
    EXPECT_CALL(renderer_, returnArea(3)).WillOnce(Return(false));
    EXPECT_FALSE(special_.holdArea(3, area));
    EXPECT_FALSE(special_.returnArea(3));
}

TEST_F(CSpecialTest, BlendingAddsInTheAdditiveModeAlone) {
    EXPECT_FALSE(special_.isBlendAdditive());
    three_d_.setBlendMode(C3d::kAdditiveBlend);
    EXPECT_TRUE(special_.isBlendAdditive());
}

TEST_F(CSpecialTest, AFrameDrawnWhileLockedIsPresentedWithoutACopy) {
    startRenderer();
    special_.lockFrame();
    special_.unlockFrame();
    EXPECT_CALL(screen_, openScreenDevice()).Times(0);
    EXPECT_CALL(renderer_, toggle()).WillOnce(Return(1));
    special_.presentToExternalRenderer();
}

TEST_F(CSpecialTest, SoftwareDrawingIsCopiedIntoTheRenderersRowsBeforePresenting) {
    startRenderer();
    special_.presentToExternalRenderer();
    for (std::size_t i = 0; i < 16; ++i) {
        first_row_[16 + i] = std::byte{7};
    }
    {
        const InSequence order;
        EXPECT_CALL(screen_, openScreenDevice());
        EXPECT_CALL(renderer_, lockFrame()).WillOnce(Return(1));
        EXPECT_CALL(renderer_, unlockFrame()).WillOnce(Return(1));
        EXPECT_CALL(screen_, closeScreenDevice());
        EXPECT_CALL(renderer_, toggle()).WillOnce(Return(1));
    }
    special_.presentToExternalRenderer();
    for (const std::byte pixel : second_row_) {
        EXPECT_EQ(pixel, std::byte{7});
    }
}

} // namespace
} // namespace nocturne::engine
