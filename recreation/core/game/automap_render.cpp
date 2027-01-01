#include "common/math/vector3f.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/charactr/character.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/dtrace/demonraytrace.h"
#include "core/enemy/enemy.h"
#include "core/game/automap.h"
#include "core/game/automapshapes.h"
#include "core/game/automaptext.h"
#include "core/hero/hero.h"
#include "core/inv/inventory.h"
#include "engine/2d/2d.h"
#include "engine/font/uiscale.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// The level's width or depth is taken as at least this, so a level with none still has a scale.
constexpr float kMinSpan = 1.0F;
// A point is held this far off the screen at most, well inside an int and the line clipper's
// arithmetic, however far in the map is zoomed.
constexpr float kFarOffScreen = 1 << 20;

// The map's window on the screen, and where the world falls in it: the pan at its centre, and
// up the screen the world's +z. The pan is a whole number of pixels, so that the map slides under it
// as one picture; each point rounded from where the pan put it would waver against the others.
class CMapWindow {
public:
    CMapWindow(const engine::SClipRect &bounds, float scale, float pan_x, float pan_z)
        : bounds_(bounds), centre_x_(bounds.left + ((bounds.right - bounds.left) / 2)),
          centre_y_(bounds.top + ((bounds.bottom - bounds.top) / 2)), scale_(scale),
          pan_x_(std::round(pan_x * scale)), pan_z_(std::round(pan_z * scale)) {}

    [[nodiscard]] int toScreenX(float x) const {
        return centre_x_ + onScreen(x, pan_x_);
    }
    [[nodiscard]] int toScreenY(float z) const {
        return centre_y_ - onScreen(z, pan_z_);
    }
    // Where the position falls, when inside the window, its right and bottom edges left out.
    [[nodiscard]] std::optional<std::pair<int, int>> find(const common::CVector3f &position) const {
        const int x = toScreenX(position.x);
        const int y = toScreenY(position.z);
        if (x < bounds_.left || x >= bounds_.right || y < bounds_.top || y >= bounds_.bottom) {
            return std::nullopt;
        }
        return std::pair{x, y};
    }
    [[nodiscard]] const engine::SClipRect &getBounds() const {
        return bounds_;
    }

private:
    [[nodiscard]] int onScreen(float position, float pan) const {
        return static_cast<int>(
            std::clamp(std::round(position * scale_) - pan, -kFarOffScreen, kFarOffScreen));
    }

    engine::SClipRect bounds_;
    int centre_x_;
    int centre_y_;
    float scale_;
    // In pixels.
    float pan_x_;
    float pan_z_;
};

// The marks of the doors, pickups and characters on the hero's storey. Doors and pickups follow
// the fog, as the walls do: a locked door seen is a note to come back with a key. Enemies show
// only while in sight, as they move; drawn wherever their room was seen, they would be an x-ray
// of the level. Other characters follow the fog.
class CMarkerPass {
public:
    CMarkerPass(engine::C2d &two_d, const CAutomap &automap, const SAutomapView &view,
                const CMapWindow &window, const engine::SAutomap &settings,
                const engine::SAutomapLook &look)
        : two_d_(two_d), automap_(automap), view_(view), window_(window), look_(look),
          ui_(engine::getUiScale(view.height)),
          eye_{.x = view.position.x,
               .y = view.position.y + static_cast<float>(settings.eye_height),
               .z = view.position.z},
          below_(view.position.y - static_cast<float>(settings.band_below)),
          above_(view.position.y + static_cast<float>(settings.band_above)),
          halo_(matchColour(two_d, look.halo_colour, 1.0F)) {
        for (const engine::SAutomapMarker &marker : look.markers) {
            marker_colours_.push_back(matchColour(two_d, marker.colour, 1.0F));
        }
    }

    // A party hero the set's actors leave out is drawn after them.
    void draw() {
        std::vector<const CDemonActor *> drawn;
        for (CDemonActor *actor : view_.actors) {
            if (actor != nullptr && actor != view_.hero && drawActor(*actor)) {
                drawn.push_back(actor);
            }
        }
        for (CHero *hero : view_.party) {
            if (hero != nullptr && hero != view_.hero && !std::ranges::contains(drawn, hero)) {
                static_cast<void>(drawCharacter(*hero, *castToClass<CCharacter>(hero)));
            }
        }
    }

private:
    // Whether a character was drawn.
    bool drawActor(CDemonActor &actor) {
        if (auto *door = castToClass<CDoor>(&actor)) {
            drawDoor(*door);
            return false;
        }
        if (const CCharacter *character = castToClass<CCharacter>(&actor)) {
            return drawCharacter(actor, *character);
        }
        drawPickup(actor);
        return false;
    }

    // On the hero's storey and in the window, where it is on the screen.
    [[nodiscard]] std::optional<std::pair<int, int>> place(const CDemonActor &actor) const {
        const common::CVector3f &position = actor.getLocation().position;
        if (position.y < below_ || position.y > above_) {
            return std::nullopt;
        }
        return window_.find(position);
    }

    void drawDoor(CDoor &door) {
        const std::optional<std::pair<int, int>> at = place(door);
        if (!at || !automap_.isSeen(door.getLocation().position)) {
            return;
        }
        const engine::SAutomapDoorLook &doors = look_.doors;
        int colour = doors.open_colour;
        if (door.getDoorState() == EDoorState::kClosed) {
            colour = getClosedDoorColour(door);
        }
        drawMarker(two_d_, engine::EAutomapShape::kBox,
                   {.colour = matchColour(two_d_, colour, 1.0F), .halo = halo_}, at->first,
                   at->second, doors.radius * ui_, look_.ring_halo * ui_, window_.getBounds());
    }

    // A door opening from neither side is locked as surely as one the hero has no key to. The
    // side is the door's, not the hero's: it divides the rooms only near the door.
    [[nodiscard]] int getClosedDoorColour(const CDoor &door) const {
        const engine::SAutomapDoorLook &doors = look_.doors;
        const auto sides = static_cast<EDoorOpenSides>(std::to_underlying(door.getAllowedSides()) &
                                                       std::to_underlying(EDoorOpenSides::kBoth));
        if (sides == EDoorOpenSides::kNeither ||
            view_.hero->getInventory().checkHasMatchingKey(
                static_cast<std::uint32_t>(door.getKeyMask())) == 0) {
            return doors.locked_colour;
        }
        return sides == EDoorOpenSides::kBoth ? doors.free_colour : doors.one_way_colour;
    }

    // What the hero could search or take, as the hero's own pickup asks; a crate to shove is
    // scenery. A class with a marker of its own draws with it.
    void drawPickup(CDemonActor &actor) {
        const auto kind = static_cast<EBoxPickupType>(actor.canPickup(view_.hero));
        const bool rummage = kind == EBoxPickupType::kRummage;
        if (!rummage && kind != EBoxPickupType::kInventory && kind != EBoxPickupType::kCarry) {
            return;
        }
        const std::optional<std::pair<int, int>> at = place(actor);
        if (!at || !automap_.isSeen(actor.getLocation().position)) {
            return;
        }
        if (const std::optional<std::size_t> marker = findMarker(actor)) {
            drawClassMarker(*marker, *at);
            return;
        }
        const engine::SAutomapPickupLook &pickups = look_.pickups;
        drawMarker(
            two_d_, rummage ? engine::EAutomapShape::kChest : engine::EAutomapShape::kDiamond,
            {.colour =
                 matchColour(two_d_, rummage ? pickups.chest_colour : pickups.item_colour, 1.0F),
             .halo = halo_},
            at->first, at->second, (rummage ? pickups.chest_radius : pickups.item_radius) * ui_,
            look_.ring_halo * ui_, window_.getBounds());
    }

    // Alive, its class's marker over a pointer the way it faces; nothing for a class without one.
    // An enemy shows while in sight, anyone else where the map is seen.
    bool drawCharacter(CDemonActor &actor, const CCharacter &character) {
        if (character.getHitPoints() <= 0.0F) {
            return false;
        }
        const std::optional<std::pair<int, int>> at = place(actor);
        const std::optional<std::size_t> marker = findMarker(actor);
        if (!at || !marker) {
            return false;
        }
        const common::CVector3f &position = actor.getLocation().position;
        const bool shows = isOfClassHash(&actor, CEnemy::kType.name_hash)
                               ? automap_.isInSight(eye_, position, view_.set)
                               : automap_.isSeen(position);
        if (!shows) {
            return false;
        }
        const engine::SAutomapMarker &style = look_.markers.at(*marker);
        common::CVector3f ahead{.x = 0.0F, .y = 0.0F, .z = 1.0F};
        common::CVector3f forward;
        actor.transformVector(&forward, &ahead);
        two_d_.setActiveRenderColor(marker_colours_.at(*marker));
        drawPointer(two_d_, forward, at->first, at->second,
                    getMarkerReach(style.shape, style.radius * ui_, look_.ring_halo * ui_),
                    window_.getBounds());
        drawClassMarker(*marker, *at);
        return true;
    }

    void drawClassMarker(std::size_t marker, std::pair<int, int> at) {
        const engine::SAutomapMarker &style = look_.markers.at(marker);
        drawMarker(two_d_, style.shape, {.colour = marker_colours_.at(marker), .halo = halo_},
                   at.first, at.second, style.radius * ui_, look_.ring_halo * ui_,
                   window_.getBounds());
    }

    // The marker of the actor's nearest class that has one.
    [[nodiscard]] std::optional<std::size_t> findMarker(const CDemonActor &actor) const {
        for (const CDemonActorType *type = &actor.getActorType(); type != nullptr;
             type = type->parent_type) {
            const auto found = std::ranges::find(look_.markers, type->class_name,
                                                 &engine::SAutomapMarker::class_name);
            if (found != look_.markers.end()) {
                return static_cast<std::size_t>(std::distance(look_.markers.begin(), found));
            }
        }
        return std::nullopt;
    }

    engine::C2d &two_d_;
    const CAutomap &automap_;
    const SAutomapView &view_;
    const CMapWindow &window_;
    const engine::SAutomapLook &look_;
    int ui_;
    common::CVector3f eye_;
    float below_;
    float above_;
    int halo_;
    // Each marker's colour, as the palette's entry, in the manifest's order.
    std::vector<int> marker_colours_;
};

} // namespace

// The window is inset by the manifest's margin at the sides and by the text's bands above and
// below, as the text is fixed in size and the map gives way to it; the level's wider side fits it
// at zoom 1. The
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
    const CAutomapOverlay overlay(two_d, look, view.text, view.width, view.height);
    const engine::SClipRect bounds{.left = look.margin,
                                   .top = overlay.getTopBand(),
                                   .right = view.width - look.margin,
                                   .bottom = view.height - overlay.getBottomBand()};
    const common::CVector3f low = raytrace_.getBBoxMin();
    const common::CVector3f high = raytrace_.getBBoxMax();
    const float span = std::max({high.x - low.x, high.z - low.z, kMinSpan});
    const float scale =
        static_cast<float>(std::min(bounds.right - bounds.left, bounds.bottom - bounds.top)) /
        span * zoom_;
    const CMapWindow window(bounds, scale, pan_x_, pan_z_);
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
            two_d.clipAndDrawLine(window.toScreenX(line.x1), window.toScreenY(line.z1),
                                  window.toScreenX(line.x2), window.toScreenY(line.z2), bounds);
        }
    };
    if (other_storeys_ > 0.0F) {
        drawLines(false, dimmed);
    }
    drawLines(true, bright);
    if (view.hero != nullptr) {
        CMarkerPass(two_d, *this, view, window, settings, look).draw();
    }
    const int ui = engine::getUiScale(view.height);
    const int hero_x = window.toScreenX(view.position.x);
    const int hero_y = window.toScreenY(view.position.z);
    const int player = matchColour(two_d, look.player_colour, 1.0F);
    two_d.setActiveRenderColor(player);
    drawPointer(two_d, view.forward, hero_x, hero_y, look.halo_radius * ui, bounds);
    two_d.setActiveRenderColor(matchColour(two_d, look.halo_colour, 1.0F));
    fillDisc(two_d, hero_x, hero_y, look.halo_radius * ui, bounds);
    two_d.setActiveRenderColor(player);
    fillDisc(two_d, hero_x, hero_y, look.player_radius * ui, bounds);
    two_d.setActiveRenderColor(matchColour(two_d, look.core_colour, 1.0F));
    fillDisc(two_d, hero_x, hero_y, look.core_radius * ui, bounds);
    overlay.draw(
        getAutomapHeading(view.text.place, getExploredPercent(), view.text.complete, complete_),
        legend_shown_, bounds.bottom);
}

} // namespace nocturne::core
