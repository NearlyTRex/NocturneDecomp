// =============================================================================
// CUTSCENE SIMULATION SUPPORT — see cutscene_sim_support.h
// =============================================================================

#include "cutscene_sim_support.h"

#include <cstdio>
#include <cstring>

namespace cutscene_sim_support {

Stand stand;

namespace {

CGame s_game = {};
CScript s_script = {};
CDemonSet s_set = {};
std::vector<SScriptLine> s_lines;
std::vector<std::string> s_texts;
std::vector<std::unique_ptr<CCharacter>> s_characters;
std::vector<std::unique_ptr<CDemonActor>> s_actors;
CCharacter_full_vtable s_vtable = {};

// What CCharacter::setWalkTarget leaves for the simulation to read.
void set_walk_target(CCharacter *walker, CDemonActor *target, float min_distance,
                     float max_distance) {
    stand.walks.push_back({walker, target, min_distance, max_distance});
    walker->walk_to_target = target;
    walker->walk_state = WALK_STATE_WALKING;
}

void place(CDemonActor &actor, const char *name, float x, float z) {
    std::snprintf(actor.actor_name, sizeof(actor.actor_name), "%s", name);
    actor.location.position = {x, 0.0f, z};
    stand.actors[name] = &actor;
}

bool is_character(const CDemonActor *actor) {
    for (const auto &character : s_characters) {
        if (&character->base == actor)
            return true;
    }
    return false;
}

} // namespace

CGame &game() {
    return s_game;
}

void set_script(const std::vector<std::string> &lines, int next) {
    s_texts = lines;
    s_lines.assign(lines.size(), SScriptLine());
    for (std::size_t i = 0; i < lines.size(); i++)
        s_lines[i].text = s_texts[i].empty() ? nullptr : s_texts[i].data();
    s_script.parsed_lines = s_lines.data();
    s_script.parsed_line_count = (int)lines.size();
    s_script.next_cmd = next;
    g_CScriptPtr = &s_script;
}

void set_next_line(int next) {
    s_script.next_cmd = next;
}

CCharacter *add_character(const char *name, float x, float z) {
    s_characters.push_back(std::make_unique<CCharacter>());
    CCharacter *character = s_characters.back().get();
    place(character->base, name, x, z);
    s_vtable._uc.setWalkTarget = &set_walk_target;
    character->base.vtable._uc = &s_vtable;
    s_set.characters[s_set.character_count++] = character;
    g_CDemonSetPtr = &s_set;
    return character;
}

CDemonActor *add_actor(const char *name, float x, float z) {
    s_actors.push_back(std::make_unique<CDemonActor>());
    CDemonActor *actor = s_actors.back().get();
    place(*actor, name, x, z);
    return actor;
}

void clear_world() {
    s_set.character_count = 0;
    s_characters.clear();
    s_actors.clear();
    s_lines.clear();
    s_texts.clear();
    s_script = CScript();
    s_game = CGame();
    // Path maps that have answered no one anywhere near.
    for (CPathMap &map : g_PathMapCache) {
        map = CPathMap();
        map.cached_world_position = {-1000.0f, -1000.0f, -1000.0f};
    }
    g_CScriptPtr = nullptr;
    g_CDemonSetPtr = nullptr;
}

} // namespace cutscene_sim_support

using cutscene_sim_support::stand;

[[noreturn]] void cutscene_sim_support_exit(int status) {
    throw cutscene_sim_support::Exited{status};
}

// --- the game's globals ------------------------------------------------------

CScript *g_CScriptPtr = nullptr;
CDemonSet *g_CDemonSetPtr = nullptr;
CPathMap g_PathMapCache[12] = {};
CEventList *g_CEventListPtr = nullptr;
CLevelLoader *g_CLevelLoaderPtr = nullptr;
CDemonMission *g_CDemonMissionPtr = nullptr;
char g_CurrentSaveFile[256] = {};
int g_GlobalDeltaTimeInt = 0;
CDemonActorType g_CDemonActorClassInfo = {};
CDemonActorType g_CCharacterClassInfo = {};

// --- what the simulation calls -------------------------------------------------

CDemonActor *__cdecl core_script_cpp_getActor_FUN_005594e0(char *actor_specifier, uint,
                                                           CDemonActorType *) {
    const auto found = stand.actors.find(actor_specifier);
    return found == stand.actors.end() ? nullptr : found->second;
}

CDemonActor *__cdecl core_actor_cpp_castToClassHash_FUN_0040c790(CDemonActor *actor_ptr, uint) {
    return cutscene_sim_support::is_character(actor_ptr) ? actor_ptr : nullptr;
}

void __cdecl core_event_cpp_CEventList_resetGameFlags_FUN_004b0460(CEventList *) {
    stand.calls.push_back("resetGameFlags");
}

void __cdecl core_level_cpp_CLevelLoader_show_FUN_00503dc0(CLevelLoader *, int, int, int) {
    stand.calls.push_back("show");
}

void __cdecl core_mission_cpp_CDemonMission_load_FUN_00522d90(CDemonMission *,
                                                              char *mission_filename, int) {
    stand.calls.push_back(std::string("load ") + mission_filename);
}

int __cdecl core_mission_cpp_CDemonMission_createHeros_FUN_00524a80(CDemonMission *, CCharacter *) {
    stand.calls.push_back("createHeros");
    return stand.heroes;
}

int __cdecl core_mission_cpp_CDemonMission_startMission_FUN_00524760(CDemonMission *) {
    stand.calls.push_back("startMission");
    return 1;
}

void __cdecl core_mission_cpp_CDemonMission_run_FUN_00524420(CDemonMission *) {
    stand.calls.push_back("run");
    if (stand.run)
        stand.run();
}
