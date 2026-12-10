#pragma once

#include "common/fwd.h"
#include "core/fwd.h"

#include <cstdint>
#include <string_view>

namespace nocturne::core {

// Where an actor plays a sound by its name, as CSound::playSound reads one: a handle for it, or 0
// when none plays. The actor that starts one, if any, is remembered for unbindActorSounds.
class IActorSounds {
public:
    virtual ~IActorSounds() = default;

    // Where the point is as it starts, staying there.
    virtual std::uint32_t playActorSound(const CDemonActor *actor, std::string_view sound_name,
                                         const common::CVector3f &position) = 0;
    // Where the tracker points as it moves.
    virtual std::uint32_t playTrackedActorSound(const CDemonActor *actor,
                                                std::string_view sound_name,
                                                const common::CVector3f *position_tracker) = 0;
    // Each as above, heard delay seconds later.
    virtual std::uint32_t playActorPositionalSoundWithDelay(const CDemonActor *actor,
                                                            std::string_view sound_name,
                                                            const common::CVector3f &position,
                                                            float delay) = 0;
    virtual std::uint32_t playTrackedActorSoundWithDelay(const CDemonActor *actor,
                                                         std::string_view sound_name,
                                                         const common::CVector3f *position_tracker,
                                                         float delay) = 0;
    // As the actor goes: the sounds it started, and those following its position, stay where
    // they last were instead of following what is freed.
    virtual void unbindActorSounds(const CDemonActor &actor) = 0;
    // Of a handle one of the above gave.
    [[nodiscard]] virtual bool isSoundPlaying(std::uint32_t sfx_handle) = 0;
    virtual void killSound(std::uint32_t sfx_handle) = 0;
};

} // namespace nocturne::core
