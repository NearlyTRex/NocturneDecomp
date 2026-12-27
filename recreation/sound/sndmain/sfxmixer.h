#pragma once

#include "sound/sndmain/reverb.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <miniaudio.h>
#include <span>
#include <vector>

namespace nocturne::sound {

// The mixer the voices play into, in the output's format: miniaudio's engine, read by the audio
// device's thread in place of the original's mix buffers. Past the output's channels it mixes
// one more, what the voices send to the reverb.
class CSfxMixer {
public:
    // A format the engine can't run is fatal.
    CSfxMixer(int channel_count, int sample_rate);
    ~CSfxMixer();
    CSfxMixer(const CSfxMixer &) = delete;
    CSfxMixer &operator=(const CSfxMixer &) = delete;
    CSfxMixer(CSfxMixer &&) = delete;
    CSfxMixer &operator=(CSfxMixer &&) = delete;

    // Mixes frames.size() / the channel count frames, interleaved.
    void readFrames(std::span<float> frames);
    // From any thread.
    void setReverb(const SReverbSettings &settings);
    // Held, what rings in the reverb is silent and waits, and nothing playing reaches it. From
    // any thread.
    void holdReverb(bool held);
    // The mixer's clock in frames, which runs while voices are playing or waiting to.
    [[nodiscard]] std::uint64_t getTime() const;
    // The output's.
    [[nodiscard]] int getChannelCount() const;
    [[nodiscard]] int getSampleRate() const;
    [[nodiscard]] ma_engine &getEngine();

private:
    ma_engine engine_{};
    std::size_t channel_count_;
    CReverb reverb_;
    std::atomic<bool> reverb_held_ = false;
    // A block as the engine mixes it, and its part for the reverb.
    std::vector<float> mixed_;
    std::vector<float> sent_;
};

} // namespace nocturne::sound
