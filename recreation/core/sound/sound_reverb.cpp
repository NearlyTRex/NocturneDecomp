#include "common/error/error.h"
#include "core/sound/sound.h"
#include "sound/sndmain/reverbsettings.h"
#include "sound/sndmain/sndmain.h"

#include <array>
#include <cstddef>

namespace nocturne::core {
namespace {

using sound::SReverbSettings;

// No reverb, then EAX 1.0's rooms in its order.
constexpr std::array kReverbPresets{
    SReverbSettings{},
    // Generic
    SReverbSettings{.volume = 0.5F, .decay_time = 1.493F, .damping = 0.5F},
    // Padded cell
    SReverbSettings{.volume = 0.25F, .decay_time = 0.1F, .damping = 0.0F},
    // Room
    SReverbSettings{.volume = 0.417F, .decay_time = 0.4F, .damping = 0.666F},
    // Bathroom
    SReverbSettings{.volume = 0.653F, .decay_time = 1.499F, .damping = 0.166F},
    // Living room
    SReverbSettings{.volume = 0.208F, .decay_time = 0.478F, .damping = 0.0F},
    // Stone room
    SReverbSettings{.volume = 0.5F, .decay_time = 2.309F, .damping = 0.888F},
    // Auditorium
    SReverbSettings{.volume = 0.403F, .decay_time = 4.279F, .damping = 0.5F},
    // Concert hall
    SReverbSettings{.volume = 0.5F, .decay_time = 3.961F, .damping = 0.5F},
    // Cave
    SReverbSettings{.volume = 0.5F, .decay_time = 2.886F, .damping = 1.304F},
    // Arena
    SReverbSettings{.volume = 0.361F, .decay_time = 7.284F, .damping = 0.332F},
    // Hangar
    SReverbSettings{.volume = 0.5F, .decay_time = 10.0F, .damping = 0.3F},
    // Carpeted hallway
    SReverbSettings{.volume = 0.153F, .decay_time = 0.259F, .damping = 2.0F},
    // Hallway
    SReverbSettings{.volume = 0.361F, .decay_time = 1.493F, .damping = 0.0F},
    // Stone corridor
    SReverbSettings{.volume = 0.444F, .decay_time = 2.697F, .damping = 0.638F},
    // Alley
    SReverbSettings{.volume = 0.25F, .decay_time = 1.752F, .damping = 0.776F},
    // Forest
    SReverbSettings{.volume = 0.111F, .decay_time = 3.145F, .damping = 0.472F},
    // City
    SReverbSettings{.volume = 0.111F, .decay_time = 2.767F, .damping = 0.224F},
    // Mountains
    SReverbSettings{.volume = 0.194F, .decay_time = 7.841F, .damping = 0.472F},
    // Quarry
    SReverbSettings{.volume = 1.0F, .decay_time = 1.499F, .damping = 0.5F},
    // Plain
    SReverbSettings{.volume = 0.097F, .decay_time = 2.767F, .damping = 0.224F},
    // Parking lot
    SReverbSettings{.volume = 0.208F, .decay_time = 1.652F, .damping = 1.5F},
    // Sewer pipe
    SReverbSettings{.volume = 0.652F, .decay_time = 2.886F, .damping = 0.25F},
    // Underwater
    SReverbSettings{.volume = 1.0F, .decay_time = 1.499F, .damping = 0.0F},
    // Drugged
    SReverbSettings{.volume = 0.875F, .decay_time = 8.392F, .damping = 1.388F},
    // Dizzy
    SReverbSettings{.volume = 0.139F, .decay_time = 17.234F, .damping = 0.666F},
    // Psychotic
    SReverbSettings{.volume = 0.486F, .decay_time = 7.563F, .damping = 0.806F},
};

} // namespace

// Kept for init, as the menus turn it off.
// nocedit 0x005b3c90
// nocturne 0x0052ecb0
// bw1 0x0057dad0
// bw2 0x0055b080
// bw3 0x00560c00
void CSound::setReverb(const sound::SReverbSettings &settings) {
    reverb_ = settings;
    sound_main_.setReverb(settings);
}

// nocedit 0x005b3cc0
// nocturne 0x0052ece0
// bw1 0x0057db00
// bw2 0x0055b0b0
// bw3 0x00560c30
void CSound::setReverbPreset(int index) {
    if (static_cast<std::size_t>(index) >= kReverbPresets.size()) {
        common::displayErrorAndQuit("CSound::setReverbPreset - invalid index");
    }
    setReverb(kReverbPresets.at(static_cast<std::size_t>(index)));
}

} // namespace nocturne::core
