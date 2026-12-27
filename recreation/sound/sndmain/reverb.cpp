#include "sound/sndmain/reverb.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

// The structure and lengths are those of Creative's reverb for the Sound Blaster Live!, as
// research/04-mp3_audio_system/eax_reverb_implementation.md describes it. Every time is in
// milliseconds.
namespace nocturne::sound {
namespace {

constexpr float kMillisecondsPerSecond = 1000.0F;
constexpr float kReferenceHz = 5000.0F;
constexpr float kDecibelsPerDecade = 20.0F;
// What a decay time takes off a sound.
constexpr float kDecayDecibels = -60.0F;

// The sent sound's gain at 5 kHz: -1 dB.
constexpr float kInputTreble = 0.891F;

// When each reflection is heard, and how long the all-pass each goes through smears it.
constexpr std::array kReflectionTimes{7.0F, 8.7F, 10.3F, 12.0F};
constexpr std::array kDiffuserTimes{9.0F, 10.3F, 11.7F, 13.0F};
constexpr float kDiffuserGain = 0.4F;
// The reflections' -20 dB, and the program's own half.
constexpr float kEarlyGain = 0.05F;

// When the sent sound goes into each line, and how long each line is.
constexpr std::array kTailTimes{27.62F, 58.0F, 23.62F, 47.48F, 20.46F, 39.21F, 18.0F, 32.73F};
constexpr std::array kLineTimes{249.65F, 92.35F, 212.08F, 59.38F, 131.38F, 84.08F, 100.0F, 76.0F};
constexpr float kLongestInputTime = 58.0F;
constexpr float kOutputTime = 2.0F;
// A long tail builds up, which the program's gain allows for.
constexpr float kLateGain = 0.17F;
constexpr float kBuildUpSeconds = 0.784F;
// Above this a line's low-pass would silence a very short tail.
constexpr float kMostPole = 0.98F;

// The whole reverb against the dry sound, which nothing found gives: 1 is as the program has it.
constexpr float kLevel = 1.0F;

// How long new levels take to be reached.
constexpr float kGlideTime = 20.0F;
// -100 dB, below which a second of it is the end of the tail.
constexpr float kSilence = 1e-5F;

float fromDecibels(float decibels) {
    return std::pow(10.0F, decibels / kDecibelsPerDecade);
}

// The pole of a one-pole low-pass that passes the gain at 5 kHz.
float getPole(float treble_gain, float sample_rate) {
    if (treble_gain >= 1.0F) {
        return 0.0F;
    }
    const float power = treble_gain * treble_gain;
    const float cosine = std::cos(2.0F * std::numbers::pi_v<float> * kReferenceHz / sample_rate);
    const float half = (1.0F - (power * cosine)) / (1.0F - power);
    return std::min(1.0F / (half + std::sqrt((half * half) - 1.0F)), kMostPole);
}

// A step of the way from value to wanted.
void approach(float &value, float wanted, float share) {
    value += (wanted - value) * share;
}

// Sums and differences of every pair, in three rounds: a Hadamard matrix.
template <std::size_t Count>
void mixLines(std::array<float, Count> &lines) {
    for (std::size_t span = 1; span < Count; span *= 2) {
        for (std::size_t index = 0; index < Count; ++index) {
            if ((index & span) == 0) {
                const float first = lines.at(index);
                const float second = lines.at(index + span);
                lines.at(index) = first + second;
                lines.at(index + span) = first - second;
            }
        }
    }
}

} // namespace

CDelayLine::CDelayLine(std::size_t length) : samples_(length) {}

float CDelayLine::read(std::size_t delay) const {
    return samples_[delay <= next_ ? next_ - delay : next_ + samples_.size() - delay];
}

void CDelayLine::push(float sample) {
    samples_[next_] = sample;
    next_ = next_ + 1 == samples_.size() ? 0 : next_ + 1;
}

void CDelayLine::clear() {
    std::ranges::fill(samples_, 0.0F);
}

std::size_t CDelayLine::getLength() const {
    return samples_.size();
}

CReverb::CReverb(int channel_count, int sample_rate)
    : channel_count_(static_cast<std::size_t>(channel_count)),
      sample_rate_(static_cast<float>(sample_rate)),
      input_pole_(getPole(kInputTreble, sample_rate_)), input_delay_(toSamples(kLongestInputTime)) {
    std::ranges::transform(kReflectionTimes, reflection_delays_.begin(),
                           [this](float time) { return toSamples(time); });
    std::ranges::transform(kTailTimes, tail_delays_.begin(),
                           [this](float time) { return toSamples(time); });
    for (const float time : kDiffuserTimes) {
        diffusers_.emplace_back(toSamples(time));
    }
    for (const float time : kLineTimes) {
        lines_.emplace_back(toSamples(time));
    }
    outputs_.assign(2, CDelayLine(toSamples(kOutputTime)));
}

// At least one, however low the rate.
std::size_t CReverb::toSamples(float milliseconds) const {
    return static_cast<std::size_t>(
        std::max(std::lround(milliseconds * sample_rate_ / kMillisecondsPerSecond), 1L));
}

void CReverb::set(const SReverbSettings &settings) {
    const std::scoped_lock lock(mutex_);
    settings_ = settings;
}

// Each line loses what the decay time takes off a sound over its length, and at 5 kHz what the
// shorter time there does. The highs can't outlast the rest, as on the card.
CReverb::SLevels CReverb::getLevels(const SReverbSettings &settings) const {
    const SReverbTone tone = convertReverb(settings);
    const float build_up = std::pow(10.0F, -kBuildUpSeconds / tone.decay_time);
    SLevels levels{.early = kLevel * tone.room * kEarlyGain,
                   .late = kLevel * tone.room * tone.late * kLateGain * std::sqrt(1.0F - build_up)};
    for (std::size_t line = 0; line < kLineCount; ++line) {
        const float decays =
            static_cast<float>(lines_.at(line).getLength()) / sample_rate_ / tone.decay_time;
        levels.gains.at(line) =
            fromDecibels(kDecayDecibels * decays) / std::sqrt(static_cast<float>(kLineCount));
        levels.poles.at(line) =
            getPole(fromDecibels(kDecayDecibels * decays * ((1.0F / tone.treble_ratio) - 1.0F)),
                    sample_rate_);
    }
    return levels;
}

std::optional<SReverbSettings> CReverb::takeSettings() {
    const std::scoped_lock lock(mutex_);
    return std::exchange(settings_, std::nullopt);
}

// With nothing ringing there is nothing to glide.
void CReverb::changeLevels(const SReverbSettings &settings) {
    wanted_ = getLevels(settings);
    if (asleep_) {
        levels_ = wanted_;
        glide_samples_ = 0;
    } else {
        glide_samples_ = toSamples(kGlideTime);
    }
}

void CReverb::glide() {
    if (glide_samples_ == 0) {
        return;
    }
    const float share = 1.0F / static_cast<float>(glide_samples_);
    approach(levels_.early, wanted_.early, share);
    approach(levels_.late, wanted_.late, share);
    for (std::size_t line = 0; line < kLineCount; ++line) {
        approach(levels_.gains.at(line), wanted_.gains.at(line), share);
        approach(levels_.poles.at(line), wanted_.poles.at(line), share);
    }
    --glide_samples_;
}

void CReverb::process(std::span<const float> sent, std::span<float> frames) {
    if (const std::optional<SReverbSettings> settings = takeSettings()) {
        changeLevels(*settings);
    }
    if (asleep_) {
        if (levels_.late <= 0.0F ||
            std::ranges::all_of(sent, [](float sample) { return sample == 0.0F; })) {
            return;
        }
        asleep_ = false;
    }
    float peak = 0.0F;
    for (std::size_t index = 0; index < sent.size(); ++index) {
        const SFrame frame = processSample(sent[index]);
        addFrame(frame, frames.subspan(index * channel_count_, channel_count_));
        peak = std::max({peak, std::abs(frame.left), std::abs(frame.right)});
    }
    quiet_samples_ = peak < kSilence ? quiet_samples_ + sent.size() : 0;
    if (static_cast<float>(quiet_samples_) >= sample_rate_) {
        clear();
    }
}

CReverb::SFrame CReverb::processSample(float sent) {
    glide();
    SFrame frame = addReflections();
    for (std::size_t line = 0; line < kLineCount; ++line) {
        const CDelayLine &delay = lines_.at(line);
        const float sample = (delay.read(delay.getLength()) * levels_.gains.at(line)) +
                             input_delay_.read(tail_delays_.at(line));
        approach(filtered_.at(line), sample, 1.0F - levels_.poles.at(line));
    }
    std::array<float, kLineCount> mixed = filtered_;
    mixLines(mixed);
    for (std::size_t line = 0; line < kLineCount; ++line) {
        lines_.at(line).push(mixed.at(line));
    }
    approach(input_, sent, 1.0F - input_pole_);
    input_delay_.push(input_);
    frame.left += levels_.late * (mixed[0] + outputs_[0].read(outputs_[0].getLength()));
    frame.right += levels_.late * (mixed[1] + outputs_[1].read(outputs_[1].getLength()));
    outputs_[0].push(mixed[2]);
    outputs_[1].push(mixed[3]);
    return frame;
}

// The first and third to the left, the others to the right.
CReverb::SFrame CReverb::addReflections() {
    std::array<float, kReflectionCount> reflections{};
    for (std::size_t index = 0; index < kReflectionCount; ++index) {
        CDelayLine &diffuser = diffusers_.at(index);
        const float held = diffuser.read(diffuser.getLength());
        const float into = input_delay_.read(reflection_delays_.at(index)) + (kDiffuserGain * held);
        diffuser.push(into);
        reflections.at(index) = held - (kDiffuserGain * into);
    }
    return {.left = levels_.early * (reflections[0] + reflections[2]),
            .right = levels_.early * (reflections[1] + reflections[3])};
}

// One channel takes the middle of the two; any past the second take nothing.
void CReverb::addFrame(const SFrame &frame, std::span<float> output) const {
    if (channel_count_ == 1) {
        output[0] += (frame.left + frame.right) / 2.0F;
        return;
    }
    output[0] += frame.left;
    output[1] += frame.right;
}

void CReverb::clear() {
    input_ = 0.0F;
    filtered_.fill(0.0F);
    input_delay_.clear();
    for (std::vector<CDelayLine> *const lines : {&diffusers_, &lines_, &outputs_}) {
        std::ranges::for_each(*lines, &CDelayLine::clear);
    }
    levels_ = wanted_;
    glide_samples_ = 0;
    quiet_samples_ = 0;
    asleep_ = true;
}

} // namespace nocturne::sound
