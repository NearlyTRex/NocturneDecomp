// =============================================================================
// REVERB — how long each room rings, how loudly, and that it ends
// =============================================================================

#include "directx/reverb.h"
#include "nocturne_test.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

using nocturne_reverb::Delay;
using nocturne_reverb::Reverb;
using nocturne_reverb::send_at;
using nocturne_reverb::Settings;

namespace {

const int kRate = 44100;
const int kBlock = 1024;

const Settings kCave = {0.5f, 2.886f, 1.304f};
const Settings kPaddedCell = {0.25f, 0.1f, 0.0f};
const Settings kDizzy = {0.139f, 17.234f, 0.666f};
const Settings kNone = {0.0f, 0.0f, 0.0f};

size_t frames_in(float seconds) {
    return (size_t)(seconds * (float)kRate);
}

// What the reverb adds to silence, a device buffer at a time.
std::vector<int> render(Reverb &reverb, const std::vector<float> &sent) {
    std::vector<int> out(sent.size() * 2, 0);
    for (size_t at = 0; at < sent.size(); at += kBlock) {
        const size_t frames = std::min((size_t)kBlock, sent.size() - at);
        reverb.mix(&sent[at], &out[at * 2], (int)frames);
    }
    return out;
}

// `seconds` of a tone at `level`, swelling and fading: cut off sharply it
// would have lows in it, which ring longer than the highs.
std::vector<float> tone(float hz, float seconds, float level) {
    std::vector<float> samples(frames_in(seconds));
    for (size_t i = 0; i < samples.size(); i++) {
        const float swell = sinf(3.14159265f * (float)i / (float)samples.size());
        samples[i] =
            level * swell * swell * sinf(2.0f * 3.14159265f * hz * (float)i / (float)kRate);
    }
    return samples;
}

int peak(const std::vector<int> &samples) {
    int highest = 0;
    for (int sample : samples)
        highest = std::max(highest, std::abs(sample));
    return highest;
}

// The seconds to fall 60 dB: three times those between 5 and 25 dB down, of
// the energy still to come.
float decay_of(const Settings &settings, float hz) {
    Reverb reverb(kRate);
    reverb.set(settings);
    std::vector<float> sent = tone(hz, 0.02f, 3.0e7f);
    sent.resize(frames_in(0.2f + settings.decay_time));
    const std::vector<int> out = render(reverb, sent);
    std::vector<double> to_come(sent.size());
    double energy = 0.0;
    for (size_t i = sent.size(); i-- > 0;) {
        energy += (double)out[i * 2] * out[i * 2] + (double)out[i * 2 + 1] * out[i * 2 + 1];
        to_come[i] = energy;
    }
    size_t from = 0, to = 0;
    for (size_t i = 0; i < to_come.size(); i++) {
        if (to_come[i] > energy * pow(10.0, -0.5))
            from = i;
        if (to_come[i] > energy * pow(10.0, -2.5))
            to = i;
    }
    return 3.0f * (float)(to - from) / (float)kRate;
}

bool within(float value, float wanted, float share) {
    return fabsf(value - wanted) <= wanted * share;
}

} // namespace

NOCTURNE_TEST(a_delay_gives_back_what_was_written) {
    Delay delay(3);
    for (float sample : {1.0f, 2.0f, 3.0f, 4.0f})
        delay.write(sample);
    CHECK_EQ(delay.length(), (size_t)3);
    CHECK_EQ(delay.tap(1), 4.0f);
    CHECK_EQ(delay.tap(3), 2.0f);
    CHECK_EQ(delay.oldest(), 2.0f);
    delay.silence();
    CHECK_EQ(delay.oldest(), 0.0f);
}

// The rooms the game uses most ring for their decay time, and their highs for
// what the damping leaves of it, which is never more.
NOCTURNE_TEST(each_room_rings_for_its_decay_time) {
    const struct {
        const char *name;
        Settings settings;
        float treble;
    } rooms[] = {
        {"cave", kCave, 2.886f},
        {"concert hall", {0.5f, 3.961f, 0.5f}, 3.961f * 0.829f},
        {"hangar", {0.5f, 10.0f, 0.3f}, 10.0f * 0.675f},
        {"stone corridor", {0.444f, 2.697f, 0.638f}, 2.697f * 0.895f},
        {"stone room", {0.5f, 2.309f, 0.888f}, 2.309f * 0.975f},
        {"sewer pipe", {0.652f, 2.886f, 0.25f}, 2.886f * 0.617f},
        {"forest", {0.111f, 3.145f, 0.472f}, 3.145f * 0.812f},
    };
    for (const auto &room : rooms) {
        const float low = decay_of(room.settings, 500.0f);
        const float high = decay_of(room.settings, 5000.0f);
        CHECK_AT(within(low, room.settings.decay_time, 0.1f),
                 std::string(room.name) + " " + std::to_string(low));
        CHECK_AT(within(high, room.treble, 0.1f),
                 std::string(room.name) + " highs " + std::to_string(high));
    }
}

// With no room asked for, or nothing sent, the mix is left as it was.
NOCTURNE_TEST(nothing_is_added_without_a_room_or_a_sound) {
    Reverb reverb(kRate);
    const std::vector<float> loud = tone(500.0f, 0.1f, 10000.0f);
    CHECK_EQ(peak(render(reverb, loud)), 0);
    reverb.set(kNone);
    CHECK_EQ(peak(render(reverb, loud)), 0);
    reverb.set(kCave);
    CHECK_EQ(peak(render(reverb, std::vector<float>(kBlock, 0.0f))), 0);
    CHECK(peak(render(reverb, loud)) > 0);
}

// The first reflection comes 7 ms after the sound.
NOCTURNE_TEST(the_first_reflection_is_seven_milliseconds_behind) {
    Reverb reverb(kRate);
    reverb.set(kCave);
    std::vector<float> click(kBlock, 0.0f);
    click[0] = 30000.0f;
    const std::vector<int> out = render(reverb, click);
    size_t first = 0;
    while (out[first] == 0)
        first++;
    CHECK_EQ(first / 2, (size_t)309);
}

// A tail is over once a second of it can't be heard, and the next sound rings
// as the first did.
NOCTURNE_TEST(a_tail_ends) {
    Reverb reverb(kRate);
    reverb.set(kPaddedCell);
    std::vector<float> sent = tone(500.0f, 0.1f, 20000.0f);
    sent.resize(frames_in(3.0f));
    const std::vector<int> first = render(reverb, sent);
    CHECK(peak(first) > 0);
    CHECK(render(reverb, sent) == first);
}

// The longest tail there is falls throughout.
NOCTURNE_TEST(the_longest_tail_never_grows) {
    Reverb reverb(kRate);
    reverb.set(kDizzy);
    render(reverb, tone(500.0f, 1.0f, 20000.0f));
    const std::vector<float> silence(frames_in(2.0f), 0.0f);
    int last = peak(render(reverb, silence));
    for (int i = 0; i < 4; i++) {
        const int next = peak(render(reverb, silence));
        CHECK(next < last);
        last = next;
    }
}

// Another room takes over in 20 ms with no step in what is heard.
NOCTURNE_TEST(the_room_changes_without_a_click) {
    Reverb reverb(kRate);
    reverb.set(kCave);
    std::vector<int> out = render(reverb, tone(200.0f, 0.5f, 20000.0f));
    const size_t change = out.size();
    reverb.set(kNone);
    const std::vector<int> after = render(reverb, std::vector<float>(kBlock * 2, 0.0f));
    out.insert(out.end(), after.begin(), after.end());
    int before_step = 0, after_step = 0;
    for (size_t i = change - kBlock * 4; i + 2 < out.size(); i++) {
        int &step = i + 2 < change ? before_step : after_step;
        step = std::max(step, std::abs(out[i + 2] - out[i]));
    }
    CHECK(before_step > 0);
    CHECK_AT(after_step <= before_step + before_step / 2,
             std::to_string(before_step) + " then " + std::to_string(after_step));
    CHECK_EQ(peak(std::vector<int>(after.end() - kBlock, after.end())), 0);
}

// -12 dB at the listener, level with the voice at 4.8 metres, and further off
// louder than it.
NOCTURNE_TEST(a_voice_is_sent_more_the_further_it_is) {
    CHECK(within(send_at(0.0f), 0.25f, 0.001f));
    CHECK(within(send_at(4.8f), 1.0f, 0.001f));
    CHECK(within(send_at(1.0e6f), 3.0f, 0.001f));
}

NOCTURNE_TEST_MAIN()
