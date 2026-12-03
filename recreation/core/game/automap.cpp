#include "core/game/automap.h"

#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "common/text/textscanner.h"
#include "common/text/values.h"
#include "core/actor/groundtype.h"
#include "core/dcube/demoncube.h"
#include "core/dcube/demoncubetriangle.h"
#include "core/dtrace/demonraytrace.h"
#include "engine/2d/2d.h"
#include "engine/font/uiscale.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <format>
#include <map>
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
constexpr float kPercentScale = 100.0F;
// The hero's pointer, in halo radii from the marker's centre: to its tip, to its base, which the
// marker covers, and half the base's width.
constexpr float kPointerTip = 1.9F;
constexpr float kPointerBase = 0.2F;
constexpr float kPointerHalfWidth = 0.75F;
// Shorter than this across the floor, the hero faces straight up or down, and has no pointer.
constexpr float kMinFacing = 1e-3F;
// A triangle's edge rising less than this has no rows of its own.
constexpr float kFlatEdge = 1e-4F;
// The level's width or depth is taken as at least this, so a level with none still has a scale.
constexpr float kMinSpan = 1.0F;
// A point is held this far off the screen at most, well inside an int and the line clipper's
// arithmetic, however far in the map is zoomed.
constexpr float kFarOffScreen = 1 << 20;
constexpr int kLastPaletteIndex = 0xff;
constexpr int kRedShift = 16;
constexpr int kGreenShift = 8;
constexpr int kChannelMask = 0xff;

// A point on the screen, between pixels.
struct SScreenPoint {
    float x = 0.0F;
    float y = 0.0F;
};

// 1 for plus, -1 for minus, 0 for both or neither.
[[nodiscard]] float getAxis(bool plus, bool minus) {
    return static_cast<float>(static_cast<int>(plus) - static_cast<int>(minus));
}

// The palette's entry closest to the 0xRRGGBB colour at the brightness, from 0 to 1.
[[nodiscard]] int matchColour(const engine::C2d &two_d, int rgb, float brightness) {
    const auto channel = [&](int shift) {
        return static_cast<int>(
            std::lround(static_cast<float>((rgb >> shift) & kChannelMask) * brightness));
    };
    return two_d.findBestPaletteMatch(channel(kRedShift), channel(kGreenShift), channel(0), 0,
                                      kLastPaletteIndex);
}

// A disc, row by row; a radius of 0 draws nothing.
void fillDisc(engine::C2d &two_d, int x, int y, int radius, const engine::SClipRect &bounds) {
    for (int row = -radius; row <= radius; ++row) {
        const auto half = static_cast<int>(
            std::lround(std::sqrt(static_cast<float>((radius * radius) - (row * row)))));
        if (half > 0) {
            two_d.clipAndDrawLine(x - half, y + row, x + half, y + row, bounds);
        }
    }
}

// A triangle, row by row: the long edge from the top corner to the bottom spans every row, and
// the short side is the top to the middle corner above the middle and the middle to the bottom
// below it. The triangle must rise more than kFlatEdge from top to bottom.
void fillTriangle(engine::C2d &two_d, std::array<SScreenPoint, 3> corners,
                  const engine::SClipRect &bounds) {
    std::ranges::sort(corners, {}, &SScreenPoint::y);
    const auto [top, middle, bottom] = corners;
    const auto first = static_cast<int>(std::ceil(top.y));
    const auto last = static_cast<int>(std::floor(bottom.y));
    for (int y = first; y <= last; ++y) {
        const auto row = static_cast<float>(y);
        const float long_x = top.x + ((bottom.x - top.x) * (row - top.y) / (bottom.y - top.y));
        float short_x = middle.x;
        if (row < middle.y) {
            short_x = top.x + ((middle.x - top.x) * (row - top.y) / (middle.y - top.y));
        } else if (bottom.y - middle.y >= kFlatEdge) {
            short_x = middle.x + ((bottom.x - middle.x) * (row - middle.y) / (bottom.y - middle.y));
        }
        const auto [left, right] = std::minmax({std::lround(long_x), std::lround(short_x)});
        two_d.clipAndDrawLine(static_cast<int>(left), y, static_cast<int>(right), y, bounds);
    }
}

// A wedge from the marker at x, y the way the hero faces, radius the marker's outermost, drawn
// before the marker so that only its point shows. Up the screen is the world's +z.
void drawPointer(engine::C2d &two_d, const common::CVector3f &forward, int x, int y, int radius,
                 const engine::SClipRect &bounds) {
    const float length = std::hypot(forward.x, forward.z);
    if (length < kMinFacing) {
        return;
    }
    const auto size = static_cast<float>(radius);
    const float across = forward.x / length * size;
    const float down = -forward.z / length * size;
    const auto centre_x = static_cast<float>(x);
    const auto centre_y = static_cast<float>(y);
    const SScreenPoint base{.x = centre_x + (across * kPointerBase),
                            .y = centre_y + (down * kPointerBase)};
    fillTriangle(
        two_d,
        {SScreenPoint{.x = centre_x + (across * kPointerTip), .y = centre_y + (down * kPointerTip)},
         SScreenPoint{.x = base.x - (down * kPointerHalfWidth),
                      .y = base.y + (across * kPointerHalfWidth)},
         SScreenPoint{.x = base.x + (down * kPointerHalfWidth),
                      .y = base.y - (across * kPointerHalfWidth)}},
        bounds);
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

// The zoom multiplies by the same share a second, so it feels even from far out to close in. The
// pad's triggers sweep the other storeys gently as they are pulled part way, and the bindings
// only count while both are released, as the pad's own codes come on past their press threshold.
void CAutomap::process(const SAutomapControls &controls, bool blocked,
                       const common::CVector3f &hero, float delta_time, int &zoom_percent) {
    if (settings_ == nullptr) {
        open_ = false;
        return;
    }
    if (blocked) {
        open_ = false;
        map_was_down_ = controls.map;
        return;
    }
    const engine::SAutomap &settings = *settings_;
    const auto zoom_min = static_cast<float>(settings.zoom_min);
    const auto zoom_max = static_cast<float>(settings.zoom_max);
    if (controls.map && !map_was_down_) {
        open_ = !open_;
        if (open_) {
            pan_x_ = hero.x;
            pan_z_ = hero.z;
            recentre_was_down_ = controls.recentre;
            zoom_ =
                std::clamp(static_cast<float>(zoom_percent) / kPercentScale, zoom_min, zoom_max);
        }
    }
    map_was_down_ = controls.map;
    if (!open_) {
        return;
    }
    pan(controls, delta_time);
    if (controls.recentre && !recentre_was_down_) {
        pan_x_ = hero.x;
        pan_z_ = hero.z;
    }
    recentre_was_down_ = controls.recentre;
    const float zoom_axis = getAxis(controls.zoom_in, controls.zoom_out);
    zoom_ = std::clamp(
        zoom_ * (1.0F + (static_cast<float>(settings.zoom_rate) * zoom_axis * delta_time)),
        zoom_min, zoom_max);
    zoom_percent = static_cast<int>(std::lround(zoom_ * kPercentScale));
    const auto deadzone = static_cast<float>(settings.trigger_deadzone);
    const auto pulled = [deadzone](float trigger) { return trigger < deadzone ? 0.0F : trigger; };
    float dim_axis = pulled(controls.axes.right_trigger) - pulled(controls.axes.left_trigger);
    if (dim_axis == 0.0F) {
        dim_axis = getAxis(controls.brighten, controls.darken);
    }
    if (dim_axis != 0.0F) {
        other_storeys_ = std::clamp(
            other_storeys_ + (dim_axis * static_cast<float>(settings.dim_rate) * delta_time), 0.0F,
            1.0F);
        other_storeys_moved_ = true;
    }
}

bool CAutomap::isOpen() const {
    return open_;
}

bool CAutomap::closeOnCancel() {
    const bool was_open = open_;
    open_ = false;
    return was_open;
}

// The window is inset by the manifest's margin, and the level's wider side fits it at zoom 1. The
// storeys the hero isn't on draw first, so the hero's draws over them; at 0 they don't draw at
// all. Up the screen is the world's +z, so the map reads with +z up.
void CAutomap::render(engine::C2d &two_d, const SAutomapView &view) const {
    if (!open_) {
        return;
    }
    const engine::SAutomap &settings = *settings_;
    const engine::SAutomapLook &look = *look_;
    const engine::SClipRect clip = two_d.getClipRect();
    const engine::SClipRect screen{
        .left = 0, .top = 0, .right = view.width - 1, .bottom = view.height - 1};
    two_d.setClipRect(screen);
    two_d.fillRectColor(screen.left, screen.top, screen.right, screen.bottom,
                        matchColour(two_d, 0, 1.0F));
    two_d.setClipRect(clip);
    const engine::SClipRect window{.left = look.margin,
                                   .top = look.margin,
                                   .right = view.width - look.margin,
                                   .bottom = view.height - look.margin};
    const int width = window.right - window.left;
    const int height = window.bottom - window.top;
    const common::CVector3f low = raytrace_.getBBoxMin();
    const common::CVector3f high = raytrace_.getBBoxMax();
    const float span = std::max({high.x - low.x, high.z - low.z, kMinSpan});
    const float scale = static_cast<float>(std::min(width, height)) / span * zoom_;
    const int centre_x = window.left + (width / 2);
    const int centre_y = window.top + (height / 2);
    const auto onScreen = [scale](float offset) {
        return static_cast<int>(std::clamp(offset * scale, -kFarOffScreen, kFarOffScreen));
    };
    const auto toScreenX = [&](float x) { return centre_x + onScreen(x - pan_x_); };
    const auto toScreenY = [&](float z) { return centre_y - onScreen(z - pan_z_); };
    std::array<int, engine::SAutomapLook::kGroundCount> bright{};
    std::array<int, engine::SAutomapLook::kGroundCount> dimmed{};
    for (std::size_t ground = 0; ground < bright.size(); ++ground) {
        bright.at(ground) = matchColour(two_d, look.ground_colours.at(ground), 1.0F);
        dimmed.at(ground) = matchColour(two_d, look.ground_colours.at(ground), other_storeys_);
    }
    const float below = view.position.y - static_cast<float>(settings.band_below);
    const float above = view.position.y + static_cast<float>(settings.band_above);
    const auto drawLines = [&](bool own_storey, const auto &colours) {
        for (const SAutomapLine &line : lines_) {
            if (!isShown(line) || (line.height >= below && line.height <= above) != own_storey) {
                continue;
            }
            two_d.setActiveRenderColor(colours.at(static_cast<std::size_t>(line.ground)));
            two_d.clipAndDrawLine(toScreenX(line.x1), toScreenY(line.z1), toScreenX(line.x2),
                                  toScreenY(line.z2), window);
        }
    };
    if (other_storeys_ > 0.0F) {
        drawLines(false, dimmed);
    }
    drawLines(true, bright);
    const int ui = engine::getUiScale(view.height);
    const int hero_x = toScreenX(view.position.x);
    const int hero_y = toScreenY(view.position.z);
    const int player = matchColour(two_d, look.player_colour, 1.0F);
    two_d.setActiveRenderColor(player);
    drawPointer(two_d, view.forward, hero_x, hero_y, look.halo_radius * ui, window);
    two_d.setActiveRenderColor(matchColour(two_d, look.halo_colour, 1.0F));
    fillDisc(two_d, hero_x, hero_y, look.halo_radius * ui, window);
    two_d.setActiveRenderColor(player);
    fillDisc(two_d, hero_x, hero_y, look.player_radius * ui, window);
    two_d.setActiveRenderColor(matchColour(two_d, look.core_colour, 1.0F));
    fillDisc(two_d, hero_x, hero_y, look.core_radius * ui, window);
}

// A pad's stick reads past its deadzone already, so a gentle push pans slowly; the bindings only
// count while it is centred, as its own codes come on past their threshold. A pan crosses the
// same share of the screen whatever the zoom.
void CAutomap::pan(const SAutomapControls &controls, float delta_time) {
    float across = controls.axes.move_x;
    if (across == 0.0F) {
        across = getAxis(controls.strafe_right, controls.strafe_left);
    }
    if (across == 0.0F) {
        across = getAxis(controls.turn_right, controls.turn_left);
    }
    float up = -controls.axes.move_y;
    if (up == 0.0F) {
        up = getAxis(controls.walk, controls.backup);
    }
    if (across == 0.0F && up == 0.0F) {
        return;
    }
    const engine::SAutomap &settings = *settings_;
    const float rate = static_cast<float>(settings.pan_rate) * delta_time / zoom_;
    const auto margin = static_cast<float>(settings.pan_margin);
    const common::CVector3f low = raytrace_.getBBoxMin();
    const common::CVector3f high = raytrace_.getBBoxMax();
    pan_x_ = std::clamp(pan_x_ + (across * rate), low.x - margin, high.x + margin);
    pan_z_ = std::clamp(pan_z_ + (up * rate), low.z - margin, high.z + margin);
}

bool CAutomap::isShown(const SAutomapLine &line) const {
    return complete_ || seen_[line.cube];
}

} // namespace nocturne::core
