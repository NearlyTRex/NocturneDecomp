#pragma once

#include "common/fwd.h"
#include "core/actor/actorsounds.h"
#include "core/fwd.h"

#include <gmock/gmock.h>

#include <cstdint>
#include <string_view>

namespace nocturne::core {

class MockActorSounds : public IActorSounds {
public:
    MOCK_METHOD(std::uint32_t, playActorSound,
                (const CDemonActor *actor, std::string_view sound_name,
                 const common::CVector3f &position),
                (override));
    MOCK_METHOD(std::uint32_t, playTrackedActorSound,
                (const CDemonActor *actor, std::string_view sound_name,
                 const common::CVector3f *position_tracker),
                (override));
    MOCK_METHOD(std::uint32_t, playActorPositionalSoundWithDelay,
                (const CDemonActor *actor, std::string_view sound_name,
                 const common::CVector3f &position, float delay),
                (override));
    MOCK_METHOD(std::uint32_t, playTrackedActorSoundWithDelay,
                (const CDemonActor *actor, std::string_view sound_name,
                 const common::CVector3f *position_tracker, float delay),
                (override));
    MOCK_METHOD(void, unbindActorSounds, (const CDemonActor &actor), (override));
    MOCK_METHOD(bool, isSoundPlaying, (std::uint32_t sfx_handle), (override));
    MOCK_METHOD(void, killSound, (std::uint32_t sfx_handle), (override));
};

} // namespace nocturne::core
