#pragma once

#include "common/fwd.h"
#include "sound/fwd.h"

#include <cstdint>
#include <string_view>

namespace nocturne::sound {

// Where an actor starts its sounds and keeps them going.
class ISfxPlayer {
public:
    virtual ~ISfxPlayer() = default;

    // The options the next startSfx takes, on top of a stack eight deep.
    virtual void setNextSfxTrackedFloatPosition(const common::CVector3f *position_source_ptr) = 0;
    virtual void setNextSfxVolume(float volume) = 0;
    virtual void setNextSfxBaseFrequency(float base_frequency) = 0;
    // Where in the sample it starts.
    virtual void setNextSfxTriggerTime(double playback_position,
                                       EPlaybackPosType playback_position_type) = 0;
    virtual void pushSfxOptions() = 0;
    virtual void popSfxOptions() = 0;

    // A handle for the sound, or 0 when it isn't playing.
    virtual std::uint32_t startSfx(std::string_view filename) = 0;
    [[nodiscard]] virtual bool isSfxPlaying(std::uint32_t sfx_handle) = 0;
    // Each false when the sound isn't playing.
    virtual bool setSfxVolume(std::uint32_t sfx_handle, float volume) = 0;
    virtual bool setSfxBaseFrequency(std::uint32_t sfx_handle, float base_frequency) = 0;
    virtual bool killSfx(std::uint32_t sfx_handle) = 0;
    // Whether the point is within the radius of where the listener was last placed.
    [[nodiscard]] virtual bool isWithinListenerRadius(double pos_x, double pos_y, double pos_z,
                                                      double radius) const = 0;
};

} // namespace nocturne::sound
