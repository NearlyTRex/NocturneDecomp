#include "common/error/error.h"
#include "common/text/path.h"
#include "core/actor/demonactor.h"
#include "core/event/eventlist.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/level/levelloader.h"
#include "core/loadingscreen.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "engine/package/gamecontent.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <memory>
#include <string>

namespace nocturne::core {
namespace {

// The loading screen of a mission chained to: its updates, and the picture it shows after a set
// missions start from.
constexpr int kChainedLoadingFrames = 9;
constexpr int kChainedLoadingPicture = 1;

} // namespace

// deferred: the local hero being the one netplay gives this machine, and the set loaded being
//   the area netplay respawns it in (the decomp's nocturne_net_respawn_world_area,
//   NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions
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

// After each session the hero is taken off the list and reset, and the mission is cleared. A
// session that ended asking for another mission goes on to it with the same hero; otherwise the
// hero goes with the mission. Leaving a set the packages' [sets] make a place missions start
// from, as the original's hq.geo was, the next mission loads behind the loading picture and goes
// straight on. Leaving any other, it loads with the loading indicator in a window, over the act's
// stats when the set's layout is one a package has, and waits as the packages say once it has
// started. The act's time and kills are counted only when the stats show, so BW2, which has none,
// leaves them uncounted. Once the missions end, an act the script ended is finished. The prompt
// to continue is CGame::waitToContinue's, placed and scaled in the layout's corner as the
// enhanced game's is (the decomp's NOCTURNE_AUTHENTIC_MENU).
// dropped: CBitFont::drawTextRight, the shipped prompt's right-aligned draw, which
//   waitToContinue's scaled draw at the layout's corner replaces
// deferred: the set loaded being the area netplay respawns the hero in (the decomp's
//   nocturne_net_respawn_world_area), with CNetGame's sessions
// deferred: netplay agreeing on the next mission and skipping the key to continue (the decomp's
//   nocturne_net_mission_*, NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions
// deferred: BW1-3's field notes cleared once the missions end, with CFieldNotes::clear
// nocedit 0x00524420
// bw1 0x0051bad0
// bw2 0x004fcb00
// bw3 0x004f72a0
void CDemonMission::run(CGame &game, const SGameSessionOwners &session) {
    runMissions(game, session);
    if (game.act_end != EActEnd::None) {
        game.finishAct(session.messages);
    }
}

void CDemonMission::runMissions(CGame &game, const SGameSessionOwners &session) {
    while (true) {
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
        const std::string set_name(
            common::pathStem(set_names_[static_cast<std::size_t>(current_set_index_)]));
        CHero *local = getHero(0);
        std::unique_ptr<CDemonActor> kept = removeActorFromList(*local);
        local->reset();
        clearMissionData();
        std::ranges::replace(heroes_, local, nullptr);
        if (!ended || pending_mission_name_.empty()) {
            return;
        }
        const std::string next = pending_mission_name_;
        const engine::SGameContent &content = game.getContent();
        const engine::SSetMeaning *set = engine::findSetMeaning(content, set_name);
        const bool away = set == nullptr || set->act_stats.has_value();
        const engine::SActStats *layout = set != nullptr && set->act_stats
                                              ? engine::findActStats(content, *set->act_stats)
                                              : nullptr;
        if (layout != nullptr) {
            game.displayActStats(session.messages, *layout);
        }
        session.level_loader.show(kChainedLoadingFrames, away,
                                  away ? CLevelLoader::kRandomImage : kChainedLoadingPicture);
        load(next, false);
        std::unique_ptr<CHero> carried(&dynamic_cast<CHero &>(*kept.release()));
        if (!createHeros(std::move(carried)) || !startMission()) {
            return;
        }
        if (away) {
            game.waitToContinue(session.messages, layout);
        }
    }
}

// nocedit 0x005235b0
bool CDemonMission::loadScript(bool is_loading) {
    return owners_.script.loadScript(std::format("{}.scr", mission_name_), is_loading);
}

} // namespace nocturne::core
