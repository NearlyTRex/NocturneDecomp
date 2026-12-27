#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "sound/sndmain/reverbsettings.h"
#include "tests/mocks/sound/sndmainfixture.h"
#include "tests/mocks/sound/wavfile.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <utility>
#include <vector>

namespace nocturne::sound {
namespace {

using ::testing::FloatNear;
using ::testing::Pair;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

constexpr float kTolerance = 1e-4F;

class CSndMainOptionsTest : public CSndMainFixture {
protected:
    CSndMainOptionsTest() {
        givenSound("tone.wav", makeConstantWav(10000, 16384));
        startOutput();
    }

    // The left and right levels the next sound plays at, 0.5 being the sample at unity gain.
    std::pair<float, float> playLevels() {
        handle_ = sound_.startSfx("tone.wav");
        EXPECT_NE(handle_, 0U);
        const std::vector<float> frames = mix(3);
        sound_.killSfx(handle_);
        return {frames[2], frames[3]};
    }

    std::uint32_t handle_ = 0;
};

TEST_F(CSndMainOptionsTest, ANonPositionalSoundPlaysAtItsVolume) {
    sound_.setNextSfxFlags(kSfxNonPositional);
    sound_.setNextSfxVolume(0.5F);
    EXPECT_THAT(playLevels(), Pair(FloatNear(0.25F, kTolerance), FloatNear(0.25F, kTolerance)));
}

TEST_F(CSndMainOptionsTest, FlagBitsAddToTheFlags) {
    sound_.setNextSfxFlags(0);
    sound_.setNextSfxFlagBits(kSfxNonPositional);
    sound_.setNextSfxStaticPosition(1000.0, 0.0, 0.0);
    EXPECT_THAT(playLevels(), Pair(FloatNear(0.5F, kTolerance), FloatNear(0.5F, kTolerance)));
}

// Twenty feet off to the right: the right ear is nearer, at 19.5 feet.
TEST_F(CSndMainOptionsTest, APositionalSoundIsHeardFromWhereItIs) {
    sound_.setNextSfxStaticPosition(20.0, 0.0, 0.0);
    sound_.setNextSfxDelay(0.0);
    EXPECT_THAT(playLevels(), Pair(FloatNear(0.5F * 20.0F / 20.5F, kTolerance),
                                   FloatNear(0.5F * 20.0F / 19.5F, kTolerance)));
}

TEST_F(CSndMainOptionsTest, ATrackedPositionIsReadWhereverItIsNow) {
    const common::CVector3f position{.x = -20.0F, .y = 0.0F, .z = 0.0F};
    sound_.setNextSfxTrackedFloatPosition(&position);
    sound_.setNextSfxDelay(0.0);
    EXPECT_THAT(playLevels(), Pair(FloatNear(0.5F * 20.0F / 19.5F, kTolerance),
                                   FloatNear(0.5F * 20.0F / 20.5F, kTolerance)));
}

// Twenty feet to the right, where it was as it was unbound, though its tracker has gone left.
class CSndMainUnbindTest : public CSndMainOptionsTest {
protected:
    // Started tracking the point, at once.
    std::uint32_t startTracking(const common::CVector3f *source) {
        sound_.setNextSfxTrackedFloatPosition(source);
        sound_.setNextSfxDelay(0.0);
        const std::uint32_t handle = sound_.startSfx("tone.wav");
        EXPECT_NE(handle, 0U);
        return handle;
    }

    // The left and right levels heard once the trackers have been read again.
    std::pair<float, float> levelsNow() {
        sound_.pollAllSfxSlots(0.0F);
        const std::vector<float> frames = mix(3);
        return {frames[2], frames[3]};
    }

    static constexpr float kLeftAt20 = 0.5F * 20.0F / 20.5F;
    static constexpr float kRightAt20 = 0.5F * 20.0F / 19.5F;
    common::CVector3f point_{.x = 20.0F};
};

TEST_F(CSndMainUnbindTest, ASoundFollowingTheSourceStaysWhereItLastWas) {
    startTracking(&point_);
    sound_.unbindSfx(nullptr, &point_);
    point_.x = -20.0F;
    EXPECT_THAT(levelsNow(),
                Pair(FloatNear(kLeftAt20, kTolerance), FloatNear(kRightAt20, kTolerance)));
}

// Whatever it follows; and once unbound the user data is forgotten, so a tracker given it later
// is left alone.
TEST_F(CSndMainUnbindTest, EverySoundTheUserDataStartedIsUnbound) {
    const int owner = 0;
    const common::CVector3f elsewhere;
    sound_.setNextSfxUserData(&owner);
    const std::uint32_t handle = startTracking(&point_);
    sound_.unbindSfx(&owner, &elsewhere);
    point_.x = -20.0F;
    EXPECT_THAT(levelsNow(),
                Pair(FloatNear(kLeftAt20, kTolerance), FloatNear(kRightAt20, kTolerance)));
    EXPECT_TRUE(sound_.setSfxTrackedFloatPosition(handle, &point_));
    sound_.unbindSfx(&owner, &elsewhere);
    EXPECT_THAT(levelsNow(),
                Pair(FloatNear(kRightAt20, kTolerance), FloatNear(kLeftAt20, kTolerance)));
}

TEST_F(CSndMainUnbindTest, AnotherSoundKeepsFollowing) {
    const int owner = 0;
    const common::CVector3f elsewhere;
    startTracking(&point_);
    sound_.unbindSfx(&owner, &elsewhere);
    point_.x = -20.0F;
    EXPECT_THAT(levelsNow(),
                Pair(FloatNear(kRightAt20, kTolerance), FloatNear(kLeftAt20, kTolerance)));
}

// Its pitch stays shifted by the velocity it last had, though the velocity is gone.
TEST_F(CSndMainUnbindTest, ASoundFollowingTheSourcesVelocityKeepsTheLastOne) {
    common::CVector3f velocity{.x = -111.64F};
    sound_.setNextSfxStaticPosition(100.0, 0.0, 0.0);
    sound_.setNextSfxTrackedVelocity1(&velocity);
    sound_.setNextSfxDelay(0.0);
    const std::uint32_t handle = sound_.startSfx("tone.wav");
    sound_.unbindSfx(nullptr, &velocity);
    velocity.x = 0.0F;
    sound_.pollAllSfxSlots(0.0F);
    (void)mix(2000);
    EXPECT_GE(sound_.getSfxPlaybackPosition(handle, EPlaybackPosType::Samples), 2200.0);
}

// The output lost it while held, so it starts again from the hold's copy, which is unbound too.
TEST_F(CSndMainUnbindTest, AHeldSoundsCopyIsUnbound) {
    const std::uint32_t handle = startTracking(&point_);
    sound_.holdAllSfx();
    sound_.unbindSfx(nullptr, &point_);
    sound_.resetSoundDevice();
    ASSERT_TRUE(sound_.enableSoundSystem());
    sound_.releaseHeldSfx();
    ASSERT_TRUE(sound_.isSfxPlaying(handle));
    point_.x = -20.0F;
    EXPECT_THAT(levelsNow(),
                Pair(FloatNear(kLeftAt20, kTolerance), FloatNear(kRightAt20, kTolerance)));
}

TEST_F(CSndMainOptionsTest, ATrackedVelocityShiftsThePitch) {
    const common::CVector3f velocity{.x = -111.64F, .y = 0.0F, .z = 0.0F};
    sound_.setNextSfxStaticPosition(100.0, 0.0, 0.0);
    sound_.setNextSfxTrackedVelocity1(&velocity);
    sound_.setNextSfxDelay(0.0);
    const std::uint32_t handle = sound_.startSfx("tone.wav");
    (void)mix(2000);
    EXPECT_GE(sound_.getSfxPlaybackPosition(handle, EPlaybackPosType::Samples), 2200.0);
}

TEST_F(CSndMainOptionsTest, TheChannelsVolumeScalesTheSound) {
    sound_.setSfxChannelVol(1, 0.5F);
    sound_.setNextSfxChannel(1);
    sound_.setNextSfxFlags(kSfxNonPositional);
    EXPECT_EQ(sound_.getSfxChannelVol(1), 0.5F);
    EXPECT_THAT(playLevels(), Pair(FloatNear(0.25F, kTolerance), FloatNear(0.25F, kTolerance)));
}

TEST_F(CSndMainOptionsTest, ASwitchedOffChannelPlaysNothingAndStopsWhatItWasPlaying) {
    sound_.setNextSfxChannel(1);
    const std::uint32_t playing = sound_.startSfx("tone.wav");
    sound_.setNextSfxChannel(0);
    const std::uint32_t other = sound_.startSfx("tone.wav");
    sound_.enableSfxChannel(1, false);
    EXPECT_FALSE(sound_.isSfxChannelEnabled(1));
    EXPECT_FALSE(sound_.isSfxPlaying(playing));
    EXPECT_TRUE(sound_.isSfxPlaying(other));
    sound_.setNextSfxChannel(1);
    EXPECT_EQ(sound_.startSfx("tone.wav"), 0U);
}

TEST_F(CSndMainOptionsTest, ABaseFrequencyPlaysItFaster) {
    sound_.setNextSfxFlags(kSfxNonPositional);
    sound_.setNextSfxBaseFrequency(2.0F);
    const std::uint32_t handle = sound_.startSfx("tone.wav");
    (void)mix(2000);
    EXPECT_GE(sound_.getSfxPlaybackPosition(handle, EPlaybackPosType::Samples), 4000.0);
}

TEST_F(CSndMainOptionsTest, ADelayHoldsTheSoundBack) {
    sound_.setNextSfxFlags(kSfxNonPositional);
    sound_.setNextSfxDelay(0.01);
    ASSERT_NE(sound_.startSfx("tone.wav"), 0U);
    const std::vector<float> frames = mix(240);
    EXPECT_EQ(frames.at(std::size_t{2} * 215), 0.0F);
    EXPECT_THAT(frames.at(std::size_t{2} * 225), FloatNear(0.5F, kTolerance));
}

TEST_F(CSndMainOptionsTest, ATriggerTimeStartsPartWayIn) {
    sound_.setNextSfxTriggerTime(0.5, EPlaybackPosType::Relative);
    const std::uint32_t handle = sound_.startSfx("tone.wav");
    EXPECT_EQ(sound_.getSfxPlaybackPosition(handle, EPlaybackPosType::Samples), 5000.0);
}

TEST_F(CSndMainOptionsTest, PushingCopiesTheOptionsAndPoppingRestoresThem) {
    sound_.setNextSfxFlags(kSfxNonPositional);
    sound_.setNextSfxVolume(0.5F);
    sound_.pushSfxOptions();
    EXPECT_THAT(playLevels(), Pair(FloatNear(0.25F, kTolerance), FloatNear(0.25F, kTolerance)));
    sound_.setNextSfxVolume(1.0F);
    EXPECT_THAT(playLevels(), Pair(FloatNear(0.5F, kTolerance), FloatNear(0.5F, kTolerance)));
    sound_.popSfxOptions();
    EXPECT_THAT(playLevels(), Pair(FloatNear(0.25F, kTolerance), FloatNear(0.25F, kTolerance)));
}

TEST_F(CSndMainOptionsTest, TheStackHoldsEight) {
    for (int depth = 1; depth < 8; ++depth) {
        sound_.pushSfxOptions();
    }
    EXPECT_THAT([this] { sound_.pushSfxOptions(); },
                ThrowsMessage<common::CFatalError>(StrEq("pushSfxOptions - stack full")));
}

TEST_F(CSndMainOptionsTest, PoppingTheLastIsFatal) {
    EXPECT_THAT([this] { sound_.popSfxOptions(); },
                ThrowsMessage<common::CFatalError>(StrEq("popSfxOptions - stack empty")));
}

TEST_F(CSndMainOptionsTest, AChannelOutsideTheThirtyTwoIsFatal) {
    const auto fatal = [](const char *message) {
        return ThrowsMessage<common::CFatalError>(StrEq(message));
    };
    EXPECT_THAT([this] { sound_.setNextSfxChannel(32); },
                fatal("setNextSfxChannel - invalid channel index: 32"));
    EXPECT_THAT([this] { sound_.setSfxChannelVol(-1, 1.0F); },
                fatal("setSfxChannelVol - invalid channel index: -1"));
    EXPECT_THAT([this] { (void)sound_.getSfxChannelVol(32); },
                fatal("getSfxChannelVol - invalid channel index: 32"));
    EXPECT_THAT([this] { sound_.enableSfxChannel(40, true); },
                fatal("enableSfxChannel - invalid channel index: 40"));
    EXPECT_THAT([this] { (void)sound_.isSfxChannelEnabled(-2); },
                fatal("isSfxChannelEnabled - invalid channel index: -2"));
}

constexpr SReverbSettings kCave{.volume = 0.5F, .decay_time = 2.886F, .damping = 1.304F};

class CSndMainReverbTest : public CSndMainOptionsTest {
protected:
    // Whether anything rings on after a sound cut off.
    bool isRingingOn() {
        sound_.setNextSfxFlags(kSfxNonPositional);
        const std::uint32_t handle = sound_.startSfx("tone.wav");
        (void)mix(2000);
        sound_.killSfx(handle);
        (void)mix(2000);
        return std::ranges::any_of(mix(2000), [](float sample) { return sample != 0.0F; });
    }
};

TEST_F(CSndMainReverbTest, TheReverbRingsOnAfterASound) {
    EXPECT_FALSE(isRingingOn());
    sound_.setReverb(kCave);
    EXPECT_EQ(sound_.getReverb(), kCave);
    EXPECT_TRUE(isRingingOn());
}

TEST_F(CSndMainReverbTest, SwitchedOffTheReverbIsKeptButNotHeard) {
    sound_.enableReverb(false);
    sound_.setReverb(kCave);
    EXPECT_FALSE(isRingingOn());
    EXPECT_EQ(sound_.getReverb(), kCave);
    sound_.enableReverb(true);
    EXPECT_TRUE(isRingingOn());
}

// Silent while the sounds are held, however long, and ringing on once they are let go.
TEST_F(CSndMainReverbTest, TheReverbWaitsWhileTheSoundsAreHeld) {
    sound_.setReverb(kCave);
    EXPECT_TRUE(isRingingOn());
    sound_.holdAllSfx();
    EXPECT_THAT(mix(200000), ::testing::Each(0.0F));
    sound_.releaseHeldSfx();
    EXPECT_TRUE(std::ranges::any_of(mix(2000), [](float sample) { return sample != 0.0F; }));
}

// With no output there is no reverb to hold.
TEST_F(CSndMainReverbTest, WithoutAnOutputTheHoldPassesTheReverbBy) {
    sound_.resetSoundDevice();
    sound_.holdAllSfx();
    sound_.releaseHeldSfx();
    ASSERT_TRUE(sound_.enableSoundSystem());
    sound_.setReverb(kCave);
    EXPECT_TRUE(isRingingOn());
}

TEST_F(CSndMainReverbTest, AnOutputOpenedLaterHasIt) {
    sound_.resetSoundDevice();
    sound_.setReverb(kCave);
    ASSERT_TRUE(sound_.enableSoundSystem());
    EXPECT_TRUE(isRingingOn());
}

TEST_F(CSndMainOptionsTest, TheIniKeepsUpToThirtyTwoChannels) {
    sound_.setNumberOfSfxChannels(32);
    EXPECT_THAT([this] { sound_.setNumberOfSfxChannels(33); },
                ThrowsMessage<common::CFatalError>(StrEq("setNumberOfSfxChannels - too many!")));
}

} // namespace
} // namespace nocturne::sound
