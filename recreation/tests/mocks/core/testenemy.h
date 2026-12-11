#pragma once

#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/enemy.h"

namespace nocturne::core {

// An enemy as alive, as aimable and as passed over for targeting as the test says.
class CTestEnemy : public CEnemy {
public:
    using CEnemy::CEnemy;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return CEnemy::kType;
    }

    int getTargetPoints(common::CVector3f * /*out_points_array*/) override {
        return target_points;
    }

    EDeathState getDeathState() override {
        return death_state;
    }

    int shouldIgnoreForTargeting() override {
        return ignored;
    }

    int target_points = 1;
    EDeathState death_state = EDeathState::DEATH_STATE_ALIVE;
    int ignored = 0;
};

} // namespace nocturne::core
