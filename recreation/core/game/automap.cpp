#include "core/game/automap.h"

#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "common/text/textscanner.h"
#include "common/text/values.h"
#include "core/actor/actorset.h"
#include "core/actor/groundtype.h"
#include "core/dcube/demoncube.h"
#include "core/dcube/demoncubetriangle.h"
#include "core/dtrace/demonraytrace.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <format>
#include <map>
#include <optional>
#include <ranges>
#include <set>
#include <span>
#include <utility>

namespace nocturne::core {
namespace {

// The axis a floor's or a ceiling's normal leans furthest along.
constexpr std::uint32_t kUpAxis = 1;
// A surface whose normal leans further up or down than this is a floor or a ceiling.
constexpr float kMaxWallNormalY = 0.5F;
constexpr float kHalf = 0.5F;
// The lines' ends are welded to this, so that neighbouring triangles' edges, which don't agree to
// the last bit, are one; a whole unit would weld away the geometry's own detail.
constexpr float kWeld = 0.5F;
// A ground type past it, which a file may hold, draws as the ordinary wall.
constexpr EGroundType kLastGroundType = EGroundType::kGravel;
constexpr std::size_t kPercent = 100;
// The geometry's name and the grid's line come before the runs.
constexpr std::size_t kHeadLines = 2;
constexpr std::size_t kRunsPerLine = 20;

// The point the distance short of the target on the line from the eye; none when the target is
// no further than that.
[[nodiscard]] std::optional<common::CVector3f>
pullBack(const common::CVector3f &eye, const common::CVector3f &target, float distance) {
    const float dx = target.x - eye.x;
    const float dy = target.y - eye.y;
    const float dz = target.z - eye.z;
    const float length = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
    if (length <= distance) {
        return std::nullopt;
    }
    const float scale = (length - distance) / length;
    return common::CVector3f{
        .x = eye.x + (dx * scale), .y = eye.y + (dy * scale), .z = eye.z + (dz * scale)};
}

// The grid's size and whether the map is complete, as the block's second line gives them.
struct SGridLine {
    common::CVector3i grid;
    bool complete = false;
};

[[nodiscard]] std::optional<SGridLine> parseGridLine(std::string_view line) {
    const std::vector<std::string_view> values = common::splitValues(line);
    std::array<int, 4> numbers{};
    for (std::size_t i = 0; i < numbers.size(); ++i) {
        const std::optional<int> number = common::parseNumber<int>(common::getValue(values, i));
        if (!number) {
            return std::nullopt;
        }
        numbers.at(i) = *number;
    }
    return SGridLine{.grid = {.x = numbers[0], .y = numbers[1], .z = numbers[2]},
                     .complete = numbers[3] != 0};
}

// A wall's triangle: on its cube's own vertices, and neither floor nor ceiling.
[[nodiscard]] bool isWall(const CDemonCubeTriangle &triangle, std::size_t vertex_count) {
    return triangle.getDominantAxis() != kUpAxis &&
           std::fabs(triangle.getNormal().y) <= kMaxWallNormalY &&
           std::ranges::all_of(triangle.getVertexIndices(), [&](int index) {
               return index >= 0 && std::cmp_less(index, vertex_count);
           });
}

[[nodiscard]] long weld(float value) {
    return std::lround(value / kWeld);
}

[[nodiscard]] EGroundType toGroundType(std::uint8_t value) {
    return value <= std::to_underlying(kLastGroundType) ? static_cast<EGroundType>(value)
                                                        : EGroundType::kDefault;
}

// The walls' lines as they are found, each edge's by its welded ends, in order, and height; and
// the triangles already drawn, by their welded corners, as a triangle crossing cubes is in each.
struct SLineBuilder {
    std::vector<SAutomapLine> lines;
    std::map<std::array<long, 5>, std::size_t> line_by_edge;
    std::set<std::array<std::array<long, 3>, 3>> triangles;
};

// An edge upright, which is a point from above, draws nothing.
void addEdge(SLineBuilder &builder, const common::CVector3f &a, const common::CVector3f &b,
             std::size_t cube, EGroundType ground) {
    std::array<long, 2> first{weld(a.x), weld(a.z)};
    std::array<long, 2> second{weld(b.x), weld(b.z)};
    if (first == second) {
        return;
    }
    if (second < first) {
        std::swap(first, second);
    }
    const float height = (a.y + b.y) * kHalf;
    const auto [found, added] = builder.line_by_edge.try_emplace(
        {first[0], first[1], second[0], second[1], weld(height)}, builder.lines.size());
    if (!added) {
        builder.lines[found->second].outline = false;
        return;
    }
    builder.lines.push_back({.x1 = static_cast<float>(first[0]) * kWeld,
                             .z1 = static_cast<float>(first[1]) * kWeld,
                             .x2 = static_cast<float>(second[0]) * kWeld,
                             .z2 = static_cast<float>(second[1]) * kWeld,
                             .height = height,
                             .cube = cube,
                             .ground = ground,
                             .outline = true});
}

// The wall triangle's edges, unless the same triangle was drawn from another cube.
void addWall(SLineBuilder &builder, std::span<const common::CVector3f> vertices,
             const CDemonCubeTriangle &triangle, std::size_t cube, EGroundType ground) {
    const std::array<int, 3> &indices = triangle.getVertexIndices();
    const std::array<common::CVector3f, 3> corners{vertices[static_cast<std::size_t>(indices[0])],
                                                   vertices[static_cast<std::size_t>(indices[1])],
                                                   vertices[static_cast<std::size_t>(indices[2])]};
    std::array<std::array<long, 3>, 3> welded{};
    for (std::size_t i = 0; i < corners.size(); ++i) {
        welded.at(i) = {weld(corners.at(i).x), weld(corners.at(i).y), weld(corners.at(i).z)};
    }
    std::ranges::sort(welded);
    if (!builder.triangles.insert(welded).second) {
        return;
    }
    for (std::size_t i = 0; i < corners.size(); ++i) {
        addEdge(builder, corners.at(i), corners.at((i + 1) % corners.size()), cube, ground);
    }
}

[[nodiscard]] std::string formatRuns(std::span<const std::size_t> runs) {
    std::string line;
    for (const std::size_t run : runs) {
        line += line.empty() ? std::format("{}", run) : std::format(" {}", run);
    }
    return line;
}

} // namespace

CAutomap::CAutomap(const CDemonRaytrace &raytrace, const engine::SGameContent &content)
    : raytrace_(raytrace), content_(content) {}

void CAutomap::reset(std::string_view geometry_filename) {
    geometry_filename_ = geometry_filename;
    seen_.clear();
    walls_.clear();
    wall_count_ = 0;
    clearSeen();
    lines_.clear();
    settings_ = nullptr;
    look_ = nullptr;
    open_ = false;
    if (!content_.automap || !content_.automap_look) {
        return;
    }
    grid_ = raytrace_.getGridSize();
    // In the order getCubeIndex counts them.
    const std::span<const CDemonCube> cubes = raytrace_.getCubes();
    if (cubes.empty()) {
        return;
    }
    settings_ = &*content_.automap;
    look_ = &*content_.automap_look;
    if (!other_storeys_moved_) {
        other_storeys_ = static_cast<float>(settings_->other_storeys);
    }
    seen_.assign(cubes.size(), false);
    walls_.assign(cubes.size(), false);
    SLineBuilder builder;
    for (std::size_t index = 0; index < cubes.size(); ++index) {
        const CDemonCube &cube = cubes[index];
        const std::span<const common::CVector3f> vertices = cube.getVertices();
        const std::span<const CDemonCubeTriangle> triangles = cube.getTriangles();
        // One for each triangle, as the cube loads them.
        const std::span<const std::uint8_t> grounds = cube.getGroundTypes();
        for (std::size_t triangle = 0; triangle < triangles.size(); ++triangle) {
            if (isWall(triangles[triangle], vertices.size())) {
                walls_[index] = true;
                addWall(builder, vertices, triangles[triangle], index,
                        toGroundType(grounds[triangle]));
            }
        }
        if (walls_[index]) {
            ++wall_count_;
        }
    }
    lines_ = std::move(builder.lines);
}

std::span<const SAutomapLine> CAutomap::getLines() const {
    return lines_;
}

// The cubes in reach are a circle across the ground, its radius counted in whole cubes of the
// grid's x, and a storey up and down.
void CAutomap::reveal(const common::CVector3f &position, IActorSet &set) {
    if (settings_ == nullptr) {
        return;
    }
    const engine::SAutomap &settings = *settings_;
    const common::CVector3f &cell = raytrace_.getCellSize();
    const auto radius = static_cast<float>(settings.reveal_radius);
    const auto storey = static_cast<float>(settings.band_below + settings.band_above);
    const int x_reach = static_cast<int>(radius / cell.x) + 1;
    const int y_reach = static_cast<int>(storey / cell.y) + 1;
    const int z_reach = static_cast<int>(radius / cell.z) + 1;
    const common::CVector3i centre = raytrace_.worldPositionToGridCoords(position);
    // From above the feet: a sight line from the floor the hero stands on would meet it at once.
    const common::CVector3f eye{.x = position.x,
                                .y = position.y + static_cast<float>(settings.eye_height),
                                .z = position.z};
    for (int dx = -x_reach; dx <= x_reach; ++dx) {
        for (int dz = -z_reach; dz <= z_reach; ++dz) {
            if ((dx * dx) + (dz * dz) <= x_reach * x_reach) {
                revealColumn(eye, centre, {.x = dx, .y = y_reach, .z = dz}, set);
            }
        }
    }
}

std::optional<SSaveBlock> CAutomap::save() const {
    if (seen_.empty()) {
        return std::nullopt;
    }
    SSaveBlock block{.label = std::string(kSaveLabel),
                     .lines = {geometry_filename_, std::format("{},{},{},{}", grid_.x, grid_.y,
                                                               grid_.z, complete_ ? 1 : 0)}};
    std::vector<std::size_t> runs;
    bool seen = false;
    for (std::size_t index = 0; index < seen_.size(); seen = !seen) {
        const std::size_t start = index;
        while (index < seen_.size() && seen_[index] == seen) {
            ++index;
        }
        runs.push_back(index - start);
    }
    const std::span<const std::size_t> all(runs);
    for (std::size_t first = 0; first < all.size(); first += kRunsPerLine) {
        block.lines.push_back(
            formatRuns(all.subspan(first, std::min(kRunsPerLine, all.size() - first))));
    }
    return block;
}

void CAutomap::load(std::span<const SSaveBlock> blocks) {
    clearSeen();
    if (seen_.empty()) {
        return;
    }
    const auto block = std::ranges::find(blocks, kSaveLabel, &SSaveBlock::label);
    if (block == blocks.end() || block->lines.size() < kHeadLines ||
        !common::equalsIgnoringAsciiCase(common::trimSpaces(block->lines[0]), geometry_filename_)) {
        return;
    }
    const std::optional<SGridLine> grid = parseGridLine(block->lines[1]);
    if (!grid || grid->grid.x != grid_.x || grid->grid.y != grid_.y || grid->grid.z != grid_.z) {
        return;
    }
    if (!loadRuns(std::span(block->lines).subspan(kHeadLines))) {
        clearSeen();
        return;
    }
    complete_ = complete_ || grid->complete;
}

std::size_t CAutomap::getCubeIndex(const common::CVector3i &cube) const {
    return (static_cast<std::size_t>(cube.x) * static_cast<std::size_t>(grid_.y) *
            static_cast<std::size_t>(grid_.z)) +
           (static_cast<std::size_t>(cube.y) * static_cast<std::size_t>(grid_.z)) +
           static_cast<std::size_t>(cube.z);
}

void CAutomap::see(std::size_t index) {
    seen_[index] = true;
    if (!walls_[index]) {
        return;
    }
    ++seen_wall_count_;
    const auto share = static_cast<std::size_t>(settings_->completion_percent);
    if (seen_wall_count_ * kPercent >= wall_count_ * share) {
        complete_ = true;
    }
}

// The column of cubes offset.x and offset.z from the centre's, offset.y up and down from it.
void CAutomap::revealColumn(const common::CVector3f &eye, const common::CVector3i &centre,
                            const common::CVector3i &offset, IActorSet &set) {
    const std::int64_t x = static_cast<std::int64_t>(centre.x) + offset.x;
    const std::int64_t z = static_cast<std::int64_t>(centre.z) + offset.z;
    if (x < 0 || x >= grid_.x || z < 0 || z >= grid_.z) {
        return;
    }
    const std::int64_t first = std::max<std::int64_t>(0, std::int64_t{centre.y} - offset.y);
    const std::int64_t last =
        std::min<std::int64_t>(grid_.y - 1, std::int64_t{centre.y} + offset.y);
    for (std::int64_t y = first; y <= last; ++y) {
        const common::CVector3i cube{
            .x = static_cast<int>(x), .y = static_cast<int>(y), .z = static_cast<int>(z)};
        const std::size_t index = getCubeIndex(cube);
        if (!seen_[index] && canSee(eye, cube, set)) {
            see(index);
        }
    }
}

// The sight line stops short of the cube's middle, on the face turned to the eye: a cube that
// holds a wall has its middle inside the wall, so a line to the middle would always be blocked.
// An actor blocks it too, as a closed door is one; an enemy in the way moves on.
bool CAutomap::canSee(const common::CVector3f &eye, const common::CVector3i &cube,
                      IActorSet &set) const {
    const common::CVector3f corner = raytrace_.getBBoxMin();
    const common::CVector3f &cell = raytrace_.getCellSize();
    const common::CVector3f middle{.x = corner.x + ((static_cast<float>(cube.x) + kHalf) * cell.x),
                                   .y = corner.y + ((static_cast<float>(cube.y) + kHalf) * cell.y),
                                   .z = corner.z + ((static_cast<float>(cube.z) + kHalf) * cell.z)};
    const auto pullback = static_cast<float>(settings_->cell_pullback);
    return !set.testLineOcclusion(eye, pullBack(eye, middle, pullback).value_or(middle));
}

// Complete, the map shows even what lies outside the grid.
bool CAutomap::isSeen(const common::CVector3f &position) const {
    if (complete_) {
        return true;
    }
    const common::CVector3i cube = raytrace_.worldPositionToGridCoords(position);
    if (cube.x < 0 || cube.x >= grid_.x || cube.y < 0 || cube.y >= grid_.y || cube.z < 0 ||
        cube.z >= grid_.z) {
        return false;
    }
    return seen_[getCubeIndex(cube)];
}

// The sight line ends at the character's chest, short of it by the manifest's pullback, clear
// of its own box. A character closer than that stands over the hero, and is seen.
bool CAutomap::isInSight(const common::CVector3f &eye, const common::CVector3f &feet,
                         IActorSet &set) const {
    const common::CVector3f chest{
        .x = feet.x, .y = feet.y + static_cast<float>(settings_->sight_height), .z = feet.z};
    const std::optional<common::CVector3f> end =
        pullBack(eye, chest, static_cast<float>(settings_->sight_pullback));
    return !end || !set.testLineOcclusion(eye, *end);
}

bool CAutomap::loadRuns(std::span<const std::string> lines) {
    std::size_t index = 0;
    bool seen = false;
    for (const std::string &line : lines) {
        common::CTextScanner scanner(line);
        while (const std::optional<int> run = scanner.scanInteger()) {
            if (*run < 0) {
                return false;
            }
            const std::size_t end = std::min(seen_.size(), index + static_cast<std::size_t>(*run));
            for (; seen && index < end; ++index) {
                see(index);
            }
            index = end;
            seen = !seen;
        }
        scanner.skipWhitespace();
        if (!scanner.atEnd()) {
            return false;
        }
    }
    return true;
}

// A complete map shows the whole level, so it reads 100 however much was seen.
int CAutomap::getExploredPercent() const {
    if (complete_) {
        return static_cast<int>(kPercent);
    }
    if (wall_count_ == 0) {
        return 0;
    }
    return static_cast<int>(seen_wall_count_ * kPercent / wall_count_);
}

std::span<const engine::SAutomapLegendItem> CAutomap::getLegend() const {
    if (look_ == nullptr) {
        return {};
    }
    return look_->legend;
}

void CAutomap::clearSeen() {
    seen_.assign(seen_.size(), false);
    seen_wall_count_ = 0;
    complete_ = false;
}

bool CAutomap::isShown(const SAutomapLine &line) const {
    return complete_ || seen_[line.cube];
}

} // namespace nocturne::core
