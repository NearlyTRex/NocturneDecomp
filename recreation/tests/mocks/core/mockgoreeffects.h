#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"

#include <gmock/gmock.h>

#include <optional>

namespace nocturne::core {

class MockGoreEffects : public IGoreEffects {
public:
    MOCK_METHOD(void, spawnBloodBurst,
                (const common::CVector3f &position,
                 const std::optional<common::CVector3f> &direction, int count,
                 EBloodType blood_type),
                (override));
    MOCK_METHOD(void, spawnBloodParticles,
                (const common::CVector3f &position,
                 const std::optional<common::CVector3f> &velocity, EBloodType blood_type),
                (override));
    MOCK_METHOD(void, createGroundBloodSplat,
                (const common::CVector3f &position, EBloodType blood_type), (override));
    MOCK_METHOD(void, createWallBloodSplat,
                (const common::CVector3f &position, const common::CVector3f &normal,
                 EBloodType blood_type),
                (override));
    MOCK_METHOD(void, createBloodPool, (const common::CVector3f &position, EBloodType blood_type),
                (override));
    MOCK_METHOD(void, spawnFliesOnActor,
                (CDemonActor & actor, int gather_count, float flies_per_minute), (override));
};

} // namespace nocturne::core
