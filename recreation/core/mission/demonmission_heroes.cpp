#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/heroplaceholder.h"
#include "core/location.h"
#include "core/mission/demonmission.h"
#include "core/set/demonset.h"
#include "shape/edittool/editortools.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <memory>
#include <span>
#include <utility>

namespace nocturne::core {

// The original also quit when the index was past the hero count or its hero was already made,
// which createHeros never asks for.
// deferred: giving a newly built player hero the weapon its class attacks with, by hero type: the
//   Colonel's pistol, an empty slot for Haystack and Ice Pick, and Scat's network pistol (the
//   decomp's hero_weapon.h nocturne_hero_default_weapon, NOCTURNE_AUTHENTIC_HERO_WEAPON), with the
//   weapon classes
// deferred: putting every hero's shoves, grab hold, Gabriella's throw, switch, pump, mask, ladder
//   and held presses, Moloch's attacks and the Colonel's aim back at rest as the first hero is
//   built (the decomp's hero_*_reset calls, NOCTURNE_AUTHENTIC_HERO_ACTIONS), with
//   CColonel::process, CGabriella::process, CHero::tryInteract for Moloch's attacks, and the grab
//   escape and shoves in CHero
// deferred: a network game's session and respawn placeholder reset as the first hero is built,
//   and a later hero with no placeholder of its own made at the first one's (the decomp's
//   NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions and respawns
// nocedit 0x00524920
// bw2 0x004fcf70
bool CDemonMission::createOneHero(std::size_t index, EHeroType hero_type,
                                  std::unique_ptr<CHero> existing_hero) {
    const auto found = std::ranges::find_if(actors_, [index](const auto &actor) {
        const auto *placeholder = castToClass<CHeroPlaceholder>(actor.get());
        return placeholder != nullptr && std::cmp_equal(placeholder->getIndex(), index);
    });
    if (found == actors_.end()) {
        owners_.editor_tools.showError(
            std::format("Can't find hero placeholder for hero {}", index));
        return false;
    }
    const auto &placeholder = dynamic_cast<const CHeroPlaceholder &>(**found);
    std::unique_ptr<CHero> hero;
    if (existing_hero == nullptr) {
        hero = placeholder.createHero(hero_type, owners_.actor, *this);
    } else {
        hero = std::move(existing_hero);
        CLocation location = placeholder.getLocation();
        common::CVector3f orientation = placeholder.getOrientation();
        hero->setPositionAndOrientation(&location.position, &orientation);
        location = hero->getLocation();
        location.area_id = placeholder.getLocation().area_id;
        hero->setLocation(location);
        hero->getModel().jumpToMotion(0, 0.0F);
        hero->setWalkTarget(nullptr, 0.0F, 0.0F);
    }
    heroes_.at(index) = hero.get();
    addActorToList(std::move(hero));
    return true;
}

// deferred: making each network player's hero, and noting which is this machine's, with CNetGame
// deferred: giving the hero the game's aim mode, with the hero's aiming
// deferred: rebuilding the set's actor lists after, with the set's per-frame readers
// deferred: reviving a hero carried into the next mission: its most hit points back, a
//   destroying death undone and STAND forced (the decomp's hero_death.h nocturne_hero_revive,
//   under NOCTURNE_AUTHENTIC_NETPLAY), with CCharacter::getDeathState
// nocedit 0x00524a80
// bw1 0x0051c0a0
// bw2 0x004fd0e0
// bw3 0x004f7880
bool CDemonMission::createHeros(std::unique_ptr<CHero> existing_hero) {
    heroes_.fill(nullptr);
    hero_count_ = 1;
    if (!createOneHero(0, owners_.game.hero_number, std::move(existing_hero))) {
        return false;
    }
    heroes_.front()->setControlType(EHeroControlType::kPlayer);
    for (auto placeholder = actors_.begin(); placeholder != actors_.end();) {
        if (isOfClass(placeholder->get(), "CHeroPlaceholder")) {
            removeActor(**placeholder);
            placeholder = actors_.begin();
        } else {
            ++placeholder;
        }
    }
    owners_.set.setLocalHero(heroes_.front());
    return true;
}

int CDemonMission::getHeroCount() const {
    return hero_count_;
}

CHero *CDemonMission::getHero(std::size_t index) const {
    return heroes_.at(index);
}

std::span<CHero *const> CDemonMission::getHeroes() const {
    return std::span(heroes_).first(static_cast<std::size_t>(hero_count_));
}

void CDemonMission::setHeroes(std::span<CHero *const> heroes) {
    const std::span<CHero *const> kept = heroes.first(std::min(heroes.size(), kMaxHeroes));
    heroes_.fill(nullptr);
    std::ranges::copy(kept, heroes_.begin());
    hero_count_ = static_cast<int>(kept.size());
    owners_.set.setLocalHero(heroes_.front());
}

CHero *CDemonMission::getLocalHero() const {
    return heroes_.front();
}

} // namespace nocturne::core
