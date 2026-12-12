#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/path/pathmap.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace nocturne::core {

// A column of a path map's grid the search has reached, and the ground height it stands at.
struct SPathQueueNode {
    int x = 0;
    int height = 0;
    int z = 0;
};

// What a path map's search works in: the step each column was first reached by, the columns
// reached and not yet searched from, in a ring, and the most a step may climb or drop.
struct SPathSearch {
    static constexpr std::size_t kQueueSize = 5000;

    std::array<std::array<std::uint8_t, CPathMap::kGridSize>, CPathMap::kGridSize> visited{};
    std::array<SPathQueueNode, kQueueSize> queue{};
    std::size_t head = 0;
    std::size_t tail = 0;
    int max_climb = 0;
};

// path.cpp's shared state: every path map made, to reset together; the twelve kept at places
// asked about, the one asked about least lately taken for a new place; and the search the maps
// share. The maps read the set's voxels, the frame's time and the simulation's random numbers
// through the actor classes.
class CPathMaps {
public:
    // The most path maps there can be, and how many are kept at places asked about.
    static constexpr std::size_t kMaxPathMaps = 200;
    static constexpr std::size_t kCachedPathMaps = 12;

    explicit CPathMaps(CActor &classes);
    ~CPathMaps();
    CPathMaps(const CPathMaps &) = delete;
    CPathMaps &operator=(const CPathMaps &) = delete;
    CPathMaps(CPathMaps &&) = delete;
    CPathMaps &operator=(CPathMaps &&) = delete;

    // The map kept at the location's voxel, or, with none, the one asked about least lately,
    // brought to the location; it is forced up to date either way. The twelve are made on the
    // first ask.
    CPathMap *getPathMap(const CLocation &location);
    // Resets every path map, in the order they were made.
    void resetAllPathMaps();

    // More than kMaxPathMaps is fatal.
    void registerPathMap(CPathMap &path_map);
    void unregisterPathMap(const CPathMap &path_map);
    [[nodiscard]] std::size_t getPathMapCount() const;

    [[nodiscard]] const IVoxelGeometry &getVoxels() const;
    [[nodiscard]] int getDeltaTimeInt() const;
    // The simulation's draw of the CRT's rand.
    [[nodiscard]] int drawRandom();
    [[nodiscard]] SPathSearch &getSearch();

private:
    CActor &classes_;
    std::vector<CPathMap *> path_maps_;
    // How long since each kept map was asked about, as a rank: 0 the latest, 11 the least lately.
    std::array<int, kCachedPathMaps> cache_ages_{};
    std::array<std::unique_ptr<CPathMap>, kCachedPathMaps> cache_;
    std::unique_ptr<SPathSearch> search_;
};

} // namespace nocturne::core
