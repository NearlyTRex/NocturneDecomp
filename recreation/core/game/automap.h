#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/groundtype.h"
#include "core/fwd.h"
#include "core/game/automaptext.h"
#include "core/game/saveblocks.h"
#include "engine/fwd.h"
#include "engine/gamepadinput.h"

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// One of the map's wall lines, seen from above: an edge of a wall's triangle, its ends welded to
// half a unit. Its height is the edge's own, which the drawn storey is tested against, and its
// cube the one it was found in, which the fog reveals.
struct SAutomapLine {
    float x1 = 0.0F;
    float z1 = 0.0F;
    float x2 = 0.0F;
    float z2 = 0.0F;
    float height = 0.0F;
    std::size_t cube = 0;
    EGroundType ground = EGroundType::kDefault;
    // No other wall triangle has the edge, so it bounds a surface: the level's outline, where an
    // edge two triangles share, such as a quad's diagonal, is only its mesh.
    bool outline = true;

    bool operator==(const SAutomapLine &) const = default;
};

// What the automap screen's controls read this frame: the bindings held, and the pad's left stick
// and triggers.
struct SAutomapControls {
    // Opens and closes the screen.
    bool map = false;
    // The view back over the hero; run.
    bool recentre = false;
    // The view panned across by the strafes, or failing them the turns, which only a keyboard's
    // keys pan, as a pad turns with the right stick; and up and down by walk and backup. The left
    // stick off centre pans in their place.
    bool strafe_left = false;
    bool strafe_right = false;
    bool turn_left = false;
    bool turn_right = false;
    bool walk = false;
    bool backup = false;
    // Next and previous weapon.
    bool zoom_in = false;
    bool zoom_out = false;
    // The other storeys brightened and dimmed by fire and draw; the triggers pulled in their place.
    bool brighten = false;
    bool darken = false;
    // The marker key shown in the heading's place, and back; item description.
    bool legend = false;
    engine::SGamepadAxes axes{};
};

// What the automap screen is drawn for: the set, the screen's size, and where the hero stands and
// which way it faces; the hero, the set's actors and the mission's heroes, whom it marks, none
// without a hero; and its text.
struct SAutomapView {
    // Whose lines of sight show the enemies.
    IActorSet &set;
    int width = 0;
    int height = 0;
    common::CVector3f position{};
    common::CVector3f forward{};
    CHero *hero = nullptr;
    std::span<CDemonActor *const> actors;
    // A hero may stand in the set without being among its actors.
    std::vector<CHero *> party;
    SAutomapText text{};
};

// The decomp's automap (AUTOMAP): the set's raytrace grid as a map of its walls' lines that fills
// in, cube by cube, as the local hero sees it, kept in the save, and a screen that shows it. A game
// whose manifest has no [features.automap] has none.
class CAutomap {
public:
    // The label of the save block that holds what has been seen.
    static constexpr std::string_view kSaveLabel = "Automap";

    CAutomap(const CDemonRaytrace &raytrace, const engine::SGameContent &content);

    // Nothing seen of the grid the geometry, as the set names it, has just been loaded into, and
    // the geometry's walls drawn out as lines; the screen closed.
    void reset(std::string_view geometry_filename);
    // The walls' lines, an edge at one height once whichever triangles have it; none without a
    // grid.
    [[nodiscard]] std::span<const SAutomapLine> getLines() const;
    // The cubes within reach of the hero's position that nothing in the set hides from the hero,
    // seen. Past the manifest's share of the walls seen, the map is complete, and stays so.
    void reveal(const common::CVector3f &position, IActorSet &set);
    // What has been seen: the geometry's name, the grid's size and whether the map is complete,
    // then the cubes in the grid's order as runs, alternately unseen and seen, unseen first, 20
    // to a line. None without a grid.
    [[nodiscard]] std::optional<SSaveBlock> save() const;
    // Nothing seen, then what the blocks' automap block says was, when it is of this geometry
    // and grid; anything else in it leaves nothing seen.
    void load(std::span<const SSaveBlock> blocks);

    // A frame of the screen, delta_time seconds on. It is closed without a grid, and while blocked,
    // when the hero has no say in the game, with the map binding's state taken so that a press
    // held since doesn't open it. Otherwise a press opens it over the hero at zoom_percent's zoom,
    // or closes it; open, the controls pan, zoom and dim it and zoom_percent follows the zoom.
    void process(const SAutomapControls &controls, bool blocked, const common::CVector3f &hero,
                 float delta_time, int &zoom_percent);
    // While open, the screen has the controls, and the world holds still.
    [[nodiscard]] bool isOpen() const;
    // Escape: whether there was a screen to close, which it is, so that the press goes no further.
    bool closeOnCancel();
    // The screen while open, over the whole frame: black, then the walls seen, those on the
    // storeys the hero isn't on at their dimmed brightness and under the hero's own; the doors,
    // pickups and characters on the hero's storey; and the hero over them, pointing the way it
    // faces. Above the map, the place and the share explored, or the marker key in their place;
    // below it, the controls borrowed and the bindings that drive them.
    void render(engine::C2d &two_d, const SAutomapView &view) const;
    // How much of the level's walls has been seen, as a percentage; 100 once complete.
    [[nodiscard]] int getExploredPercent() const;
    // Whether the marker key shows in the heading's place.
    [[nodiscard]] bool isLegendShown() const;
    // The marker key's items, whose labels the screen's text translates; none without a grid.
    [[nodiscard]] std::span<const engine::SAutomapLegendItem> getLegend() const;
    // Whether the map shows the place: the cube it is in seen, or the map complete.
    [[nodiscard]] bool isSeen(const common::CVector3f &position) const;
    // Whether, from the eye, nothing in the set hides a character standing there.
    [[nodiscard]] bool isInSight(const common::CVector3f &eye, const common::CVector3f &feet,
                                 IActorSet &set) const;

private:
    [[nodiscard]] std::size_t getCubeIndex(const common::CVector3i &cube) const;
    // A cube not seen yet.
    void see(std::size_t index);
    void revealColumn(const common::CVector3f &eye, const common::CVector3i &centre,
                      const common::CVector3i &offset, IActorSet &set);
    [[nodiscard]] bool canSee(const common::CVector3f &eye, const common::CVector3i &cube,
                              IActorSet &set) const;
    // The runs' cubes seen; false for a negative run.
    [[nodiscard]] bool loadRuns(std::span<const std::string> lines);
    void clearSeen();
    // The view moved by the frame's pan, held within the level's bounds and the manifest's margin.
    void pan(const SAutomapControls &controls, float delta_time);
    // Whether a line draws: the walls seen, all of them once the map is complete.
    [[nodiscard]] bool isShown(const SAutomapLine &line) const;

    const CDemonRaytrace &raytrace_;
    const engine::SGameContent &content_;
    // The manifest's automap, while there is a grid to map; null otherwise.
    const engine::SAutomap *settings_ = nullptr;
    const engine::SAutomapLook *look_ = nullptr;
    std::string geometry_filename_;
    common::CVector3i grid_;
    // By the cube's index in the grid; both empty without a grid.
    std::vector<bool> seen_;
    std::vector<bool> walls_;
    std::size_t wall_count_ = 0;
    std::size_t seen_wall_count_ = 0;
    bool complete_ = false;
    std::vector<SAutomapLine> lines_;
    bool open_ = false;
    bool map_was_down_ = false;
    bool recentre_was_down_ = false;
    bool legend_shown_ = false;
    bool legend_was_down_ = false;
    // The world position at the window's centre.
    float pan_x_ = 0.0F;
    float pan_z_ = 0.0F;
    float zoom_ = 1.0F;
    // How brightly the other storeys draw: the manifest's at each level until the player moves it,
    // then the player's from level to level.
    float other_storeys_ = 0.0F;
    bool other_storeys_moved_ = false;
};

} // namespace nocturne::core
