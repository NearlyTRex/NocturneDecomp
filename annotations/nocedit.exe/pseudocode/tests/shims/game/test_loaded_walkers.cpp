// =============================================================================
// LOADED WALKERS — scripted walks across a save
// =============================================================================
//
// A set of NPCs and heroes, each given a class through class_support and a
// motion from one motion list. setDesiredStateByName records what each
// character was told.

#include "class_support.h"
#include "game/loaded_walkers.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <cstdio>
#include <map>
#include <memory>
#include <string>

CDemonActorType g_CCharacterClassInfo = {};
CDemonActorType g_CNPCClassInfo = {};

namespace {

CDemonActorType s_hero_type = {};

std::map<const CMotionController *, std::string> s_told; // by setDesiredStateByName

// The last two motions name a state past the list's and one before it.
enum Motion { kStand, kWalk, kRun, kTalk, kStateless, kUnstated };

CMotionList *motion_list() {
    static std::unique_ptr<CMotionList> list(new CMotionList());
    const char *states[] = {"STAND", "Walk", "RUN", "TALK"};
    list->state_count = 4;
    for (int i = 0; i < 4; i++) {
        std::snprintf(list->state_names[i], sizeof(list->state_names[i]), "%s", states[i]);
        list->motions[i].state_index = i;
    }
    list->motions[kStateless].state_index = list->state_count;
    list->motions[kUnstated].state_index = -1;
    list->motion_count = kUnstated + 1;
    return list.get();
}

struct World {
    std::unique_ptr<CDemonSet> set{new CDemonSet()};
    std::unique_ptr<CNPC> npcs[4];
    std::unique_ptr<CHero> hero{new CHero()};
    CDemonActor_vtable vtable = {};

    World() {
        g_CCharacterClassInfo = class_support::make("CCharacter", 0x100);
        g_CNPCClassInfo = class_support::make("CNPC", 0x200, &g_CCharacterClassInfo);
        s_hero_type = class_support::make("CHero", 0x300, &g_CCharacterClassInfo);
        vtable.getActorType = class_support::actor_type;
        class_support::types.clear();
        s_told.clear();
        for (std::unique_ptr<CNPC> &npc : npcs) {
            npc.reset(new CNPC());
            add(&npc->base, &g_CNPCClassInfo);
        }
        add(&hero->base, &s_hero_type);
    }

    void add(CCharacter *character, CDemonActorType *type) {
        character->base.vtable._ub = &vtable;
        character->model.base.motion_list_ptr = motion_list();
        class_support::types[&character->base] = type;
        set->actors[set->actor_count++] = &character->base;
    }
};

void playing(CCharacter *character, int motion) {
    character->model.base.current_motion_index = motion;
}

std::string told(CCharacter *character) {
    std::map<const CMotionController *, std::string>::const_iterator it =
        s_told.find(&character->model.base);
    return (it != s_told.end()) ? it->second : std::string();
}

} // namespace

void __cdecl core_motion_cpp_CMotionController_setDesiredStateByName_FUN_0052db90(
    CMotionController *this_ptr, char *state_name, int force_immediate) {
    s_told[this_ptr] = std::string(state_name) + (force_immediate != 0 ? "!" : "");
}

// An NPC loaded walking or running with nowhere to go stands at once; one
// still walking somewhere, standing, or doing anything else is left alone.
NOCTURNE_TEST(an_npc_loaded_mid_walk_with_nowhere_to_go_stands) {
    World world;
    CDemonActor target = {};
    CDoor *door = reinterpret_cast<CDoor *>(&target);
    playing(&world.npcs[0]->base, kWalk);
    playing(&world.npcs[1]->base, kRun);
    playing(&world.npcs[2]->base, kWalk);
    world.npcs[2]->base.walk_to_target = &target;
    playing(&world.npcs[3]->base, kWalk);
    world.npcs[3]->base.door_target = door;
    playing(&world.hero->base, kWalk);

    nocturne_stand_loaded_walkers(world.set.get());
    CHECK_EQ(told(&world.npcs[0]->base), std::string("STAND!"));
    CHECK_EQ(told(&world.npcs[1]->base), std::string("STAND!"));
    CHECK(told(&world.npcs[2]->base).empty());
    CHECK(told(&world.npcs[3]->base).empty());
    CHECK(told(&world.hero->base).empty());
}

NOCTURNE_TEST(an_npc_not_in_a_walking_motion_is_left_alone) {
    World world;
    playing(&world.npcs[0]->base, kStand);
    playing(&world.npcs[1]->base, kTalk);
    playing(&world.npcs[2]->base, kStateless);
    playing(&world.npcs[3]->base, kUnstated);
    nocturne_stand_loaded_walkers(world.set.get());
    nocturne_stand_loaded_walkers(nullptr);
    CHECK(s_told.empty());

    // Outside the list's motions, before its motion list is set, or still
    // known only by its saved name.
    playing(&world.npcs[0]->base, kUnstated + 1);
    playing(&world.npcs[1]->base, kWalk);
    world.npcs[1]->base.model.base.motion_list_ptr = nullptr;
    playing(&world.npcs[2]->base, kWalk);
    std::snprintf(world.npcs[2]->base.model.base.current_motion_name,
                  sizeof(world.npcs[2]->base.model.base.current_motion_name), "%s", "walk");
    playing(&world.npcs[3]->base, -1);
    nocturne_stand_loaded_walkers(world.set.get());
    CHECK(s_told.empty());
}

NOCTURNE_TEST_MAIN()
