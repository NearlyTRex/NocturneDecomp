#include "common/error/fatalerror.h"
#include "common/math/vector3i.h"
#include "core/color3i.h"
#include "core/dfont/dfont.h"
#include "core/level/levelloader.h"
#include "engine/2d/2d.h"
#include "engine/console/console.h"
#include "engine/font/bitfont.h"
#include "engine/font/font.h"
#include "engine/keys/keys.h"
#include "platform/mrglprimitivequad.h"
#include "platform/rendervertex.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"
#include "tests/mocks/core/moonfixture.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/engine/mockrawinput.h"
#include "tests/mocks/engine/shippedgamecontent.h"
#include "tests/mocks/platform/mockclipboard.h"
#include "tests/mocks/platform/mockclock.h"
#include "tests/mocks/platform/mockosfontfactory.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using engine::SClipRect;
using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

TEST(CLevelLoader, PublicInterface) {
    static_assert(std::is_constructible_v<CLevelLoader, const SLevelLoaderOwners &>);
    static_assert(std::is_base_of_v<ILoadingScreen, CLevelLoader>);
    static_assert(std::is_same_v<decltype(&CLevelLoader::reset), void (CLevelLoader::*)()>);
    static_assert(
        std::is_same_v<decltype(&CLevelLoader::show), void (CLevelLoader::*)(int, bool, int)>);
    static_assert(std::is_same_v<decltype(&CLevelLoader::update),
                                 void (CLevelLoader::*)(std::string_view, bool)>);
    static_assert(std::is_same_v<decltype(&CLevelLoader::resume), void (CLevelLoader::*)()>);
    static_assert(std::is_same_v<decltype(&CLevelLoader::hold), void (CLevelLoader::*)()>);
    static_assert(std::is_same_v<decltype(&CLevelLoader::cleanup), void (CLevelLoader::*)()>);
    static_assert(CLevelLoader::kRandomImage != CLevelLoader::kNoImage);
}

constexpr std::uint32_t kBackground = 0x555555;
constexpr std::uint32_t kText = 0xabcdef;
// Each picture's pixels are palette entry 0x40, grey 0x40.
constexpr std::uint32_t kPicture = 0x404040;
constexpr SClipRect kFullScreen{.left = 0, .top = 0, .right = 639, .bottom = 479};
// The status box on a 640x480 screen: from (31, 447) to (609, 473).
constexpr int kBoxLeft = 31;
constexpr int kBoxTop = 447;
constexpr int kBoxRight = 609;
constexpr int kBoxBottom = 473;
// The field of view in each case, as setProjectionScale bakes it from 18 / the scale.
constexpr int kFullScreenProjection = 21065;
constexpr int kWindowProjection = 14043;
constexpr int kLightReach = 37000;

// What a draw saw: the clip and the projection then, its flags and, for the glow, its corners.
struct SDraw {
    SClipRect clip;
    int projection = 0;
    int flags = 0;
    std::vector<platform::SRenderVertex> corners;
    bool quick_lighting = false;
};

// The loading screen over the moon fixture, drawing through the hardware renderer, with the
// game's fonts, the theme font's glyphs blocks, and four pictures on disk.
class CLevelLoaderTest : public CMoonFixture {
protected:
    CLevelLoaderTest() {
        givenFile("art\\nocfont.raw", engine::makeSheetOfSize(0x136, 0x1ae, '\0'));
        givenFile("art\\nocsmall.raw", engine::makeSheetOfSize(0xf8, 0x158, '\0'));
        givenFile("art\\menufont.raw", engine::makeBlockFontSheet(0xfa, 0x23f, 0x99, 1, 2));
        givenFile("art\\menufont.act", solidGlyphs());
        givenFile("art\\fnte_pfd.RAW", engine::makeSheetOfSize(0x94, 0xec, '\0'));
        givenFile("art\\fnte_f.RAW", engine::makeSheetOfSize(0x94, 0xec, '\xff'));
        givenFile("art\\micro.raw", engine::makeSheetOfSize(0x94, 0xec, '\0'));
        givenFile("art\\MOONGLOW.RAW", std::string(std::size_t{32} * 32, '\x01'));
        for (const char *name : {"load1", "load2", "load3", "load4"}) {
            givenImage(name, std::string(std::size_t{kWidth} * kHeight, '\x40'));
        }
        fonts_.initFonts();
        color_table32_[0xf8] = kText;
        ON_CALL(screen_, getColorTable32())
            .WillByDefault(Return(std::span<const std::uint32_t, 256>(color_table32_)));
        ON_CALL(renderer_, drawPolygon2(_, _, _))
            .WillByDefault([this](platform::SRenderVertex **corners, int count, int flags) {
                SDraw draw = seen(flags);
                for (int i = 0; i < count; ++i) {
                    draw.corners.push_back(*corners[i]);
                }
                glows_.push_back(draw);
                return 1;
            });
        ON_CALL(renderer_, drawPolyList(_, _, _, _))
            .WillByDefault([this](platform::SRenderVertex *,
                                  const platform::SMRGLPrimitiveQuad *const *, int, int flags) {
                moons_.push_back(seen(flags));
                return 1;
            });
        special_.setUseDirect3D(true);
        EXPECT_EQ(special_.setResolutionAndColorTable(kWidth, kHeight, 32), 1);
        three_d_.setRenderAlpha(0xffff);
        std::ranges::fill(pixels_, kBackground);
    }

    // The block glyphs are '#', which this palette makes full cover of the text colour.
    static std::string solidGlyphs() {
        std::vector<std::uint8_t> levels(std::size_t{'#'} * 3, 0);
        levels.insert(levels.end(), {0xff, 0xff, 0xff});
        return engine::makePalette(levels);
    }

    [[nodiscard]] SDraw seen(int flags) const {
        return {.clip = two_d_.getClipRect(),
                .projection = matrix_.getProjectionScale(),
                .flags = flags,
                .corners = {},
                .quick_lighting = set_.isQuickLighting()};
    }

    // The columns of row y holding text, between the box's sides.
    [[nodiscard]] std::vector<int> textColumns(int y) const {
        std::vector<int> columns;
        for (int x = kBoxLeft; x <= kBoxRight; ++x) {
            if (pixel(x, y) != 0) {
                columns.push_back(x);
            }
        }
        return columns;
    }

    std::array<std::uint32_t, 256> color_table32_{};
    std::vector<SDraw> glows_;
    std::vector<SDraw> moons_;
    NiceMock<engine::MockRawInput> raw_input_;
    engine::CKeys keys_{raw_input_, screen_};
    NiceMock<platform::MockClock> platform_clock_;
    NiceMock<platform::MockClipboard> clipboard_;
    shape::CEditorTools editor_tools_{{.two_d = two_d_,
                                       .matrix = matrix_,
                                       .three_d = three_d_,
                                       .screen = screen_,
                                       .special = special_,
                                       .keys = keys_,
                                       .raw_input = raw_input_,
                                       .game_clock = clock_,
                                       .clock = platform_clock_,
                                       .clipboard = clipboard_,
                                       .content = content_}};
    engine::CFontColors colors_;
    NiceMock<platform::MockOsFontFactory> os_fonts_;
    support::CNewMsg messages_{dosio_};
    CDFont fonts_{dosio_,    screen_,   two_d_,        three_d_, colors_,
                  os_fonts_, messages_, editor_tools_, content_};
    engine::CConsole console_{file_system_, 80, 50, 0, 0};
    // The shipped game's pictures, until a test changes them.
    engine::SGameContent content_ = engine::getShippedGameContent();
    CLevelLoader loader_{{.dosio = dosio_,
                          .screen = screen_,
                          .special = special_,
                          .two_d = two_d_,
                          .matrix = matrix_,
                          .renderer = demon_renderer_,
                          .set = set_,
                          .fonts = fonts_,
                          .crt_random = crt_random_,
                          .console = console_,
                          .content = content_,
                          .display = display_,
                          .clock = platform_clock_,
                          .raw_input = raw_input_}};
};

// Shown for two of its three seconds, then held for the last, the window's messages handled and
// nothing presented.
TEST_F(CLevelLoaderTest, AScreenIsHeldForTheRestOfItsLeastTime) {
    std::uint64_t now = 5000;
    double slept = 0.0;
    ON_CALL(platform_clock_, getCounterFrequency()).WillByDefault(Return(1000U));
    ON_CALL(platform_clock_, getCounter()).WillByDefault([&now] { return now; });
    ON_CALL(platform_clock_, sleep(_)).WillByDefault([&](std::chrono::duration<double> duration) {
        slept += duration.count();
        now += 500;
    });
    content_.loading_min_seconds = 3.0;
    loader_.show(4, false, 0);
    now += 2000;
    EXPECT_CALL(screen_, swapBuffers()).Times(0);
    EXPECT_CALL(raw_input_, processWindowMessages()).Times(2);
    loader_.hold();
    EXPECT_EQ(now, 8000U);
    EXPECT_GT(slept, 0.0);
}

// One that has stopped, or that no package gives a least time, isn't held.
TEST_F(CLevelLoaderTest, AStoppedScreenOrOneWithoutALeastTimeIsntHeld) {
    EXPECT_CALL(platform_clock_, sleep(_)).Times(0);
    content_.loading_min_seconds = 3.0;
    loader_.hold();
    content_.loading_min_seconds.reset();
    loader_.show(4, false, 0);
    loader_.hold();
}

TEST_F(CLevelLoaderTest, CleanupStopsTheScreenAndReportsItsUpdates) {
    loader_.show(4, false, 99);
    loader_.update("", false);
    loader_.update("", false);
    moons_.clear();
    loader_.cleanup();
    EXPECT_EQ(console_.getRow(0), "gLevelIndicator: Used 2 calls");
    EXPECT_CALL(screen_, swapBuffers()).Times(0);
    loader_.update("", false);
    EXPECT_TRUE(moons_.empty());
}

TEST_F(CLevelLoaderTest, NothingIsDrawnBeforeItIsShown) {
    EXPECT_CALL(screen_, swapBuffers()).Times(0);
    loader_.update("X", true);
    EXPECT_TRUE(moons_.empty());
    EXPECT_EQ(pixel(0, 0), kBackground);
}

TEST_F(CLevelLoaderTest, WithoutAWindowOrPictureTheMoonHasTheClearedScreen) {
    EXPECT_CALL(renderer_, clear());
    loader_.show(4, false, 99);
    EXPECT_CALL(screen_, swapBuffers());
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, kFullScreen);
    EXPECT_EQ(moons_[0].projection, kFullScreenProjection);
    EXPECT_EQ(moons_[0].flags, 0x205);
    EXPECT_EQ(set_.getFlatColor(), (CColor3i{.r = 0xff00, .g = 0xff00, .b = 0xff00}));
    EXPECT_EQ(set_.getAmbientBaseQuick(), 0x280);
    // The moon is lit by the quick light, and the set by its spatial lights after.
    EXPECT_TRUE(moons_[0].quick_lighting);
    EXPECT_FALSE(set_.isQuickLighting());
}

// The renderer draws in a scene, which its pass opens.
TEST_F(CLevelLoaderTest, TheMoonAndGlowAreDrawnInTheRenderersPass) {
    loader_.show(4, false, 99);
    EXPECT_CALL(renderer_, beginOverlay(platform::SOverlayPlacement{})).WillOnce([this] {
        EXPECT_TRUE(moons_.empty());
        EXPECT_TRUE(glows_.empty());
        return true;
    });
    EXPECT_CALL(renderer_, endOverlay()).WillOnce([this] {
        EXPECT_EQ(moons_.size(), 1U);
        EXPECT_EQ(glows_.size(), 1U);
    });
    loader_.update("", false);
}

TEST_F(CLevelLoaderTest, ClearingBlacksTheScreenFirst) {
    loader_.show(4, false, 99);
    std::ranges::fill(pixels_, kBackground);
    loader_.update("", true);
    EXPECT_EQ(pixel(0, 0), 0U);
    EXPECT_EQ(pixel(639, 479), 0U);
}

// The light starts behind the moon, from the camera's side, and turns half way round it to the
// far side as the frames go by, then stays there.
TEST_F(CLevelLoaderTest, TheLightTurnsHalfWayRoundOverTheFrames) {
    loader_.show(2, false, 99);
    loader_.update("", false);
    EXPECT_EQ(set_.getLightDirection(),
              (common::CVector3i{.x = 0, .y = -kLightReach, .z = -kLightReach}));
    loader_.update("", false);
    EXPECT_EQ(set_.getLightDirection(), (common::CVector3i{.x = kLightReach, .y = -kLightReach}));
    loader_.update("", false);
    loader_.update("", false);
    EXPECT_EQ(set_.getLightDirection(),
              (common::CVector3i{.x = 0, .y = -kLightReach, .z = kLightReach}));
}

// A square of the whole glow texture in the moon's colour, its corners going round from the
// top right.
TEST_F(CLevelLoaderTest, TheGlowIsATexturedSquareOverTheMoon) {
    loader_.show(2, false, 99);
    loader_.update("", false);
    ASSERT_EQ(glows_.size(), 1U);
    EXPECT_EQ(glows_[0].flags, 0x327);
    const std::vector<platform::SRenderVertex> &corners = glows_[0].corners;
    ASSERT_EQ(corners.size(), 4U);
    std::vector<std::array<int, 3>> texels(corners.size());
    std::ranges::transform(corners, texels.begin(), [](const platform::SRenderVertex &corner) {
        return std::array<int, 3>{corner.u, corner.v, corner.g};
    });
    EXPECT_EQ(texels, (std::vector<std::array<int, 3>>{{0x1000000, 0, 0xff00},
                                                       {0, 0, 0xff00},
                                                       {0, 0x1000000, 0xff00},
                                                       {0x1000000, 0x1000000, 0xff00}}));
    EXPECT_LT(corners[1].projected_vertex.screen_x, corners[0].projected_vertex.screen_x);
    EXPECT_LT(corners[0].projected_vertex.screen_y, corners[3].projected_vertex.screen_y);
}

// The second corner fades in with the frames, and stays once they run out; the rest stay clear.
TEST_F(CLevelLoaderTest, TheGlowFadesInByOneCorner) {
    loader_.show(2, false, 99);
    for (int i = 0; i < 4; ++i) {
        loader_.update("", false);
    }
    std::vector<std::array<int, 4>> alphas(glows_.size());
    std::ranges::transform(glows_, alphas.begin(), [](const SDraw &glow) {
        return std::array<int, 4>{glow.corners[0].a, glow.corners[1].a, glow.corners[2].a,
                                  glow.corners[3].a};
    });
    EXPECT_EQ(alphas, (std::vector<std::array<int, 4>>{
                          {0, 0, 0, 0}, {0, 0x7fff, 0, 0}, {0, 0xffff, 0, 0}, {0, 0xffff, 0, 0}}));
}

TEST_F(CLevelLoaderTest, AWindowPutsTheMoonInTheTopRightCornerWithNoStatus) {
    EXPECT_CALL(renderer_, clear()).Times(0);
    loader_.show(4, true, CLevelLoader::kRandomImage);
    EXPECT_EQ(pixel(0, 0), kBackground);
    loader_.update("X", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 447, .top = 0, .right = 639, .bottom = 192}));
    EXPECT_EQ(moons_[0].projection, kWindowProjection);
    EXPECT_EQ(glows_[0].clip, moons_[0].clip);
    EXPECT_EQ(two_d_.getClipRect(), kFullScreen);
    EXPECT_EQ(pixel(kBoxLeft, kBoxTop), kBackground);
}

// A game's own corner window, tint and ambient.
TEST_F(CLevelLoaderTest, TheCornerWindowTintAndAmbientAreTheGamesOwn) {
    std::optional<engine::SMoonIndicator> &look = content_.moon_indicator;
    ASSERT_TRUE(look.has_value());
    look->corner_x = 10;
    look->corner_y = 20;
    look->corner_size = 100;
    look->default_tint = {0x1000, 0x2000, 0x3000};
    look->ambient = 0x123;
    loader_.show(4, true, CLevelLoader::kRandomImage);
    loader_.update("X", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 10, .top = 20, .right = 110, .bottom = 120}));
    EXPECT_EQ(set_.getFlatColor(), (CColor3i{.r = 0x1000, .g = 0x2000, .b = 0x3000}));
    EXPECT_EQ(set_.getAmbientBaseQuick(), 0x123);
}

TEST_F(CLevelLoaderTest, AnIndicatorThisBuildDoesntDrawIsFatal) {
    content_.front_end.loading_indicator = "hourglass";
    EXPECT_THAT([this] { loader_.show(4, false, CLevelLoader::kNoImage); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("The loading indicator hourglass isn't in this build")));
}

TEST_F(CLevelLoaderTest, WithoutTheMoonsLookShowingIsFatal) {
    content_.moon_indicator.reset();
    EXPECT_THAT([this] { loader_.show(4, false, CLevelLoader::kNoImage); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("No package gives the moon loading indicator's look")));
}

// The CRT's first draw from seed 1 is 16838, which picks the third of the shipped game's three.
TEST_F(CLevelLoaderTest, ARandomPictureIsOneMarkedRandomWithTheMoonInItsWindow) {
    loader_.show(4, false, CLevelLoader::kRandomImage);
    EXPECT_EQ(pixel(0, 0), kPicture);
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 159, .top = 1, .right = 249, .bottom = 91}));
    EXPECT_EQ(moons_[0].projection, kWindowProjection);
    EXPECT_EQ(set_.getFlatColor(), (CColor3i{.r = 0x9e00, .g = 0xe100, .b = 0xff00}));
}

TEST_F(CLevelLoaderTest, EachPictureHasItsOwnWindowAndColour) {
    struct SExpected {
        SClipRect clip;
        CColor3i color;
    };
    const std::array<SExpected, 4> expected = {{
        {.clip = {.left = 120, .top = 130, .right = 210, .bottom = 220},
         .color = {.r = 0x8200, .g = 0xc800, .b = 0xf400}},
        {.clip = {.left = 484, .top = 66, .right = 574, .bottom = 156},
         .color = {.r = 0x8200, .g = 0xbd00, .b = 0xff00}},
        {.clip = {.left = 159, .top = 1, .right = 249, .bottom = 91},
         .color = {.r = 0x9e00, .g = 0xe100, .b = 0xff00}},
        {.clip = {.left = 379, .top = 68, .right = 469, .bottom = 158},
         .color = {.r = 0x6b00, .g = 0x9a00, .b = 0xff00}},
    }};
    for (int variant = 0; variant < 4; ++variant) {
        std::ranges::fill(pixels_, kBackground);
        moons_.clear();
        loader_.show(4, true, variant);
        EXPECT_EQ(pixel(0, 0), kPicture);
        loader_.update("", false);
        ASSERT_EQ(moons_.size(), 1U);
        EXPECT_EQ(moons_[0].clip, expected[static_cast<std::size_t>(variant)].clip);
        EXPECT_EQ(set_.getFlatColor(), expected[static_cast<std::size_t>(variant)].color);
    }
}

TEST_F(CLevelLoaderTest, OnlyPicturesMarkedRandomArePickedAtRandom) {
    for (engine::SLoadingPicture &picture : content_.loading) {
        picture.random = picture.id == "load4";
    }
    loader_.show(4, false, CLevelLoader::kRandomImage);
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 379, .top = 68, .right = 469, .bottom = 158}));
}

TEST_F(CLevelLoaderTest, WithNoPictureMarkedRandomTheMoonHasTheClearedScreen) {
    for (engine::SLoadingPicture &picture : content_.loading) {
        picture.random = false;
    }
    loader_.show(4, false, CLevelLoader::kRandomImage);
    EXPECT_NE(pixel(0, 0), kPicture);
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, kFullScreen);
}

// The screen takes the version whose aspect is nearest its own, 5:4 before 16:9 on 4:3, drawn at
// its art's size, its moon window placed on that art and as large against the screen as the
// layout's.
TEST_F(CLevelLoaderTest, TheScreenTakesThePictureVersionNearestItsShape) {
    givenImage("near", std::string(std::size_t{320} * 240, '\x40'));
    content_.loading[0].pictures = {
        {.aspect = {.width = 16, .height = 9},
         .picture = "wide",
         .width = 854,
         .height = 480,
         .moon = {},
         .icon = {}},
        {.aspect = {.width = 5, .height = 4},
         .picture = "near",
         .width = 320,
         .height = 240,
         .moon = engine::SMoonWindow{.x = 60, .y = 65, .tint = {0xff00, 0xff00, 0xff00}},
         .icon = {}}};
    loader_.show(4, false, 0);
    EXPECT_EQ(pixel(639, 479), kPicture);
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 120, .top = 130, .right = 210, .bottom = 220}));
}

TEST_F(CLevelLoaderTest, APictureWithoutAMoonWindowLeavesTheMoonWhereItWas) {
    for (engine::SLoadingVersion &version : content_.loading[0].pictures) {
        version.moon.reset();
    }
    loader_.show(4, false, 0);
    EXPECT_EQ(pixel(0, 0), kPicture);
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, kFullScreen);
    EXPECT_EQ(moons_[0].projection, kFullScreenProjection);
}

TEST_F(CLevelLoaderTest, NoImageDrawsNoPicture) {
    loader_.show(4, false, CLevelLoader::kNoImage);
    EXPECT_NE(pixel(0, 0), kPicture);
}

// The 640x480 picture and its window centred together, 104 columns in at 16:9.
TEST_F(CLevelLoaderTest, OnAWideScreenThePictureAndItsWindowAreCentred) {
    givenWideScreen();
    std::ranges::fill(pixels_, kBackground);
    loader_.show(4, true, 0);
    EXPECT_EQ(pixel(103, 0), kBackground);
    EXPECT_EQ(pixel(104, 0), kPicture);
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 224, .top = 130, .right = 314, .bottom = 220}));
}

// The picture picked at random comes back, placed for the new mode with its moon.
TEST_F(CLevelLoaderTest, ThePictureComesBackAfterAModeSet) {
    loader_.show(4, false, CLevelLoader::kRandomImage);
    givenWideScreen();
    std::ranges::fill(pixels_, kBackground);
    loader_.resume();
    EXPECT_EQ(pixel(103, 0), kBackground);
    EXPECT_EQ(pixel(104, 0), kPicture);
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 263, .top = 1, .right = 353, .bottom = 91}));
}

// The corner's moon was on another screen's picture; one with the screen to itself goes on.
TEST_F(CLevelLoaderTest, OnlyAMoonWithTheScreenToItselfGoesOnAfterAModeSet) {
    loader_.show(4, true, CLevelLoader::kRandomImage);
    loader_.resume();
    loader_.update("", false);
    EXPECT_TRUE(moons_.empty());
    loader_.show(4, false, CLevelLoader::kNoImage);
    loader_.resume();
    loader_.update("", false);
    EXPECT_EQ(moons_.size(), 1U);
}

TEST_F(CLevelLoaderTest, AScreenPutAwayStaysAwayAfterAModeSet) {
    loader_.show(4, false, 0);
    loader_.cleanup();
    std::ranges::fill(pixels_, kBackground);
    loader_.resume();
    EXPECT_EQ(pixel(0, 0), kBackground);
}

// A widescreen version of its own fills the 16:9 screen, its moon window where it puts it.
// Nocturne's 16:9 version is its 640x480 picture; this one takes its place.
TEST_F(CLevelLoaderTest, OnAWideScreenAWideVersionFillsIt) {
    givenWideScreen();
    givenImage("wide", std::string(std::size_t{kWideWidth} * kHeight, '\x40'));
    std::vector<engine::SLoadingVersion> &versions = content_.loading[0].pictures;
    ASSERT_EQ(versions.size(), 2U);
    versions[1] = engine::SLoadingVersion{
        .aspect = {.width = 16, .height = 9},
        .picture = "wide",
        .width = kWideWidth,
        .height = kHeight,
        .moon = engine::SMoonWindow{.x = 500, .y = 100, .tint = {0xff00, 0xff00, 0xff00}},
        .icon = {}};
    std::ranges::fill(pixels_, kBackground);
    loader_.show(4, false, 0);
    EXPECT_EQ(pixel(0, 0), kPicture);
    EXPECT_EQ(pixel(kWideWidth - 1, 0), kPicture);
    loader_.update("", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 500, .top = 100, .right = 590, .bottom = 190}));
}

TEST_F(CLevelLoaderTest, OnAWideScreenTheCornerWindowMovesWithTheLayout) {
    givenWideScreen();
    loader_.show(4, true, CLevelLoader::kRandomImage);
    loader_.update("X", false);
    ASSERT_EQ(moons_.size(), 1U);
    EXPECT_EQ(moons_[0].clip, (SClipRect{.left = 551, .top = 0, .right = 743, .bottom = 192}));
}

// The text is centred in the box, its middle at x 320 and the box's middle row.
// BW2's: across the top, the bar grows from a pixel inside the trough, as far as the frames done
// before this update are of all of them; no moon or glow, and the status line still at the foot.
TEST_F(CLevelLoaderTest, TheProgressBarGrowsAcrossTheTopWithTheFrames) {
    constexpr std::uint32_t kBar = 0x123456;
    color_table32_[4] = kBar;
    content_.front_end.loading_indicator = "progress_bar";
    content_.progress_bar_indicator =
        engine::getShippedGameContent("blairwitch2").progress_bar_indicator;
    loader_.show(4, false, CLevelLoader::kNoImage);
    std::ranges::fill(pixels_, kBackground);
    loader_.update("XX", false);
    // None done: the trough, empty, inside the frame.
    EXPECT_EQ(pixel(0, 0), 0U);
    EXPECT_EQ(pixel(100, 10), 0U);
    EXPECT_EQ(pixel(100, 21), kBackground);
    loader_.update("XX", false);
    // A quarter done: 638 across a quarter is 159.5, so to 160.
    EXPECT_EQ(pixel(1, 10), 0U);
    EXPECT_EQ(pixel(2, 10), kBar);
    EXPECT_EQ(pixel(160, 10), kBar);
    EXPECT_EQ(pixel(161, 10), 0U);
    EXPECT_EQ(pixel(100, 1), 0U);
    EXPECT_EQ(pixel(100, 2), kBar);
    EXPECT_EQ(pixel(100, 18), kBar);
    EXPECT_EQ(pixel(100, 19), 0U);
    EXPECT_TRUE(moons_.empty());
    EXPECT_TRUE(glows_.empty());
    EXPECT_EQ(pixel(kBoxLeft, kBoxTop), 0U);
}

// A picture's moon window, which the bar draws no moon in, keeps the status line off it.
TEST_F(CLevelLoaderTest, APicturesWindowKeepsTheProgressBarsStatusOff) {
    content_.front_end.loading_indicator = "progress_bar";
    content_.progress_bar_indicator =
        engine::getShippedGameContent("blairwitch2").progress_bar_indicator;
    loader_.show(4, false, 0);
    std::ranges::fill(pixels_, kBackground);
    loader_.update("XX", false);
    EXPECT_EQ(pixel(kBoxLeft, kBoxTop), kBackground);
}

TEST_F(CLevelLoaderTest, WithoutTheProgressBarsLookShowingIsFatal) {
    content_.front_end.loading_indicator = "progress_bar";
    EXPECT_THAT([this] { loader_.show(4, false, CLevelLoader::kNoImage); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                    "No package gives the progress_bar loading indicator's look")));
}

// BW3's icon: 128 by 128 at 75, 298 on its picture.
engine::SLoadingIcon blairWitch3Icon() {
    return {.picture = "icon", .x = 75, .y = 298, .width = 128, .height = 128};
}

// BW3's: a random picture whatever was asked for, its icon at 75, 298 fading in over BW3's own
// count of updates, and no status line.
TEST_F(CLevelLoaderTest, TheIconFadesInOverItsPictureWithNoStatus) {
    givenImage("icon", std::string(std::size_t{128} * 128, '\x80'));
    content_.front_end.loading_indicator = "icon";
    content_.icon_indicator = engine::getShippedGameContent("blairwitch3").icon_indicator;
    for (engine::SLoadingPicture &picture : content_.loading) {
        for (engine::SLoadingVersion &version : picture.pictures) {
            version.icon = blairWitch3Icon();
        }
        picture.random = true;
    }
    loader_.show(4, false, CLevelLoader::kNoImage);
    std::vector<std::uint32_t> blues;
    for (int i = 0; i < 12; ++i) {
        loader_.update("XX", false);
        blues.push_back(pixel(100, 320) & 0xffU);
    }
    // From most of the picture's 0x40 to all of the icon's 0x80, never back.
    EXPECT_LT(blues.front(), 0x50U);
    EXPECT_TRUE(std::ranges::is_sorted(blues));
    EXPECT_EQ(blues.back(), 0x80U);
    EXPECT_EQ(pixel(74, 320), kPicture);
    EXPECT_EQ(pixel(203, 320), kPicture);
    EXPECT_EQ(pixel(kBoxLeft, kBoxTop), kPicture);
}

// A widescreen version places its icon on its own art: here 300 in on the 16:9 screen's own
// 848x480, where the 640x480 version's would sit 104 further in.
TEST_F(CLevelLoaderTest, AWideVersionPlacesItsOwnIcon) {
    givenWideScreen();
    givenImage("icon", std::string(std::size_t{128} * 128, '\x80'));
    givenImage("wide", std::string(std::size_t{kWideWidth} * kHeight, '\x40'));
    content_.front_end.loading_indicator = "icon";
    content_.icon_indicator = engine::getShippedGameContent("blairwitch3").icon_indicator;
    engine::SLoadingIcon icon = blairWitch3Icon();
    icon.x = 300;
    content_.loading = {{.id = "wide",
                         .fit = {},
                         .random = true,
                         .pictures = {{.aspect = {.width = 16, .height = 9},
                                       .picture = "wide",
                                       .width = kWideWidth,
                                       .height = kHeight,
                                       .moon = {},
                                       .icon = icon}}}};
    loader_.show(4, false, CLevelLoader::kNoImage);
    for (int i = 0; i < 12; ++i) {
        loader_.update("XX", false);
    }
    EXPECT_EQ(pixel(299, 320) & 0xffU, 0x40U);
    EXPECT_EQ(pixel(300, 320) & 0xffU, 0x80U);
    EXPECT_EQ(pixel(427, 320) & 0xffU, 0x80U);
    EXPECT_EQ(pixel(428, 320) & 0xffU, 0x40U);
}

// A picture without an icon is shown alone.
TEST_F(CLevelLoaderTest, APictureWithoutAnIconShowsNone) {
    content_.front_end.loading_indicator = "icon";
    content_.icon_indicator = engine::getShippedGameContent("blairwitch3").icon_indicator;
    for (engine::SLoadingPicture &picture : content_.loading) {
        for (engine::SLoadingVersion &version : picture.pictures) {
            version.icon.reset();
        }
        picture.random = true;
    }
    loader_.show(4, false, CLevelLoader::kNoImage);
    loader_.update("XX", false);
    EXPECT_EQ(pixel(100, 320), kPicture);
}

// With no frames to count, the bar stays empty.
TEST_F(CLevelLoaderTest, AProgressBarOfNoFramesStaysEmpty) {
    constexpr std::uint32_t kBar = 0x123456;
    color_table32_[4] = kBar;
    content_.front_end.loading_indicator = "progress_bar";
    content_.progress_bar_indicator =
        engine::getShippedGameContent("blairwitch2").progress_bar_indicator;
    loader_.show(0, false, CLevelLoader::kNoImage);
    loader_.update("XX", false);
    loader_.update("XX", false);
    EXPECT_EQ(pixel(2, 10), 0U);
}

TEST_F(CLevelLoaderTest, WithoutTheIconsLookShowingIsFatal) {
    content_.front_end.loading_indicator = "icon";
    EXPECT_THAT([this] { loader_.show(4, false, CLevelLoader::kNoImage); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("No package gives the icon loading indicator's look")));
}

TEST_F(CLevelLoaderTest, TheStatusIsCentredInABlackBoxNearTheBottom) {
    loader_.show(4, false, 99);
    std::ranges::fill(pixels_, kBackground);
    loader_.update("XX", false);
    EXPECT_EQ(pixel(kBoxLeft - 1, kBoxTop - 1), kBackground);
    EXPECT_EQ(pixel(kBoxRight + 1, kBoxBottom + 1), kBackground);
    EXPECT_EQ(pixel(kBoxLeft, kBoxTop), 0U);
    EXPECT_EQ(pixel(kBoxRight, kBoxBottom), 0U);
    const engine::CBitFont &font = *fonts_.getThemeFont();
    const int top = 460 - (font.getMaxCharHeight() / 2) + font.getCharYOffset('X');
    const std::vector<int> columns = textColumns(top);
    ASSERT_FALSE(columns.empty());
    const int width = font.getTextWidth("XX");
    EXPECT_EQ(columns.front(), 320 - (width / 2));
    EXPECT_EQ(columns.back(), columns.front() + width - 1);
}

TEST_F(CLevelLoaderTest, WithoutTextTheBoxIsEmpty) {
    loader_.show(4, false, 99);
    loader_.update("", false);
    for (int y = kBoxTop; y <= kBoxBottom; ++y) {
        EXPECT_TRUE(textColumns(y).empty());
    }
}

} // namespace
} // namespace nocturne::core
