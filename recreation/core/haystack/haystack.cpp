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

// His fists start down and his head ahead.
// nocedit 0x004f0c10
// bw2 0x004cc760
CHaystack::CHaystack(CActor &classes) : CHero(classes), classes_(classes) {
    getModel().init("haystack.dfm");
}

// nocedit 0x004f1d10
CHaystack::~CHaystack() = default;

// The original keeps the bones for every Haystack in one global; here each keeps his own. His
// fists are put down.
// nocedit 0x004f0c80
void CHaystack::setup() {
    CHero::setup();
    bones_ = findHeroBones(*getModel().getSkeletonPtr());
    fists_raised_ = false;
}

const SHeroBones &CHaystack::getBones() const {
    return bones_;
}

float CHaystack::getHeadTurn() const {
    return head_turn_;
}

// His fists raised: his weapon drawn.
// nocedit 0x004f1ca0
// bw1 0x004ea270
// bw2 0x004cd9b0
void CHaystack::drawWeapon(int drawn) {
    fists_raised_ = drawn != 0;
}

// nocedit 0x004f1c90
// bw1 0x004ea260
// bw2 0x004cd9a0
int CHaystack::isWeaponDrawn() {
    return fists_raised_ ? 1 : 0;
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
