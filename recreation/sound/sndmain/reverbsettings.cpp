#include "sound/sndmain/reverbsettings.h"

#include <algorithm>
#include <cmath>

// The driver's own figures, from research/04-mp3_audio_system/eax_reverb_implementation.md.
namespace nocturne::sound {
namespace {

constexpr float kShortestDecay = 0.1F;
constexpr float kLongestDecay = 20.0F;
// The generic room's late reverb, 8.02 dB, at its own decay time.
constexpr float kGenericLate = 2.518F;
constexpr float kGenericDecay = 1.49F;
// Damping is given at 12 kHz: what is left of a one-pole filter's loss there at 5 kHz.
constexpr float kDampingShareAt5kHz = 0.2066F;
constexpr float kLeastTreble = 0.1F;
constexpr float kMostTreble = 2.0F;

constexpr float kMetresPerFoot = 0.3048F;
// The reverb's share of a sound: 0.8 / 4 at the listener, rising toward 0.75.
constexpr float kNearShare = 0.8F;
constexpr float kSharePerMetre = 0.75F;
constexpr float kShareDistance = 4.0F;

float convertDamping(float damping) {
    if (damping <= 0.0F) {
        return kLeastTreble;
    }
    const float ratio = damping >= 1.0F
                            ? damping
                            : 1.0F / (1.0F + (kDampingShareAt5kHz * ((1.0F / damping) - 1.0F)));
    return std::clamp(ratio, kLeastTreble, kMostTreble);
}

} // namespace

// A longer tail is made louder, so it starts no quieter than a short one.
SReverbTone convertReverb(const SReverbSettings &settings) {
    const float decay_time = std::clamp(settings.decay_time, kShortestDecay, kLongestDecay);
    return {.room = std::clamp(settings.volume, 0.0F, 1.0F),
            .late = kGenericLate * std::sqrt(decay_time / kGenericDecay),
            .decay_time = decay_time,
            .treble_ratio = convertDamping(settings.damping)};
}

float getReverbSend(float distance) {
    const float metres = distance * kMetresPerFoot;
    const float share = (kNearShare + (kSharePerMetre * metres)) / (metres + kShareDistance);
    return share / (1.0F - share);
}

} // namespace nocturne::sound
