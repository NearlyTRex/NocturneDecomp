#include "sound/sndmain/reverbsettings.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>

namespace nocturne::sound {
namespace {

using ::testing::FloatNear;

float toDecibels(float gain) {
    return 20.0F * std::log10(gain);
}

// What the driver makes of a preset, its gains in dB.
struct SConversion {
    SReverbSettings settings;
    float room;
    float late;
    float decay_time;
    float treble_ratio;
};

class CConvertReverbTest : public ::testing::TestWithParam<SConversion> {};

TEST_P(CConvertReverbTest, GivesTheDriversFigures) {
    const SConversion &expected = GetParam();
    const SReverbTone tone = convertReverb(expected.settings);
    EXPECT_THAT(toDecibels(tone.room), FloatNear(expected.room, 0.06F));
    EXPECT_THAT(toDecibels(tone.late), FloatNear(expected.late, 0.06F));
    EXPECT_EQ(tone.decay_time, expected.decay_time);
    EXPECT_THAT(tone.treble_ratio, FloatNear(expected.treble_ratio, 0.006F));
}

INSTANTIATE_TEST_SUITE_P(
    Presets, CConvertReverbTest,
    ::testing::Values(
        // Cave, concert hall, hangar, stone corridor, stone room, sewer pipe and forest.
        SConversion{{.volume = 0.5F, .decay_time = 2.886F, .damping = 1.304F},
                    -6.0F,
                    10.9F,
                    2.886F,
                    1.304F},
        SConversion{
            {.volume = 0.5F, .decay_time = 3.961F, .damping = 0.5F}, -6.0F, 12.3F, 3.961F, 0.83F},
        SConversion{
            {.volume = 0.5F, .decay_time = 10.0F, .damping = 0.3F}, -6.0F, 16.3F, 10.0F, 0.68F},
        SConversion{{.volume = 0.444F, .decay_time = 2.697F, .damping = 0.638F},
                    -7.1F,
                    10.6F,
                    2.697F,
                    0.90F},
        SConversion{
            {.volume = 0.5F, .decay_time = 2.309F, .damping = 0.888F}, -6.0F, 9.9F, 2.309F, 0.98F},
        SConversion{{.volume = 0.652F, .decay_time = 2.886F, .damping = 0.25F},
                    -3.7F,
                    10.9F,
                    2.886F,
                    0.62F},
        SConversion{{.volume = 0.111F, .decay_time = 3.145F, .damping = 0.472F},
                    -19.1F,
                    11.3F,
                    3.145F,
                    0.81F}));

TEST(ConvertReverb, HoldsEachValueToItsRange) {
    const SReverbTone least = convertReverb({.volume = -1.0F, .decay_time = 0.0F, .damping = 0.0F});
    EXPECT_EQ(least.room, 0.0F);
    EXPECT_EQ(least.decay_time, 0.1F);
    EXPECT_EQ(least.treble_ratio, 0.1F);
    const SReverbTone most = convertReverb({.volume = 3.0F, .decay_time = 50.0F, .damping = 9.0F});
    EXPECT_EQ(most.room, 1.0F);
    EXPECT_EQ(most.decay_time, 20.0F);
    EXPECT_EQ(most.treble_ratio, 2.0F);
}

// -12 dB at the listener, as loud as the direct sound at 10.67 metres, and never past 9.6 dB.
TEST(ReverbSend, GrowsWithDistance) {
    constexpr float kFeetPerMetre = 3.28084F;
    EXPECT_THAT(getReverbSend(0.0F), FloatNear(0.25F, 1e-4F));
    EXPECT_THAT(getReverbSend(4.8F * kFeetPerMetre), FloatNear(1.0F, 1e-3F));
    EXPECT_THAT(toDecibels(getReverbSend(1e6F)), FloatNear(9.54F, 0.01F));
}

} // namespace
} // namespace nocturne::sound
