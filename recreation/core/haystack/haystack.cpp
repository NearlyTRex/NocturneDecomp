#include "core/haystack/haystack.h"

#include "core/actor/demonactortype.h"
#include "core/hero/herobones.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <memory>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;

} // namespace

// nocedit 0x004f0ba0
constinit const CDemonActorType CHaystack::kType =
    makeActorType("CHaystack", &CHero::kType, &CHaystack::create, kVersion);

// deferred: the defaults the constructor gives Haystack's own fields, with the steps that read
//   them
// nocedit 0x004f0c10
// bw2 0x004cc760
CHaystack::CHaystack(CActor &classes) : CHero(classes) {
    getModel().init("haystack.dfm");
}

// nocedit 0x004f1d10
CHaystack::~CHaystack() = default;

// The original keeps the bones for every Haystack in one global; here each keeps his own.
// deferred: his guns not drawn, with CHaystack::drawWeapon and isWeaponDrawn
// nocedit 0x004f0c80
void CHaystack::setup() {
    CHero::setup();
    bones_ = findHeroBones(*getModel().getSkeletonPtr());
}

const SHeroBones &CHaystack::getBones() const {
    return bones_;
}

// nocedit 0x004f0c00
const CDemonActorType &CHaystack::getActorType() const {
    return kType;
}

// nocedit 0x004f1b50
void CHaystack::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
}

// nocedit 0x004f1b60
int CHaystack::renderOpaque(const SActorRenderOwners &owners) {
    return CCharacter::renderOpaque(owners);
}

// nocedit 0x004f0bd0
// bw1 0x004e8ff0
// bw2 0x004cc730
std::unique_ptr<CDemonActor> CHaystack::create(CActor &classes) {
    return std::make_unique<CHaystack>(classes);
}

} // namespace nocturne::core
