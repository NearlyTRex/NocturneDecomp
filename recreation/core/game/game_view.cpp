#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/video/panandscan.h"
#include "core/actor/demonactor.h"
#include "core/box/boundingbox3d.h"
#include "core/dcamera/demoncamera.h"
#include "core/game/automap.h"
#include "core/game/game.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "engine/gamepadinput.h"
#include "engine/screendevice.h"
#include "platform/display.h"

#include <optional>

namespace nocturne::core {
namespace {

constexpr float kScreenFixedOne = 65536.0F;

} // namespace

std::optional<common::CVector3i> CGame::projectMiddle(CDemonActor *actor, CDemonCamera &camera) {
    if (actor == nullptr) {
        return std::nullopt;
    }
    CBoundingBox3D box;
    actor->getBoundingBox(&box);
    common::CVector3f middle = box.getCentre();
    common::CVector3f world;
    actor->localToWorldPoint(&world, &middle);
    common::CVector3i point = world.toFixed8();
    common::CVector3i screen_point;
    camera.worldToScreenWithFrustumCull(&point, &screen_point);
    return screen_point.z == 0 ? std::nullopt : std::optional(screen_point);
}

// The decomp's widescreen_focus.h (NOCTURNE_AUTHENTIC_MENU).
void CGame::trackView(const SGameSessionOwners &session) {
    const std::optional<common::CVector3i> focus =
        projectMiddle(session.script.getFocusActor(), session.camera);
    pan_and_scan_.track(
        {.screen = {.width = owners_.screen.getWindowWidth(),
                    .height = owners_.screen.getWindowHeight()},
         .camera = session.set.getSelectedCameraIndex(),
         .focus_row =
             focus ? std::optional(static_cast<float>(focus->y) / kScreenFixedOne) : std::nullopt,
         .cinematic = letterbox_mode != ELetterbox::Off,
         .look = getViewLook(session),
         .look_stays = moved_view == EMovedView::Stays,
         .seconds = delta_time_float_});
    owners_.display.setSceneCropTop(pan_and_scan_.getTop());
}

// The decomp's view_look.h (NOCTURNE_AUTHENTIC_MENU).
bool CGame::isStickMovingView() const {
    return game_control == EControlMode::CONTROL_MODE_GAMEPAD &&
           stick_up_down == EStickUpDown::MovesView;
}

float CGame::getViewLook(const SGameSessionOwners &session) const {
    if (session.automap.isOpen()) {
        return 0.0F;
    }
    const bool up = isActionHeld(EGameAction::ViewUp);
    const bool down = isActionHeld(EGameAction::ViewDown);
    if (up != down) {
        return up ? 1.0F : -1.0F;
    }
    return isStickMovingView() ? -owners_.gamepad.getAxes().look_y : 0.0F;
}

} // namespace nocturne::core
