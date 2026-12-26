// =============================================================================
// REVERB — implementation
// =============================================================================
//
// See reverb.h. Times are in milliseconds unless they say otherwise.

#include "directx/reverb.h"

#include <algorithm>
#include <cmath>

namespace nocturne_reverb {

namespace {

const float kPi = 3.14159265f;

// --- what the driver made of the three values --------------------------------

const float kShortestDecay = 0.1f;
const float kLongestDecay = 20.0f;
// The late reverb's 8.02 dB in a generic room, and that room's decay time. A
// longer tail is louder by the root of how much longer it is.
const float kGenericLate = 2.518f;
const float kGenericDecay = 1.49f;
// Damping is given at 12 kHz; this much of it is left at 5 kHz.
const float kDampingAt5kHz = 0.2066f;
const float kDullest = 0.1f;

// --- the DSP program ----------------------------------------------------------

const float kReferenceHz = 5000.0f;
// What is sent loses 1 dB at the reference frequency.
const float kInputTreble = 0.891f;

const float kEarlyTimes[] = {7.0f, 8.7f, 10.3f, 12.0f};
const float kDiffuserTimes[] = {9.0f, 10.3f, 11.7f, 13.0f};
const float kDiffusion = 0.4f;
// The reflections' -20 dB, halved by the program.
const float kEarlyGain = 0.05f;

// When the input reaches each line, and how long each is.
const float kLateTimes[] = {27.62f, 58.0f, 23.62f, 47.48f, 20.46f, 39.21f, 18.0f, 32.73f};
const float kLineTimes[] = {249.65f, 92.35f, 212.08f, 59.38f, 131.38f, 84.08f, 100.0f, 76.0f};
const float kLatestTap = 58.0f;
// The second pair of outputs, behind the first.
const float kSpreadTime = 2.0f;
const float kLateGain = 0.17f;
const float kBuildUp = 0.784f; // seconds
const float kHighestPole = 0.98f;

// --- ours -----------------------------------------------------------------------

// The reverb against the dry mix. The card's own is not known; 1 is what its
// program works out to.
const float kLevel = 1.0f;
const float kGlideTime = 20.0f;
// -100 dB of 16 bits. A second under it ends the tail.
const float kSilence = 0.33f;

// The gain left by a 60 dB decay after `share` of its time.
float decayed(float share) {
    return powf(10.0f, -3.0f * share);
}

// The one-pole low-pass that leaves `gain` at the reference frequency.
float pole_for(float gain, float rate) {
    if (gain >= 1.0f)
        return 0.0f;
    const float power = gain * gain;
    const float a = (1.0f - power * cosf(2.0f * kPi * kReferenceHz / rate)) / (1.0f - power);
    return std::min(a - sqrtf(a * a - 1.0f), kHighestPole);
}

// How much of the decay time the reference frequency gets, no more than all.
float treble_ratio(float damping) {
    if (damping >= 1.0f)
        return 1.0f;
    if (damping <= 0.0f)
        return kDullest;
    return std::max(1.0f / (1.0f + kDampingAt5kHz * (1.0f / damping - 1.0f)), kDullest);
}

// Every line into every other, by sums and differences.
template <size_t Lines>
void exchange(std::array<float, Lines> &line) {
    for (size_t apart = 1; apart < Lines; apart *= 2) {
        for (size_t i = 0; i < Lines; i++) {
            if ((i & apart) != 0)
                continue;
            const float a = line[i];
            const float b = line[i + apart];
            line[i] = a + b;
            line[i + apart] = a - b;
        }
    }
}

} // namespace

void Delay::silence() {
    std::fill(samples_.begin(), samples_.end(), 0.0f);
}

Reverb::Reverb(int rate)
    : rate_((float)rate), input_pole_(pole_for(kInputTreble, rate_)),
      input_delay_(samples(kLatestTap)) {
    for (size_t i = 0; i < kEarly; i++) {
        early_taps_[i] = samples(kEarlyTimes[i]);
        diffusers_.emplace_back(samples(kDiffuserTimes[i]));
    }
    for (size_t i = 0; i < kLines; i++) {
        late_taps_[i] = samples(kLateTimes[i]);
        lines_.emplace_back(samples(kLineTimes[i]));
    }
    spread_.assign(2, Delay(samples(kSpreadTime)));
}

size_t Reverb::samples(float milliseconds) const {
    return (size_t)lroundf(milliseconds * rate_ / 1000.0f);
}

Reverb::Levels Reverb::levels_for(const Settings &settings) const {
    const float room = kLevel * std::min(std::max(settings.volume, 0.0f), 1.0f);
    const float decay = std::min(std::max(settings.decay_time, kShortestDecay), kLongestDecay);
    const float treble = treble_ratio(settings.damping);
    const float late = kGenericLate * sqrtf(decay / kGenericDecay);
    Levels levels = {};
    levels.early = room * kEarlyGain;
    levels.late = room * late * kLateGain * sqrtf(1.0f - powf(10.0f, -kBuildUp / decay));
    for (size_t i = 0; i < kLines; i++) {
        const float share = (float)lines_[i].length() / rate_ / decay;
        levels.gain[i] = decayed(share) / sqrtf((float)kLines);
        levels.pole[i] = pole_for(decayed(share * (1.0f / treble - 1.0f)), rate_);
    }
    return levels;
}

void Reverb::set(const Settings &settings) {
    wanted_ = levels_for(settings);
    if (asleep_)
        now_ = wanted_;
    else
        glide_left_ = samples(kGlideTime);
}

void Reverb::glide() {
    if (glide_left_ == 0)
        return;
    const float share = 1.0f / (float)glide_left_--;
    now_.early += (wanted_.early - now_.early) * share;
    now_.late += (wanted_.late - now_.late) * share;
    for (size_t i = 0; i < kLines; i++) {
        now_.gain[i] += (wanted_.gain[i] - now_.gain[i]) * share;
        now_.pole[i] += (wanted_.pole[i] - now_.pole[i]) * share;
    }
}

void Reverb::mix(const float *sent, int *stereo, int frames) {
    if (asleep_) {
        const bool silent =
            std::all_of(sent, sent + frames, [](float sample) { return sample == 0.0f; });
        if (silent || now_.late <= 0.0f)
            return;
        asleep_ = false;
    }
    float peak = 0.0f;
    for (int i = 0; i < frames; i++) {
        float left, right;
        step(sent[i], &left, &right);
        *stereo++ += (int)left;
        *stereo++ += (int)right;
        peak = std::max(peak, std::max(fabsf(left), fabsf(right)));
    }
    quiet_ = peak < kSilence ? quiet_ + (size_t)frames : 0;
    if ((float)quiet_ >= rate_)
        silence();
}

void Reverb::step(float sent, float *left, float *right) {
    glide();

    // The reflections, each smeared by an all-pass.
    std::array<float, kEarly> early;
    for (size_t i = 0; i < kEarly; i++) {
        const float held = diffusers_[i].oldest();
        const float into = input_delay_.tap(early_taps_[i]) + kDiffusion * held;
        diffusers_[i].write(into);
        early[i] = held - kDiffusion * into;
    }

    // The tail, once round the lines.
    for (size_t i = 0; i < kLines; i++) {
        const float in = lines_[i].oldest() * now_.gain[i] + input_delay_.tap(late_taps_[i]);
        filtered_[i] += (in - filtered_[i]) * (1.0f - now_.pole[i]);
    }
    std::array<float, kLines> late = filtered_;
    exchange(late);
    for (size_t i = 0; i < kLines; i++)
        lines_[i].write(late[i]);

    input_ += (sent - input_) * (1.0f - input_pole_);
    input_delay_.write(input_);

    *left = now_.early * (early[0] + early[2]) + now_.late * (late[0] + spread_[0].oldest());
    *right = now_.early * (early[1] + early[3]) + now_.late * (late[1] + spread_[1].oldest());
    spread_[0].write(late[2]);
    spread_[1].write(late[3]);
}

// The tail over, everything in it forgotten.
void Reverb::silence() {
    input_ = 0.0f;
    filtered_.fill(0.0f);
    input_delay_.silence();
    for (std::vector<Delay> *delays : {&diffusers_, &lines_, &spread_}) {
        for (Delay &delay : *delays)
            delay.silence();
    }
    now_ = wanted_;
    glide_left_ = 0;
    quiet_ = 0;
    asleep_ = true;
}

float send_at(float metres) {
    const float share = (0.8f + 0.75f * metres) / (metres + 4.0f);
    return share / (1.0f - share);
}

} // namespace nocturne_reverb
