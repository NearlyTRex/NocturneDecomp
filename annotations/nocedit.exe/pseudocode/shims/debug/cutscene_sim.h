#pragma once

// =============================================================================
// CUTSCENE SIMULATION (debug)
// =============================================================================
//
// Plays one stretch of a mission's script with nobody at the keys, at a frame
// rate chosen from a seed, and writes down every scripted walk: where it went,
// where it stopped making progress, and whether the script ever got past it. A
// cutscene whose walkers stick only sometimes sticks on some seeds and not
// others, so many runs of it say how often, where and against what.
//
// Set NOCTURNE_CUTSCENE_SIM to a scene file to run one. The main menu is never
// shown: the scene's mission is played the way the chapter list starts one,
// movies are passed over, and the process exits when the scene ends.
//
//   NOCTURNE_CUTSCENE_SIM        the scene file
//   NOCTURNE_CUTSCENE_SIM_SEED   the run's seed, 1 when not set
//   NOCTURNE_CUTSCENE_SIM_LOG    where the run's report goes,
//                                cutscene_sim.log in the working directory
//                                when not set
//   NOCTURNE_CUTSCENE_SIM_TRACE  if set, a file every walker's place is
//                                written to four times a second
//
// THE SCENE FILE. A line a setting, `#` to the end of a line a comment:
//
//   mission <file.msn>       the mission to play
//   end <label>              the scene is over when the script reaches it
//   fps <lowest> <highest>   the run's frame rate is picked between these
//                            from the seed; each frame is then up to a fifth
//                            longer or shorter, as frames are on a real machine
//   stuck <seconds>          a walker that has come no nearer its target in
//                            this long is reported stuck (8)
//   giveup <seconds>         ...and one stuck this long stalls the run (60)
//   limit <seconds>          the most the scene may take (600)
//   draw on|off              whether frames are drawn (on). Off runs faster;
//                            nothing the walkers do depends on it
//   at <label> walk <who> <target> [<distance>]
//                            when the script reaches the label, walk `who` to
//                            `target` as the script's walkTo does, standing in
//                            for the player where the script waits on them.
//                            `$` is the hero, as in the scripts. A label's
//                            walks run in order, each once the one before it
//                            has arrived.
//
// A label is seen once a frame, from the script line run next, so one whose
// section the script runs straight through within a frame is never reached.
// Name labels the script waits in.
//
// THE REPORT. A line per event, each led by the scene time in seconds:
// `label`, `walk`, `arrive`, `drop` (the walk was cancelled), `stuck` (with
// the walker's place and facing, the target's place, the planner's last answer
// for it, the script line waiting and every character within reach), and
// `recover`. The last line is `end`: finished, stuck (finished, though someone
// stuck on the way), stalled or error. The exit status says the same: 0, 1, 2
// or 3.
//
// scripts/Python/cutscene_sim.py runs a scene over many seeds and sums the
// reports up. Compiled in with the NOCTURNE_CUTSCENE_SIM flag
// (shim_config_debug.h), which also gates its hooks; nothing happens unless
// the variable names a scene.

#include "shim_config.h"

#ifdef __cplusplus
extern "C" {
#endif

struct CGame;

// Nonzero when NOCTURNE_CUTSCENE_SIM names a scene.
int nocturne_cutscene_sim_requested(void);

// In place of the main menu: plays the scene and exits the process with its
// outcome. Never returns.
int nocturne_cutscene_sim_run(void);

// From CGame::processFrame once the next frame's time is known: replaces it
// with the run's own and watches the script and its walkers. Does nothing
// outside a simulation.
void nocturne_cutscene_sim_frame(struct CGame *game);

#ifdef __cplusplus
}
#endif
