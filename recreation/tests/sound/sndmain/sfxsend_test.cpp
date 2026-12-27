#include "sound/sndmain/sfxmixer.h"
#include "sound/sndmain/sfxsample.h"
#include "sound/sndmain/sfxsend.h"
#include "sound/sndmain/sfxstream.h"
#include "sound/sndmain/sfxvoice.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <type_traits>
#include <vector>

namespace nocturne::sound {
namespace {

TEST(CSfxSend, IsNeitherCopiedNorMoved) {
    static_assert(!std::is_copy_constructible_v<CSfxSend>);
    static_assert(!std::is_move_constructible_v<CSfxSend>);
}

// A click through a voice in a cave, sent at the gain.
class CSfxSendTest : public ::testing::Test {
protected:
    static std::vector<float> play(const SReverbSettings &reverb, float gain) {
        CSfxSample sample;
        sample.sample_info.num_channels = 1;
        sample.sample_info.sample_rate = 22050;
        sample.sample_info.sample_count = 100;
        sample.sample_data.assign(100, 0.5F);
        CSfxMixer mixer(2, 22050);
        mixer.setReverb(reverb);
        CSfxVoice voice(mixer, sample);
        voice.setGains(std::array{0.5F, 1.0F});
        voice.setReverbSend(gain);
        voice.start(0);
        std::vector<float> frames(8192);
        mixer.readFrames(frames);
        return frames;
    }

    static constexpr SReverbSettings kCave{.volume = 0.5F, .decay_time = 2.886F, .damping = 1.304F};
};

// The mixer's third channel is what is sent, and goes no further with the reverb off.
TEST_F(CSfxSendTest, WithoutAReverbTheSoundIsAsItWas) {
    EXPECT_EQ(play({}, 1.0F), play({}, 0.0F));
}

TEST_F(CSfxSendTest, SentAtNothingThereIsNoReverb) {
    EXPECT_EQ(play(kCave, 0.0F), play({}, 0.0F));
}

// The reverb rings on after the voice has ended, twice as loud when sent at twice the gain.
TEST_F(CSfxSendTest, TheReverbIsAsLoudAsTheSend) {
    const std::vector<float> once = play(kCave, 1.0F);
    const std::vector<float> twice = play(kCave, 2.0F);
    const auto loudest = std::ranges::max_element(once.begin() + 1000, once.end());
    EXPECT_GT(*loudest, 0.001F);
    EXPECT_NEAR(twice[static_cast<std::size_t>(loudest - once.begin())], *loudest * 2.0F, 1e-5F);
}

} // namespace
} // namespace nocturne::sound
