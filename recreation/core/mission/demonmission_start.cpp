#include "common/error/error.h"
#include "core/actor/demonactor.h"
#include "core/actor/notported.h"
#include "core/event/eventlist.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/loadingscreen.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"

#include <algorithm>
#include <format>
#include <memory>

namespace nocturne::core {

// deferred: the local hero being the one netplay gives this machine, and the set loaded being
//   the area netplay respawns it in (the decomp's nocturne_net_respawn_world_area), with
//   CNetGame's sessions
// deferred: clearing the pending teleport to area -1 at the origin, with setTeleportTarget
// deferred: clearing the letterbox, with CGame's readers of it
// nocedit 0x00524760
bool CDemonMission::startMission() {
    if (hero_count_ < 1) {
        owners_.editor_tools.showError("Can't run mission - no heros");
        return false;
    }
    const CHero *hero = getHero(0);
    if (hero == nullptr) {
        owners_.editor_tools.showError("Can't run mission - no local hero");
        return false;
    }
    prepareAllActors();
    owners_.events.reset();
    loadSet(hero->getLocation().area_id);
    owners_.loading_screen.update(owners_.messages.getLocalizedString("Loading script"), false);
    if (!loadScript(owners_.game.is_loading)) {
        return false;
    }
    owners_.script.initRuntime();
    owners_.script.executeInitSection();
    owners_.set.clearCameraSwitchCooldown();
    return true;
}

// deferred: the set loaded being the area netplay respawns the hero in (the decomp's
//   nocturne_net_respawn_world_area), with CNetGame's sessions
// After the session the hero is taken off the list and reset, the mission is cleared, and the
// hero goes with it.
// deferred: going on to the mission an ended session asked for, the hero kept for it, with its
//   act's stats, a loading screen and a key to continue away from headquarters, its prompt
//   placed by the front end's layout (the decomp's nocturne_continue_prompt), with
//   displayActStats and the next mission's load
// deferred: finishing the act once it is complete, with finishAct and the act's completion
// deferred: netplay agreeing on the next mission and skipping the key to continue (the decomp's
//   nocturne_net_mission_*), with CNetGame's sessions
// nocedit 0x00524420
void CDemonMission::run(CGame &game, const SGameSessionOwners &session) {
    if (hero_count_ < 1) {
        common::displayErrorAndQuit("CDemonMission::run - hero list empty");
    }
    const CHero *hero = getHero(0);
    if (hero == nullptr) {
        common::displayErrorAndQuit("CDemonMission::run - no gLocalHero");
    }
    loadSet(hero->getLocation().area_id);
    pending_mission_name_.clear();
    buildActiveSetActorList();
    const bool ended = game.runGameSession(session) != 0;
    CHero *local = getHero(0);
    const std::unique_ptr<CDemonActor> kept = removeActorFromList(*local);
    local->reset();
    clearMissionData();
    std::ranges::replace(heroes_, local, nullptr);
    if (ended && !pending_mission_name_.empty()) {
        quitNotPorted("CDemonMission", "run's next mission");
    }
}

// nocedit 0x005235b0
bool CDemonMission::loadScript(bool is_loading) {
    return owners_.script.loadScript(std::format("{}.scr", mission_name_), is_loading);
}

} // namespace nocturne::core
