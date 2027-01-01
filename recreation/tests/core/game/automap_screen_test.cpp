#include "common/math/vector3f.h"
#include "core/actor/groundtype.h"
#include "core/game/automap.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/font/font.h"
#include "engine/light/light.h"
#include "engine/matrix/matrix.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockrawinput.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::NiceMock;

constexpr std::string_view kGeometry = "set.geo";
// A square screen, its map window 4 pixels in: 32 across, as wide as the grid's 4 cubes of 8, so
// a unit is a pixel at zoom 1, and its centre at 20, 20.
constexpr int kSize = 40;
constexpr int kCentre = 20;

// The palette's entries the map's colours are.
constexpr int kBlack = 0;
constexpr int kPlayer = 1;
constexpr int kHalo = 2;
constexpr int kCore = 3;
constexpr int kWall = 4;
// The wall at half brightness, as the other storeys first draw.
constexpr int kDimWall = 5;
constexpr int kGrass = 6;
// What the screen holds before the map draws.
constexpr int kUnderneath = 7;

// The palette, each entry a colour the map draws in, with nothing else close to them.
std::string palette() {
    return engine::makePalette({0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0xff,
                                0x00, 0xff, 0xff, 0xff, 0x00, 0x00, 0xff, 0x00,
                                0x00, 0x80, 0xff, 0xff, 0x00, 0x10, 0x20, 0x30});
}

// A wall's triangle across x from x0 to x1 at z, from y0 up to y1: its lines are along x at z,
// at y0 and halfway up.
void addWall(SGeoCube &cube, float x0, float x1, float z, float y0, float y1,
             std::uint8_t ground = 0) {
    const auto first = static_cast<std::int32_t>(cube.vertices.size());
    cube.vertices.push_back({.x = x0, .y = y0, .z = z});
    cube.vertices.push_back({.x = x1, .y = y0, .z = z});
    cube.vertices.push_back({.x = x0, .y = y1, .z = z});
    cube.vertex_count = static_cast<std::int32_t>(cube.vertices.size());
    cube.triangles.push_back({.indices = {first, first + 1, first + 2},
                              .normal = {.x = 0, .y = 0, .z = 1},
                              .plane_distance = -z,
                              .dominant_axis = 2,
                              .ground_type = ground});
    cube.triangle_count = static_cast<std::int32_t>(cube.triangles.size());
}

// The screen over four cubes along x. The second holds a grassy wall at z 20 on the hero's storey,
// the third a wall at z 4 on the storey above and one at z 8 on the storey below, and the fourth a
// wall at z 20 on the hero's storey; the first three are seen. The hero stands at the grid's
// middle, 12 across and up, which the screen opens on.
class CAutomapScreenTest : public CSetFileFixture {
protected:
    CAutomapScreenTest() {
        set_parts_.content.automap = engine::SAutomap{.reveal_radius = 8.0,
                                                      .eye_height = 5.0,
                                                      .cell_pullback = 5.5,
                                                      .band_below = 2.0,
                                                      .band_above = 11.0,
                                                      .completion_percent = 100,
                                                      .zoom_min = 0.5,
                                                      .zoom_max = 2.0,
                                                      .zoom_rate = 1.0,
                                                      .pan_rate = 8.0,
                                                      .pan_margin = 4.0,
                                                      .other_storeys = 0.5,
                                                      .dim_rate = 0.5,
                                                      .trigger_deadzone = 0.1};
        engine::SAutomapLook look{.margin = 4,
                                  .halo_colour = 0x00ff00,
                                  .halo_radius = 3,
                                  .player_colour = 0xff0000,
                                  .player_radius = 2,
                                  .core_colour = 0xffffff,
                                  .core_radius = 1};
        look.ground_colours.fill(0x0000ff);
        look.ground_colours.at(static_cast<std::size_t>(EGroundType::kGrass)) = 0xffff00;
        set_parts_.content.automap_look = look;
        givenFile("art\\map.act", palette());
        two_d_map_.loadPaletteFile("map.act");
        two_d_map_.setupViewportAndClipping(0, 0, kSize - 1, kSize - 1);
    }

    void givenLevel() {
        SGeoCube grass;
        addWall(grass, 8, 16, 20, 0, 4, static_cast<std::uint8_t>(EGroundType::kGrass));
        SGeoCube storeys;
        addWall(storeys, 16, 24, 4, 20, 24);
        addWall(storeys, 16, 24, 8, -10, -6);
        SGeoCube far;
        addWall(far, 24, 32, 20, 0, 4);
        givenFile("data\\set.geo", geoFile(4, {.x = 4, .y = 1, .z = 1}, {{}, grass, storeys, far},
                                           {.x = 32.0F, .y = 16.0F, .z = 24.0F}));
        ASSERT_TRUE(set_parts_.raytrace.loadAndSyncWithGeoFile(kGeometry));
        automap_.reset(kGeometry);
        automap_.reveal({.x = 4.0F, .y = 2.0F, .z = 12.0F}, set_);
    }

    void frame(const SAutomapControls &controls, float delta_time = 1.0F, bool blocked = false) {
        automap_.process(controls, blocked, hero_, delta_time, zoom_percent_);
    }

    // The map pressed and let go.
    void open(int zoom_percent = 100) {
        zoom_percent_ = zoom_percent;
        frame({.map = true});
        frame({});
    }

    // The hero faces up the screen unless told otherwise.
    void render(const common::CVector3f &forward = {.x = 0, .y = 1, .z = 0}) {
        two_d_map_.fillRectColor(0, 0, kSize - 1, kSize - 1, kUnderneath);
        // Without a hero, nothing else is marked.
        automap_.render(two_d_map_, SAutomapView{.set = set_,
                                                 .width = kSize,
                                                 .height = kSize,
                                                 .position = hero_,
                                                 .forward = forward,
                                                 .hero = nullptr,
                                                 .actors = {},
                                                 .party = {}});
    }

    [[nodiscard]] int at(int x, int y) const {
        return static_cast<int>(screen_map_.pixel(x, y));
    }

    // The middle of the hero's core, a row three pixels across; -1, -1 when it isn't drawn.
    [[nodiscard]] std::pair<int, int> heroAt() const {
        std::vector<std::pair<int, int>> core;
        for (int y = 0; y < kSize; ++y) {
            for (int x = 0; x < kSize; ++x) {
                if (at(x, y) == kCore) {
                    core.emplace_back(x, y);
                }
            }
        }
        if (core.empty()) {
            return {-1, -1};
        }
        return {(core.front().first + core.back().first) / 2, core.front().second};
    }

    engine::CMemoryScreen screen_map_{kSize, kSize, 8};
    NiceMock<engine::MockRawInput> raw_input_map_;
    engine::C2d two_d_map_{dosio_, screen_map_, raw_input_map_};
    engine::CLight light_;
    engine::CMatrix matrix_{two_d_map_, light_};
    engine::C3d three_d_{matrix_};
    engine::CFontColors colors_;
    engine::CBitFont font_{dosio_, screen_map_, two_d_map_, three_d_, colors_};
    CAutomap &automap_ = set_parts_.automap;
    common::CVector3f hero_{.x = 12.0F, .y = 2.0F, .z = 12.0F};
    int zoom_percent_ = 100;
};

TEST_F(CAutomapScreenTest, WithoutAGridTheScreenStaysShut) {
    automap_.reset(kGeometry);
    frame({.map = true});
    EXPECT_FALSE(automap_.isOpen());
}

TEST_F(CAutomapScreenTest, AShutScreenDrawsNothing) {
    givenLevel();
    render();
    EXPECT_EQ(at(0, 0), kUnderneath);
}

// Held, the press does nothing more.
TEST_F(CAutomapScreenTest, APressOpensTheScreenAndAnotherShutsIt) {
    givenLevel();
    frame({.map = true});
    EXPECT_TRUE(automap_.isOpen());
    frame({.map = true});
    EXPECT_TRUE(automap_.isOpen());
    frame({});
    frame({.map = true});
    EXPECT_FALSE(automap_.isOpen());
}

TEST_F(CAutomapScreenTest, BlockedTheScreenShutsAndAPressHeldSinceWaits) {
    givenLevel();
    open();
    frame({.map = true}, 1.0F, true);
    EXPECT_FALSE(automap_.isOpen());
    frame({.map = true});
    EXPECT_FALSE(automap_.isOpen());
    frame({});
    frame({.map = true});
    EXPECT_TRUE(automap_.isOpen());
}

TEST_F(CAutomapScreenTest, EscapeShutsAnOpenScreen) {
    givenLevel();
    open();
    EXPECT_TRUE(automap_.closeOnCancel());
    EXPECT_FALSE(automap_.isOpen());
    EXPECT_FALSE(automap_.closeOnCancel());
}

TEST_F(CAutomapScreenTest, ANewLevelShutsTheScreen) {
    givenLevel();
    open();
    automap_.reset(kGeometry);
    EXPECT_FALSE(automap_.isOpen());
}

// The second cube's grass is at x 8 to 16, the fourth's unseen wall at 24 to 32, both 8 up the
// screen; the other storeys' walls are 8 and 4 down it, at half brightness. The clip is left as
// it was.
TEST_F(CAutomapScreenTest, TheScreenShowsTheSeenWallsOverBlack) {
    givenLevel();
    open();
    render();
    EXPECT_EQ(at(0, 0), kBlack);
    EXPECT_EQ(at(18, 12), kGrass);
    EXPECT_EQ(at(34, 12), kBlack);
    EXPECT_EQ(at(28, 28), kDimWall);
    EXPECT_EQ(at(28, 24), kDimWall);
    EXPECT_EQ(two_d_map_.getClipRect(),
              (engine::SClipRect{.left = 0, .top = 0, .right = kSize - 1, .bottom = kSize - 1}));
}

// Two of the three walls seen is past half of them.
TEST_F(CAutomapScreenTest, ACompleteMapShowsEveryWall) {
    common::required(set_parts_.content.automap).completion_percent = 50;
    givenLevel();
    open();
    render();
    EXPECT_EQ(at(34, 12), kWall);
}

// Rings of 3, 2 and 1 pixels, the core three across and the player's two either side of the
// centre, the halo's past it.
TEST_F(CAutomapScreenTest, TheHeroIsADiscOnAHaloWithACore) {
    givenLevel();
    open();
    render();
    EXPECT_EQ(at(kCentre, kCentre), kCore);
    EXPECT_EQ(at(kCentre - 2, kCentre), kPlayer);
    EXPECT_EQ(at(kCentre - 3, kCentre), kHalo);
    EXPECT_EQ(at(kCentre, kCentre + 2), kHalo);
    EXPECT_EQ(at(kCentre, kCentre + 3), kBlack);
}

// Its tip 1.9 halo radii ahead, 5.7 up, which rounds into row 15.
TEST_F(CAutomapScreenTest, TheHerosPointerShowsTheWayItFaces) {
    givenLevel();
    open();
    render({.x = 0, .y = 0, .z = 1});
    EXPECT_EQ(at(kCentre, 15), kPlayer);
    EXPECT_EQ(at(kCentre, 14), kBlack);
    render();
    EXPECT_EQ(at(kCentre, 15), kBlack);
}

TEST_F(CAutomapScreenTest, APointerAtAnAngleRunsAlongIt) {
    givenLevel();
    open();
    render({.x = 1, .y = 0, .z = 1});
    EXPECT_EQ(at(24, 16), kPlayer);
}

// A halo of 5 puts the pointer's base on a row of its own.
TEST_F(CAutomapScreenTest, APointersBaseCanLieAlongARow) {
    common::required(set_parts_.content.automap_look).halo_radius = 5;
    givenLevel();
    open();
    render({.x = 0, .y = 0, .z = 1});
    EXPECT_EQ(at(kCentre, 11), kPlayer);
}

// At zoom 0.5 the view pans 16 units a second, 8 pixels, and no further than 4 past the level.
TEST_F(CAutomapScreenTest, ThePanMovesTheViewWithinTheLevel) {
    givenLevel();
    open(50);
    const auto heroAfter = [this](const SAutomapControls &controls, float seconds) {
        frame(controls, seconds);
        render();
        return heroAt();
    };
    EXPECT_EQ(heroAfter({.strafe_right = true}, 1.0F), std::pair(12, 20));
    EXPECT_EQ(heroAfter({.walk = true}, 1.0F), std::pair(12, 28));
    EXPECT_EQ(heroAfter({.strafe_left = true}, 10.0F), std::pair(28, 28));
    EXPECT_EQ(heroAfter({.backup = true}, 10.0F), std::pair(28, 12));
    EXPECT_EQ(heroAfter({.strafe_right = true}, 10.0F), std::pair(8, 12));
    EXPECT_EQ(heroAfter({.recentre = true}, 1.0F), std::pair(kCentre, kCentre));
}

// However far the pan goes in a frame, the wall keeps its length and its place beside the hero.
TEST_F(CAutomapScreenTest, TheMapSlidesAsOnePictureUnderThePan) {
    givenLevel();
    open(130);
    const auto wallFromHero = [this] {
        render();
        const auto [hero_x, hero_y] = heroAt();
        std::vector<std::pair<int, int>> wall;
        for (int y = 0; y < kSize; ++y) {
            for (int x = 0; x < kSize; ++x) {
                if (at(x, y) == kGrass) {
                    wall.emplace_back(x - hero_x, y - hero_y);
                }
            }
        }
        return wall;
    };
    const std::vector<std::pair<int, int>> wall = wallFromHero();
    EXPECT_FALSE(wall.empty());
    for (int i = 0; i < 20; ++i) {
        frame({.strafe_right = true, .walk = true}, 0.05F);
        EXPECT_EQ(wallFromHero(), wall) << i;
    }
}

// The stick's y is down the screen; the turns pan only while the strafes don't.
TEST_F(CAutomapScreenTest, TheStickPansInPlaceOfTheBindingsAndTheTurnsAfterTheStrafes) {
    givenLevel();
    open(50);
    frame({.strafe_left = true, .axes = {.move_x = 0.5F}});
    frame({.walk = true, .axes = {.move_y = 0.5F}});
    render();
    EXPECT_EQ(heroAt(), std::pair(16, 16));
    frame({.turn_right = true});
    render();
    EXPECT_EQ(heroAt(), std::pair(8, 16));
    frame({.strafe_left = true, .strafe_right = true, .turn_left = true});
    render();
    EXPECT_EQ(heroAt(), std::pair(16, 16));
}

TEST_F(CAutomapScreenTest, ARecentreHeldAsTheScreenOpensWaits) {
    givenLevel();
    frame({.map = true, .recentre = true});
    frame({.recentre = true, .strafe_right = true});
    render();
    EXPECT_EQ(heroAt(), std::pair(12, kCentre));
    frame({});
    frame({.recentre = true});
    render();
    EXPECT_EQ(heroAt(), std::pair(kCentre, kCentre));
}

// Each press shows the key or the heading back; a press held as the screen opens waits, and the
// screen opens on the heading.
TEST_F(CAutomapScreenTest, TheKeysBindingTogglesItAndTheScreenOpensOnTheHeading) {
    givenLevel();
    frame({.map = true, .legend = true});
    frame({.legend = true});
    EXPECT_FALSE(automap_.isLegendShown());
    frame({});
    frame({.legend = true});
    EXPECT_TRUE(automap_.isLegendShown());
    frame({.legend = true});
    EXPECT_TRUE(automap_.isLegendShown());
    frame({});
    frame({.legend = true});
    EXPECT_FALSE(automap_.isLegendShown());
    frame({});
    frame({.legend = true});
    frame({.map = true});
    frame({});
    open();
    EXPECT_FALSE(automap_.isLegendShown());
}

// The heading's band is a line and its padding above the map, and the help line's the margin
// without controls, so the window's middle moves down by half the difference.
TEST_F(CAutomapScreenTest, TheTextsBandsSqueezeTheMapsWindow) {
    givenFile("art\\font.act", palette());
    givenFile("art\\font.raw", engine::makeBlockFontSheet(0x100, 7, 'Z', 2, 5));
    font_.openFontFile("font.raw", 0x100, 7, 0);
    engine::SAutomapLook &look = common::required(set_parts_.content.automap_look);
    look.text.colour = 0x102030;
    givenLevel();
    open();
    two_d_map_.fillRectColor(0, 0, kSize - 1, kSize - 1, kUnderneath);
    automap_.render(
        two_d_map_,
        SAutomapView{
            .set = set_,
            .width = kSize,
            .height = kSize,
            .position = hero_,
            .forward = {.x = 0, .y = 1, .z = 0},
            .hero = nullptr,
            .actors = {},
            .party = {},
            .text = {.font = &font_, .place = "A", .complete = {}, .legend = {}, .help = {}}});
    const int top = font_.getCharHeightScaled('X', 1.0F) + (look.text.padding * 2);
    EXPECT_EQ(heroAt(), std::pair(kCentre, top + ((kSize - look.margin - top) / 2)));
    // The heading's A, in the text's colour, which is the palette's last entry.
    int heading = 0;
    for (int y = 0; y < top; ++y) {
        for (int x = 0; x < kSize; ++x) {
            heading += at(x, y) == kUnderneath ? 1 : 0;
        }
    }
    EXPECT_GT(heading, 0);
}

// It opens at the saved share, held to the manifest's, and a held key multiplies it by the rate.
TEST_F(CAutomapScreenTest, TheZoomStartsAtTheSavedShareAndFollowsTheKeys) {
    givenLevel();
    open(1000);
    EXPECT_EQ(zoom_percent_, 200);
    frame({.zoom_out = true}, 0.25F);
    EXPECT_EQ(zoom_percent_, 150);
    frame({.zoom_in = true}, 0.5F);
    EXPECT_EQ(zoom_percent_, 200);
    frame({.zoom_out = true}, 2.0F);
    EXPECT_EQ(zoom_percent_, 50);
}

// The right trigger brightens and the left dims, past the deadzone; the bindings count while
// neither is pulled. At 0 the other storeys don't draw.
TEST_F(CAutomapScreenTest, TheOtherStoreysDimAndBrighten) {
    givenLevel();
    open();
    frame({.axes = {.right_trigger = 1.0F}});
    render();
    EXPECT_EQ(at(28, 28), kWall);
    frame({.darken = true, .axes = {.left_trigger = 0.05F}});
    render();
    EXPECT_EQ(at(28, 28), kDimWall);
    frame({.axes = {.left_trigger = 1.0F}});
    render();
    EXPECT_EQ(at(28, 28), kBlack);
    EXPECT_EQ(at(28, 24), kBlack);
    EXPECT_EQ(at(18, 12), kGrass);
    frame({.brighten = true});
    render();
    EXPECT_EQ(at(28, 28), kDimWall);
}

// Once moved, the brightness is the player's and the next level keeps it.
TEST_F(CAutomapScreenTest, TheOtherStoreysBrightnessIsKeptFromLevelToLevel) {
    givenLevel();
    open();
    frame({.brighten = true});
    givenLevel();
    open();
    render();
    EXPECT_EQ(at(28, 28), kWall);
}

} // namespace
} // namespace nocturne::core
