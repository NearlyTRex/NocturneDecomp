#include "common/error/error.h"
#include "sound/sndmain/sfxmixer.h"
#include "sound/sndmain/sndmain.h"

#include <algorithm>
#include <cmath>
#include <format>

namespace nocturne::sound {

CSfxOptions &CSndMain::getNextSfxOptions() {
    return sfx_options_.at(sfx_last_slot_);
}

// nocedit 0x005a88e0
// bw1 0x00572780
// bw2 0x00550110
// bw3 0x00555c90
void CSndMain::setNextSfxStaticPosition(double pos_x, double pos_y, double pos_z) {
    CSfxOptions &options = getNextSfxOptions();
    options.position = {.x = pos_x, .y = pos_y, .z = pos_z};
    options.position_source_ptr = nullptr;
}

// The original followed a null source too, reading through it; here it stops the following.
// nocedit 0x005a8940
// bw1 0x005727e0
// bw2 0x00550170
// bw3 0x00555cf0
void CSndMain::setNextSfxTrackedFloatPosition(const common::CVector3f *position_source_ptr) {
    getNextSfxOptions().position_source_ptr = position_source_ptr;
}

// The original followed a null source too, reading through it; here it stops the following.
// nocedit 0x005a8a00
// bw1 0x00572880
// bw2 0x00550210
// bw3 0x00555d90
void CSndMain::setNextSfxTrackedVelocity1(const common::CVector3f *velocity_source_ptr) {
    getNextSfxOptions().velocity_source_ptr = velocity_source_ptr;
}

// nocedit 0x005a8a60
// bw1 0x005728e0
// bw2 0x00550270
// bw3 0x00555df0
void CSndMain::setNextSfxVolume(float volume) {
    getNextSfxOptions().current_volume = volume;
}

// nocedit 0x005a8a80
// bw1 0x00572900
// bw2 0x00550290
// bw3 0x00555e10
void CSndMain::setNextSfxBaseFrequency(float base_frequency) {
    getNextSfxOptions().base_frequency = base_frequency;
}

// nocedit 0x005a8af0
// bw1 0x00572980
// bw2 0x00550310
// bw3 0x00555e90
void CSndMain::setNextSfxChannel(int channel_index) {
    checkSfxChannel("setNextSfxChannel", channel_index);
    getNextSfxOptions().channel_index = channel_index;
}

// nocedit 0x005a8b40
// bw1 0x005729d0
// bw2 0x00550360
// bw3 0x00555ee0
void CSndMain::setNextSfxDelay(double delay_seconds) {
    getNextSfxOptions().delay_remaining = delay_seconds;
}

// nocedit 0x005a8b70
// bw1 0x005729f0
// bw2 0x00550380
// bw3 0x00555f00
void CSndMain::setNextSfxFlags(std::uint32_t flags) {
    getNextSfxOptions().flags = flags;
}

// The original kept two, by an index outside which was fatal; the game only ever set the first.
// nocedit 0x005a8aa0
// bw1 0x00572920
// bw2 0x005502b0
// bw3 0x00555e30
void CSndMain::setNextSfxUserData(const void *user_data) {
    getNextSfxOptions().user_data = user_data;
}

// nocedit 0x005a8b90
// bw1 0x00572a10
// bw2 0x005503a0
// bw3 0x00555f20
void CSndMain::setNextSfxFlagBits(std::uint32_t flag_mask) {
    getNextSfxOptions().flags |= flag_mask;
}

// nocedit 0x005a8be0
// bw1 0x00572a50
// bw2 0x005503e0
// bw3 0x00555f60
void CSndMain::setNextSfxTriggerTime(double playback_position,
                                     EPlaybackPosType playback_position_type) {
    CSfxOptions &options = getNextSfxOptions();
    options.playback_position = playback_position;
    options.playback_position_type = playback_position_type;
}

// nocedit 0x005a8c30
// bw1 0x00572ac0
// bw2 0x00550450
// bw3 0x00555fd0
void CSndMain::pushSfxOptions() {
    if (sfx_last_slot_ + 1 == sfx_options_.size()) {
        common::displayErrorAndQuit("pushSfxOptions - stack full");
    }
    ++sfx_last_slot_;
    sfx_options_.at(sfx_last_slot_) = sfx_options_.at(sfx_last_slot_ - 1);
}

// nocedit 0x005a8cb0
void CSndMain::popSfxOptions() {
    if (sfx_last_slot_ == 0) {
        common::displayErrorAndQuit("popSfxOptions - stack empty");
    }
    --sfx_last_slot_;
}

void CSndMain::checkSfxChannel(std::string_view function, int channel_index) {
    if (channel_index < 0 || channel_index >= kMaxSfxChannels) {
        common::displayErrorAndQuit(
            std::format("{} - invalid channel index: {}", function, channel_index));
    }
}

// The original's audio thread took the new volume up at its next mix, and pushed it to a
// hardware voice at once; here the channel's sounds take it at once, without waiting on a poll.
// nocedit 0x005a9cf0
void CSndMain::setSfxChannelVol(int channel_index, float volume) {
    checkSfxChannel("setSfxChannelVol", channel_index);
    sfx_channel_volumes_.at(static_cast<std::size_t>(channel_index)) = volume;
    for (CSfxSlot &slot : sfx_slots_) {
        if (slot.options.channel_index == channel_index) {
            static_cast<void>(slot.compute(0.0F));
        }
    }
}

// nocedit 0x005a9d90
float CSndMain::getSfxChannelVol(int channel_index) const {
    checkSfxChannel("getSfxChannelVol", channel_index);
    return sfx_channel_volumes_.at(static_cast<std::size_t>(channel_index));
}

// nocedit 0x005a9de0
void CSndMain::setNumberOfSfxChannels(int channel_count) {
    if (channel_count > kMaxSfxChannels) {
        common::displayErrorAndQuit("setNumberOfSfxChannels - too many!");
    }
    max_sound_channels_ = channel_count;
}

// nocedit 0x005a9e20
// bw1 0x00573c50
// bw2 0x00551220
// bw3 0x00556db0
void CSndMain::enableSfxChannel(int channel_index, bool enable_state) {
    checkSfxChannel("enableSfxChannel", channel_index);
    sfx_channel_enabled_.at(static_cast<std::size_t>(channel_index)) = enable_state;
    if (enable_state) {
        return;
    }
    for (CSfxSlot &slot : sfx_slots_) {
        if (slot.options.channel_index == channel_index) {
            slot.kill();
        }
    }
}

// nocedit 0x005a9ea0
bool CSndMain::isSfxChannelEnabled(int channel_index) const {
    checkSfxChannel("isSfxChannelEnabled", channel_index);
    return sfx_channel_enabled_.at(static_cast<std::size_t>(channel_index));
}

// nocedit 0x005a96b0
bool CSndMain::isSoundMuted() const {
    return sound_muted_;
}

// nocedit 0x005a96c0
void CSndMain::setSoundMuted(bool muted) {
    sound_muted_ = muted;
    if (muted) {
        resetSoundDevice();
    }
}

float CSndMain::getMovieVolume() const {
    return static_cast<float>(movie_volume_percent_) / kFullMovieVolumePercent;
}

// Rounded: the menu steps in fifths, and five steps of 0.2 come to a hair under 1.
void CSndMain::setMovieVolume(float volume) {
    movie_volume_percent_ =
        std::clamp(static_cast<int>(std::lround(volume * kFullMovieVolumePercent)), 0,
                   kFullMovieVolumePercent);
}

// The original sent it to the sound card, whose EAX the mixer's reverb stands in for.
// nocedit 0x005ab6e0
// nocturne 0x00528630
// bw1 0x005756f0
// bw2 0x00552cc0
// bw3 0x00558860
void CSndMain::setReverb(const SReverbSettings &settings) {
    reverb_ = settings;
    updateMixerReverb();
}

const SReverbSettings &CSndMain::getReverb() const {
    return reverb_;
}

bool CSndMain::isReverbEnabled() const {
    return reverb_enabled_;
}

void CSndMain::enableReverb(bool enable_state) {
    reverb_enabled_ = enable_state;
    updateMixerReverb();
}

void CSndMain::updateMixerReverb() {
    if (mixer_ != nullptr) {
        mixer_->setReverb(reverb_enabled_ ? reverb_ : SReverbSettings{});
    }
}

} // namespace nocturne::sound
