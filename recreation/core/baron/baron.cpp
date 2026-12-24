#include "core/baron/baron.h"

#include "common/math/extendedfloat.h"
#include "common/render/renderstate.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/damageinfo.h"
#include "core/hero/herocontroltype.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"

#include <cmath>
#include <cstdint>
#include <memory>
#include <string>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 2;
// The version that first held the events and whether the Baron is summoned.
constexpr int kSummonVersion = 2;
// The states he fades in through, as summoned, and out through, as sent away.
constexpr int kAppearingState = 5;
constexpr int kSummonedState = 6;
constexpr int kGoingAwayState = 7;
// Fully faded in.
constexpr int kFullFade = 65000;
// The level of detail his size on the screen picks.
constexpr int kPickedLod = -1;
// His body, textured and blended by its source alpha, smooth, tested and written to the depths.
constexpr std::uint32_t kBodyFlags = common::kRenderTextured | common::kRenderBlend |
                                     common::kRenderSmooth | common::kRenderSourceAlpha |
                                     common::kRenderDepthTest | common::kRenderDepthWrite |
                                     common::kRenderVertexColor;

} // namespace

// nocedit 0x00412b20
constinit const CDemonActorType CBaron::kType =
    makeActorType("CBaron", &CHero::kType, &CBaron::create, kVersion);

// deferred: naming the shell's model baronshell.kfm, and the defaults the constructor gives the
//   head, target, attack, transparency and shell fields, with the steps that read them
// nocedit 0x00412bc0
// bw2 0x0040f690
CBaron::CBaron(CActor &classes) : CHero(classes) {
    getModel().init("baron.dfm");
}

// nocedit 0x00414100
CBaron::~CBaron() = default;

// nocedit 0x00412bb0
const CDemonActorType &CBaron::getActorType() const {
    return kType;
}

// Nothing meets the Baron.
// nocedit 0x004140a0
// bw1 0x00410720
// bw2 0x00410ba0
ECollisionType CBaron::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kNone;
}

// nocedit 0x00413a70
// bw1 0x00410180
// bw2 0x00410600
void CBaron::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
    if (actor_archive.getSavedVersion(kType) < kSummonVersion) {
        return;
    }
    actor_archive.archiveString(summon_event_, "summonEvent");
    actor_archive.archiveString(go_away_event_, "goAwayEvent");
    actor_archive.archiveFlag(summoned_, "summoned");
}

// The Baron is drawn with the transparent actors.
// nocedit 0x00413ad0
int CBaron::renderOpaque(const SActorRenderOwners & /*owners*/) {
    return 0;
}

// An unsummoned Baron the game drives is not drawn. Otherwise his body is added to the screen,
// nearest faces first, as opaque as his fade: in while he appears, out while he goes away.
// deferred: his shell, two thirds as opaque, turned about y by its spin, while it shows, with
//   the shell's model and spin, CBaron::process and CBaron::advanceMotion
// deferred: the motion's debug drawing, with the motion debug switch and
//   CMotionController::render
// unverified: the fade's fraction, which the original took at the x87's precision, against an
//   oracle of the machine code
// nocedit 0x00413ae0
// bw1 0x004101f0
// bw2 0x00410670
int CBaron::renderTransparent(const SActorRenderOwners &owners) {
    if (!summoned_ && getControlType() == EHeroControlType::kAi) {
        return 0;
    }
    const int alpha = getFadeAlpha();
    return renderIfBoxVisible(owners,
                              [this, &owners, alpha] {
                                  engine::CDemonRenderer &renderer = owners.renderer;
                                  renderer.setBlendMode(engine::C3d::kAdditiveBlend);
                                  renderer.setRenderAlpha(alpha);
                                  renderer.setTextureCaptureMode(true);
                                  getModel().renderWithOptions(kPickedLod, kBodyFlags, true, false,
                                                               owners);
                                  renderer.processCapturedFaces();
                                  renderer.setBlendMode(engine::C3d::kMixedBlend);
                              })
               ? 1
               : 0;
}

// The fraction of his motion played while he appears, or left while he goes away, of 65000.
int CBaron::getFadeAlpha() {
    const SMotion &motion = getModel().getCurrentMotion();
    const common::CExtendedFloat frame(getModel().getCurrentFrameNumber());
    const common::CExtendedFloat frames(static_cast<float>(motion.frame_count));
    common::CExtendedFloat through(0.0);
    if (motion.state_index == kAppearingState || motion.state_index == kSummonedState) {
        through = frame;
    } else if (motion.state_index == kGoingAwayState) {
        through = frames - frame;
    } else {
        return kFullFade;
    }
    return static_cast<int>(
        std::round((through * common::CExtendedFloat(kFullFade) / frames).toDouble()));
}

const std::string &CBaron::getSummonEvent() const {
    return summon_event_;
}

const std::string &CBaron::getGoAwayEvent() const {
    return go_away_event_;
}

bool CBaron::isSummoned() const {
    return summoned_;
}

// Nothing harms the Baron.
// deferred: BW1's and BW2's invulnerable Baron, whom a blow leaves alone altogether, with the
//   invulnerableFlag CCharacter::archive reads from their files
// nocedit 0x00413cd0
// nocturne 0x004112f0
// bw1 0x00410400
// bw2 0x00410880
void CBaron::processDamage(SDamageInfo *damage_info) {
    damage_info->damage_amount = 0.0F;
    CCharacter::processDamage(damage_info);
}

// Nothing takes hold of the Baron, or hunts him. The original's shares its code with renderOpaque.
int CBaron::isGrabbable(CDemonActor * /*grabber*/) {
    return 0;
}

// nocedit 0x00412b80
// bw1 0x0040f1e0
// bw2 0x0040f660
std::unique_ptr<CDemonActor> CBaron::create(CActor &classes) {
    return std::make_unique<CBaron>(classes);
}

} // namespace nocturne::core
