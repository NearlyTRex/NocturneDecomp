#pragma once

#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/fire/fireeffects.h"
#include "core/fire/spark.h"
#include "core/fwd.h"

#include <gmock/gmock.h>

#include <optional>

namespace nocturne::core {

class MockFireEffects : public IFireEffects {
public:
    MOCK_METHOD(void, createDefaultSmoke, (const common::CVector3f &position), (override));
    MOCK_METHOD(void, createSmokeParticle,
                (const common::CVector3f &position, float drag_factor,
                 const common::CVector3f &wind_influence, int alpha_value),
                (override));
    MOCK_METHOD(void, createSpark,
                (const common::CVector3f &position,
                 const std::optional<common::CVector3f> &velocity, const SSparkBurn &burn,
                 int spark_type),
                (override));
    MOCK_METHOD(void, createMuzzleFlash,
                (const common::CVector3f &position, const common::CMatrix3x3f &rotation_matrix),
                (override));
    MOCK_METHOD(void, createShell,
                (const common::CVector3f &position, const common::CVector3f &euler_angles,
                 const common::CVector3f &velocity, CKeyFramedModel &model),
                (override));
    MOCK_METHOD(void, createBulletImpact,
                (const common::CVector3f &impact_pos, const common::CVector3f &surface_normal,
                 int ground_type, CDemonActor *hit_actor),
                (override));
    MOCK_METHOD(void, forgetActor, (const CDemonActor &actor), (override));
};

} // namespace nocturne::core
