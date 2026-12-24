#pragma once

#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/deathstate.h"
#include "core/enemy/enemy.h"

#include <algorithm>
#include <vector>

namespace nocturne::core {

// An enemy as alive, as aimable and as passed over for targeting as the test says. Its points to
// aim at are the ones given, or else only counted.
class CTestEnemy : public CEnemy {
public:
    using CEnemy::CEnemy;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return CEnemy::kType;
    }

    int getTargetPoints(common::CVector3f *out_points_array) override {
        if (points.empty()) {
            return target_points;
        }
        std::ranges::copy(points, out_points_array);
        return static_cast<int>(points.size());
    }

    EDeathState getDeathState() override {
        return death_state;
    }

    int shouldIgnoreForTargeting() override {
        return ignored;
    }

    int target_points = 1;
    std::vector<common::CVector3f> points;
    EDeathState death_state = EDeathState::DEATH_STATE_ALIVE;
    int ignored = 0;
};

} // namespace nocturne::core
