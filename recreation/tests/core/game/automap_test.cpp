#include "common/math/vector3f.h"
#include "core/actor/collisiontype.h"
#include "core/actor/groundtype.h"
#include "core/game/automap.h"
#include "core/game/saveblocks.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/testactor.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;

// The grid's cubes are 8 by 16 by 24, from the origin.
constexpr std::string_view kGeometry = "set.geo";

// A cube holding one triangle over the vertices, of the normal, distance and axis.
SGeoCube cubeWith(std::vector<common::CVector3f> vertices, const common::CVector3f &normal,
                  float plane_distance, std::uint32_t dominant_axis,
                  std::array<std::int32_t, 3> indices = {0, 1, 2}) {
    SGeoCube cube;
    cube.vertex_count = static_cast<std::int32_t>(vertices.size());
    cube.vertices = std::move(vertices);
    cube.triangle_count = 1;
    cube.triangles = {{.indices = indices,
                       .normal = normal,
                       .plane_distance = plane_distance,
                       .dominant_axis = dominant_axis,
                       .ground_type = 0}};
    return cube;
}

// A wall across the grid at x = 18, which a sight line going +x meets from behind.
SGeoCube wallCube() {
    return cubeWith(
        {{.x = 18, .y = 0, .z = 0}, {.x = 18, .y = 32, .z = 0}, {.x = 18, .y = 0, .z = 48}},
        {.x = 1, .y = 0, .z = 0}, -18.0F, 0);
}

// A triangle in the cube's far corner, out of every sight line's way.
SGeoCube cornerCube(const common::CVector3f &normal, std::uint32_t dominant_axis,
                    std::array<std::int32_t, 3> indices = {0, 1, 2}) {
    return cubeWith(
        {{.x = 16, .y = 1, .z = 22}, {.x = 17, .y = 1, .z = 22}, {.x = 16, .y = 1, .z = 23}},
        normal, -1.0F, dominant_axis, indices);
}

// The automap over grids of the fixture's set, Nocturne's values but for the reach and the
// completion, which take every wall.
class CAutomapTest : public CSetFileFixture {
protected:
    CAutomapTest() {
        set_parts_.content.automap = settings(8.0);
        set_parts_.content.automap_look = engine::SAutomapLook{};
    }

    static engine::SAutomap settings(double reveal_radius) {
        return {.reveal_radius = reveal_radius,
                .eye_height = 5.0,
                .cell_pullback = 5.5,
                .band_below = 2.0,
                .band_above = 11.0,
                .completion_percent = 100};
    }

    void givenGrid(const common::CVector3i &grid, const std::vector<SGeoCube> &cubes) {
        givenFile("data\\set.geo", geoFile(4, grid, cubes,
                                           {.x = 8.0F * static_cast<float>(grid.x),
                                            .y = 16.0F * static_cast<float>(grid.y),
                                            .z = 24.0F * static_cast<float>(grid.z)}));
        ASSERT_TRUE(set_parts_.raytrace.loadAndSyncWithGeoFile(kGeometry));
        automap_.reset(kGeometry);
    }

    // Four cubes along x, the third holding the wall when asked.
    void givenRow(bool wall) {
        givenGrid({.x = 4, .y = 1, .z = 1}, {{}, {}, wall ? wallCube() : SGeoCube{}, {}});
    }

    void revealFrom(float x, float y = 2.0F, float z = 12.0F) {
        automap_.reveal({.x = x, .y = y, .z = z}, set_);
    }

    // The block's lines; none without one.
    [[nodiscard]] std::vector<std::string> saved() const {
        const std::optional<SSaveBlock> block = automap_.save();
        return block ? block->lines : std::vector<std::string>{};
    }

    void loadLines(std::vector<std::string> lines) {
        automap_.load(std::vector{SSaveBlock{.label = "Automap", .lines = std::move(lines)}});
    }

    CAutomap &automap_ = set_parts_.automap;
};

TEST_F(CAutomapTest, AGameWithoutTheTableHasNoMap) {
    set_parts_.content.automap.reset();
    givenRow(true);
    revealFrom(4.0F);
    EXPECT_EQ(automap_.save(), std::nullopt);
    EXPECT_TRUE(automap_.getLines().empty());
    EXPECT_TRUE(automap_.getLegend().empty());
}

// The merge drops such a game's automap; a map made from one anyway has nothing to draw with.
TEST_F(CAutomapTest, AGameWithoutTheLookHasNoMap) {
    set_parts_.content.automap_look.reset();
    givenRow(true);
    revealFrom(4.0F);
    EXPECT_EQ(automap_.save(), std::nullopt);
    EXPECT_TRUE(automap_.getLines().empty());
}

TEST_F(CAutomapTest, TheMarkerKeyIsTheLooks) {
    givenRow(true);
    EXPECT_THAT(automap_.getLegend(), ::testing::ElementsAreArray(engine::SAutomapLook{}.legend));
}

// Two walls of four seen, then all of them, which completes the map; a level without walls has
// nothing to explore.
TEST_F(CAutomapTest, TheExploredShareIsOfTheWallsSeen) {
    set_parts_.content.automap = settings(0.0);
    const SGeoCube wall = cornerCube({.x = 1, .y = 0, .z = 0}, 0);
    givenGrid({.x = 4, .y = 1, .z = 1}, {wall, wall, wall, wall});
    EXPECT_EQ(automap_.getExploredPercent(), 0);
    revealFrom(28.0F);
    EXPECT_EQ(automap_.getExploredPercent(), 50);
    revealFrom(4.0F);
    EXPECT_EQ(automap_.getExploredPercent(), 100);
    givenRow(false);
    revealFrom(4.0F);
    EXPECT_EQ(automap_.getExploredPercent(), 0);
}

// The map shows every wall once complete, so its share reads all of them.
TEST_F(CAutomapTest, ACompleteMapIsAllExplored) {
    engine::SAutomap half = settings(0.0);
    half.completion_percent = 50;
    set_parts_.content.automap = half;
    const SGeoCube wall = cornerCube({.x = 1, .y = 0, .z = 0}, 0);
    givenGrid({.x = 4, .y = 1, .z = 1}, {wall, wall, wall, wall});
    revealFrom(28.0F);
    EXPECT_EQ(automap_.getExploredPercent(), 100);
}

TEST_F(CAutomapTest, NoGridIsNoMap) {
    automap_.reset(kGeometry);
    revealFrom(4.0F);
    loadLines({"set.geo", "0,0,0,0"});
    EXPECT_EQ(automap_.save(), std::nullopt);
}

TEST_F(CAutomapTest, ANewGridStartsUnseen) {
    givenRow(false);
    EXPECT_EQ(automap_.save(),
              (SSaveBlock{.label = "Automap", .lines = {"set.geo", "4,1,1,0", "4"}}));
}

// 8 units reach two cubes along x: the last is too far.
TEST_F(CAutomapTest, TheCubesWithinReachAreSeen) {
    givenRow(false);
    revealFrom(4.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "0 3 1"));
}

// The far cube's sight line crosses the wall; the third's stops short of its middle, before it.
TEST_F(CAutomapTest, AWallHidesWhatIsBehindIt) {
    set_parts_.content.automap = settings(24.0);
    givenRow(true);
    revealFrom(4.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,1", "0 3 1"));
    // From the far side the line meets the wall's front, which doesn't hide.
    revealFrom(28.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,1", "0 4"));
}

// A shut door across x = 14 hides the cubes past it; the second's sight line stops before it.
TEST_F(CAutomapTest, AnActorHidesWhatIsBehindIt) {
    set_parts_.content.automap = settings(24.0);
    givenRow(false);
    CTestActor door(kTestBaseType);
    door.collision_type = ECollisionType::kMesh;
    door.bounds = {.min = {.x = -0.25F, .y = 0, .z = -12}, .max = {.x = 0.25F, .y = 16, .z = 12}};
    door.setLocation({.position = {.x = 14, .y = 0, .z = 12}});
    door.updateOrientationMatrix();
    set_.setActors({&door});
    set_.buildCollidableActorList();
    revealFrom(4.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "0 2 2"));
}

// A storey of 13 reaches one 16-high cube up and down.
TEST_F(CAutomapTest, TheCubesAStoreyAboveAndBelowAreSeen) {
    givenGrid({.x = 1, .y = 4, .z = 1}, {{}, {}, {}, {}});
    revealFrom(4.0F, 18.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "1,4,1,0", "0 3 1"));
}

TEST_F(CAutomapTest, AHeroOutsideTheGridSeesNothingOfIt) {
    givenRow(false);
    revealFrom(-100.0F);
    revealFrom(400.0F);
    revealFrom(4.0F, 2.0F, -100.0F);
    revealFrom(4.0F, 2.0F, 400.0F);
    revealFrom(4.0F, 400.0F);
    revealFrom(4.0F, -400.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "4"));
}

// Only a wall counts: a floor, a surface too steep, or a triangle off the cube's vertices doesn't.
TEST_F(CAutomapTest, TheMapIsCompleteOnceItsWallsAreSeen) {
    set_parts_.content.automap = settings(24.0);
    givenRow(false);
    revealFrom(4.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "0 4"));
    givenGrid({.x = 4, .y = 1, .z = 1}, {cornerCube({.x = 0, .y = 1, .z = 0}, 1),
                                         cornerCube({.x = 0.6F, .y = 0.8F, .z = 0}, 0),
                                         cornerCube({.x = 1, .y = 0, .z = 0}, 0, {0, 1, 3}),
                                         cornerCube({.x = 1, .y = 0, .z = 0}, 0, {-1, 1, 2})});
    revealFrom(4.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "0 4"));
    givenGrid({.x = 4, .y = 1, .z = 1}, {{}, cornerCube({.x = 1, .y = 0, .z = 0}, 2), {}, {}});
    revealFrom(28.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,1", "0 4"));
}

TEST_F(CAutomapTest, TheMapIsCompleteAtTheManifestsShare) {
    engine::SAutomap half = settings(0.0);
    half.completion_percent = 50;
    set_parts_.content.automap = half;
    const SGeoCube wall = cornerCube({.x = 1, .y = 0, .z = 0}, 0);
    givenGrid({.x = 4, .y = 1, .z = 1}, {wall, wall, wall, wall});
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "4"));
    // Two walls of four.
    revealFrom(28.0F);
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,1", "2 2"));
}

TEST_F(CAutomapTest, WhatWasSeenComesBackFromItsBlock) {
    set_parts_.content.automap = settings(24.0);
    givenRow(true);
    revealFrom(4.0F);
    const std::optional<SSaveBlock> block = automap_.save();
    ASSERT_TRUE(block.has_value());
    automap_.reset(kGeometry);
    automap_.load(std::vector{SSaveBlock{.label = "Other", .lines = {}}, *block});
    EXPECT_EQ(automap_.save(), block);
}

// Twenty runs to a line, the last line what is left.
TEST_F(CAutomapTest, TheRunsAreWrittenTwentyToALine) {
    givenGrid({.x = 25, .y = 1, .z = 1}, std::vector<SGeoCube>(25));
    loadLines({"set.geo", "25,1,1,0", "1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1", "1 1 1 1 1"});
    EXPECT_THAT(saved(), ElementsAre("set.geo", "25,1,1,0",
                                     "1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1", "1 1 1 1 1"));
}

// As the decomp wrote them: a space after each run, and an empty line after a full one.
TEST_F(CAutomapTest, TheDecompsRunsAreRead) {
    givenRow(false);
    loadLines({"SET.GEO ", "4,1,1,0", "0 2 ", "", "2 "});
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "0 2 2"));
}

TEST_F(CAutomapTest, RunsPastTheGridStopAtItsEnd) {
    givenRow(false);
    loadLines({"set.geo", "4,1,1,0", "1 100 3"});
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "1 3"));
}

TEST_F(CAutomapTest, TheBlocksCompleteFlagIsKept) {
    givenRow(true);
    loadLines({"set.geo", "4,1,1,2", "4"});
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,1", "4"));
    loadLines({"set.geo", "4,1,1,0", "2 1 1"});
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,1", "2 1 1"));
}

// Another level's block, a damaged one, or none leaves the level unseen, whatever was seen.
TEST_F(CAutomapTest, AnythingButThisGridsBlockLeavesNothingSeen) {
    givenRow(true);
    for (const std::vector<std::string> &lines : std::vector<std::vector<std::string>>{
             {"set.geo"},
             {"other.geo", "4,1,1,1", "0 4"},
             {"set.geo", "5,1,1,1", "0 4"},
             {"set.geo", "4,2,1,1", "0 4"},
             {"set.geo", "4,1,2,1", "0 4"},
             {"set.geo", "4,1,1", "0 4"},
             {"set.geo", "4,1,x,1", "0 4"},
             {"set.geo", "4,1,1,1", "0 -4"},
             {"set.geo", "4,1,1,1", "0 4 x"},
         }) {
        loadLines({"set.geo", "4,1,1,0", "0 4"});
        loadLines(lines);
        EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "4")) << lines.size();
    }
    loadLines({"set.geo", "4,1,1,0", "0 4"});
    automap_.load({});
    EXPECT_THAT(saved(), ElementsAre("set.geo", "4,1,1,0", "4"));
}

// A wall's edges from above, at their own heights; its upright edge is a point and draws nothing.
// The top and bottom edges over the same ground are each a line, so each storey keeps its own.
TEST_F(CAutomapTest, AWallsEdgesAreItsLinesAtTheirHeights) {
    givenGrid({.x = 1, .y = 1, .z = 1}, {wallCube()});
    const auto along = [](float height) {
        return SAutomapLine{.x1 = 18.0F,
                            .z1 = 0.0F,
                            .x2 = 18.0F,
                            .z2 = 48.0F,
                            .height = height,
                            .cube = 0,
                            .ground = EGroundType::kDefault,
                            .outline = true};
    };
    EXPECT_THAT(automap_.getLines(), ElementsAre(along(16.0F), along(0.0F)));
}

// A quad's diagonal is the edge both its triangles have: mesh, where the rest is its outline.
// The ends are welded to half a unit, so ends a hair apart meet.
TEST_F(CAutomapTest, AnEdgeTwoWallsHaveIsMeshNotOutline) {
    SGeoCube quad;
    quad.vertex_count = 5;
    quad.vertices = {{.x = 0, .y = 0, .z = 0},
                     {.x = 8, .y = 0, .z = 0},
                     {.x = 8, .y = 16, .z = 0},
                     {.x = 0, .y = 16, .z = 0},
                     {.x = 8.1F, .y = 16, .z = 0}};
    quad.triangle_count = 2;
    const SGeoTriangle half{.normal = {.x = 0, .y = 0, .z = 1}, .dominant_axis = 2};
    quad.triangles = {half, half};
    quad.triangles[0].indices = {0, 1, 2};
    quad.triangles[1].indices = {0, 4, 3};
    givenGrid({.x = 1, .y = 1, .z = 1}, {quad});
    std::vector<std::pair<float, bool>> lines;
    for (const SAutomapLine &line : automap_.getLines()) {
        lines.emplace_back(line.height, line.outline);
    }
    EXPECT_THAT(lines,
                ElementsAre(std::pair{0.0F, true}, std::pair{8.0F, false}, std::pair{16.0F, true}));
}

// A triangle crossing cubes is in each, and draws once, from the first, its edges still outline.
TEST_F(CAutomapTest, ATriangleInTwoCubesDrawsOnce) {
    givenGrid({.x = 2, .y = 1, .z = 1}, {wallCube(), wallCube()});
    ASSERT_EQ(automap_.getLines().size(), 2U);
    for (const SAutomapLine &line : automap_.getLines()) {
        EXPECT_EQ(line.cube, 0U);
        EXPECT_TRUE(line.outline);
    }
}

// A line is of its wall's ground; one past the last a file holds draws as the ordinary wall. A
// floor draws no line.
TEST_F(CAutomapTest, ALineIsOfItsWallsGround) {
    SGeoCube wood = wallCube();
    wood.triangles[0].ground_type = std::to_underlying(EGroundType::kWood);
    SGeoCube unknown = wallCube();
    unknown.vertices[1].y = 64.0F;
    unknown.triangles[0].ground_type = 200;
    givenGrid({.x = 3, .y = 1, .z = 1}, {wood, unknown, cornerCube({.x = 0, .y = 1, .z = 0}, 1)});
    using SCubeGround = std::pair<std::size_t, EGroundType>;
    std::vector<SCubeGround> grounds;
    for (const SAutomapLine &line : automap_.getLines()) {
        grounds.emplace_back(line.cube, line.ground);
    }
    EXPECT_THAT(grounds,
                ElementsAre(SCubeGround{0, EGroundType::kWood}, SCubeGround{0, EGroundType::kWood},
                            SCubeGround{1, EGroundType::kDefault}));
}

} // namespace
} // namespace nocturne::core
