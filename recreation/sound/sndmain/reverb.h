#pragma once

#include "sound/sndmain/reverbsettings.h"

#include <array>
#include <cstddef>
#include <mutex>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::sound {

// The last length samples pushed, all silent at first.
class CDelayLine {
public:
    explicit CDelayLine(std::size_t length);

    // The sample pushed delay pushes ago, from 1 to the length.
    [[nodiscard]] float read(std::size_t delay) const;
    void push(float sample);
    void clear();
    [[nodiscard]] std::size_t getLength() const;

private:
    std::vector<float> samples_;
    std::size_t next_ = 0;
};

// The one reverb every sound is sent to, in place of the sound card's: a few early reflections,
// then a tail from eight delay lines feeding each other.
class CReverb {
public:
    CReverb(int channel_count, int sample_rate);

    // Taken up over the next moments mixed, the tail left ringing; from any thread.
    void set(const SReverbSettings &settings);
    // Adds the reverb of the sent samples to as many interleaved frames.
    void process(std::span<const float> sent, std::span<float> frames);

private:
    static constexpr std::size_t kLineCount = 8;
    static constexpr std::size_t kReflectionCount = 4;

    struct SFrame {
        float left = 0.0F;
        float right = 0.0F;
    };
    // What the settings change.
    struct SLevels {
        float early = 0.0F;
        float late = 0.0F;
        // Each line's gain, and its low-pass's pole.
        std::array<float, kLineCount> gains{};
        std::array<float, kLineCount> poles{};
    };

    [[nodiscard]] std::size_t toSamples(float milliseconds) const;
    [[nodiscard]] SLevels getLevels(const SReverbSettings &settings) const;
    [[nodiscard]] std::optional<SReverbSettings> takeSettings();
    void changeLevels(const SReverbSettings &settings);
    void glide();
    [[nodiscard]] SFrame processSample(float sent);
    [[nodiscard]] SFrame addReflections();
    void addFrame(const SFrame &frame, std::span<float> output) const;
    void clear();

    std::size_t channel_count_;
    float sample_rate_;

    std::mutex mutex_;
    // Set but not taken up yet.
    std::optional<SReverbSettings> settings_ = SReverbSettings{};

    // The levels now and those they glide to, and the samples left to get there.
    SLevels levels_;
    SLevels wanted_;
    std::size_t glide_samples_ = 0;
    // Nothing sent and nothing left ringing.
    bool asleep_ = true;
    std::size_t quiet_samples_ = 0;

    // The sent sound, its highs a little lower.
    float input_pole_;
    float input_ = 0.0F;
    CDelayLine input_delay_;
    std::array<std::size_t, kReflectionCount> reflection_delays_{};
    std::vector<CDelayLine> diffusers_;
    std::array<std::size_t, kLineCount> tail_delays_{};
    std::vector<CDelayLine> lines_;
    std::array<float, kLineCount> filtered_{};
    // The tail's second pair of outputs, a little behind the first.
    std::vector<CDelayLine> outputs_;
};

} // namespace nocturne::sound
