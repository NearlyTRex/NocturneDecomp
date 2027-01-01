// =============================================================================
// LOADED WALKERS — scripted walks across a save — implementation
// =============================================================================

#include "game/loaded_walkers.h"

#include "core/ascii_case.h"
#include "game/save_block_lines.h"
#include "nocturne.h"
#include "shim_config.h"

#include <cstdio>
#include <cstring>

#if !NOCTURNE_AUTHENTIC_LOAD_WALK

namespace {

// What a walk to no actor, or no door, is written as.
const char *const kNoActor = "(none)";

const char *name_of(const CDemonActor *actor) {
    return (actor != nullptr) ? actor->actor_name : kNoActor;
}

// The mission's actor of that class by that name, or nullptr.
void *find_actor(char *name, uint class_hash) {
    CDemonActor *actor =
        core_mission_cpp_CDemonMission_findActorByName_FUN_00524030(g_CDemonMissionPtr, name);
    if (actor == nullptr) {
        return nullptr;
    }
    return core_actor_cpp_castToClassHash_FUN_0040c790(actor, class_hash);
}

void load_walk(const char *line) {
    char walker_name[64];
    char target_name[64];
    char door_name[64];
    int state = 0;
    float nearest = 0.0f;
    float behind = 0.0f;
    float timeout = 0.0f;
    if ((std::sscanf(line, "\"%63[^\"]\",\"%63[^\"]\",\"%63[^\"]\",%d,%f,%f,%f", walker_name,
                     target_name, door_name, &state, &nearest, &behind, &timeout) != 7) ||
        (state < WALK_STATE_IDLE) || (state > WALK_STATE_NO_PATH)) {
        return;
    }
    CCharacter *walker = (CCharacter *)find_actor(walker_name, g_CCharacterClassInfo.name_hash);
    CDemonActor *target = core_mission_cpp_CDemonMission_findActorByName_FUN_00524030(
        g_CDemonMissionPtr, target_name);
    CDoor *door = (CDoor *)find_actor(door_name, g_CDoorClassInfo.name_hash);
    if ((walker == nullptr) || ((target == nullptr) && (std::strcmp(target_name, kNoActor) != 0)) ||
        ((door == nullptr) && (std::strcmp(door_name, kNoActor) != 0))) {
        return;
    }
    walker->walk_to_target = target;
    walker->door_target = door;
    walker->walk_state = state;
    walker->walk_min_distance = nearest;
    walker->walk_max_distance = behind;
    walker->walk_timeout = timeout;
}

// The state of the motion `motion` is playing, or nullptr while its motion is
// still known only by the name a load gave it.
const char *motion_state(const CMotionController *motion) {
    const CMotionList *list = motion->motion_list_ptr;
    if ((list == nullptr) || (motion->current_motion_name[0] != '\0') ||
        (motion->current_motion_index < 0) ||
        (motion->current_motion_index >= list->motion_count)) {
        return nullptr;
    }
    const int state = list->motions[motion->current_motion_index].state_index;
    if ((state < 0) || (state >= list->state_count)) {
        return nullptr;
    }
    return list->state_names[state];
}

} // namespace

extern "C" void nocturne_stand_loaded_walkers(CDemonSet *set) {
    if (set == nullptr) {
        return;
    }
    for (int i = 0; i < set->actor_count; i++) {
        CCharacter *npc = (CCharacter *)core_actor_cpp_castToClassHash_FUN_0040c790(
            set->actors[i], g_CNPCClassInfo.name_hash);
        if ((npc == nullptr) || (npc->walk_to_target != nullptr) || (npc->door_target != nullptr)) {
            continue;
        }
        const char *state = motion_state(&npc->model.base);
        if ((state != nullptr) &&
            (nocturne_ascii_iequals(state, "WALK") || nocturne_ascii_iequals(state, "RUN"))) {
            core_motion_cpp_CMotionController_setDesiredStateByName_FUN_0052db90(
                &npc->model.base, (char *)"STAND", 1);
        }
    }
}

// The line's last field is whether the walk is a turn on the spot, which here
// its nearest distance alone says.
NocturneBlockLines nocturne_walks_save_lines(const CDemonSet *set) {
    NocturneBlockLines lines;
    for (int i = 0; i < set->actor_count; i++) {
        const CCharacter *walker = (const CCharacter *)core_actor_cpp_castToClassHash_FUN_0040c790(
            set->actors[i], g_CCharacterClassInfo.name_hash);
        if ((walker == nullptr) ||
            ((walker->walk_to_target == nullptr) && (walker->door_target == nullptr))) {
            continue;
        }
        char line[256];
        std::snprintf(line, sizeof(line), "\"%s\",\"%s\",\"%s\",%d,%.9g,%.9g,%.9g,%d",
                      name_of(&walker->base), name_of(walker->walk_to_target),
                      name_of((const CDemonActor *)walker->door_target), walker->walk_state,
                      (double)walker->walk_min_distance, (double)walker->walk_max_distance,
                      (double)walker->walk_timeout, (walker->walk_min_distance < 0.0f) ? 1 : 0);
        lines.push_back(line);
    }
    return lines;
}

void nocturne_walks_load_lines(const NocturneBlockLines &lines) {
    for (const std::string &line : lines) {
        load_walk(line.c_str());
    }
}

#else

extern "C" void nocturne_stand_loaded_walkers(CDemonSet *) {}
NocturneBlockLines nocturne_walks_save_lines(const CDemonSet *) {
    return NocturneBlockLines();
}
void nocturne_walks_load_lines(const NocturneBlockLines &) {}

#endif // !NOCTURNE_AUTHENTIC_LOAD_WALK
