// =============================================================================
// LOADED WALKERS — scripted walks across a save — implementation
// =============================================================================

#include "game/loaded_walkers.h"

#include "core/ascii_case.h"
#include "nocturne.h"
#include "shim_config.h"

#if !NOCTURNE_AUTHENTIC_LOAD_WALK

namespace {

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
        if ((npc == nullptr) || (npc->walk_to_target != nullptr) ||
            (npc->door_target != nullptr)) {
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

#else

extern "C" void nocturne_stand_loaded_walkers(CDemonSet *) {}

#endif // !NOCTURNE_AUTHENTIC_LOAD_WALK
