#pragma once

#include "common/fwd.h"
#include "sound/sndmain/sampleinfo.h"
#include "sound/sndmain/sfxplayer.h"

#include <gmock/gmock.h>

#include <cstdint>
#include <string_view>

namespace nocturne::sound {

class MockSfxPlayer : public ISfxPlayer {
public:
    MOCK_METHOD(void, setNextSfxTrackedFloatPosition,
                (const common::CVector3f *position_source_ptr), (override));
    MOCK_METHOD(void, setNextSfxVolume, (float volume), (override));
    MOCK_METHOD(void, setNextSfxBaseFrequency, (float base_frequency), (override));
    MOCK_METHOD(void, setNextSfxTriggerTime,
                (double playback_position, EPlaybackPosType playback_position_type), (override));
    MOCK_METHOD(void, pushSfxOptions, (), (override));
    MOCK_METHOD(void, popSfxOptions, (), (override));
    MOCK_METHOD(std::uint32_t, startSfx, (std::string_view filename), (override));
    MOCK_METHOD(bool, isSfxPlaying, (std::uint32_t sfx_handle), (override));
    MOCK_METHOD(bool, setSfxVolume, (std::uint32_t sfx_handle, float volume), (override));
    MOCK_METHOD(bool, setSfxBaseFrequency, (std::uint32_t sfx_handle, float base_frequency),
                (override));
    MOCK_METHOD(bool, killSfx, (std::uint32_t sfx_handle), (override));
    MOCK_METHOD(bool, isWithinListenerRadius,
                (double pos_x, double pos_y, double pos_z, double radius), (const, override));
};

} // namespace nocturne::sound
