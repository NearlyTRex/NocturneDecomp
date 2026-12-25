#include "common/error/error.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/game/game.h"
#include "core/location.h"
#include "sound/sndmain/sfxplayer.h"

#include <utility>

namespace nocturne::core {

namespace {

constexpr float kMessageSeconds = 5.0F;

} // namespace

// deferred: BW's way to ask it of a door whatever its lock, and its "You cannot enter here.", with
//   BW's actions
// nocedit 0x00481070
// nocturne 0x004564b0
// bw1 0x00478b40
// bw2 0x00460630
// bw3 0x00465380
EDoorMove CDoor::getMoveType(CDemonActor *opener) {
    common::CVector3f position = opener->getLocation().position;
    common::CVector3f local;
    worldToLocalPoint(&local, &position);
    const EDoorOpenSides side =
        local.z <= 0.0F ? EDoorOpenSides::kNegativeZ : EDoorOpenSides::kPositiveZ;
    if ((std::to_underlying(allowed_sides_) & std::to_underlying(side)) == 0) {
        if (allowed_sides_ != EDoorOpenSides::kNeither) {
            onLocked();
            classes_.getGame().displayLocalizedMessage("The door is locked from the other side.",
                                                       kMessageSeconds);
        }
        return EDoorMove::kNone;
    }
    const bool closed = door_state_ == EDoorState::kClosed;
    const auto isAhead = [&local, closed](bool reversed) {
        return (reversed == closed ? -local.z : local.z) >= 0.0F;
    };
    switch (door_type_) {
    case EDoorType::kSwing:
        return isAhead(door_swing_ != EDoorSwing::kClockwise) ? EDoorMove::kSwingForward
                                                              : EDoorMove::kSwingBack;
    case EDoorType::kVertical:
        return closed ? EDoorMove::kRaise : EDoorMove::kLower;
    case EDoorType::kSlide:
        return isAhead(door_side_ != EDoorSide::kRight) ? EDoorMove::kSlideLeft
                                                        : EDoorMove::kSlideRight;
    case EDoorType::kTilt:
        return EDoorMove::kByItself;
    }
    common::displayErrorAndQuit("CDoor::getMoveType - invalid door!");
}

// The original's doors shared the one rattle, so none rattled while another did.
// nocedit 0x00481210
// nocturne 0x00456650
// bw1 0x00478d10
// bw2 0x00460800
// bw3 0x00465550
void CDoor::onLocked() {
    if (!classes_.getSfx().isSfxPlaying(locked_sfx_handle_)) {
        locked_sfx_handle_ = playSound(locked_sound_.data());
    }
}

} // namespace nocturne::core
