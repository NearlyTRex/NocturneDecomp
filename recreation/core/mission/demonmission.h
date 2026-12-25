#pragma once

#include "common/fwd.h"
#include "core/actor/actorlookup.h"
#include "core/actor/actormission.h"
#include "core/fwd.h"
#include "engine/fwd.h"
#include "shape/fwd.h"
#include "support/fwd.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// What a mission reads its file with, makes its actors from, draws the C library's random numbers
// from, shows its loading on, asks about a missing hero with, picks its hero by, loads its sets
// into, and starts its script and events with.
struct SMissionOwners {
    const engine::CDosIo &dosio;
    const support::CNewMsg &messages;
    const CGame &game;
    CActor &actor;
    common::CWatcomRandom &crt_random;
    ILoadingScreen &loading_screen;
    CDemonSet &set;
    engine::CTexture &textures;
    shape::CEditorTools &editor_tools;
    const shape::SPickListOwners &pick_list;
    CScript &script;
    CEventList &events;
    // The blood its file ends with.
    CGore &gore;
};

// The mission: its file, and the actors it places, in the order its file lists them.
class CDemonMission : public IActorLookup, public IActorMission {
public:
    // The most heroes a mission can hold.
    static constexpr std::size_t kMaxHeroes = 4;

    explicit CDemonMission(const SMissionOwners &owners);
    ~CDemonMission() override;
    CDemonMission(const CDemonMission &) = delete;
    CDemonMission &operator=(const CDemonMission &) = delete;
    CDemonMission(CDemonMission &&) = delete;
    CDemonMission &operator=(CDemonMission &&) = delete;

    // No mission loaded, no actors, and none waiting to be loaded.
    void reset();
    void clearMission();
    // Reads world\mission_filename, showing the loading screen's next step, then makes sure the
    // mission has a place for its first hero. A missing file is fatal.
    void load(std::string_view mission_filename, bool keep_assets);
    // Replaces the mission with the one the text holds, freeing the loaded models and textures
    // first unless keep_assets is set. A version this game can't read, a class unknown or newer
    // than the game's, or actor counts that don't add up, is fatal.
    void readMissionFile(common::CTextScanner &scanner, bool keep_assets);
    // Frees the textures, and the models the mission's actors loaded.
    void freeAllAssets();
    // While the mission file is read, the carried items it lists, in order: one not named as asked,
    // or none left, is fatal.
    [[nodiscard]] std::unique_ptr<CDemonActor>
    getNextLoadedInventoryActor(std::string_view name) override;
    // Writes the mission as readMissionFile reads it, at its newest version, the actors set up
    // first if they aren't, then the gore after them. More than 2000 actors and carried items is
    // fatal.
    void writeFile(CSaveText &save);
    // Quoted by name; one that isn't, or can't be read to the end of its line, is fatal.
    [[nodiscard]] CDemonActor *loadActor(common::CTextScanner &scanner, const CDemonActor &owner,
                                         std::string_view description) const override;
    // To the end of the list.
    void addActorToList(std::unique_ptr<CDemonActor> actor) override;
    // Takes the actor off the list and hands it back; null when it wasn't on it.
    std::unique_ptr<CDemonActor> removeActorFromList(const CDemonActor &actor_ptr);
    // Takes the actor off the list and destroys it, if it is on it; a hero is no longer one of the
    // mission's heroes, and flies no longer follow it.
    void removeActor(const CDemonActor &actor);
    // Destroys every actor, first to last, leaving no heroes.
    void removeAllActors();
    [[nodiscard]] CDemonActor *findActorByName(std::string_view name) const override;
    void releaseSpeaker(const CDemonActor &actor) override;
    void setTeleportTarget(CLocation *teleport_target);
    void markActorToDelete(CDemonActor &actor) override;
    void process();
    // Loads the set the hero is in, gives it the actors created so far, and plays the session, then
    // each mission it chains to; the act the script ended is finished once they end.
    void run(CGame &game, const SGameSessionOwners &session);
    // Asks for the mission to load next, by name.
    void setMissionName(std::string_view name);
    // Names the actor after its class, without the leading 'C', and one more than the highest
    // number following that in any actor's name, counting on past names already taken.
    void generateActorName(CDemonActor &actor) const;
    // Sets the actors up, loads the set the hero is in, then loads the mission's script and runs
    // its initSection. False, after an error box, with no hero, or when the script won't load.
    [[nodiscard]] bool startMission();
    // world\<mission name>.scr, checked unless a saved game is being loaded.
    [[nodiscard]] bool loadScript(bool is_loading);
    // Loads the set of that number, unless it is loaded already, gives it the actors in it, and
    // sets every actor up the first time a set loads. A set the mission doesn't name is fatal.
    void loadSet(int set_index);
    // Sets every actor up, showing the loading screen's progress.
    void prepareAllActors();
    // Puts the game's hero at the place for the first hero: the hero given, or a new one when none
    // is, then takes away every hero placeholder. False, the hero given destroyed, when there is
    // no place for it.
    [[nodiscard]] bool createHeros(std::unique_ptr<CHero> existing_hero);
    // The heroes a save names, first to last, from the actors already on the list; those past
    // kMaxHeroes are left out. The first is the set's local hero.
    void setHeroes(std::span<CHero *const> heroes);
    // The enemies that are no longer alive.
    [[nodiscard]] int countDamageableEnemies() const;

    [[nodiscard]] bool isInEditor() const;
    // -1 until a mission file is read.
    [[nodiscard]] int getMissionVersionNum() const;
    [[nodiscard]] const std::string &getMissionName() const;
    // The mission a script or menu asked for next; empty when none is waiting.
    [[nodiscard]] const std::string &getPendingMissionName() const;
    // The actors in list order.
    [[nodiscard]] std::span<const std::unique_ptr<CDemonActor>> getActors() const;
    // How many heroes createHeros asked for.
    [[nodiscard]] int getHeroCount() const;
    // The hero of that number, the first being 0; null when it hasn't been made.
    [[nodiscard]] CHero *getHero(std::size_t index) const;
    [[nodiscard]] std::span<CHero *const> getHeroes() const override;
    [[nodiscard]] CHero *getLocalHero() const override;
    // The sets the mission file names, the first being 0.
    [[nodiscard]] std::span<const std::string> getSetNames() const;
    // The set loaded, or -1 when none is since the mission was read.
    [[nodiscard]] int getCurrentSetIndex() const;

private:
    // run's sessions, until one ends without chaining on or a mission chained to won't start.
    void runMissions(CGame &game, const SGameSessionOwners &session);
    // Gives the set the actors whose place is in it, in list order.
    void buildSetActorList();
    // As buildSetActorList, but only actors that have been created. One not yet created is
    // created, or destroyed, by its chance once its creation event holds.
    void buildActiveSetActorList();
    [[nodiscard]] bool isCreationDue(const CDemonActor &actor) const;
    // Makes them the set's actors, and has it sort them into its lists.
    void giveSetActors(std::vector<CDemonActor *> actors);
    [[nodiscard]] std::string generateUniqueActorName(std::string_view base_name) const;
    void clearMissionData();
    // Notes the version each class's fields were saved in.
    void readActorTypes(common::CTextScanner &scanner);
    // Unless a hero placeholder for the first hero is there, offers to turn a hero into one.
    void ensureHeroPlaceholder();
    // Puts the hero given, or a new one of the type, at the place for that hero and adds it to
    // the list. False, showing an error, when there is no such place.
    bool createOneHero(std::size_t index, EHeroType hero_type,
                       std::unique_ptr<CHero> existing_hero);

    SMissionOwners owners_;
    bool is_in_editor_ = false;
    int mission_version_num_ = -1;
    std::string mission_name_;
    std::string pending_mission_name_;
    std::vector<std::unique_ptr<CDemonActor>> actors_;
    // Those to destroy as the next frame starts.
    std::vector<const CDemonActor *> delete_queue_;
    std::vector<std::string> set_names_;
    // Zero, as the original's began, until a mission file is read.
    int current_set_index_ = 0;
    bool actors_prepared_ = false;
    // Where the carried items not yet claimed start, while a file that lists them is read.
    std::optional<std::size_t> carried_start_;
    int hero_count_ = 0;
    // On the list, which owns them.
    std::array<CHero *, kMaxHeroes> heroes_{};
};

} // namespace nocturne::core
