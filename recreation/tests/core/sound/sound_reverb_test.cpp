#include "common/error/fatalerror.h"
#include "core/sound/sound.h"
#include "sound/sndmain/reverbsettings.h"
#include "sound/sndmain/sndmain.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/sound/wavfile.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

using ::testing::Return;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

constexpr int kCave = 9;
constexpr sound::SReverbSettings kCaveSettings{
    .volume = 0.5F, .decay_time = 2.886F, .damping = 1.304F};

class CSoundReverbTest : public CMissionFixture {
protected:
    CSoundReverbTest() {
        ON_CALL(audio_device_, open).WillByDefault(Return(true));
        givenFile("sound\\splash-music-22.wav", sound::makeConstantWav(1000, 0));
        sound_.findAllSoundFiles();
    }

    void initSound() {
        sound_.init({.camera = *set_parts_.camera, .set = set_});
    }
};

TEST_F(CSoundReverbTest, APresetIsARoomsThreeValues) {
    sound_.setReverbPreset(kCave);
    EXPECT_EQ(sound_main_.getReverb(), kCaveSettings);
    sound_.setReverbPreset(26);
    EXPECT_EQ(sound_main_.getReverb(),
              (sound::SReverbSettings{.volume = 0.486F, .decay_time = 7.563F, .damping = 0.806F}));
    sound_.setReverbPreset(0);
    EXPECT_EQ(sound_main_.getReverb(), sound::SReverbSettings{});
}

TEST_F(CSoundReverbTest, APresetThereIsNotIsFatal) {
    const auto message =
        ThrowsMessage<common::CFatalError>(StrEq("CSound::setReverbPreset - invalid index"));
    EXPECT_THAT([this] { sound_.setReverbPreset(-1); }, message);
    EXPECT_THAT([this] { sound_.setReverbPreset(27); }, message);
}

TEST_F(CSoundReverbTest, TheMenusHaveNoneAndTheSessionsComesBack) {
    sound_.setReverbPreset(kCave);
    sound_.configure();
    EXPECT_EQ(sound_main_.getReverb(), sound::SReverbSettings{});
    initSound();
    EXPECT_EQ(sound_main_.getReverb(), kCaveSettings);
}

// Over the sounds the pause menu holds too.
TEST_F(CSoundReverbTest, ThePauseMenuHasNoneUntilItCloses) {
    sound_.setReverbPreset(kCave);
    initSound();
    sound_.holdSounds();
    sound_.configure();
    EXPECT_EQ(sound_main_.getReverb(), sound::SReverbSettings{});
    sound_.resumeSounds({.camera = *set_parts_.camera, .set = set_});
    EXPECT_EQ(sound_main_.getReverb(), kCaveSettings);
}

} // namespace
} // namespace nocturne::core
