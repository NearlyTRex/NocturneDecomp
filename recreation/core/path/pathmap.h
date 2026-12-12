#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/fwd.h"

#include <array>
#include <cstdint>

namespace nocturne::core {

// A grid of 100 by 100 voxel columns centred on a place, each column's ground height read from
// the set's voxels as the search first steps on it, over which the way from a nearby point to the
// middle is searched. A hero or NPC keeps one at itself for others to find it by; the path maps
// keep twelve more at places asked about.
class CPathMap {
public:
    // The grid's side, in voxels, and its middle, the place the map is at.
    static constexpr int kGridSize = 100;
    static constexpr int kGridMiddle = 50;
    // findPathWithRetry's results: a way found, or none, and the heading straight at the middle.
    static constexpr int kPathFound = 1;
    static constexpr int kPathStraight = 2;

    // Registered with the maps, and reset. More maps than they hold is fatal.
    explicit CPathMap(CPathMaps &maps);
    // Unregistered.
    ~CPathMap();
    CPathMap(const CPathMap &) = delete;
    CPathMap &operator=(const CPathMap &) = delete;
    CPathMap(CPathMap &&) = delete;
    CPathMap &operator=(CPathMap &&) = delete;

    // Brings the map to the place, centring it again, and resetting it, when the place's voxel
    // changed. Unless forced, it does so only once a time of 0 to 16383 65536ths of a second runs
    // out, or the place is 4 units or more on any axis from where the last way was asked from;
    // forced, the time is drawn again.
    void updateIfNeeded(const common::CVector3f &source_position, bool force_update);
    // The heading, about y, of the way from the destination to the map's middle, searched with
    // steps up or down of 1 voxel, then 2, then 3, until one finds a way; the last result. Asked
    // again from the same place, the last heading and result.
    //
    // The spread index, the actor's place in the set's list, picks one of eight places 4 voxels
    // off the middle, or the middle itself, for the way to end at; the original works the place
    // out only when the middle is in plain sight, and never uses it.
    int findPathWithRetry(const common::CVector3f &dest_position,
                          common::CVector3f *out_euler_angles, int spread_index);
    // Whether the map was last centred on the voxel; a map never centred is on none.
    [[nodiscard]] bool isCentredOn(const common::CVector3i &voxel) const;
    void renderPathMap(int depth, int red, int green, int fog);
    // Forgets every column's height and the last way asked, and draws a new update time.
    void reset();
    void setupPathSearch();

private:
    using CGridHeights = std::array<std::array<int, kGridSize>, kGridSize>;

    int findPathToDestination(const common::CVector3f &dest_position,
                              common::CVector3f *out_euler_angles);
    // The heading straight from the destination at the map's middle.
    [[nodiscard]] common::CVector3f
    headingStraightFrom(const common::CVector3f &dest_position) const;
    // The ground height of the grid's column, read from the highest solid voxel at or below 5
    // voxels over the height given, and kept for that height; off the grid, -9999.
    int getCachedVoxelHeight(int grid_z, int grid_x, int current_height);
    // Whether a line of steps from the start to the end, each with its two neighbours across the
    // line, climbs or drops no more than the climb allowed, ending at the end's height.
    bool isLineWalkable(int start_x, int start_z, int start_height, int end_x, int end_z,
                        int end_height);
    // 1 when the way from one column to the other along x, then z, is clear, each step and its two
    // neighbours across it climbing or dropping no more than the climb allowed; 2 when along z,
    // then x, is; otherwise 0.
    int checkAxisAlignedPath(int to_x, int to_z, int from_x, int from_z);
    // Whether a search from the column out over steps climbing or dropping less than the climb
    // allowed reaches the middle.
    bool searchGrid(int start_x, int start_z, int start_height);
    // The heading of the first step of the way, averaged with the next, and the one after when
    // it repeats either; each a step none (-1) adds nothing. A hundredth of the heading straight
    // from the destination is taken off.
    [[nodiscard]] float getDirection(int current_direction, int next_direction, int prev_direction,
                                     const common::CVector3f &dest_position) const;

    CPathMaps &maps_;
    common::CVector3f position_;
    common::CVector3i voxel_;
    common::CVector3i destination_voxel_;
    // The voxel of the grid's corner column, at the middle's height.
    common::CVector3i grid_origin_;
    CGridHeights heights_{};
    // The height each column's ground was read for.
    CGridHeights height_tags_{};
    // The voxel the map was last centred on.
    common::CVector3i centred_voxel_;
    int last_result_ = 0;
    // Where the last way was asked from, which the original names its cached world position.
    common::CVector3f last_destination_;
    common::CVector3f heading_;
    int update_timer_ = 0;
};

} // namespace nocturne::core
