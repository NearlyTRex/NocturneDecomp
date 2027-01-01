// =============================================================================
// LOADED WALKERS — scripted walks across a save
// =============================================================================
//
// A set of NPCs and heroes, each given a class through class_support and a
// motion from one motion list. setDesiredStateByName records what each
// character was told, and the mission finds the set's actors by name.

#include "class_support.h"
#include "game/loaded_walkers.h"
#include "game/save_block_lines.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <cstdio>
#include <map>
#include <memory>
#include <string>

CDemonActorType g_CCharacterClassInfo = {};
CDemonActorType g_CNPCClassInfo = {};
CDemonActorType g_CDoorClassInfo = {};
CDemonMission *g_CDemonMissionPtr = nullptr;

namespace {

CDemonActorType s_hero_type = {};

std::map<const CMotionController *, std::string> s_told; // by setDesiredStateByName
const CDemonSet *s_mission_set = nullptr;                // whose actors the mission has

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

CDemonActor *__cdecl core_mission_cpp_CDemonMission_findActorByName_FUN_00524030(CDemonMission *,
                                                                                 char *name) {
    for (int i = 0; i < s_mission_set->actor_count; i++) {
        if (std::string(s_mission_set->actors[i]->actor_name) == name)
            return s_mission_set->actors[i];
    }
    return nullptr;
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

namespace {

// The world's NPCs and hero by name, with a waypoint and a door beside them.
struct NamedWorld : World {
    CDemonActor waypoint = {};
    std::unique_ptr<CDoor> door{new CDoor()};
    CDemonActorType waypoint_type = class_support::make("CWayPoint", 0x400);

    NamedWorld() {
        g_CDoorClassInfo = class_support::make("CDoor", 0x500);
        const char *names[] = {"Hans", "Moloch", "Colonel", "Haus"};
        for (int i = 0; i < 4; i++)
            name(&npcs[i]->base.base, names[i]);
        name(&hero->base.base, "Stranger");
        waypoint.vtable._ub = &vtable;
        door->base.vtable._ub = &vtable;
        class_support::types[&waypoint] = &waypoint_type;
        class_support::types[&door->base] = &g_CDoorClassInfo;
        name(&waypoint, "WayPoint1");
        name(&door->base, "Elevator");
        set->actors[set->actor_count++] = &waypoint;
        set->actors[set->actor_count++] = &door->base;
        s_mission_set = set.get();
    }

    static void name(CDemonActor *actor, const char *text) {
        std::snprintf(actor->actor_name, sizeof(actor->actor_name), "%s", text);
    }
};

void walk_of(CCharacter &walker, CDemonActor *target, CDoor *door, int state, float nearest,
             float behind, float timeout) {
    walker.walk_to_target = target;
    walker.door_target = door;
    walker.walk_state = (EWalkState)state;
    walker.walk_min_distance = nearest;
    walker.walk_max_distance = behind;
    walker.walk_timeout = timeout;
}

} // namespace

// Written as the recreation writes them: who, where to, through which door, and
// how; only for a character on a walk.
NOCTURNE_TEST(each_walk_is_a_line) {
    NamedWorld world;
    walk_of(world.npcs[0]->base, &world.waypoint, nullptr, 1, 3.0f, 30.0f, -1.0f);
    walk_of(world.npcs[2]->base, nullptr, world.door.get(), 3, 0.1f, 1e30f, 2.5f);
    walk_of(world.hero->base, &world.waypoint, nullptr, 2, -1.0f, 1e30f, -1.0f);

    const NocturneBlockLines lines = nocturne_walks_save_lines(world.set.get());
    CHECK_EQ(lines.size(), (size_t)3);
    CHECK_EQ(lines[0], std::string("\"Hans\",\"WayPoint1\",\"(none)\",1,3,30,-1,0"));
    CHECK_EQ(lines[1],
             std::string("\"Colonel\",\"(none)\",\"Elevator\",3,0.100000001,1.00000002e+30,2.5,0"));
    CHECK_EQ(lines[2],
             std::string("\"Stranger\",\"WayPoint1\",\"(none)\",2,-1,1.00000002e+30,-1,1"));
}

NOCTURNE_TEST(a_saved_walk_is_taken_up_again) {
    NamedWorld saved;
    walk_of(saved.npcs[0]->base, &saved.waypoint, nullptr, 1, 0.1f, 30.0f, -1.0f);
    walk_of(saved.npcs[1]->base, nullptr, saved.door.get(), 2, 3.0f, 1e30f, 2.5f);
    const NocturneBlockLines lines = nocturne_walks_save_lines(saved.set.get());

    NamedWorld world;
    playing(&world.npcs[0]->base, kWalk);
    playing(&world.npcs[2]->base, kWalk);
    nocturne_walks_load_lines(lines);
    const CCharacter &first = world.npcs[0]->base;
    CHECK(first.walk_to_target == &world.waypoint);
    CHECK(first.door_target == nullptr);
    CHECK_EQ((int)first.walk_state, 1);
    CHECK_EQ(first.walk_min_distance, 0.1f);
    CHECK_EQ(first.walk_max_distance, 30.0f);
    CHECK_EQ(first.walk_timeout, -1.0f);
    const CCharacter &second = world.npcs[1]->base;
    CHECK(second.walk_to_target == nullptr);
    CHECK(second.door_target == world.door.get());
    CHECK_EQ((int)second.walk_state, 2);
    CHECK_EQ(second.walk_max_distance, 1e30f);
    CHECK_EQ(second.walk_timeout, 2.5f);

    // Taken up first, a walk isn't stood by the check after it.
    nocturne_stand_loaded_walkers(world.set.get());
    CHECK(told(&world.npcs[0]->base).empty());
    CHECK_EQ(told(&world.npcs[2]->base), std::string("STAND!"));
}

NOCTURNE_TEST(a_walk_that_cannot_be_is_passed_over) {
    NamedWorld world;
    nocturne_walks_load_lines({
        "",
        "\"Hans\",\"WayPoint1\",\"(none)\",1,3,30",          // cut short
        "\"Hans\",\"WayPoint1\",\"(none)\",-1,3,30,-1,0",    // no such state
        "\"Hans\",\"WayPoint1\",\"(none)\",4,3,30,-1,0",     //
        "\"Nobody\",\"WayPoint1\",\"(none)\",1,3,30,-1,0",   // no such actor
        "\"Elevator\",\"WayPoint1\",\"(none)\",1,3,30,-1,0", // not a character
        "\"Hans\",\"Nowhere\",\"(none)\",1,3,30,-1,0",       // no such target
        "\"Hans\",\"WayPoint1\",\"Nowhere\",1,3,30,-1,0",    // no such door
        "\"Hans\",\"WayPoint1\",\"WayPoint1\",1,3,30,-1,0",  // not a door
    });
    CHECK(nocturne_walks_save_lines(world.set.get()).empty());
}

NOCTURNE_TEST_MAIN()
