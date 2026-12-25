#include "common/error/error.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/event/eventlist.h"
#include "core/loadingscreen.h"
#include "core/location.h"
#include "core/mission/demonmission.h"
#include "core/set/demonset.h"
#include "support/newmsg/newmsg.h"

#include <cstddef>
#include <format>
#include <memory>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// The most actors a set can hold.
constexpr std::size_t kMaxSetActors = 2000;

} // namespace

// The original read past its names for a set it didn't have.
// nocedit 0x00523fb0
void CDemonMission::loadSet(int set_index) {
    if (set_index == current_set_index_) {
        return;
    }
    if (set_index < 0 || static_cast<std::size_t>(set_index) >= set_names_.size()) {
        common::displayErrorAndQuit(
            std::format("CDemonMission::loadSet - the mission has no set {}", set_index));
    }
    current_set_index_ = set_index;
    owners_.set.load(set_names_[static_cast<std::size_t>(set_index)]);
    buildSetActorList();
    if (!actors_prepared_) {
        prepareAllActors();
    }
    for (CDemonActor *actor : owners_.set.getActors()) {
        actor->updateCollisionData(owners_.set);
    }
}

// The loading screen moves on as the first quarter, half and three quarters are set up, once for
// each of those a count falls on, so twice at once for some short lists.
// deferred: setting a hero up as the local hero in a network game, with CNetGame's sessions (the
//   decomp's NOCTURNE_AUTHENTIC_NETPLAY)
// nocedit 0x00523cf0
void CDemonMission::prepareAllActors() {
    const std::string step(owners_.messages.getLocalizedString("Setting up actors"));
    owners_.loading_screen.update(step, false);
    const std::size_t count = actors_.size();
    std::size_t prepared = 0;
    for (const std::unique_ptr<CDemonActor> &actor : actors_) {
        actor->setup();
        ++prepared;
        for (const std::size_t point : {count / 4, count / 2, count * 3 / 4}) {
            if (prepared == point) {
                owners_.loading_screen.update(step, false);
            }
        }
    }
    actors_prepared_ = true;
}

// nocedit 0x00523e60
// bw1 0x0051b420
// bw2 0x004fc4c0
// bw3 0x004f6bf0
void CDemonMission::buildSetActorList() {
    std::vector<CDemonActor *> in_set;
    for (const std::unique_ptr<CDemonActor> &actor : actors_) {
        if (actor->getLocation().area_id != current_set_index_) {
            continue;
        }
        if (in_set.size() >= kMaxSetActors) {
            common::displayErrorAndQuit(
                "CDemonMission::buildSetActorList - Too many actors in current set!");
        }
        in_set.push_back(actor.get());
    }
    giveSetActors(std::move(in_set));
}

// The actors marked to delete go, then the set's are listed again, so one whose creation event
// comes appears.
// deferred: a pending teleport putting the local hero at its place and, in another set,
//   "Changing sets..." shown while that set loads with its lights and scene and the script's
//   focus marked changed; BW1 and BW3 blank the frames instead and BW2 shows nothing, with
//   setTeleportTarget; the enhanced game teleports every placed hero, not only the local one
//   (the decomp's NOCTURNE_AUTHENTIC_NETPLAY)
// nocedit 0x00524250
// bw1 0x0051b8d0
// bw2 0x004fc940
// bw3 0x004f70a0
void CDemonMission::process() {
    for (const CDemonActor *actor : std::exchange(delete_queue_, {})) {
        removeActor(*actor);
    }
    buildActiveSetActorList();
}

// An actor whose creation event is "none" in any case, or empty, needs only its chance.
// nocedit 0x00524120
// bw1 0x0051b7b0
// bw2 0x004fc820
// bw3 0x004f6f80
void CDemonMission::buildActiveSetActorList() {
    std::vector<CDemonActor *> in_set;
    for (const std::unique_ptr<CDemonActor> &actor : actors_) {
        if (actor->getLocation().area_id != current_set_index_) {
            continue;
        }
        if (actor->getLifecycleState() == EActorLifecycleState::kNotCreated &&
            isCreationDue(*actor)) {
            actor->setLifecycleState(owners_.actor.randomChance(actor->getCreateProbability()) != 0
                                         ? EActorLifecycleState::kCreated
                                         : EActorLifecycleState::kDestroyed);
        }
        if (actor->getLifecycleState() != EActorLifecycleState::kCreated) {
            continue;
        }
        if (in_set.size() >= kMaxSetActors) {
            common::displayErrorAndQuit(
                "CDemonMission::buildActiveSetActorList - Too many actors in current set!");
        }
        in_set.push_back(actor.get());
    }
    giveSetActors(std::move(in_set));
}

bool CDemonMission::isCreationDue(const CDemonActor &actor) const {
    const std::string &event = actor.getCreateEvent();
    return event.empty() || common::equalsIgnoringAsciiCase(event, "none") ||
           owners_.events.evaluateCondition(event);
}

void CDemonMission::giveSetActors(std::vector<CDemonActor *> actors) {
    owners_.set.setActors(std::move(actors));
    owners_.set.buildCollidableActorList();
    owners_.set.buildActorTypeLists();
}

std::span<const std::string> CDemonMission::getSetNames() const {
    return set_names_;
}

int CDemonMission::getCurrentSetIndex() const {
    return current_set_index_;
}

} // namespace nocturne::core
