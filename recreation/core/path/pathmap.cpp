#include "core/path/pathmap.h"

#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dtrace/voxelgeometry.h"
#include "core/path/path.h"
#include "core/vecdir/vecdir.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <utility>

namespace nocturne::core {
namespace {

// The voxel a map is centred on until it first is.
constexpr int kNeverCentred = std::numeric_limits<int>::max();
// The height no column's ground was read for.
constexpr int kNoHeightTag = 0x7f7f7f7f;
// A column off the grid.
constexpr int kOffGrid = -9999;
// How far over the height asked a column's ground is read from.
constexpr int kHeightProbeLift = 5;
// Where no way has been asked from.
constexpr float kNoDestination = 1e30F;
// The update time's mask, and the time it runs over at.
constexpr int kUpdateTimeMask = 0x3fff;
constexpr int kUpdatePeriod = 0x4000;
// How near, on each axis, the place may stay to where the last way was asked from.
constexpr float kNearLastDestination = 4.0F;
// The most voxels the destination may be from the map's place along x or z.
constexpr std::int64_t kFarthestOnMap = 49;
// The climbs tried, from the first to the one past the last.
constexpr int kFirstClimb = 1;
constexpr int kPastLastClimb = 4;
// The most the middle's ground may be off the map's voxel for a searched way to be taken.
constexpr int kMostMiddleOffset = 3;
// The share of the heading straight from the destination taken off a way's.
constexpr float kStraightHeadingShare = 0.01F;
// checkAxisAlignedPath's results.
constexpr int kNoAxisPath = 0;
constexpr int kAlongXFirst = 1;
constexpr int kAlongZFirst = 2;
// A step getDirection is given when there's none.
constexpr int kNoWay = -1;

// The steps between columns, as the search marks the column each reaches: none, then up and
// down z, then up and down x.
enum EPathStep : std::uint8_t {
    kNoStep = 0,
    kStepUpZ = 1,
    kStepDownZ = 2,
    kStepUpX = 3,
    kStepDownX = 4,
};

// A step's change in x and z, by the step.
struct SStepDelta {
    int x = 0;
    int z = 0;
};
// A column beside the one searched from, and the step that reaches it.
struct SNeighbour {
    int x = 0;
    int z = 0;
    EPathStep step = kNoStep;
};

// A column to check, z first as the grid is indexed.
struct SProbe {
    int z = 0;
    int x = 0;
};

constexpr std::array<SStepDelta, kStepDownX + 1> kStepDeltas{{
    {.x = 0, .z = 0},
    {.x = 0, .z = 1},
    {.x = 0, .z = -1},
    {.x = 1, .z = 0},
    {.x = -1, .z = 0},
}};

bool onGrid(int grid_x, int grid_z) {
    return grid_x >= 0 && grid_x < CPathMap::kGridSize && grid_z >= 0 &&
           grid_z < CPathMap::kGridSize;
}

template <typename Cell, std::size_t Size>
Cell &cellAt(std::array<std::array<Cell, Size>, Size> &grid, int grid_z, int grid_x) {
    return grid.at(static_cast<std::size_t>(grid_z)).at(static_cast<std::size_t>(grid_x));
}

// Whether the place stays near where the last way was asked from on every axis; a NaN counts as
// near, as the original's unordered compare takes it.
bool nearOnEachAxis(const common::CVector3f &place, const common::CVector3f &last) {
    return !(std::abs(place.x - last.x) >= kNearLastDestination) &&
           !(std::abs(place.y - last.y) >= kNearLastDestination) &&
           !(std::abs(place.z - last.z) >= kNearLastDestination);
}

// The first step along an axis, from the start toward the middle.
EPathStep stepToward(int start, EPathStep up, EPathStep down) {
    return start < CPathMap::kGridMiddle ? up : down;
}

} // namespace

// nocedit 0x00546450
// nocturne 0x004efd50
// bw1 0x00532fe0
// bw2 0x00511c90
// bw3 0x0050acc0
CPathMap::CPathMap(CPathMaps &maps)
    : maps_(maps), centred_voxel_{.x = kNeverCentred, .y = kNeverCentred, .z = kNeverCentred} {
    reset();
    maps_.registerPathMap(*this);
}

// nocedit 0x005464d0
// nocturne 0x004efdd0
// bw1 0x00533060
// bw2 0x00511d10
// bw3 0x0050ad40
CPathMap::~CPathMap() {
    maps_.unregisterPathMap(*this);
}

// The place is set before the voxel is found from it, and the time is counted down by the
// frame's whether the map moves or not. A forced update's time is a sim draw, CActor::getSimRand
// through drawRandom (the decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x00546a60
// nocturne 0x004f0360
// bw1 0x005334f0
// bw2 0x005121a0
// bw3 0x0050b1d0
void CPathMap::updateIfNeeded(const common::CVector3f &source_position, bool force_update) {
    if (!force_update) {
        update_timer_ -= maps_.getDeltaTimeInt();
        if (update_timer_ < 0) {
            update_timer_ += kUpdatePeriod;
        } else if (nearOnEachAxis(source_position, last_destination_)) {
            return;
        }
    } else {
        update_timer_ = maps_.drawRandom() & kUpdateTimeMask;
    }
    position_ = source_position;
    voxel_ = maps_.getVoxels().worldPositionToVoxelCoords(position_);
    if (voxel_ == centred_voxel_) {
        return;
    }
    centred_voxel_ = voxel_;
    grid_origin_ = {.x = common::wrappingSubtract(voxel_.x, kGridMiddle),
                    .y = voxel_.y,
                    .z = common::wrappingSubtract(voxel_.z, kGridMiddle)};
    reset();
}

// The climb tried last stays the search's climb.
// nocedit 0x00547d00
// nocturne 0x004f1600
// bw1 0x005349a0
// bw2 0x00513650
// bw3 0x0050c680
int CPathMap::findPathWithRetry(const common::CVector3f &dest_position,
                                common::CVector3f *out_euler_angles, int /*spread_index*/) {
    if (dest_position.x != last_destination_.x || dest_position.y != last_destination_.y ||
        dest_position.z != last_destination_.z) {
        last_destination_ = dest_position;
        int &max_climb = maps_.getSearch().max_climb;
        max_climb = kFirstClimb;
        do {
            last_result_ = findPathToDestination(dest_position, &heading_);
            if (last_result_ == kPathFound) {
                break;
            }
            ++max_climb;
        } while (max_climb < kPastLastClimb);
    }
    *out_euler_angles = heading_;
    return last_result_;
}

// With the destination over 49 voxels off along x or z, or off the grid, the heading is straight
// and no way is found; at the middle, or with the middle in plain sight, it is straight and a
// way is. Otherwise a way along x then z, or z then x, heads along its first step; failing those
// the searched way heads along its first steps, unless it ends over 3 voxels off the map's
// height. BW1-3 also round the map's place and the destination to whole units, and the
// destination's z, for nothing.
// nocedit 0x00547320
// nocturne 0x004f0c20
// bw1 0x00533dc0
// bw2 0x00512a70
// bw3 0x0050baa0
int CPathMap::findPathToDestination(const common::CVector3f &dest_position,
                                    common::CVector3f *out_euler_angles) {
    destination_voxel_ = maps_.getVoxels().worldPositionToVoxelCoords(dest_position);
    if (std::abs(std::int64_t{voxel_.x} - destination_voxel_.x) > kFarthestOnMap ||
        std::abs(std::int64_t{voxel_.z} - destination_voxel_.z) > kFarthestOnMap) {
        *out_euler_angles = headingStraightFrom(dest_position);
        return kPathStraight;
    }
    const int start_x = common::wrappingSubtract(destination_voxel_.x, grid_origin_.x);
    const int start_z = common::wrappingSubtract(destination_voxel_.z, grid_origin_.z);
    if (!onGrid(start_x, start_z)) {
        *out_euler_angles = headingStraightFrom(dest_position);
        return kPathStraight;
    }
    if (start_x == kGridMiddle && start_z == kGridMiddle) {
        *out_euler_angles = headingStraightFrom(dest_position);
        return kPathFound;
    }
    const int start_height = getCachedVoxelHeight(start_z, start_x, destination_voxel_.y);
    const int middle_height = getCachedVoxelHeight(kGridMiddle, kGridMiddle, voxel_.y);
    if (isLineWalkable(start_x, start_z, start_height, kGridMiddle, kGridMiddle, middle_height)) {
        *out_euler_angles = headingStraightFrom(dest_position);
        return kPathFound;
    }
    // Along x then z, the first step is along x unless the destination is level with the middle
    // in x. The original also steps along x on a way along z then x from a destination level
    // with the middle in z, which never comes to it: the way along x then z is the same walk,
    // and is tried first.
    const int axis_path = checkAxisAlignedPath(kGridMiddle, kGridMiddle, start_x, start_z);
    if (axis_path != kNoAxisPath) {
        const bool along_x = axis_path == kAlongXFirst && start_x != kGridMiddle;
        const EPathStep step = along_x ? stepToward(start_x, kStepUpX, kStepDownX)
                                       : stepToward(start_z, kStepUpZ, kStepDownZ);
        *out_euler_angles = {
            .x = 0.0F, .y = getDirection(step, kNoWay, kNoWay, dest_position), .z = 0.0F};
        return kPathFound;
    }
    if (!searchGrid(start_x, start_z, destination_voxel_.y) ||
        std::abs(cellAt(heights_, kGridMiddle, kGridMiddle) - voxel_.y) > kMostMiddleOffset) {
        *out_euler_angles = headingStraightFrom(dest_position);
        return kPathStraight;
    }
    // Back from the middle along the steps that reached each column, to the destination's; the
    // original also gives up on a column no step reached, and quits on a step off the grid,
    // neither of which a searched way has.
    const SPathSearch &search = maps_.getSearch();
    int grid_x = kGridMiddle;
    int grid_z = kGridMiddle;
    int step = kNoWay;
    int next_step = kNoWay;
    int step_after = kNoWay;
    do {
        step_after = next_step;
        next_step = step;
        step = search.visited.at(static_cast<std::size_t>(grid_z))
                   .at(static_cast<std::size_t>(grid_x));
        const SStepDelta &delta = kStepDeltas.at(static_cast<std::size_t>(step));
        grid_x -= delta.x;
        grid_z -= delta.z;
    } while (grid_x != start_x || grid_z != start_z);
    *out_euler_angles = {
        .x = 0.0F, .y = getDirection(step, next_step, step_after, dest_position), .z = 0.0F};
    return kPathFound;
}

common::CVector3f CPathMap::headingStraightFrom(const common::CVector3f &dest_position) const {
    return convertDirectionVectorToEulerAngles({.x = position_.x - dest_position.x,
                                                .y = position_.y - dest_position.y,
                                                .z = position_.z - dest_position.z});
}

// nocedit 0x00546ba0
// nocturne 0x004f04a0
// bw1 0x00533640
// bw2 0x005122f0
// bw3 0x0050b320
int CPathMap::getCachedVoxelHeight(int grid_z, int grid_x, int current_height) {
    if (!onGrid(grid_x, grid_z)) {
        return kOffGrid;
    }
    int &height = cellAt(heights_, grid_z, grid_x);
    int &tag = cellAt(height_tags_, grid_z, grid_x);
    if (tag != current_height) {
        height = maps_.getVoxels().getVoxelHeightAtVoxelCoords(
            {.x = common::wrappingAdd(grid_origin_.x, grid_x),
             .y = common::wrappingAdd(current_height, kHeightProbeLift),
             .z = common::wrappingAdd(grid_origin_.z, grid_z)});
        tag = current_height;
    }
    return height;
}

// From the end nearer z's start, along the axis it crosses more of, a step across the other
// axis each time the error goes over 0: the error starts at twice the lesser span less the
// greater, gains the lesser span each step, and loses the greater, not twice it, on a step
// across. Each column is read for the one before's height, from the start's.
// nocedit 0x00546c40
// nocturne 0x004f0540
// bw1 0x005336e0
// bw2 0x00512390
// bw3 0x0050b3c0
bool CPathMap::isLineWalkable(int start_x, int start_z, int start_height, int end_x, int end_z,
                              int end_height) {
    if (end_z < start_z) {
        std::swap(start_x, end_x);
        std::swap(start_z, end_z);
        std::swap(start_height, end_height);
    }
    const int max_climb = maps_.getSearch().max_climb;
    int across = end_x - start_x;
    const int along = end_z - start_z;
    int x_step = 1;
    if (across < 0) {
        across = -across;
        x_step = -1;
    }
    int grid_x = start_x;
    int grid_z = start_z;
    int height = start_height;
    const auto steady = [&](const SProbe &probe) {
        return std::abs(getCachedVoxelHeight(probe.z, probe.x, height) - height) <= max_climb;
    };
    if (along < across) {
        int error = (along * 2) - across;
        for (int count = 0; count <= across; ++count) {
            const std::array<SProbe, 3> probes{{{.z = grid_z - 1, .x = grid_x},
                                                {.z = grid_z + 1, .x = grid_x},
                                                {.z = grid_z, .x = grid_x}}};
            if (!std::ranges::all_of(probes, steady)) {
                return false;
            }
            height = getCachedVoxelHeight(grid_z, grid_x, height);
            if (error > 0) {
                error -= across;
                ++grid_z;
            }
            grid_x += x_step;
            error += along;
        }
    } else {
        int error = (across * 2) - along;
        for (int count = 0; count <= along; ++count) {
            const std::array<SProbe, 3> probes{{{.z = grid_z, .x = grid_x + 1},
                                                {.z = grid_z, .x = grid_x - 1},
                                                {.z = grid_z, .x = grid_x}}};
            if (!std::ranges::all_of(probes, steady)) {
                return false;
            }
            height = getCachedVoxelHeight(grid_z, grid_x, height);
            if (error > 0) {
                error -= along;
                grid_x += x_step;
            }
            error += across;
            ++grid_z;
        }
    }
    return height == end_height;
}

// Each step is checked at the column ahead and the two beside the one it leaves, each for the
// height walked to. Either way it is taken only if the last column checked, which is one beside
// the last column left, has the ground of the column walked to, read for the map's height.
// nocedit 0x00546e90
// nocturne 0x004f0790
// bw1 0x00533930
// bw2 0x005125e0
// bw3 0x0050b610
int CPathMap::checkAxisAlignedPath(int to_x, int to_z, int from_x, int from_z) {
    const int max_climb = maps_.getSearch().max_climb;
    const int x_step = to_x - from_x < 0 ? -1 : 1;
    const int z_step = to_z - from_z < 0 ? -1 : 1;
    const int x_steps = std::abs(to_x - from_x);
    const int z_steps = std::abs(to_z - from_z);
    int grid_x = from_x;
    int grid_z = from_z;
    int height = 0;
    int last_checked = 0;
    const auto steady = [&](const SProbe &probe) {
        last_checked = getCachedVoxelHeight(probe.z, probe.x, height);
        return std::abs(last_checked - height) <= max_climb;
    };
    // Each walks as many steps as it can, and says how many it had left.
    const auto walkX = [&](int steps) {
        for (; steps > 0; --steps) {
            const int next_x = grid_x + x_step;
            const std::array<SProbe, 3> probes{{{.z = grid_z, .x = next_x},
                                                {.z = grid_z - 1, .x = grid_x},
                                                {.z = grid_z + 1, .x = grid_x}}};
            if (!std::ranges::all_of(probes, steady)) {
                break;
            }
            height = getCachedVoxelHeight(grid_z, next_x, height);
            grid_x = next_x;
        }
        return steps;
    };
    const auto walkZ = [&](int steps) {
        for (; steps > 0; --steps) {
            const int next_z = grid_z + z_step;
            const std::array<SProbe, 3> probes{{{.z = next_z, .x = grid_x},
                                                {.z = grid_z, .x = grid_x - 1},
                                                {.z = grid_z, .x = grid_x + 1}}};
            if (!std::ranges::all_of(probes, steady)) {
                break;
            }
            height = getCachedVoxelHeight(next_z, grid_x, height);
            grid_z = next_z;
        }
        return steps;
    };
    const auto arrives = [&] { return last_checked == getCachedVoxelHeight(to_z, to_x, voxel_.y); };
    height = getCachedVoxelHeight(from_z, from_x, destination_voxel_.y);
    if (walkX(x_steps) == 0 && walkZ(z_steps) == 0 && arrives()) {
        return kAlongXFirst;
    }
    grid_x = from_x;
    grid_z = from_z;
    height = getCachedVoxelHeight(from_z, from_x, destination_voxel_.y);
    if (walkZ(z_steps) == 0 && walkX(x_steps) == 0 && arrives()) {
        return kAlongZFirst;
    }
    return kNoAxisPath;
}

// A ring of the columns reached, from the start, each searched from only when it is the start,
// or none of the four beside it drops the climb or more below it; from it, each of the four on
// the grid and not yet reached, up z, up x, down z and down x, that climbs or drops less than the
// climb. The start is marked as reached up z. The original also lets the middle be searched from,
// and quits on taking from an empty ring, neither of which the search comes to: it stops once the
// middle is reached.
// nocedit 0x005487a0
// nocturne 0x004f20a0
// bw1 0x00535490
// bw2 0x00514140
// bw3 0x0050d170
bool CPathMap::searchGrid(int start_x, int start_z, int start_height) {
    SPathSearch &search = maps_.getSearch();
    for (auto &row : search.visited) {
        row.fill(kNoStep);
    }
    search.head = 0;
    search.tail = 0;
    const auto push = [&search](int grid_x, int grid_z, int height, EPathStep step) {
        cellAt(search.visited, grid_z, grid_x) = step;
        search.queue.at(search.tail) = {.x = grid_x, .height = height, .z = grid_z};
        search.tail = (search.tail + 1) % SPathSearch::kQueueSize;
    };
    push(start_x, start_z, start_height, kStepUpZ);
    const int max_climb = search.max_climb;
    const auto unreached = [&search](int grid_z, int grid_x) {
        return cellAt(search.visited, grid_z, grid_x) == kNoStep;
    };
    do {
        if (!unreached(kGridMiddle, kGridMiddle)) {
            return true;
        }
        const SPathQueueNode node = search.queue.at(search.head);
        search.head = (search.head + 1) % SPathSearch::kQueueSize;
        const std::array<SNeighbour, 4> neighbours{{
            {.x = node.x, .z = node.z + 1, .step = kStepUpZ},
            {.x = node.x + 1, .z = node.z, .step = kStepUpX},
            {.x = node.x, .z = node.z - 1, .step = kStepDownZ},
            {.x = node.x - 1, .z = node.z, .step = kStepDownX},
        }};
        std::array<int, 4> heights{};
        for (std::size_t i = 0; i < neighbours.size(); ++i) {
            heights.at(i) =
                getCachedVoxelHeight(neighbours.at(i).z, neighbours.at(i).x, node.height);
        }
        const bool at_start = node.x == start_x && node.z == start_z;
        const auto drops = [&](int height) { return node.height - height >= max_climb; };
        if (!at_start && std::ranges::any_of(heights, drops)) {
            continue;
        }
        for (std::size_t i = 0; i < neighbours.size(); ++i) {
            const SNeighbour &next = neighbours.at(i);
            const int height = heights.at(i);
            if (onGrid(next.x, next.z) && unreached(next.z, next.x) &&
                std::abs(height - node.height) < max_climb) {
                push(next.x, next.z, height, next.step);
            }
        }
    } while (search.head != search.tail);
    return false;
}

// The steps summed, a unit each along their axis, over how many there are, and turned to a
// heading. The original also turns toward the first step alone, or one of the four diagonals,
// when the steps cancel (BW1-3 adding half a turn as a float, nocedit as a double), and quits on
// anything else; a way never doubles back on itself.
// nocedit 0x005465b0
// nocturne 0x004efeb0
// bw1 0x00533140
// bw2 0x00511df0
// bw3 0x0050ae20
float CPathMap::getDirection(int current_direction, int next_direction, int prev_direction,
                             const common::CVector3f &dest_position) const {
    const float offset = -(headingStraightFrom(dest_position).y * kStraightHeadingShare);
    float sum_x = 0.0F;
    float sum_z = 0.0F;
    int count = 0;
    const auto add = [&](int step) {
        const SStepDelta &delta = kStepDeltas.at(static_cast<std::size_t>(step));
        sum_x += static_cast<float>(delta.x);
        sum_z += static_cast<float>(delta.z);
        ++count;
    };
    add(current_direction);
    if (next_direction != kNoWay) {
        add(next_direction);
    }
    if ((prev_direction == current_direction || prev_direction == next_direction) &&
        prev_direction != kNoWay) {
        add(prev_direction);
    }
    const float share = 1.0F / static_cast<float>(count);
    return convertDirectionVectorToEulerAngles({.x = sum_x * share, .y = 0.0F, .z = sum_z * share})
               .y +
           offset;
}

bool CPathMap::isCentredOn(const common::CVector3i &voxel) const {
    return centred_voxel_ == voxel;
}

// The update time is a sim draw, CActor::getSimRand through drawRandom (the decomp's
// NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x00548510
// nocturne 0x004f1e10
// bw1 0x00535200
// bw2 0x00513eb0
// bw3 0x0050cee0
void CPathMap::reset() {
    for (auto &row : height_tags_) {
        row.fill(kNoHeightTag);
    }
    last_result_ = 0;
    last_destination_ = {.x = kNoDestination, .y = 0.0F, .z = 0.0F};
    heading_ = {};
    update_timer_ = maps_.drawRandom() & kUpdateTimeMask;
}

} // namespace nocturne::core
