#pragma once

#include "common/fwd.h"
#include "common/math/vector3i.h"
#include "core/fwd.h"
#include "core/game/saveblocks.h"
#include "engine/fwd.h"

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// The decomp's automap (AUTOMAP): the set's raytrace grid as a map that fills in, cube by cube,
// as the local hero sees it, kept in the save. A game whose manifest has no [features.automap]
// has none.
class CAutomap {
public:
    // The label of the save block that holds what has been seen.
    static constexpr std::string_view kSaveLabel = "Automap";

    CAutomap(const CDemonRaytrace &raytrace, const engine::SGameContent &content);

    // Nothing seen of the grid the geometry, as the set names it, has just been loaded into.
    void reset(std::string_view geometry_filename);
    // The cubes within reach of the hero's position that the geometry lets the hero see, seen.
    // Past the manifest's share of the walls seen, the map is complete, and stays so.
    void reveal(const common::CVector3f &position);
    // What has been seen: the geometry's name, the grid's size and whether the map is complete,
    // then the cubes in the grid's order as runs, alternately unseen and seen, unseen first, 20
    // to a line. None without a grid.
    [[nodiscard]] std::optional<SSaveBlock> save() const;
    // Nothing seen, then what the blocks' automap block says was, when it is of this geometry
    // and grid; anything else in it leaves nothing seen.
    void load(std::span<const SSaveBlock> blocks);

private:
    [[nodiscard]] std::size_t getCubeIndex(const common::CVector3i &cube) const;
    // A cube not seen yet.
    void see(std::size_t index);
    void revealColumn(const common::CVector3f &eye, const common::CVector3i &centre,
                      const common::CVector3i &offset);
    [[nodiscard]] bool canSee(const common::CVector3f &eye, const common::CVector3i &cube) const;
    // The runs' cubes seen; false for a negative run.
    [[nodiscard]] bool loadRuns(std::span<const std::string> lines);
    void clearSeen();

    const CDemonRaytrace &raytrace_;
    const engine::SGameContent &content_;
    // The manifest's automap, while there is a grid to map; null otherwise.
    const engine::SAutomap *settings_ = nullptr;
    std::string geometry_filename_;
    common::CVector3i grid_;
    // By the cube's index in the grid; both empty without a grid.
    std::vector<bool> seen_;
    std::vector<bool> walls_;
    std::size_t wall_count_ = 0;
    std::size_t seen_wall_count_ = 0;
    bool complete_ = false;
};

} // namespace nocturne::core
