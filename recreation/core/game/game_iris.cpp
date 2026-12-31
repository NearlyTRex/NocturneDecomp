#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/video/presentation.h"
#include "common/video/widescreen.h"
#include "core/actor/demonactor.h"
#include "core/box/boundingbox3d.h"
#include "core/dcamera/demoncamera.h"
#include "core/game/game.h"
#include "core/script/script.h"
#include "engine/2d/2d.h"
#include "engine/package/gamecontent.h"
#include "engine/screendevice.h"
#include "platform/display.h"

#include <algorithm>
#include <cmath>

namespace nocturne::core {
namespace {

using common::CExtendedFloat;

constexpr int kScreenFixedOne = 0x10000;
// The iris widens by this much of the screen's height for each delta unit.
constexpr double kIrisStepScale = 256.0;
constexpr double kIrisStepDivisor = 31457280.0;
constexpr int kBlack = 0;

[[nodiscard]] CExtendedFloat load(float value) {
    return CExtendedFloat(static_cast<double>(value));
}

} // namespace

// nocedit 0x004e0920
// bw1 0x004d6030
// bw2 0x004bb240
// bw3 0x004bd620
void CGame::beginFadeIn(CDemonActor *focus, CDemonCamera &camera) {
    iris_fade_ = EIrisFade::Starting;
    iris_center_ = {.x = owners_.screen.getWindowWidth() / 2,
                    .y = owners_.screen.getWindowHeight() / 2};
    iris_radius_ = 0.0F;
    iris_black_frames_ = 0;
    calculateIrisFadeCenter(focus, camera);
}

// nocedit 0x004e0960
// bw1 0x004d6070
// bw2 0x004bb280
// bw3 0x004bd660
void CGame::beginFadeOut(CDemonActor *focus, CDemonCamera &camera) {
    iris_fade_ = EIrisFade::Closing;
    iris_center_ = {.x = owners_.screen.getWindowWidth() / 2,
                    .y = owners_.screen.getWindowHeight() / 2};
    iris_radius_ = static_cast<float>(owners_.screen.getWindowWidth());
    calculateIrisFadeCenter(focus, camera);
}

// The original scaled a point of the camera's 640x480 space to a taller screen as the renderer
// stretches the scene; here it lands where a pillarboxed or panned picture shows it too, as the
// enhanced game's widescreen asks (the decomp's NOCTURNE_AUTHENTIC_MENU).
// nocedit 0x004e09a0
// bw1 0x004d60b0
// bw2 0x004bb2c0
// bw3 0x004bd6a0
void CGame::calculateIrisFadeCenter(CDemonActor *focus, CDemonCamera &camera) {
    if (focus == nullptr) {
        return;
    }
    CBoundingBox3D box;
    focus->getBoundingBox(&box);
    common::CVector3f middle = box.getCentre();
    common::CVector3f world;
    focus->localToWorldPoint(&world, &middle);
    common::CVector3i point = world.toFixed8();
    common::CVector3i screen_point;
    camera.worldToScreenWithFrustumCull(&point, &screen_point);
    if (screen_point.z == 0) {
        return;
    }
    iris_center_ = common::getScenePointOnScreen(
        owners_.display.getWidescreen(),
        {.width = owners_.screen.getWindowWidth(), .height = owners_.screen.getWindowHeight()},
        {.x = screen_point.x / kScreenFixedOne, .y = screen_point.y / kScreenFixedOne});
}

// Each step is worked as the x87 did: its divisor kept as a float, the rest at full precision
// until the radius is stored.
// nocedit 0x004e09c0
// bw1 0x004d60e0
// bw2 0x004bb2f0
// bw3 0x004bd6d0
void CGame::updateFadeTransition() {
    const auto divisor = static_cast<float>(kIrisStepDivisor /
                                            static_cast<double>(owners_.screen.getWindowHeight()));
    const CExtendedFloat step =
        (CExtendedFloat(static_cast<double>(delta_time_int_)) * CExtendedFloat(kIrisStepScale)) /
        load(divisor);
    switch (iris_fade_) {
    case EIrisFade::Idle:
        return;
    case EIrisFade::Starting:
        ++iris_black_frames_;
        if (iris_black_frames_ >= getIrisContent().black_frames) {
            iris_fade_ = EIrisFade::Opening;
        }
        return;
    case EIrisFade::Opening:
        iris_radius_ = (load(iris_radius_) + step).toFloat();
        if (iris_radius_ > static_cast<float>(owners_.screen.getWindowWidth())) {
            iris_fade_ = EIrisFade::Idle;
        }
        return;
    case EIrisFade::Closing:
        iris_radius_ = (load(iris_radius_) - step).toFloat();
        if (iris_radius_ < 0.0F) {
            iris_radius_ = 0.0F;
            iris_fade_ = EIrisFade::Closed;
        }
        return;
    default:
        iris_fade_ = EIrisFade::Black;
        return;
    }
}

EIrisFade CGame::getIrisFade() const {
    return iris_fade_;
}

// nocedit 0x004e0b90
// bw1 0x004d62e0
// bw2 0x004bb4e0
// bw3 0x004bd8d0
bool CGame::fadeIn() const {
    return iris_fade_ == EIrisFade::Idle || iris_fade_ == EIrisFade::Black;
}

const engine::SGameContent &CGame::getContent() const {
    return owners_.content;
}

engine::SIris CGame::getIrisContent() const {
    return owners_.content.iris.value_or(engine::SIris{});
}

// An opening iris keeps the centre it began with. The original re-centred it every frame too, so
// one that began while its actor was off the screen jumped onto him part-way, reading as the
// fade starting over (the decomp's NOCTURNE_AUTHENTIC_IRIS_FADE); a closing one still follows him.
// At 16
// bits the original left the disc's outside as it was. BW2's tinted the outside red instead of
// blacking it, but nothing in BW2 begins an iris. The hardware renderer draws the black where it
// draws the frame (the decomp's NOCTURNE_AUTHENTIC_MENU).
// deferred: BW1-3's iris left undrawn while the field notes show, with CFieldNotes
// deferred: BW2's screen black while its alpha fade is full, with CGame's alpha fade
// nocedit 0x004e0aa0
// bw1 0x004d61e0
// bw2 0x004bb3d0
// bw3 0x004bd7d0
void CGame::renderIrisFade(const SGameSessionOwners &session) {
    if (iris_fade_ == EIrisFade::Idle) {
        return;
    }
    const bool disc = (iris_fade_ == EIrisFade::Opening || iris_fade_ == EIrisFade::Closing) &&
                      iris_radius_ >= 1.0F;
    if (!disc) {
        owners_.two_d.fillRectColor(0, 0, owners_.screen.getWindowWidth() - 1,
                                    owners_.screen.getWindowHeight() - 1, kBlack);
        return;
    }
    if (iris_fade_ == EIrisFade::Closing) {
        calculateIrisFadeCenter(session.script.getFocusActor(), session.camera);
    }
    const double radius = iris_radius_;
    maskOutsideIris(static_cast<int>(std::lround(radius * radius)));
}

void CGame::maskOutsideIris(int threshold) {
    engine::C2d &two_d = owners_.two_d;
    const int right = owners_.screen.getWindowWidth() - 1;
    const int bottom = owners_.screen.getWindowHeight() - 1;
    // How far the disc reaches up and down from its centre, then to each side of it in each row.
    const auto reach = static_cast<int>(std::sqrt(static_cast<double>(threshold)));
    const int first = std::max(iris_center_.y - reach, 0);
    const int last = std::min(iris_center_.y + reach, bottom);
    two_d.fillRectColor(0, 0, right, first - 1, kBlack);
    for (int y = first; y <= last; ++y) {
        const int dy = iris_center_.y - y;
        const auto across = static_cast<int>(std::sqrt(static_cast<double>(threshold - (dy * dy))));
        two_d.fillRectColor(0, y, iris_center_.x - across - 1, y, kBlack);
        two_d.fillRectColor(iris_center_.x + across + 1, y, right, y, kBlack);
    }
    two_d.fillRectColor(0, std::max(last + 1, 0), right, bottom, kBlack);
}

} // namespace nocturne::core
