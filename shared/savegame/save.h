#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace nocturne::savegame {

// A saved game as data, whichever format it came from. What each value means is in
// research/30-save_games/spec-recreation.md; an optional one is a value there isn't.

struct SEventTimer {
    double seconds = 0;
    std::string event;
};

struct SEventCounter {
    std::int64_t value = 0;
    std::string name;
};

struct SActorVariable {
    std::string variable;
    std::string actor;
};

struct SEvents {
    std::vector<std::string> events;
    std::vector<std::string> current_events;
    std::vector<std::string> persistent_events;
    std::vector<SEventTimer> timers;
    std::vector<SEventCounter> counters;
    std::vector<SActorVariable> actor_variables;
    std::vector<std::string> game_flags;
};

struct SScript {
    std::int64_t letterbox = 0;
    double letterbox_black = 0;
    bool damage_allowed = true;
    bool enemy_attack_allowed = true;
    std::int64_t next_line = 0;
    std::string message;
    std::optional<double> command_seconds;
    std::optional<double> dialogue_seconds;
    std::optional<std::string> speaker;
    std::optional<std::string> focus;
    bool focus_locked = false;
    std::vector<std::int64_t> return_lines;
    // None from a save made before scripts were checked.
    std::optional<std::int64_t> crc;
};

struct SHeroes {
    std::int64_t local = 0;
    std::vector<std::string> names;
};

struct SPoint {
    double x = 0;
    double y = 0;
    double z = 0;
};

struct SCrater {
    std::int64_t place = 0;
    bool has_smoke = false;
    double smoke_delay = 0;
    double smoke_timer = 0;
    // The centre, the three smokes, then the four corners.
    std::vector<SPoint> points;
};

struct SStats {
    double act_seconds = 0;
    double earlier_seconds = 0;
    std::int64_t act_kills = 0;
    std::int64_t earlier_kills = 0;
    std::optional<double> end_seconds;
    std::optional<std::string> music;
};

struct SCamera {
    bool enabled = false;
    std::optional<double> ambient;
    std::optional<std::int64_t> group;
};

struct SFieldNotesEntry {
    std::string name;
    std::int64_t kind = 0;
};

struct SFieldNotesMap {
    std::string name;
    std::int64_t width = 0;
    std::int64_t height = 0;
    // Two hex digits a cell.
    std::vector<std::string> rows;
    std::vector<std::string> annotations;
};

struct SFieldNotes {
    std::string file;
    std::vector<SFieldNotesEntry> entries;
    std::vector<SFieldNotesMap> maps;
};

struct SWalk {
    std::string walker;
    // Empty for none.
    std::string target;
    std::string door;
    std::int64_t state = 0;
    double near_distance = 0;
    double behind_distance = 0;
    double timeout = 0;
    bool turn = false;
};

struct SAutomap {
    std::string geometry;
    std::int64_t size_x = 0;
    std::int64_t size_y = 0;
    std::int64_t size_z = 0;
    bool complete = false;
    // Cube counts, unexplored and explored by turns.
    std::vector<std::int64_t> runs;
};

struct SSave {
    std::string game;
    std::vector<std::string> packages;
    std::string writer;
    // The mission block's lines, as the original formats have them.
    std::vector<std::string> mission;
    SHeroes heroes;
    SEvents events;
    SScript script;
    std::optional<std::vector<SCrater>> craters;
    std::optional<std::vector<bool>> lights;
    std::optional<SStats> stats;
    std::optional<std::vector<SCamera>> cameras;
    std::optional<SFieldNotes> field_notes;
    std::optional<std::vector<SWalk>> walks;
    std::optional<SAutomap> automap;
};

// A save read, or why it couldn't be.
struct SReadResult {
    std::optional<SSave> save;
    std::string error;
};

} // namespace nocturne::savegame
