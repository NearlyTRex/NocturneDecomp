#pragma once

#include "core/actor/actorrenderowners.h"
#include "tests/mocks/core/actorrenderfixture.h"

namespace nocturne::core {

// Real owners to hand a draw that quits before it uses them, outside a fixture.
class CRenderOwnersStandIn : private CActorRenderFixture {
public:
    [[nodiscard]] const SActorRenderOwners &get() const {
        return render_owners_;
    }

private:
    void TestBody() override {}
};

} // namespace nocturne::core
