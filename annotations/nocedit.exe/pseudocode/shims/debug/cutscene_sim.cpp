// =============================================================================
// CUTSCENE SIMULATION — see cutscene_sim.h
// =============================================================================

#include "debug/cutscene_sim.h"

#include "nocturne.h"

#include <cctype>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

// How the run leaves the process. The tests name a function of their own, which
// throws instead.
#ifdef NOCTURNE_CUTSCENE_SIM_EXIT
[[noreturn]] void NOCTURNE_CUTSCENE_SIM_EXIT(int status);
#else
#define NOCTURNE_CUTSCENE_SIM_EXIT std::_Exit
#endif

#if NOCTURNE_CUTSCENE_SIM

namespace {

enum Outcome { FINISHED = 0, FINISHED_STUCK = 1, STALLED = 2, FAILED = 3 };

const char *const kOutcomeNames[] = {"finished", "stuck", "stalled", "error"};

// The engine's time steps are 1/65536 s.
const float kTicksPerSecond = 65536.0f;
// Each frame is up to this much longer or shorter than the run's own.
const float kFrameJitter = 0.2f;
// Coming this much nearer, in world units, is progress.
const float kProgress = 0.1f;
// A target moved further than this since the last frame is a new place to reach.
const float kTargetMoved = 0.05f;
// Characters this near a stuck walker are named in its report.
const float kNearby = 4.0f;
// The trace's interval.
const float kTraceEvery = 0.25f;
// walkTo's furthest distance when the script gives none.
const float kNoMaxDistance = 1e10f;

struct Action {
    std::string label;
    std::string who;
    std::string target_name;
    float distance = 0.0f;
    bool armed = false; // its label has been reached
    bool started = false;
    CCharacter *walker = nullptr;
    CDemonActor *target = nullptr;
};

struct Scene {
    std::string mission;
    std::string end_label;
    float fps_lowest = 30.0f;
    float fps_highest = 60.0f;
    float stuck = 8.0f;
    float give_up = 60.0f;
    float limit = 600.0f;
    bool draw = true;
    std::vector<Action> actions;
};

struct Watch {
    CCharacter *walker = nullptr;
    CDemonActor *target = nullptr;
    // Kept apart: the target may be gone by the time the walk is.
    std::string target_name;
    int state = WALK_STATE_IDLE;
    CVector3f target_at = {};
    float best = 0.0f;
    float since = 0.0f;
    bool flagged = false;
};

struct Run {
    bool started = false;
    Scene scene;
    std::uint64_t random = 0;
    float frame = 0.0f; // the run's frame time, before jitter
    float last_step = 0.0f;
    float time = 0.0f;
    float next_trace = 0.0f;
    int stuck_count = 0;
    std::string label;
    std::vector<Watch> watches;
    FILE *log = nullptr;
    FILE *trace = nullptr;
};

Run s_run;

bool same_name(const std::string &a, const char *b) {
    const std::size_t length = std::strlen(b);
    if (a.size() != length)
        return false;
    for (std::size_t i = 0; i < length; i++) {
        if (std::tolower((unsigned char)a[i]) != std::tolower((unsigned char)b[i]))
            return false;
    }
    return true;
}

// splitmix64: the same numbers from the same seed on every machine.
std::uint64_t next_random() {
    std::uint64_t z = (s_run.random += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

// In [0, 1).
float next_fraction() {
    return (float)(next_random() >> 40) / (float)(1ULL << 24);
}

void report(const char *format, ...) {
    std::fprintf(s_run.log, "%.2f ", s_run.time);
    va_list args;
    va_start(args, format);
    std::vfprintf(s_run.log, format, args);
    va_end(args);
    std::fputc('\n', s_run.log);
    std::fflush(s_run.log);
}

[[noreturn]] void finish(Outcome outcome, const char *why) {
    report("end %s %d %s", kOutcomeNames[outcome], s_run.stuck_count, why);
    s_run.started = false;
    std::fclose(s_run.log);
    if (s_run.trace != nullptr)
        std::fclose(s_run.trace);
    NOCTURNE_CUTSCENE_SIM_EXIT(outcome);
}

// Words split on blanks, a `#` ending the line.
std::vector<std::string> words(const char *line) {
    std::vector<std::string> result;
    std::string word;
    for (const char *at = line;; at++) {
        const char c = *at;
        if (c == '\0' || c == '#' || std::isspace((unsigned char)c)) {
            if (!word.empty())
                result.push_back(word);
            word.clear();
            if (c == '\0' || c == '#')
                return result;
        } else {
            word += c;
        }
    }
}

bool number(const std::string &text, float &out) {
    char *end = nullptr;
    out = std::strtof(text.c_str(), &end);
    return end != text.c_str() && *end == '\0';
}

// The scene file into s_run.scene; the first fault, or empty.
std::string read_scene(const std::string &path) {
    FILE *file = std::fopen(path.c_str(), "r");
    if (file == nullptr)
        return "cannot open " + path;
    std::string fault;
    char line[512];
    int line_number = 0;
    Scene &scene = s_run.scene;
    while (fault.empty() && std::fgets(line, sizeof(line), file) != nullptr) {
        line_number++;
        const std::vector<std::string> w = words(line);
        bool ok = true;
        if (w.empty()) {
        } else if (w[0] == "mission" && w.size() == 2) {
            scene.mission = w[1];
        } else if (w[0] == "end" && w.size() == 2) {
            scene.end_label = w[1];
        } else if (w[0] == "fps" && w.size() == 3) {
            ok = number(w[1], scene.fps_lowest) && number(w[2], scene.fps_highest) &&
                 scene.fps_lowest > 0.0f && scene.fps_highest >= scene.fps_lowest;
        } else if (w[0] == "stuck" && w.size() == 2) {
            ok = number(w[1], scene.stuck);
        } else if (w[0] == "giveup" && w.size() == 2) {
            ok = number(w[1], scene.give_up);
        } else if (w[0] == "draw" && w.size() == 2 && (w[1] == "on" || w[1] == "off")) {
            scene.draw = w[1] == "on";
        } else if (w[0] == "limit" && w.size() == 2) {
            ok = number(w[1], scene.limit);
        } else if (w[0] == "at" && (w.size() == 5 || w.size() == 6) && w[2] == "walk") {
            Action action;
            action.label = w[1];
            action.who = w[3];
            action.target_name = w[4];
            ok = w.size() == 5 || number(w[5], action.distance);
            scene.actions.push_back(action);
        } else {
            ok = false;
        }
        if (!ok)
            fault = path + ":" + std::to_string(line_number) + ": cannot read " + words(line)[0];
    }
    std::fclose(file);
    if (fault.empty() && (scene.mission.empty() || scene.end_label.empty()))
        fault = path + ": needs a mission and an end";
    return fault;
}

float horizontal_distance(const CVector3f &a, const CVector3f &b) {
    const float dx = a.x - b.x;
    const float dz = a.z - b.z;
    return std::sqrt(dx * dx + dz * dz);
}

// The label of the section the script is in: the nearest label line at or
// above the one it runs next. Empty before the first.
std::string current_label() {
    const CScript *script = g_CScriptPtr;
    int line = script->next_cmd;
    if (line >= script->parsed_line_count)
        line = script->parsed_line_count - 1;
    for (; line >= 0; line--) {
        const char *text = script->parsed_lines[line].text;
        if (text == nullptr)
            continue;
        while (*text == ' ' || *text == '\t')
            text++;
        if (*text == ':') {
            text++;
            while (*text == ' ' || *text == '\t')
                text++;
            std::string label(text);
            while (!label.empty() && std::isspace((unsigned char)label.back()))
                label.pop_back();
            return label;
        }
    }
    return std::string();
}

// The script line to run next, for a report.
const char *current_line() {
    const CScript *script = g_CScriptPtr;
    if (script->next_cmd < 0 || script->next_cmd >= script->parsed_line_count)
        return "";
    const char *text = script->parsed_lines[script->next_cmd].text;
    if (text == nullptr)
        return "";
    while (*text == ' ' || *text == '\t')
        text++;
    return text;
}

CDemonActor *find_actor(const std::string &name) {
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%s", name.c_str());
    return core_script_cpp_getActor_FUN_005594e0(buffer, g_CDemonActorClassInfo.name_hash,
                                                 &g_CDemonActorClassInfo);
}

void start_action(Action &action) {
    action.started = true;
    CDemonActor *who = find_actor(action.who);
    action.target = find_actor(action.target_name);
    action.walker = who == nullptr ? nullptr
                                   : (CCharacter *)core_actor_cpp_castToClassHash_FUN_0040c790(
                                         who, g_CCharacterClassInfo.name_hash);
    if (action.walker == nullptr || action.target == nullptr)
        finish(FAILED,
               ("no " + (action.walker == nullptr ? action.who : action.target_name)).c_str());
    (*((action.walker->base).vtable._uc->_uc).setWalkTarget)(action.walker, action.target,
                                                             action.distance, kNoMaxDistance);
    report("act %s walk %s %s", action.label.c_str(), action.walker->base.actor_name,
           action.target->actor_name);
}

bool action_over(const Action &action) {
    return action.walker->walk_to_target != action.target ||
           action.walker->walk_state == WALK_STATE_IDLE;
}

// The armed walks of a label run in the scene file's order, each once the one
// before it has arrived or been called off.
void run_actions() {
    const Action *before = nullptr;
    for (Action &action : s_run.scene.actions) {
        if (!action.armed)
            continue;
        const bool waiting = before != nullptr && before->label == action.label &&
                             (!before->started || !action_over(*before));
        if (!action.started && !waiting)
            start_action(action);
        before = &action;
    }
}

void follow_script() {
    const std::string label = current_label();
    if (label != s_run.label) {
        s_run.label = label;
        report("label %s", label.c_str());
        if (same_name(s_run.scene.end_label, label.c_str()))
            finish(s_run.stuck_count == 0 ? FINISHED : FINISHED_STUCK, label.c_str());
        for (Action &action : s_run.scene.actions) {
            if (same_name(action.label, label.c_str()))
                action.armed = true;
        }
    }
    run_actions();
}

CDemonActor *walk_target(const CCharacter *walker) {
    if (walker->walk_to_target != nullptr)
        return walker->walk_to_target;
    if (walker->door_target != nullptr)
        return &walker->door_target->base;
    return nullptr;
}

Watch &watch_for(CCharacter *walker) {
    for (Watch &watch : s_run.watches) {
        if (watch.walker == walker)
            return watch;
    }
    s_run.watches.push_back(Watch());
    s_run.watches.back().walker = walker;
    return s_run.watches.back();
}

void report_stuck(const Watch &watch, float distance) {
    const CCharacter *walker = watch.walker;
    const CVector3f &at = walker->base.location.position;
    const CVector3f &target_at = watch.target->location.position;
    char planner[64] = "-";
    for (const CPathMap &map : g_PathMapCache) {
        const CVector3f &asked = map.cached_world_position;
        if (asked.x == at.x && asked.y == at.y && asked.z == at.z) {
            std::snprintf(planner, sizeof(planner), "%d@%.2f", map.last_pathfinding_result,
                          map.path_heading.y);
            break;
        }
    }
    report("stuck %s %s at %.2f,%.2f,%.2f facing %.2f to %.2f,%.2f,%.2f distance %.2f best "
           "%.2f state %d planner %s line \"%s\"",
           walker->base.actor_name, watch.target->actor_name, at.x, at.y, at.z,
           walker->base.orient.vec.y, target_at.x, target_at.y, target_at.z, distance, watch.best,
           watch.state, planner, current_line());
    for (int i = 0; i < g_CDemonSetPtr->character_count; i++) {
        const CCharacter *other = g_CDemonSetPtr->characters[i];
        if (other == walker)
            continue;
        const float apart = horizontal_distance(other->base.location.position, at);
        if (apart <= kNearby) {
            const CVector3f &there = other->base.location.position;
            report("near %s %s %.2f at %.2f,%.2f,%.2f", walker->base.actor_name,
                   other->base.actor_name, apart, there.x, there.y, there.z);
        }
    }
}

void watch_walker(CCharacter *walker) {
    CDemonActor *target = walk_target(walker);
    const int state = walker->walk_state;
    const bool walking = target != nullptr && state != WALK_STATE_IDLE;
    Watch &watch = watch_for(walker);
    if (!walking) {
        if (watch.target != nullptr)
            report("%s %s %s", target == nullptr ? "drop" : "arrive", walker->base.actor_name,
                   watch.target_name.c_str());
        watch.target = nullptr;
        watch.flagged = false;
        return;
    }
    const CVector3f &target_at = target->location.position;
    const float distance = horizontal_distance(walker->base.location.position, target_at);
    if (target != watch.target) {
        report("walk %s %s distance %.2f", walker->base.actor_name, target->actor_name, distance);
        watch.target = target;
        watch.target_name = target->actor_name;
        watch.flagged = false;
        watch.best = distance;
        watch.since = s_run.time;
        watch.target_at = target_at;
    }
    watch.state = state;
    if (horizontal_distance(target_at, watch.target_at) > kTargetMoved) {
        watch.target_at = target_at;
        watch.best = distance;
        watch.since = s_run.time;
    } else if (distance < watch.best - kProgress) {
        watch.best = distance;
        if (watch.flagged)
            report("recover %s %s after %.2f", walker->base.actor_name, target->actor_name,
                   s_run.time - watch.since);
        watch.flagged = false;
        watch.since = s_run.time;
    }
    const float still = s_run.time - watch.since;
    if (!watch.flagged && still > s_run.scene.stuck) {
        watch.flagged = true;
        s_run.stuck_count++;
        report_stuck(watch, distance);
    }
    if (still > s_run.scene.give_up)
        finish(STALLED, walker->base.actor_name);
}

void write_trace() {
    if (s_run.trace == nullptr || s_run.time < s_run.next_trace)
        return;
    s_run.next_trace = s_run.time + kTraceEvery;
    for (int i = 0; i < g_CDemonSetPtr->character_count; i++) {
        const CCharacter *walker = g_CDemonSetPtr->characters[i];
        const CDemonActor *target = walk_target(walker);
        if (target == nullptr)
            continue;
        const CVector3f &at = walker->base.location.position;
        std::fprintf(s_run.trace, "%.2f %s %.2f %.2f %.2f %.2f %s %d\n", s_run.time,
                     walker->base.actor_name, at.x, at.y, at.z, walker->base.orient.vec.y,
                     target->actor_name, walker->walk_state);
    }
}

void step_time(CGame *game) {
    s_run.time += s_run.last_step;
    const float step = s_run.frame * (1.0f + kFrameJitter * (2.0f * next_fraction() - 1.0f));
    int ticks = (int)std::lround(step * kTicksPerSecond);
    if (ticks < 1)
        ticks = 1;
    game->delta_time_int = ticks;
    game->delta_time_float = (float)ticks / kTicksPerSecond;
    g_GlobalDeltaTimeInt = ticks;
    s_run.last_step = game->delta_time_float;
}

} // namespace

extern "C" int nocturne_cutscene_sim_requested(void) {
    const char *scene = std::getenv("NOCTURNE_CUTSCENE_SIM");
    return scene != nullptr && *scene != '\0' ? 1 : 0;
}

extern "C" int nocturne_cutscene_sim_run(void) {
    s_run = Run();
    const char *log_path = std::getenv("NOCTURNE_CUTSCENE_SIM_LOG");
    s_run.log = std::fopen(log_path != nullptr ? log_path : "cutscene_sim.log", "w");
    if (s_run.log == nullptr)
        NOCTURNE_CUTSCENE_SIM_EXIT(FAILED);
    const char *trace_path = std::getenv("NOCTURNE_CUTSCENE_SIM_TRACE");
    if (trace_path != nullptr)
        s_run.trace = std::fopen(trace_path, "w");
    const char *seed_text = std::getenv("NOCTURNE_CUTSCENE_SIM_SEED");
    const unsigned long seed = seed_text != nullptr ? std::strtoul(seed_text, nullptr, 10) : 1;
    const char *scene_path = std::getenv("NOCTURNE_CUTSCENE_SIM");
    const std::string fault = read_scene(scene_path != nullptr ? scene_path : "");
    if (!fault.empty())
        finish(FAILED, fault.c_str());
    s_run.random = seed;
    const Scene &scene = s_run.scene;
    const float fps = scene.fps_lowest + (scene.fps_highest - scene.fps_lowest) * next_fraction();
    s_run.frame = 1.0f / fps;
    std::srand((unsigned)seed);
    report("seed %lu fps %.1f mission %s", seed, fps, scene.mission.c_str());

    char mission[256];
    std::snprintf(mission, sizeof(mission), "%s", scene.mission.c_str());
    core_event_cpp_CEventList_resetGameFlags_FUN_004b0460(g_CEventListPtr);
    std::snprintf(g_CurrentSaveFile, sizeof(g_CurrentSaveFile), "%s", mission);
    core_level_cpp_CLevelLoader_show_FUN_00503dc0(g_CLevelLoaderPtr, 10, 0, 0);
    core_mission_cpp_CDemonMission_load_FUN_00522d90(g_CDemonMissionPtr, mission, 0);
    if (core_mission_cpp_CDemonMission_createHeros_FUN_00524a80(g_CDemonMissionPtr, nullptr) == 0)
        finish(FAILED, "no heroes");
    core_mission_cpp_CDemonMission_startMission_FUN_00524760(g_CDemonMissionPtr);
    s_run.started = true;
    core_mission_cpp_CDemonMission_run_FUN_00524420(g_CDemonMissionPtr);
    finish(STALLED, "the mission ended");
}

extern "C" void nocturne_cutscene_sim_frame(CGame *game) {
    if (!s_run.started)
        return;
    step_time(game);
    game->skip_frame_render = s_run.scene.draw ? 0 : 1;
    // Out of time whether or not the script has started.
    if (s_run.time > s_run.scene.limit)
        finish(STALLED, "out of time");
    if (g_CScriptPtr == nullptr || g_CScriptPtr->parsed_line_count <= 0 ||
        g_CDemonSetPtr == nullptr)
        return;
    follow_script();
    for (int i = 0; i < g_CDemonSetPtr->character_count; i++)
        watch_walker(g_CDemonSetPtr->characters[i]);
    write_trace();
}

#endif
