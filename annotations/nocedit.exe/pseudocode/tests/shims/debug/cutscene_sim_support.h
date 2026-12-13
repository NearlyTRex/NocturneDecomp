#pragma once

// =============================================================================
// CUTSCENE SIMULATION SUPPORT — a mission for the simulation to play
// =============================================================================
//
// The game the cutscene simulation drives, stood in for: a script of lines, a
// set of characters with a vtable whose setWalkTarget does what the engine's
// does to the fields the simulation reads, actors found by name, and the
// mission calls, which are written down, with the run loop handed to the test.
// The process exit this directory's build of cutscene_sim.cpp is given throws
// Exited instead. A test sets what it needs; reset() puts it all back.

#include "nocturne.h"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace cutscene_sim_support {

// What the simulation exited with.
struct Exited {
    int status;
};

struct Walk {
    CCharacter *walker;
    CDemonActor *target;
    float min_distance;
    float max_distance;
};

struct Stand {
    // The mission calls, in order: "resetGameFlags", "show", "load <file>",
    // "createHeros", "startMission", "run".
    std::vector<std::string> calls;
    // What createHeros answers.
    int heroes = 1;
    // The run loop: the test's frames. Returning ends the mission.
    std::function<void()> run;
    // Every setWalkTarget.
    std::vector<Walk> walks;
    // Actors by the name getActor is asked for.
    std::map<std::string, CDemonActor *> actors;

    void reset() {
        *this = Stand();
    }
};

extern Stand stand;

// The game the frames are given.
CGame &game();

// The script's lines, the next to run first.
void set_script(const std::vector<std::string> &lines, int next);
void set_next_line(int next);

// A character in the set, named and placed, found by name and walking as the
// engine's setWalkTarget makes it; and an actor that is not a character.
CCharacter *add_character(const char *name, float x, float z);
CDemonActor *add_actor(const char *name, float x, float z);

// Empties the set, the script and the path maps.
void clear_world();

} // namespace cutscene_sim_support

[[noreturn]] void cutscene_sim_support_exit(int status);
