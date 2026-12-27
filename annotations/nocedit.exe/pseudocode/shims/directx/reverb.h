#pragma once

// =============================================================================
// REVERB — the room EAX 1.0 asked the sound card for
// =============================================================================
//
// The game sends three values with every camera (volume, decay time, damping)
// through DirectSound's property set, and left the reverb itself to a Sound
// Blaster Live!. This is that reverb in software: a few early reflections, then
// a tail from eight delay lines feeding each other, at the lengths and levels
// Creative's driver used. The working is in
// research/04-mp3_audio_system/eax_reverb_implementation.md.
//
// One of them serves the whole mix, as on the card: directx/dsound.cpp sums what
// each voice sends and adds the result to the output. It runs on the audio
// thread, and set() with it held off by SDL's audio lock.

#include <array>
#include <cstddef>
#include <vector>

namespace nocturne_reverb {

// EAX 1.0's properties, as they arrive. A volume of 0 is no reverb.
struct Settings {
    float volume;     // 0 to 1
    float decay_time; // seconds to fall 60 dB
    float damping;    // 0 the dullest tail, 1 even
};

// The last `length` samples written.
class Delay {
public:
    explicit Delay(size_t length) : samples_(length, 0.0f) {}

    // The sample written `ago` writes back, from 1 to the length.
    float tap(size_t ago) const {
        return samples_[ago <= at_ ? at_ - ago : at_ + samples_.size() - ago];
    }
    float oldest() const {
        return samples_[at_];
    }
    void write(float sample) {
        samples_[at_] = sample;
        at_ = at_ + 1 == samples_.size() ? 0 : at_ + 1;
    }
    size_t length() const {
        return samples_.size();
    }
    void silence();

private:
    std::vector<float> samples_;
    size_t at_ = 0;
};

class Reverb {
public:
    explicit Reverb(int rate);

    // The levels move there over the next moments; the tail rings on.
    void set(const Settings &settings);

    // The reverb of `frames` mono samples, added to as many stereo frames.
    // Both are in 16-bit units.
    void mix(const float *sent, int *stereo, int frames);

    // The tail over, everything in it forgotten.
    void silence();

private:
    static const size_t kLines = 8;
    static const size_t kEarly = 4;

    struct Levels {
        float early;
        float late;
        std::array<float, kLines> gain; // of each line, once round
        std::array<float, kLines> pole; // and its low-pass
    };

    size_t samples(float milliseconds) const;
    Levels levels_for(const Settings &settings) const;
    void glide();
    void step(float sent, float *left, float *right);

    float rate_;
    Levels now_ = {};
    Levels wanted_ = {};
    size_t glide_left_ = 0;
    bool asleep_ = true; // nothing sent, nothing ringing
    size_t quiet_ = 0;   // frames since anything was heard

    float input_pole_;
    float input_ = 0.0f;
    Delay input_delay_;
    std::array<size_t, kEarly> early_taps_;
    std::array<size_t, kLines> late_taps_;
    std::vector<Delay> diffusers_;
    std::vector<Delay> lines_;
    std::vector<Delay> spread_;
    std::array<float, kLines> filtered_ = {};
};

// The gain a voice `metres` away is sent at, over the gain it is heard at: -12
// dB at the listener, passing it at 4.8 metres.
float send_at(float metres);

// And a voice with no position: -10 dB.
const float kPlainSend = 0.316f;

} // namespace nocturne_reverb
