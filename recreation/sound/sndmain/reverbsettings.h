#pragma once

namespace nocturne::sound {

// A reverb as the game asks for one: EAX 1.0's three values, all 0 for none.
struct SReverbSettings {
    // 0 to 1.
    float volume = 0.0F;
    // Seconds for the tail to fall 60 dB, 0.1 to 20.
    float decay_time = 0.0F;
    // How long the highs last against the rest: 0 the least, 1 as long, 2 the longest.
    float damping = 0.0F;

    bool operator==(const SReverbSettings &) const = default;
};

// What a Sound Blaster Live!'s LiveWare 3.0 driver made of the values.
struct SReverbTone {
    // The gain of the whole reverb, and the late reverb's within it.
    float room = 0.0F;
    float late = 0.0F;
    float decay_time = 0.0F;
    // The decay time at 5 kHz over the decay time, 0.1 to 2.
    float treble_ratio = 0.0F;
};

[[nodiscard]] SReverbTone convertReverb(const SReverbSettings &settings);

// The gain a sound without a position is sent to the reverb at: -10 dB.
inline constexpr float kPlainReverbSend = 0.316F;

// The gain a sound this many feet away is sent to the reverb at, over its direct sound's.
[[nodiscard]] float getReverbSend(float distance);

} // namespace nocturne::sound
