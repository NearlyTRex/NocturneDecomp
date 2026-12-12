#include "core/path/path.h"

#include "common/error/error.h"
#include "core/actor/actor.h"
#include "core/actor/actorset.h"
#include "core/dtrace/voxelgeometry.h"
#include "core/game/game.h"
#include "core/location.h"

#include <cstddef>
#include <memory>
#include <vector>

namespace nocturne::core {

// The kept maps are asked about in turn from the first.
CPathMaps::CPathMaps(CActor &classes)
    : classes_(classes), search_(std::make_unique<SPathSearch>()) {
    for (std::size_t i = 0; i < kCachedPathMaps; ++i) {
        cache_ages_.at(i) = static_cast<int>(i);
    }
}

CPathMaps::~CPathMaps() = default;

// The original's getPathMap asks its getOrCreatePathMap, which this is. It keeps its twelve until
// the game ends, so on a network game each machine's are as
// the missions it played before left them.
// deferred: the twelve put back as made for each network mission, drawing their update times
//   alike on every machine, as the decomp's net_pathcache does, with
//   CDemonMission::removeAllActors
// nocedit 0x00548500
// nocturne 0x004f1e00
// bw1 0x005351f0
// bw2 0x00513ea0
// bw3 0x0050ced0
// nocedit 0x00548390
// nocturne 0x004f1c90
// bw1 0x00535080
// bw2 0x00513d30
// bw3 0x0050cd60
CPathMap *CPathMaps::getPathMap(const CLocation &location) {
    if (!cache_.front()) {
        for (std::unique_ptr<CPathMap> &path_map : cache_) {
            path_map = std::make_unique<CPathMap>(*this);
        }
    }
    const common::CVector3i voxel = getVoxels().worldPositionToVoxelCoords(location.position);
    std::size_t chosen = 0;
    std::size_t oldest = 0;
    for (; chosen < kCachedPathMaps; ++chosen) {
        if (cache_.at(chosen)->isCentredOn(voxel)) {
            break;
        }
        if (cache_ages_.at(oldest) < cache_ages_.at(chosen)) {
            oldest = chosen;
        }
    }
    if (chosen == kCachedPathMaps) {
        chosen = oldest;
    }
    const int age = cache_ages_.at(chosen);
    for (int &other : cache_ages_) {
        if (other < age) {
            ++other;
        }
    }
    cache_ages_.at(chosen) = 0;
    CPathMap &path_map = *cache_.at(chosen);
    path_map.updateIfNeeded(location.position, true);
    return &path_map;
}

// The original also quits on an empty place in its list, which it never leaves.
// nocedit 0x00548590
// nocturne 0x004f1e90
// bw1 0x00535280
// bw2 0x00513f30
// bw3 0x0050cf60
void CPathMaps::resetAllPathMaps() {
    for (CPathMap *path_map : path_maps_) {
        path_map->reset();
    }
}

void CPathMaps::registerPathMap(CPathMap &path_map) {
    if (path_maps_.size() >= kMaxPathMaps) {
        common::displayErrorAndQuit("Too many pathmaps!");
    }
    path_maps_.push_back(&path_map);
}

void CPathMaps::unregisterPathMap(const CPathMap &path_map) {
    std::erase(path_maps_, &path_map);
}

std::size_t CPathMaps::getPathMapCount() const {
    return path_maps_.size();
}

const IVoxelGeometry &CPathMaps::getVoxels() const {
    return classes_.getSet().getVoxels();
}

int CPathMaps::getDeltaTimeInt() const {
    return classes_.getGame().getDeltaTimeInt();
}

int CPathMaps::drawRandom() {
    return classes_.getSimRand();
}

SPathSearch &CPathMaps::getSearch() {
    return *search_;
}

} // namespace nocturne::core
