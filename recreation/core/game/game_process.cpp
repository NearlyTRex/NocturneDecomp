#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "core/event/eventlist.h"
#include "core/game/game.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "core/sound/sound.h"
#include "core/terrain/terrain.h"
#include "core/water/water.h"
#include "core/weather/weather.h"
#include "engine/2d/2d.h"

#include <cstdint>

namespace nocturne::core {
namespace {

// The director's mode that switches even when a camera is chosen.
constexpr int kDirectorSwitches = 2;

} // namespace

// The frame's draws come off the sim stream while it runs, seeded from the CRT's, the seed the
// enhanced game's declared seed draw takes (the decomp's NOCTURNE_AUTHENTIC_RNG).
// deferred: a network game's frame seeded from the host's seed, and the frame noted in the sim
//   trace, with CNetGame::initializeNetworkToHost and initializeNetworkToJoin (the decomp's
//   NOCTURNE_AUTHENTIC_NETPLAY)
// deferred: the frame's simulation time and each part's printed while profiling, with
//   processCheatCodes' profile mode
// deferred: BW2's alpha fade stepped after the iris, with CGame's alpha fade
// deferred: the movie screen's filter stepped to the projector's next frame (CFilterFX::process),
//   with CFilterFX::openMovie
// deferred: the blood's drops, splats and pools aging (CGore::process), with the gore's spawners
//   (CGore's spawnBloodParticles, createGroundBloodSplat, createWallBloodSplat and
//   createBloodPool)
// deferred: the fire effects' particles moving and burning out, and their textures' frames
//   stepped (CFireEffect::process), with the fire effects' create functions
// deferred: BW2's simple particles moving after the fire's, with CSimpleParticleSystem
// deferred: the gas room's netplay tick (the decomp's nocturne_net_sim_gas_tick), with
//   CNetGame::initializeNetworkToHost and initializeNetworkToJoin
// deferred: the cheat codes, with processCheatCodes
// deferred: BW1-3's field notes and puzzle stepped, and the actors left still while BW1's and
//   BW3's field notes show, with CFieldNotes and CPuzzle
// deferred: the goggles' look stepped and the heroes' goggles published after the actors' frames
//   (the decomp's NOCTURNE_AUTHENTIC_GOGGLE_LOOK and NOCTURNE_AUTHENTIC_NETPLAY), with the goggles
// The frame's time counts toward the act's play time.
// nocedit 0x004e3190
// bw1 0x004d8060
// bw2 0x004bd570
// bw3 0x004bf4b0
void CGame::process(const SGameSessionOwners &session) {
    is_processing = 1;
    session.actor.setRandomSeed(static_cast<std::uint32_t>(session.crt_random.rand()));
    updateFadeTransition();
    session.script.process();
    if (session.script.takeInputTaken()) {
        resetInputAndCenterCursor(session);
    }
    processCinematicSkip(session);
    session.set.process();
    session.water.process();
    session.events.process(delta_time_float_);
    session.terrain.process(getDeltaTimeInt());
    session.weather.update(session.camera);
    session.set.processActors();
    session.mission.process();
    is_processing = 0;
    total_play_time_ += delta_time_float_;
}

// The director switches for the focus whatever camera is chosen, and a new clock starts.
void CGame::processCinematicSkip(const SGameSessionOwners &session) {
    if (!skipping_cinematic) {
        return;
    }
    if (letterbox_mode != ELetterbox::Off) {
        owners_.two_d.clearInputAndWait();
        return;
    }
    skipping_cinematic = false;
    session.sound.init(getSoundScene(session));
    static_cast<void>(
        session.set.evaluateVirtualDirector(session.script.getFocusActor(), kDirectorSwitches));
    saveClockTime();
    static_cast<void>(session.script.takeFocusActorChanged());
}

} // namespace nocturne::core
