#include "core/flies/flies_functions.h"

#include "core/actor/actor_functions.h"
#include "core/actor/actorset.h"
#include "core/flies/flies.h"

namespace nocturne::core {

// nocedit 0x004cca50
// nocturne 0x0048fbe0
// bw1 0x004c0970
// bw2 0x004a79a0
// bw3 0x004ae6c0
CFlies *findFliesByFollowActor(const IActorSet &set, const CDemonActor &actor) {
    for (CDemonActor *const candidate : set.getActors()) {
        auto *const flies = castToClass<CFlies>(candidate);
        if (flies != nullptr && flies->getFollowedActor() == &actor) {
            return flies;
        }
    }
    return nullptr;
}

} // namespace nocturne::core
