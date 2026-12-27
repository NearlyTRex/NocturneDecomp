#include "sound/sndmain/sfxmixer.h"

#include "common/error/error.h"

#include <algorithm>
#include <format>

namespace nocturne::sound {

CSfxMixer::CSfxMixer(int channel_count, int sample_rate)
    : channel_count_(static_cast<std::size_t>(channel_count)), reverb_(channel_count, sample_rate) {
    ma_engine_config config = ma_engine_config_init();
    config.noDevice = MA_TRUE;
    config.channels = static_cast<ma_uint32>(channel_count) + 1;
    config.sampleRate = static_cast<ma_uint32>(sample_rate);
    if (channel_count < 1 || ma_engine_init(&config, &engine_) != MA_SUCCESS) {
        common::displayErrorAndQuit(
            std::format("Unable to mix {} channels at {} Hz", channel_count, sample_rate));
    }
}

CSfxMixer::~CSfxMixer() {
    ma_engine_uninit(&engine_);
}

// The engine mixes nothing at all while no voice is playing, so what it leaves is silence, over
// which the reverb still rings out.
void CSfxMixer::readFrames(std::span<float> frames) {
    const std::size_t frame_count = frames.size() / channel_count_;
    const std::size_t mixed_channels = channel_count_ + 1;
    mixed_.assign(frame_count * mixed_channels, 0.0F);
    sent_.resize(frame_count);
    ma_engine_read_pcm_frames(&engine_, mixed_.data(), frame_count, nullptr);
    for (std::size_t frame = 0; frame < frame_count; ++frame) {
        const std::span<const float> mixed =
            std::span(mixed_).subspan(frame * mixed_channels, mixed_channels);
        std::ranges::copy(mixed.first(channel_count_),
                          frames.subspan(frame * channel_count_).begin());
        sent_[frame] = mixed.back();
    }
    if (!reverb_held_) {
        reverb_.process(sent_, frames);
    }
}

void CSfxMixer::setReverb(const SReverbSettings &settings) {
    reverb_.set(settings);
}

void CSfxMixer::holdReverb(bool held) {
    reverb_held_ = held;
}

std::uint64_t CSfxMixer::getTime() const {
    return ma_engine_get_time_in_pcm_frames(&engine_);
}

int CSfxMixer::getChannelCount() const {
    return static_cast<int>(channel_count_);
}

int CSfxMixer::getSampleRate() const {
    return static_cast<int>(ma_engine_get_sample_rate(&engine_));
}

ma_engine &CSfxMixer::getEngine() {
    return engine_;
}

} // namespace nocturne::sound
