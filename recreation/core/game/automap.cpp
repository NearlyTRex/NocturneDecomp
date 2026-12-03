#include "core/game/automap.h"

#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "common/text/textscanner.h"
#include "common/text/values.h"
#include "core/dcube/demoncube.h"
#include "core/dcube/demoncubetriangle.h"
#include "core/dtrace/demonraytrace.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <format>
#include <ranges>
#include <span>
#include <utility>

namespace nocturne::core {
namespace {

// The axis a floor's or a ceiling's normal leans furthest along.
constexpr std::uint32_t kUpAxis = 1;
// A surface whose normal leans further up or down than this is a floor or a ceiling.
constexpr float kMaxWallNormalY = 0.5F;
constexpr float kHalf = 0.5F;
constexpr std::size_t kPercent = 100;
// The geometry's name and the grid's line come before the runs.
constexpr std::size_t kHeadLines = 2;
constexpr std::size_t kRunsPerLine = 20;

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

// Whether the cube holds a wall: a triangle on its own vertices that is neither floor nor ceiling.
[[nodiscard]] bool isWall(const CDemonCube &cube) {
    const std::span<const common::CVector3f> vertices = cube.getVertices();
    return std::ranges::any_of(cube.getTriangles(), [&](const CDemonCubeTriangle &triangle) {
        return triangle.getDominantAxis() != kUpAxis &&
               std::fabs(triangle.getNormal().y) <= kMaxWallNormalY &&
               std::ranges::all_of(triangle.getVertexIndices(), [&](int index) {
                   return index >= 0 && std::cmp_less(index, vertices.size());
               });
    });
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
    settings_ = nullptr;
    if (!content_.automap) {
        return;
    }
    grid_ = raytrace_.getGridSize();
    // In the order getCubeIndex counts them.
    const std::span<const CDemonCube> cubes = raytrace_.getCubes();
    if (cubes.empty()) {
        return;
    }
    settings_ = &*content_.automap;
    seen_.assign(cubes.size(), false);
    walls_.assign(cubes.size(), false);
    for (std::size_t index = 0; index < cubes.size(); ++index) {
        if (isWall(cubes[index])) {
            walls_[index] = true;
            ++wall_count_;
        }
    }
}

// The cubes in reach are a circle across the ground, its radius counted in whole cubes of the
// grid's x, and a storey up and down.
void CAutomap::reveal(const common::CVector3f &position) {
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
                revealColumn(eye, centre, {.x = dx, .y = y_reach, .z = dz});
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
                            const common::CVector3i &offset) {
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
        if (!seen_[index] && canSee(eye, cube)) {
            see(index);
        }
    }
}

// The sight line stops short of the cube's middle, on the face turned to the eye: a cube that
// holds a wall has its middle inside the wall, so a line to the middle would always be blocked.
// Only the geometry blocks it here, not the actors the decomp's line also met.
bool CAutomap::canSee(const common::CVector3f &eye, const common::CVector3i &cube) const {
    const common::CVector3f corner = raytrace_.getBBoxMin();
    const common::CVector3f &cell = raytrace_.getCellSize();
    common::CVector3f target{.x = corner.x + ((static_cast<float>(cube.x) + kHalf) * cell.x),
                             .y = corner.y + ((static_cast<float>(cube.y) + kHalf) * cell.y),
                             .z = corner.z + ((static_cast<float>(cube.z) + kHalf) * cell.z)};
    const float dx = target.x - eye.x;
    const float dy = target.y - eye.y;
    const float dz = target.z - eye.z;
    const float length = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
    const auto pullback = static_cast<float>(settings_->cell_pullback);
    if (length > pullback) {
        const float scale = (length - pullback) / length;
        target = {.x = eye.x + (dx * scale), .y = eye.y + (dy * scale), .z = eye.z + (dz * scale)};
    }
    return !raytrace_.rayVoxelGridTest(eye, target);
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

void CAutomap::clearSeen() {
    seen_.assign(seen_.size(), false);
    seen_wall_count_ = 0;
    complete_ = false;
}

} // namespace nocturne::core
