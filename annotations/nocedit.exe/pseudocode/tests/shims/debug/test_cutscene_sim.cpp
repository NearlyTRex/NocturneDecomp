// =============================================================================
// CUTSCENE SIMULATION — a scene played with nobody at the keys, written down
// =============================================================================
//
// The scene file read, the mission started the way the chapter list starts
// one, each frame given the run's own time, and the script's labels and every
// scripted walk reported: where it went, where it stuck and whether it
// recovered, until the scene's end label, a stall or the time limit.

#include "cutscene_sim_support.h"
#include "debug/cutscene_sim.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

namespace {

namespace fs = std::filesystem;

void set_env(const char *name, const std::string &value) {
#if defined(_WIN32)
    _putenv_s(name, value.c_str());
#else
    setenv(name, value.c_str(), 1);
#endif
}

// On Windows an empty value removes the variable, which the simulation reads
// as unset either way.
void unset_env(const char *name) {
#if defined(_WIN32)
    _putenv_s(name, "");
#else
    unsetenv(name);
#endif
}
using cutscene_sim_support::add_actor;
using cutscene_sim_support::add_character;
using cutscene_sim_support::Exited;
using cutscene_sim_support::game;
using cutscene_sim_support::set_next_line;
using cutscene_sim_support::set_script;
using cutscene_sim_support::stand;

// A run's outcomes, as it exits.
const int kFinished = 0;
const int kStuck = 1;
const int kStalled = 2;
const int kFailed = 3;

fs::path dir() {
    std::error_code ec;
    return fs::temp_directory_path(ec) / "nocturne_cutscene_sim_test";
}

std::string read(const fs::path &path) {
    std::ifstream in(path);
    std::stringstream text;
    text << in.rdbuf();
    return text.str();
}

std::string report() {
    return read(dir() / "report.txt");
}

bool has(const std::string &text, const std::string &part) {
    return text.find(part) != std::string::npos;
}

// A fresh world and a run reading `scene`, reporting to report.txt, without a
// trace or a seed unless a test sets one.
void prepare(const std::string &scene) {
    std::error_code ec;
    fs::remove_all(dir(), ec);
    fs::create_directories(dir());
    std::ofstream(dir() / "scene.txt") << scene;
    set_env("NOCTURNE_CUTSCENE_SIM", (dir() / "scene.txt").string());
    set_env("NOCTURNE_CUTSCENE_SIM_LOG", (dir() / "report.txt").string());
    unset_env("NOCTURNE_CUTSCENE_SIM_TRACE");
    unset_env("NOCTURNE_CUTSCENE_SIM_SEED");
    stand.reset();
    cutscene_sim_support::clear_world();
}

// Plays the run; its exit status.
int play() {
    try {
        nocturne_cutscene_sim_run();
    } catch (const Exited &exited) {
        return exited.status;
    }
    return -1;
}

void frames(int count) {
    for (int i = 0; i < count; i++)
        nocturne_cutscene_sim_frame(&game());
}

// A tenth of a second a frame, give or take a fifth.
const char *const kScene = "mission m.msn\nend done\nfps 10 10\nstuck 1\ngiveup 30\n";

// Lines whose labels the tests move between.
const std::vector<std::string> kLines = {"idle",   ":intro",  " \twalkto($, W)",
                                         ":other", "wait(1)", ":done"};
const int kIntro = 2;
const int kOther = 4;
const int kDone = 5;

} // namespace

NOCTURNE_TEST(the_variable_names_the_scene) {
    unset_env("NOCTURNE_CUTSCENE_SIM");
    CHECK_EQ(nocturne_cutscene_sim_requested(), 0);
    set_env("NOCTURNE_CUTSCENE_SIM", "");
    CHECK_EQ(nocturne_cutscene_sim_requested(), 0);
    set_env("NOCTURNE_CUTSCENE_SIM", "scene.txt");
    CHECK_EQ(nocturne_cutscene_sim_requested(), 1);
}

// Outside a run the frame is the game's own.
NOCTURNE_TEST(a_frame_outside_a_run_is_left_alone) {
    prepare(kScene);
    game().delta_time_int = 5;
    frames(1);
    CHECK_EQ(game().delta_time_int, 5);
}

NOCTURNE_TEST(a_report_that_cannot_be_written_ends_the_run_at_once) {
    prepare(kScene);
    set_env("NOCTURNE_CUTSCENE_SIM_LOG", (dir() / "missing" / "report.txt").string());
    CHECK_EQ(play(), kFailed);
    CHECK(stand.calls.empty());
}

// The report goes to the working directory unless it is put elsewhere.
NOCTURNE_TEST(without_a_scene_the_run_is_an_error) {
    prepare(kScene);
    unset_env("NOCTURNE_CUTSCENE_SIM");
    unset_env("NOCTURNE_CUTSCENE_SIM_LOG");
    const fs::path was = fs::current_path();
    fs::current_path(dir());
    CHECK_EQ(play(), kFailed);
    fs::current_path(was);
    CHECK(has(read(dir() / "cutscene_sim.log"), "end error 0 cannot open \n"));
}

NOCTURNE_TEST(a_scene_it_cannot_read_is_an_error) {
    const struct {
        const char *scene;
        const char *fault;
    } cases[] = {
        {"mission m.msn\n", "needs a mission and an end"},
        {"end done # and nothing else\n", "needs a mission and an end"},
        {"bogus\n", ":1: cannot read bogus"},
        {"mission\n", "cannot read mission"},
        {"end a b\n", "cannot read end"},
        {"fps 0 10\n", "cannot read fps"},
        {"fps 20 10\n", "cannot read fps"},
        {"fps x 10\n", "cannot read fps"},
        {"fps 10 y\n", "cannot read fps"},
        {"fps 10\n", "cannot read fps"},
        {"stuck x\n", "cannot read stuck"},
        {"stuck\n", "cannot read stuck"},
        {"giveup x\n", "cannot read giveup"},
        {"giveup\n", "cannot read giveup"},
        {"limit 5x\n", "cannot read limit"},
        {"limit\n", "cannot read limit"},
        {"draw maybe\n", "cannot read draw"},
        {"draw\n", "cannot read draw"},
        {"at intro run $ W\n", "cannot read at"},
        {"at intro walk $\n", "cannot read at"},
        {"at intro walk $ W x\n", "cannot read at"},
        {"mission m.msn\n\n\tlimit\n", ":3: cannot read limit"},
    };
    for (const auto &c : cases) {
        prepare(c.scene);
        CHECK_EQ_AT(play(), kFailed, c.scene);
        CHECK_AT(has(report(), c.fault), c.scene);
        CHECK_AT(stand.calls.empty(), c.scene);
    }
}

// As the chapter list starts one: flags reset, the loader up, the mission
// loaded, its heroes made, and nothing to play without them.
NOCTURNE_TEST(without_heroes_the_mission_is_not_started) {
    prepare(kScene);
    stand.heroes = 0;
    CHECK_EQ(play(), kFailed);
    CHECK(stand.calls ==
          (std::vector<std::string>{"resetGameFlags", "show", "load m.msn", "createHeros"}));
    CHECK_EQ(std::string(g_CurrentSaveFile), std::string("m.msn"));
    CHECK(has(report(), "end error 0 no heroes"));
}

// A mission that ends before the scene does never reached its end.
NOCTURNE_TEST(a_mission_that_ends_first_stalls_the_run) {
    prepare(kScene);
    CHECK_EQ(play(), kStalled);
    CHECK(stand.calls.back() == "run");
    CHECK(has(report(), "0.00 seed 1 fps 10.0 mission m.msn\n"));
    CHECK(has(report(), "end stalled 0 the mission ended"));
}

// Each frame's time is the run's, give or take a fifth, in the engine's
// sixty-fourth-thousandths; and the frame is drawn or not as the scene says.
NOCTURNE_TEST(each_frame_is_given_the_runs_time) {
    prepare(kScene);
    stand.run = [] {
        for (int i = 0; i < 50; i++) {
            frames(1);
            CHECK(game().delta_time_int >= 5242 && game().delta_time_int <= 7865);
            CHECK_EQ(g_GlobalDeltaTimeInt, game().delta_time_int);
            CHECK_EQ(game().delta_time_float, (float)game().delta_time_int / 65536.0f);
            CHECK_EQ(game().skip_frame_render, 0);
        }
    };
    CHECK_EQ(play(), kStalled);

    prepare(std::string(kScene) + "draw off\ndraw on\n");
    stand.run = [] {
        frames(1);
        CHECK_EQ(game().skip_frame_render, 0);
    };
    CHECK_EQ(play(), kStalled);

    prepare(std::string(kScene) + "draw off\nfps 1000000 1000000\n");
    set_env("NOCTURNE_CUTSCENE_SIM_SEED", "7");
    stand.run = [] {
        frames(1);
        CHECK_EQ(game().delta_time_int, 1);
        CHECK_EQ(game().skip_frame_render, 1);
    };
    CHECK_EQ(play(), kStalled);
    CHECK(has(report(), "seed 7 fps 1000000.0"));
}

// The same seed is the same run; another is another.
NOCTURNE_TEST(the_seed_picks_the_frame_rate) {
    std::string first;
    for (const char *seed : {"3", "3", "4"}) {
        prepare("mission m.msn\nend done\nfps 20 240\n");
        set_env("NOCTURNE_CUTSCENE_SIM_SEED", seed);
        CHECK_EQ(play(), kStalled);
        const std::string text = report();
        const std::string line = text.substr(text.find("fps"), text.find('\n') - text.find("fps"));
        if (first.empty())
            first = line;
        else
            CHECK_EQ(line == first, std::string(seed) == "3");
    }
}

// Without a script or a set there is only the time to keep.
NOCTURNE_TEST(without_a_script_nothing_is_watched) {
    prepare(kScene);
    stand.run = [] {
        frames(2);
        set_script({}, 0);
        frames(2);
        set_script(kLines, kDone);
        frames(2);
    };
    CHECK_EQ(play(), kStalled);
    CHECK(!has(report(), "label"));
}

// The label is the nearest above the line to run next, however it is spaced;
// the scene is over at its end label.
NOCTURNE_TEST(the_script_is_followed_by_its_labels) {
    prepare(kScene);
    stand.run = [] {
        // A label with no name is no label to report.
        set_script({": \t", "idle", " \t: \tintro \t", "", "walkto($, W)", ":done"}, 1);
        add_character("Stranger", 0, 0);
        frames(1);
        set_next_line(2);
        frames(1);
        set_next_line(4);
        frames(1);
        set_next_line(99);
        frames(1);
    };
    CHECK_EQ(play(), kFinished);
    const std::string text = report();
    CHECK(has(text, " label intro\n"));
    CHECK(has(text, " label done\n"));
    CHECK(has(text, "end finished 0 done\n"));
    CHECK(!has(text, "label \n"));
}

// Each walk is reported as it starts and as it ends, arrived or called off; a
// door is walked to as its actor.
NOCTURNE_TEST(walks_are_reported_from_start_to_end) {
    prepare(kScene);
    stand.run = [] {
        set_script(kLines, kIntro);
        CCharacter *stranger = add_character("Stranger", 0, 0);
        CCharacter *colonel = add_character("Colonel", 50, 0);
        CDemonActor *waypoint = add_actor("W", 0, 20);
        CDoor door = {};
        std::snprintf(door.base.actor_name, sizeof(door.base.actor_name), "Door");
        door.base.location.position = {50, 0, 30};
        stranger->walk_to_target = waypoint;
        stranger->walk_state = WALK_STATE_WALKING;
        colonel->door_target = &door;
        colonel->walk_state = WALK_STATE_NO_PATH;
        for (int i = 0; i < 5; i++) {
            stranger->base.location.position.z += 1.0f;
            frames(1);
        }
        stranger->walk_state = WALK_STATE_IDLE;
        frames(1);
        stranger->walk_state = WALK_STATE_WALKING;
        frames(1);
        stranger->walk_to_target = nullptr;
        frames(2);
        colonel->door_target = nullptr;
        frames(1);
        set_next_line(kDone);
        frames(1);
    };
    CHECK_EQ(play(), kFinished);
    const std::string text = report();
    CHECK(has(text, "0.00 walk Stranger W distance 19.00\n"));
    CHECK(has(text, "0.00 walk Colonel Door distance 30.00\n"));
    CHECK(has(text, " arrive Stranger W\n"));
    CHECK(has(text, " drop Stranger W\n"));
    CHECK(has(text, " drop Colonel Door\n"));
    CHECK(!has(text, "stuck"));
}

// One that comes no nearer is stuck: where it is and faces, where it was going,
// the planner's last answer for it if a path map holds one, the script line
// waiting and who is near; then it recovers when it comes nearer again. A
// target on the move is a new place to reach, not a walker making no progress.
NOCTURNE_TEST(a_walker_that_comes_no_nearer_is_stuck) {
    prepare(kScene);
    stand.run = [] {
        set_script(kLines, kIntro);
        CCharacter *stranger = add_character("Stranger", 0, 0);
        CCharacter *colonel = add_character("Colonel", 3, 0);
        add_character("Far", 30, 0);
        CDemonActor *waypoint = add_actor("W", 0, 20);
        stranger->base.orient.vec.y = 1.25f;
        stranger->walk_to_target = waypoint;
        stranger->walk_state = WALK_STATE_WALKING;
        colonel->walk_to_target = &stranger->base;
        colonel->walk_state = WALK_STATE_WALKING;
        g_PathMapCache[3].cached_world_position = colonel->base.location.position;
        g_PathMapCache[3].last_pathfinding_result = 2;
        g_PathMapCache[3].path_heading.y = 1.5f;
        g_PathMapCache[4].cached_world_position = colonel->base.location.position;
        // Asked for places the stranger is nearly at, never quite.
        g_PathMapCache[0].cached_world_position = {0.0f, 1.0f, 0.0f};
        g_PathMapCache[1].cached_world_position = {0.0f, 0.0f, 1.0f};
        for (int i = 0; i < 25; i++) {
            frames(1);
            if (i < 8)
                waypoint->location.position.x += 0.5f;
        }
        stranger->base.location.position.z = 10.0f;
        frames(1);
        set_next_line(kDone);
        frames(1);
    };
    CHECK_EQ(play(), kStuck);
    const std::string text = report();
    CHECK(has(text, " stuck Colonel Stranger at 3.00,0.00,0.00 facing 0.00 to 0.00,0.00,0.00 "
                    "distance 3.00 best 3.00 state 1 planner 2@1.50 line \"walkto($, W)\"\n"));
    CHECK(has(text, " near Colonel Stranger 3.00 at 0.00,0.00,0.00\n"));
    CHECK(has(text, " stuck Stranger W at 0.00,0.00,0.00 facing 1.25 to 4.00,0.00,20.00 "
                    "distance 20.40 best 20.40 state 1 planner - line \"walkto($, W)\"\n"));
    CHECK(has(text, " near Stranger Colonel 3.00 at 3.00,0.00,0.00\n"));
    CHECK(!has(text, "near Stranger Far"));
    CHECK(has(text, " recover Stranger W after "));
    CHECK(has(text, "end stuck 2 done\n"));
    // The stranger's stuck came after the waypoint stopped moving, the
    // colonel's a second in.
    CHECK(text.find("stuck Colonel") < text.find("stuck Stranger"));
}

// The script line in a stuck report is empty when there is none to run.
NOCTURNE_TEST(a_stuck_walker_with_no_line_to_run) {
    for (const int next : {-1, 1, 9}) {
        prepare(kScene);
        stand.run = [next] {
            set_script({":intro", ""}, 1);
            CCharacter *stranger = add_character("Stranger", 0, 0);
            stranger->walk_to_target = add_actor("W", 0, 20);
            stranger->walk_state = WALK_STATE_WALKING;
            frames(1);
            set_next_line(next);
            frames(15);
        };
        CHECK_EQ(play(), kStalled);
        CHECK(has(report(), "planner - line \"\"\n"));
    }
}

NOCTURNE_TEST(a_walker_stuck_past_giving_up_stalls_the_run) {
    prepare("mission m.msn\nend done\nfps 10 10\nstuck 1\ngiveup 2\n");
    stand.run = [] {
        set_script(kLines, kIntro);
        CCharacter *stranger = add_character("Stranger", 0, 0);
        stranger->walk_to_target = add_actor("W", 0, 20);
        stranger->walk_state = WALK_STATE_WALKING;
        frames(100);
    };
    CHECK_EQ(play(), kStalled);
    CHECK(has(report(), "end stalled 1 Stranger\n"));
}

NOCTURNE_TEST(a_scene_past_its_limit_stalls_the_run) {
    prepare("mission m.msn\nend done\nfps 10 10\nlimit 1\n");
    stand.run = [] {
        set_script(kLines, kIntro);
        frames(100);
    };
    CHECK_EQ(play(), kStalled);
    CHECK(has(report(), "end stalled 0 out of time\n"));
}

// A label's walks start when it is reached, in order, each once the one before
// has arrived or been called off; another label's wait for theirs.
NOCTURNE_TEST(the_scenes_walks_stand_in_for_the_player) {
    prepare(std::string(kScene) + "at intro walk $ W 1\nat intro walk $ X\nat intro walk $ Y 2\n"
                                  "at other walk Colonel W\n");
    stand.run = [] {
        set_script(kLines, 0);
        CCharacter *stranger = add_character("Stranger", 0, 0);
        add_character("Colonel", 5, 5);
        stand.actors["$"] = &stranger->base;
        CDemonActor *w = add_actor("W", 0, 1);
        CDemonActor *x = add_actor("X", 0, 2);
        CDemonActor *y = add_actor("Y", 0, 3);
        frames(1);
        CHECK(stand.walks.empty());
        set_next_line(kIntro);
        frames(2);
        CHECK_EQ(stand.walks.size(), (std::size_t)1);
        CHECK(stand.walks[0].walker == stranger && stand.walks[0].target == w);
        CHECK_EQ(stand.walks[0].min_distance, 1.0f);
        CHECK_EQ(stand.walks[0].max_distance, 1e10f);
        stranger->walk_state = WALK_STATE_IDLE;
        frames(1);
        CHECK_EQ(stand.walks.size(), (std::size_t)2);
        CHECK(stand.walks[1].target == x);
        CHECK_EQ(stand.walks[1].min_distance, 0.0f);
        frames(1);
        CHECK_EQ(stand.walks.size(), (std::size_t)2);
        stranger->walk_to_target = w;
        frames(1);
        CHECK_EQ(stand.walks.size(), (std::size_t)3);
        CHECK(stand.walks[2].target == y);
        set_next_line(kOther);
        frames(1);
        CHECK_EQ(stand.walks.size(), (std::size_t)4);
        set_next_line(kDone);
        frames(1);
    };
    CHECK_EQ(play(), kFinished);
    CHECK(has(report(), " act intro walk Stranger W\n"));
    CHECK(has(report(), " act other walk Colonel W\n"));
}

// A walk the scene names that the mission does not have is an error.
NOCTURNE_TEST(a_walk_with_no_one_to_walk_is_an_error) {
    for (const char *walk : {"Nobody W", "W W", "$ Nobody"}) {
        prepare(std::string(kScene) + "at intro walk " + walk + "\n");
        stand.run = [] {
            set_script(kLines, kIntro);
            stand.actors["$"] = &add_character("Stranger", 0, 0)->base;
            add_actor("W", 0, 1);
            frames(1);
        };
        CHECK_EQ_AT(play(), kFailed, walk);
        const std::string missing = std::string(walk) == "Nobody W" ? "Nobody"
                                    : std::string(walk) == "W W"    ? "W"
                                                                    : "Nobody";
        CHECK_AT(has(report(), "end error 0 no " + missing + "\n"), walk);
    }
}

// Four times a second, every walker's place, facing, target and state.
NOCTURNE_TEST(the_trace_follows_the_walkers) {
    prepare(kScene);
    set_env("NOCTURNE_CUTSCENE_SIM_TRACE", (dir() / "trace.txt").string());
    stand.run = [] {
        set_script(kLines, kIntro);
        CCharacter *stranger = add_character("Stranger", 1, 2);
        add_character("Idle", 5, 5);
        stranger->base.orient.vec.y = 0.5f;
        stranger->walk_to_target = add_actor("W", 0, 20);
        stranger->walk_state = WALK_STATE_WALKING;
        frames(10);
        set_next_line(kDone);
        frames(1);
    };
    CHECK_EQ(play(), kFinished);
    const std::string trace = read(dir() / "trace.txt");
    CHECK(has(trace, "0.00 Stranger 1.00 0.00 2.00 0.50 W 1\n"));
    CHECK(!has(trace, "Idle"));
    int lines = 0;
    for (const char c : trace)
        lines += c == '\n' ? 1 : 0;
    CHECK(lines >= 3 && lines <= 5);
}

// A trace that cannot be written is gone without.
NOCTURNE_TEST(a_trace_that_cannot_be_written_is_left_out) {
    prepare(kScene);
    set_env("NOCTURNE_CUTSCENE_SIM_TRACE", (dir() / "missing" / "trace.txt").string());
    stand.run = [] {
        set_script(kLines, kIntro);
        CCharacter *stranger = add_character("Stranger", 1, 2);
        stranger->walk_to_target = add_actor("W", 0, 20);
        stranger->walk_state = WALK_STATE_WALKING;
        frames(3);
    };
    CHECK_EQ(play(), kStalled);
    CHECK(!fs::exists(dir() / "missing"));
}

NOCTURNE_TEST_MAIN()
