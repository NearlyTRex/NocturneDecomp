#include "sound/sndmain/reverb.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <numbers>
#include <span>
#include <vector>

namespace nocturne::sound {
namespace {

using ::testing::Each;
using ::testing::FloatNear;

constexpr int kSampleRate = 22050;
constexpr std::size_t kBlock = 480;
constexpr SReverbSettings kCave{.volume = 0.5F, .decay_time = 2.886F, .damping = 1.304F};
constexpr SReverbSettings kSewerPipe{.volume = 0.652F, .decay_time = 2.886F, .damping = 0.25F};
constexpr SReverbSettings kHangar{.volume = 0.5F, .decay_time = 10.0F, .damping = 0.3F};
constexpr SReverbSettings kPaddedCell{.volume = 0.25F, .decay_time = 0.1F, .damping = 0.0F};
constexpr SReverbSettings kDizzy{.volume = 0.139F, .decay_time = 17.234F, .damping = 0.666F};

std::size_t toFrames(float seconds) {
    return static_cast<std::size_t>(seconds * static_cast<float>(kSampleRate));
}

// The reverb alone of what is sent, block by block, as interleaved stereo.
std::vector<float> render(CReverb &reverb, std::span<const float> sent) {
    std::vector<float> frames(sent.size() * 2);
    for (std::size_t start = 0; start < sent.size(); start += kBlock) {
        const std::size_t count = std::min(kBlock, sent.size() - start);
        reverb.process(sent.subspan(start, count), std::span(frames).subspan(start * 2, count * 2));
    }
    return frames;
}

std::vector<float> makeTone(float frequency, std::size_t count) {
    std::vector<float> tone(count);
    for (std::size_t index = 0; index < count; ++index) {
        tone[index] = std::sin(2.0F * std::numbers::pi_v<float> * frequency *
                               static_cast<float>(index) / static_cast<float>(kSampleRate));
    }
    return tone;
}

float getPeak(std::span<const float> samples) {
    float peak = 0.0F;
    for (const float sample : samples) {
        peak = std::max(peak, std::abs(sample));
    }
    return peak;
}

// The seconds to fall 60 dB, from the energy still to come after each frame of the tail left by a
// short tone.
float measureDecay(const SReverbSettings &settings, float frequency) {
    CReverb reverb(2, kSampleRate);
    reverb.set(settings);
    std::vector<float> sent = makeTone(frequency, toFrames(0.02F));
    // Swelling and fading, as a tone cut off sharply has lows in it, which outlast the highs.
    for (std::size_t index = 0; index < sent.size(); ++index) {
        const float swell = std::sin(std::numbers::pi_v<float> * static_cast<float>(index) /
                                     static_cast<float>(sent.size()));
        sent[index] *= swell * swell;
    }
    sent.resize(toFrames(0.2F + settings.decay_time));
    const std::vector<float> frames = render(reverb, sent);
    std::vector<double> remaining(sent.size());
    double energy = 0.0;
    for (std::size_t index = sent.size(); index-- > 0;) {
        energy += std::pow(static_cast<double>(frames[index * 2]), 2);
        energy += std::pow(static_cast<double>(frames[(index * 2) + 1]), 2);
        remaining[index] = energy;
    }
    // Between 5 and 25 dB down.
    const auto fallsTo = [&remaining](double share) {
        return std::ranges::lower_bound(remaining, remaining[0] * share, std::greater<>()) -
               remaining.begin();
    };
    return static_cast<float>(fallsTo(std::pow(10.0, -2.5)) - fallsTo(std::pow(10.0, -0.5))) *
           3.0F / static_cast<float>(kSampleRate);
}

TEST(CDelayLine, GivesBackWhatWasPushedThatLongAgo) {
    CDelayLine line(3);
    EXPECT_EQ(line.getLength(), 3U);
    for (const float sample : {1.0F, 2.0F, 3.0F, 4.0F}) {
        line.push(sample);
    }
    EXPECT_EQ(line.read(1), 4.0F);
    EXPECT_EQ(line.read(3), 2.0F);
    line.clear();
    EXPECT_EQ(line.read(1), 0.0F);
}

class CReverbDecayTest : public ::testing::TestWithParam<SReverbSettings> {};

TEST_P(CReverbDecayTest, TheTailFallsInItsDecayTimeAndTheHighsInTheirs) {
    const SReverbSettings &settings = GetParam();
    const float decay = settings.decay_time;
    const float treble = decay * std::min(convertReverb(settings).treble_ratio, 1.0F);
    EXPECT_THAT(measureDecay(settings, 500.0F), FloatNear(decay, decay * 0.1F));
    EXPECT_THAT(measureDecay(settings, 5000.0F), FloatNear(treble, treble * 0.1F));
}

// Concert hall, stone corridor, stone room and forest besides.
INSTANTIATE_TEST_SUITE_P(
    Presets, CReverbDecayTest,
    ::testing::Values(kCave, kSewerPipe, kHangar,
                      SReverbSettings{.volume = 0.5F, .decay_time = 3.961F, .damping = 0.5F},
                      SReverbSettings{.volume = 0.444F, .decay_time = 2.697F, .damping = 0.638F},
                      SReverbSettings{.volume = 0.5F, .decay_time = 2.309F, .damping = 0.888F},
                      SReverbSettings{.volume = 0.111F, .decay_time = 3.145F, .damping = 0.472F}));

TEST(CReverb, SilenceStaysSilent) {
    CReverb reverb(2, kSampleRate);
    reverb.set(kCave);
    EXPECT_THAT(render(reverb, std::vector<float>(kBlock)), Each(0.0F));
}

// It adds to what is there, and with none asked for leaves it as it is.
TEST(CReverb, WithoutSettingsTheFramesAreUntouched) {
    CReverb reverb(2, kSampleRate);
    std::vector<float> frames(kBlock * 2, 0.3F);
    reverb.process(makeTone(500.0F, kBlock), frames);
    EXPECT_THAT(frames, Each(0.3F));
}

// Nothing before the first reflection, 7 ms and a 9 ms all-pass's first pass later.
TEST(CReverb, TheFirstReflectionIsSevenMillisecondsBehind) {
    CReverb reverb(2, kSampleRate);
    reverb.set(kCave);
    std::vector<float> sent(toFrames(0.05F));
    sent[0] = 1.0F;
    const std::vector<float> frames = render(reverb, sent);
    const auto first = std::ranges::find_if(frames, [](float sample) { return sample != 0.0F; });
    EXPECT_EQ((first - frames.begin()) / 2, std::lround(0.007F * kSampleRate));
}

// After a quiet second the tail is over, to the last bit.
TEST(CReverb, ATailEnds) {
    CReverb reverb(2, kSampleRate);
    reverb.set(kPaddedCell);
    std::vector<float> sent = makeTone(500.0F, toFrames(0.1F));
    sent.resize(toFrames(3.0F));
    EXPECT_GT(getPeak(render(reverb, sent)), 0.001F);
    EXPECT_THAT(render(reverb, std::vector<float>(kBlock)), Each(0.0F));
    EXPECT_GT(getPeak(render(reverb, sent)), 0.001F);
}

// The longest tail there is falls second after second.
TEST(CReverb, TheLongestTailNeverGrows) {
    CReverb reverb(2, kSampleRate);
    reverb.set(kDizzy);
    static_cast<void>(render(reverb, makeTone(500.0F, toFrames(1.0F))));
    const std::vector<float> silence(toFrames(2.0F));
    float peak = getPeak(render(reverb, silence));
    for (int turn = 0; turn < 4; ++turn) {
        const float next = getPeak(render(reverb, silence));
        EXPECT_LT(next, peak);
        peak = next;
    }
}

// The level moves over, so no sample is further from the last than the tone itself goes.
TEST(CReverb, AnotherRoomTakesOverWithoutAJump) {
    CReverb reverb(2, kSampleRate);
    reverb.set(kCave);
    const std::vector<float> tone = makeTone(200.0F, toFrames(1.0F));
    std::vector<float> frames = render(reverb, tone);
    reverb.set({});
    const std::vector<float> after = render(reverb, std::span(tone).first(kBlock * 2));
    frames.insert(frames.end(), after.begin(), after.end());
    const auto getStep = [&frames](std::size_t first, std::size_t count) {
        float step = 0.0F;
        for (std::size_t index = first; index < first + count; ++index) {
            step = std::max(step, std::abs(frames[index + 2] - frames[index]));
        }
        return step;
    };
    const std::size_t change = tone.size() * 2;
    EXPECT_LT(getStep(change - 2, kBlock * 2), getStep(change - (kBlock * 4), kBlock * 3) * 1.2F);
    EXPECT_THAT(std::span(after).last(kBlock), Each(FloatNear(0.0F, 1e-6F)));
}

TEST(CReverb, OneChannelTakesTheMiddleAndThoseBeyondTwoNothing) {
    const std::vector<float> sent = makeTone(500.0F, kBlock);
    CReverb stereo(2, kSampleRate);
    stereo.set(kCave);
    std::vector<float> both(kBlock * 2);
    stereo.process(sent, both);
    CReverb mono(1, kSampleRate);
    mono.set(kCave);
    std::vector<float> middle(kBlock);
    mono.process(sent, middle);
    CReverb quad(4, kSampleRate);
    quad.set(kCave);
    std::vector<float> four(kBlock * 4);
    quad.process(sent, four);
    constexpr std::size_t kLast = kBlock - 1;
    EXPECT_NE(both[kLast * 2], 0.0F);
    EXPECT_FLOAT_EQ(middle[kLast], (both[kLast * 2] + both[(kLast * 2) + 1]) / 2.0F);
    EXPECT_EQ(four[kLast * 4], both[kLast * 2]);
    EXPECT_EQ(four[(kLast * 4) + 2], 0.0F);
}

} // namespace
} // namespace nocturne::sound
