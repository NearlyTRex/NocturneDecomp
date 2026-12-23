#include "core/fire/shell.h"

#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorsounds.h"
#include "core/dcamera/demoncamera.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fire/billboard.h"
#include "core/game/game.h"
#include "core/set/demonset.h"
#include "engine/drender/demonrenderer.h"

#include <algorithm>
#include <numbers>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr float kLifetimeSeconds = 3.0F;
// The most it turns, either way, in radians a second.
constexpr float kPitchRate = 2.0F * std::numbers::pi_v<float>;
constexpr float kYawRate = std::numbers::pi_v<float>;
// Each bounce takes a quarter off its turning, until the fourth leaves none.
constexpr int kLastBounce = 4;
constexpr double kTurnPerBounce = 0.25;
// A shotgun's shells sound different from every other's.
constexpr std::string_view kShotgunShell = "shell.kfm";
constexpr std::string_view kShotgunLanding = "sh-sh?c @ .15";
constexpr std::string_view kLanding = "44-sh?c @ .2";

} // namespace

// nocedit 0x004c94f0
// nocturne 0x0048c9c0
// bw1 0x004b7560
// bw2 0x0049ec90
// bw3 0x004a45b0
CShell::CShell() = default;

// nocedit 0x004c9510
// nocturne 0x0048c9e0
// bw1 0x004b7580
// bw2 0x0049ecb0
// bw3 0x004a45d0
CShell::~CShell() = default;

// The draws are cosmetic, the enhanced game's fx door (the decomp's NOCTURNE_AUTHENTIC_RNG), here
// and in onCollision.
// nocedit 0x004c6170
// nocturne 0x00489640
// bw1 0x004b4000
// bw2 0x0049b660
// bw3 0x004a0960
void CShell::setup(const common::CVector3f &position, const common::CVector3f &euler_angles,
                   const common::CVector3f &velocity, CKeyFramedModel &model, LandingSounds &sounds,
                   CActor &classes) {
    CParticle::setup(position, velocity, classes);
    euler_angles_ = euler_angles;
    model_ = &model;
    sounds_ = &sounds;
    tumble(1.0, classes);
    bounce_count_ = 0;
    setLifetime(kLifetimeSeconds);
}

void CShell::tumble(double share, CActor &classes) {
    const float pitch = classes.getCosmeticFloatFromRange(-kPitchRate, kPitchRate);
    const float yaw = classes.getCosmeticFloatFromRange(-kYawRate, kYawRate);
    angular_velocity_ = {.x = static_cast<float>(static_cast<double>(pitch) * share),
                         .y = static_cast<float>(static_cast<double>(yaw) * share),
                         .z = 0.0F};
}

// nocedit 0x004c6300
// nocturne 0x004897d0
// bw1 0x004b4190
// bw2 0x0049b7f0
// bw3 0x004a0af0
void CShell::process(CActor &classes) {
    if (!isAlive()) {
        return;
    }
    CParticle::process(classes);
    const auto seconds = static_cast<double>(classes.getGame().getDeltaTimeFloat());
    const auto turn = [seconds](float angle, float rate) {
        return static_cast<float>(static_cast<double>(angle) +
                                  (static_cast<double>(rate) * seconds));
    };
    euler_angles_.x = turn(euler_angles_.x, angular_velocity_.x);
    euler_angles_.y = turn(euler_angles_.y, angular_velocity_.y);
}

// It is lit as a point, its box left empty.
// nocedit 0x004c6200
// nocturne 0x004896d0
// bw1 0x004b4090
// bw2 0x0049b6f0
// bw3 0x004a09f0
void CShell::render(const SActorRenderOwners &owners) {
    if (!isAlive() || !isPointVisible(owners, getPosition())) {
        return;
    }
    engine::CDemonRenderer &renderer = owners.renderer;
    if (renderer.isShadowPass() == 0) {
        common::CVector3f at = getPosition();
        getSceneCamera(owners).setupPerspectiveAndFog(&at, nullptr);
    }
    owners.set.setLightingParameters(CDemonSet::SLightingReference{
        .position = getPosition(),
        .orientation = euler_angles_,
        .box = {},
        .rotation_matrix = {.m = {{{.x = 1.0F}, {.y = 1.0F}, {.z = 1.0F}}}}});
    renderer.processCameraRelativeVertex(getPosition());
    renderer.applyScaledTransform(euler_angles_, nullptr);
    model_->prepareForRender(0, CKeyFramedModelInstance::kModelsOwnFlags, renderer, owners.set);
    renderer.matrixPop();
}

// Its tumbling is a cosmetic draw, the enhanced game's (the decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x004c6380
// nocturne 0x00489850
// bw1 0x004b4230
// bw2 0x0049b890
// bw3 0x004a0b90
bool CShell::onCollision(const common::CVector3f & /*collision_normal*/, CActor &classes) {
    tumble(std::max(kLastBounce - bounce_count_, 0) * kTurnPerBounce, classes);
    if (bounce_count_ == 0) {
        playLanding(classes);
    }
    ++bounce_count_;
    return false;
}

// Not heard while as many as may play already do. The original gave the fire effects as the actor
// that played it, which no actor is.
void CShell::playLanding(CActor &classes) {
    IActorSounds &sounds = classes.getSounds();
    const bool shotgun = common::equalsIgnoringAsciiCase(model_->getModelFilename(), kShotgunShell);
    for (std::uint32_t &handle : *sounds_) {
        if (!sounds.isSoundPlaying(handle)) {
            handle =
                sounds.playActorSound(nullptr, shotgun ? kShotgunLanding : kLanding, getPosition());
            return;
        }
    }
}

const common::CVector3f &CShell::getEulerAngles() const {
    return euler_angles_;
}

} // namespace nocturne::core
