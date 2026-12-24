#include "common/math/distance.h"
#include "common/math/vector3f.h"
#include "common/sort/watcomqsort.h"
#include "core/actor/demonactor.h"
#include "core/box/boundingbox3d.h"
#include "core/location.h"
#include "core/set/demonset.h"
#include "engine/drender/demonrenderer.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::core {
namespace {

// Every pass's bit, which a mask of all of them sets on every actor.
constexpr std::uint32_t kAllPasses = 0xffffffffU;
// An actor is listed while its opaque or tinted pass has something to draw, whichever pass the
// list is for, and while spotlights are shown, while it is in one.
constexpr std::uint32_t kAlwaysDrawnPasses =
    SDrawnTransform::kOpaquePass | SDrawnTransform::kTransparentPass;
constexpr std::uint32_t kSpotlightPasses =
    SDrawnTransform::kSpotlightPass | SDrawnTransform::kLitBySpotlight;

// An actor to draw and how far its box's middle is from the camera, squared.
struct SDisplayEntry {
    CDemonActor *actor = nullptr;
    float distance_squared = 0.0F;
};

// The original's entries were 8 bytes, which its qsort swapped into place.
constexpr std::size_t kOriginalDisplayEntrySize = 8;

// Nearer first; a NaN distance sorts before any other.
// nocedit 0x0056fba0
[[nodiscard]] int qsortByDisplayListEntry(const SDisplayEntry &a, const SDisplayEntry &b) {
    if (a.distance_squared > b.distance_squared) {
        return 1;
    }
    return a.distance_squared >= b.distance_squared ? 0 : -1;
}

[[nodiscard]] bool isWhereDrawn(const CDemonActor &actor) {
    const SDrawnTransform &drawn = actor.getDrawnTransform();
    const common::CVector3f &position = actor.getLocation().position;
    const common::CVector3f &orientation = actor.getOrientation();
    return position.x == drawn.position.x && position.y == drawn.position.y &&
           position.z == drawn.position.z && orientation.x == drawn.orientation.x &&
           orientation.y == drawn.orientation.y && orientation.z == drawn.orientation.z;
}

} // namespace

// The original also cleared a flag only a panning camera reads, which retail can't load.
// nocedit 0x0056ade0
void CDemonSet::snapshotActorTransformState(CDemonActor &actor) {
    actor.setDrawnTransform({.position = actor.getLocation().position,
                             .orientation = actor.getOrientation(),
                             .dirty_flags = SDrawnTransform::kEveryPass});
}

// The distances are worked out at the x87's precision and stored. Retail has no panning camera,
// and the game is never in the editor, whose hidden actors the original passed over.
// A destroyed local hero is left off the list, his parts drawn alone (the decomp's
// NOCTURNE_AUTHENTIC_DESTROYED_HERO).
// While a dynamic light is added, an actor due in its pass is listed too.
// deferred: listing an actor due in the dynamic lights' pass while the goggles are on, with the
//   goggles
// deferred: listing the local hero only while netplay has it in the world (the decomp's
//   nocturne_net_respawn_hero_in_world), with CNetGame's sessions (the decomp's
//   NOCTURNE_AUTHENTIC_NETPLAY)
// deferred: the time the list took, in profile mode, with processHotkeys
// nocedit 0x0056fbd0
void CDemonSet::buildDisplayList(std::uint32_t dirty_flags_mask) {
    common::CVector3f camera;
    owners_.renderer.getCameraOriginWorld(&camera);
    std::vector<SDisplayEntry> entries;
    const std::uint32_t listed =
        kAlwaysDrawnPasses | (dynamic_lights_.empty() ? 0U : SDrawnTransform::kDynamicLightPass) |
        (spotlights_.empty() ? 0U : kSpotlightPasses);
    for (CDemonActor *actor : renderable_actors_) {
        if (actor == local_hero_) {
            continue;
        }
        SDrawnTransform drawn = actor->getDrawnTransform();
        if (dirty_flags_mask == kAllPasses) {
            drawn.dirty_flags = kAllPasses;
        }
        if (!isWhereDrawn(*actor)) {
            drawn.dirty_flags |= dirty_flags_mask;
        }
        actor->setDrawnTransform(drawn);
        if ((drawn.dirty_flags & listed) == 0) {
            continue;
        }
        CBoundingBox3D box;
        actor->getBoundingBox(&box);
        common::CVector3f centre = box.getCentre();
        common::CVector3f world;
        actor->localToWorldPoint(&world, &centre);
        entries.push_back(
            {.actor = actor,
             .distance_squared = common::extendedDistanceSquared(camera, world).toFloat()});
    }
    common::watcomQsort(std::span(entries), kOriginalDisplayEntrySize, qsortByDisplayListEntry);
    sorted_render_actors_.clear();
    // The original drew a hero blown or torn apart frozen and whole where he died; his parts are
    // actors of their own.
    if (local_hero_ != nullptr &&
        local_hero_->getLifecycleState() != EActorLifecycleState::kDestroyed) {
        sorted_render_actors_.push_back(local_hero_);
    }
    for (const SDisplayEntry &entry : entries) {
        sorted_render_actors_.push_back(entry.actor);
    }
}

void CDemonSet::setLocalHero(CDemonActor *local_hero) {
    local_hero_ = local_hero;
}

std::span<CDemonActor *const> CDemonSet::getSortedRenderActors() const {
    return sorted_render_actors_;
}

} // namespace nocturne::core
