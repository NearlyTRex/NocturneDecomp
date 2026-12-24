#include "common/error/error.h"
#include "common/math/fixed.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/demonactor.h"
#include "core/box/boundingbox3d.h"
#include "core/chain/chain_functions.h"
#include "core/color3f.h"
#include "core/dcamera/demoncamera.h"
#include "core/dglobe/demonglobe.h"
#include "core/dlight/demonlight.h"
#include "core/location.h"
#include "core/set/demonset.h"
#include "core/setutil/3dslight.h"
#include "engine/drender/demonrenderer.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::core {
namespace {

using common::CVector3f;
using common::CVector3i;

constexpr int kBrightest = 0xffff;
// A globe's 24.8 radius must pass this for its corona.
constexpr int kLeastCoronaRadius = 0xff;
// The level an omni light's colour gives what no unattenuated omni light reaches: two thirds.
constexpr int kUnlitOmniTint = 0xaaaa;
// An omni light's 0 to 1 colour as a 16.16 tint.
constexpr double kTintScale = 256.0;
// How much of an attenuated omni light's colour reaches, before it is doubled.
constexpr float kOmniFalloffShare = 0.666F;
constexpr double kOmniFalloffGain = 2.0;
// A vertex's omni light, 0 to 255 a channel in the vertex's 8.8, grey without any omni light.
constexpr float kUnlitOmniLevel = 128.0F;
constexpr float kBrightestOmniLevel = 255.0F;
constexpr int kOmniLevelShift = 8;

// The distance's rough square root as the original took it, from the squared distance stored as
// a float.
[[nodiscard]] double roughDistance(double distance_squared) {
    return double{fastSqrt(static_cast<float>(distance_squared))};
}

// The tint's channel: the 0 to 1 sum in 16.16, rounded to nearest.
[[nodiscard]] int toTint(float sum) {
    return static_cast<int>(std::nearbyint(static_cast<double>(sum) * kTintScale));
}

} // namespace

// The original took a missing matrix, a shell's, as no turn; every caller passes one here.
// nocedit 0x0056d380
void CDemonSet::setLightingParameters(const std::optional<SLightingReference> &reference) {
    if (!reference) {
        lights_due_ = ELightsDue::kAll;
        return;
    }
    lighting_reference_ = *reference;
    lights_due_ = ELightsDue::kForReference;
}

void CDemonSet::setLightingParametersFor(CDemonActor &actor) {
    CBoundingBox3D box;
    actor.getBoundingBox(&box);
    setLightingParameters(SLightingReference{.position = actor.getLocation().position,
                                             .orientation = actor.getOrientation(),
                                             .box = box,
                                             .rotation_matrix = actor.getOrientationMatrix()});
}

void CDemonSet::setFullLight(bool full_light) {
    lighting_quality_ = full_light ? ELightingQuality::kFull : ELightingQuality::kNormal;
}

void CDemonSet::setQuickLighting(bool quick_lighting) {
    quick_lighting_ = quick_lighting;
}

bool CDemonSet::isQuickLighting() const {
    return quick_lighting_;
}

void CDemonSet::setDisableDirectionalLighting(bool disable) {
    disable_directional_lighting_ = disable;
}

// deferred: in a network game another hero's beam giving way when the list is full, dropped
//   itself or making room (the decomp's hero_light.h, NOCTURNE_AUTHENTIC_NETPLAY), with each
//   hero's own beam
// nocedit 0x0056d090
void CDemonSet::addDynamicLight(CDemonLight &light) {
    if (!light.isLightEnabled() || std::ranges::contains(dynamic_lights_, &light)) {
        return;
    }
    if (dynamic_lights_.size() >= kMaxDynamicLights) {
        common::displayErrorAndQuit("Too many dynamic lights!");
    }
    dynamic_lights_.push_back(&light);
}

std::span<CDemonLight *const> CDemonSet::getDynamicLights() const {
    return dynamic_lights_;
}

CDemonLight &CDemonSet::getFlashlight() const {
    return owners_.flashlight;
}

// nocedit 0x0056d110
void CDemonSet::addCoronaGlobe(CDemonGlobe &globe) {
    if (globe.getLinearRadiusScaled() > kLeastCoronaRadius &&
        corona_globes_.size() < kMaxCoronaGlobes) {
        corona_globes_.push_back(&globe);
    }
}

// deferred: the mirror each globe was drawn in, its corona drawn there and not lighting the
//   scene (the renderer's alpha mask), with CDemonRenderer::getAlphaMask and the mirror passes
// nocedit 0x0056d140
void CDemonSet::addQueuedCoronaGlobe(CDemonGlobe &globe) {
    if (queued_corona_globes_.size() < kMaxCoronaGlobes) {
        queued_corona_globes_.push_back(&globe);
    }
}

std::span<CDemonGlobe *const> CDemonSet::getCoronaGlobes() const {
    return corona_globes_;
}

std::span<CDemonGlobe *const> CDemonSet::getQueuedCoronaGlobes() const {
    return queued_corona_globes_;
}

std::span<CDemonGlobe *const> CDemonSet::getVisibleCoronaGlobes() const {
    return visible_corona_globes_;
}

std::span<const C3DSLight *const> CDemonSet::getLitOmniLights() const {
    return lit_by_omni_lights_;
}

const CColor3i &CDemonSet::getOmniTint() const {
    return omni_tint_;
}

// With every light due, any that is on; for the reference, one that is on and sees its box.
bool CDemonSet::isLitBy(CDemonLight &light) const {
    if (!light.isLightEnabled()) {
        return false;
    }
    if (lights_due_ == ELightsDue::kAll) {
        return true;
    }
    const SLightingReference &reference = lighting_reference_;
    return light.isBoundingBoxVisible(reference.position, reference.orientation, reference.box);
}

// With every light due, the globes added this frame; for the reference, those and the queued
// globes the last coronas took up whose ball takes in its box.
void CDemonSet::gatherGlobes() {
    if (lights_due_ == ELightsDue::kAll) {
        lit_by_globes_ = corona_globes_;
        return;
    }
    lit_by_globes_.clear();
    const SLightingReference &reference = lighting_reference_;
    for (const std::vector<CDemonGlobe *> *globes : {&corona_globes_, &visible_corona_globes_}) {
        for (CDemonGlobe *globe : *globes) {
            if (globe->intersectAABB(reference.position, reference.rotation_matrix,
                                     reference.box.min, reference.box.max)) {
                lit_by_globes_.push_back(globe);
            }
        }
    }
}

// An omni light reaches the box when the box, grown by the light's reach, takes in the light,
// in the box's own turn. The tint is each omni light's colour: whole for a light with no reach,
// two thirds for none of them, and for a light reaching the box's far corner its colour less with
// the distance out to its reach, by four thirds at the light. Gathering every light leaves the
// tint as the last reference had it.
// nocedit 0x0056d4a0
void CDemonSet::gatherVisibleLights() {
    lit_by_dynamic_lights_.clear();
    lit_by_spotlights_.clear();
    for (CDemonLight *light : dynamic_lights_) {
        if (isLitBy(*light)) {
            lit_by_dynamic_lights_.push_back(light);
        }
    }
    for (const SShownSpotlight &shown : spotlights_) {
        if (isLitBy(*shown.light)) {
            lit_by_spotlights_.push_back(shown.light);
        }
    }
    gatherGlobes();
    if (lights_due_ == ELightsDue::kAll) {
        lit_by_omni_lights_ = omni_lights_;
        return;
    }
    const SLightingReference &reference = lighting_reference_;
    const CBoundingBox3D &box = reference.box;
    lit_by_omni_lights_.clear();
    for (const C3DSLight *omni : omni_lights_) {
        const CVector3f &at = omni->getPos();
        const CVector3f local =
            reference.rotation_matrix.transformVectorTranspose({.x = at.x - reference.position.x,
                                                                .y = at.y - reference.position.y,
                                                                .z = at.z - reference.position.z});
        const double reach = omni->getAttenEnd();
        const auto within = [reach](float low, float point, float high) {
            return double{low} <= double{point} + reach && double{point} - reach <= double{high};
        };
        if (within(box.min.x, local.x, box.max.x) && within(box.min.y, local.y, box.max.y) &&
            within(box.min.z, local.z, box.max.z)) {
            lit_by_omni_lights_.push_back(omni);
        }
    }
    if (lit_by_omni_lights_.empty()) {
        return;
    }
    const CVector3f corner = reference.rotation_matrix.transformVector(
        {.x = box.max.x - box.min.x, .y = box.max.y - box.min.y, .z = box.max.z - box.min.z});
    CColor3f unattenuated;
    CColor3f attenuated;
    int unattenuated_count = 0;
    for (const C3DSLight *omni : lit_by_omni_lights_) {
        const CColor3f &color = omni->getColor();
        if (omni->getAttenEnd() == 0.0F) {
            unattenuated.r += color.r;
            unattenuated.g += color.g;
            unattenuated.b += color.b;
            ++unattenuated_count;
            continue;
        }
        const CVector3f &at = omni->getPos();
        const double x = double{at.x} - (double{reference.position.x} + double{corner.x});
        const double y = double{at.y} - (double{reference.position.y} + double{corner.y});
        const double z = double{at.z} - (double{reference.position.z} + double{corner.z});
        const double distance_squared = ((z * z) + (y * y)) + (x * x);
        if (distance_squared > double{omni->getAttenEndSquared()}) {
            continue;
        }
        const double share =
            (1.0 - (roughDistance(distance_squared) * double{omni->getAttenEndReciprocal()})) *
            double{kOmniFalloffShare};
        const auto add = [share](float &sum, float channel) {
            sum = static_cast<float>(((share * double{channel}) * kOmniFalloffGain) + double{sum});
        };
        add(attenuated.r, color.r);
        add(attenuated.g, color.g);
        add(attenuated.b, color.b);
    }
    const CColor3i base =
        unattenuated_count == 0
            ? CColor3i{.r = kUnlitOmniTint, .g = kUnlitOmniTint, .b = kUnlitOmniTint}
            : CColor3i{.r = toTint(unattenuated.r),
                       .g = toTint(unattenuated.g),
                       .b = toTint(unattenuated.b)};
    omni_tint_ = {.r = std::min(common::wrappingAdd(toTint(attenuated.r), base.r), kBrightest),
                  .g = std::min(common::wrappingAdd(toTint(attenuated.g), base.g), kBrightest),
                  .b = std::min(common::wrappingAdd(toTint(attenuated.b), base.b), kBrightest)};
}

// The globes reaching it add their light after the dynamic lights and spotlights.
// deferred: the dynamic lights' light reflected in each mirror glass added in, with
//   buildMirrorList, CMirrorReflection::transformMirrorVertex and
//   CMirrorReflection::transformMirrorEdgeToIntegerSpace
// nocedit 0x0056db80
int CDemonSet::calculateSpatialLighting(const CVector3i &world_position,
                                        const std::optional<CVector3i> &surface_normal) {
    if (lights_due_ != ELightsDue::kNone) {
        gatherVisibleLights();
        lights_due_ = ELightsDue::kNone;
    }
    int level = 0;
    for (const std::vector<CDemonLight *> *lit : {&lit_by_dynamic_lights_, &lit_by_spotlights_}) {
        for (CDemonLight *light : *lit) {
            level = common::wrappingAdd(level, CDemonCamera::calculateAttenuatedDirectionalLight(
                                                   world_position, *light, surface_normal));
        }
    }
    for (const CDemonGlobe *globe : lit_by_globes_) {
        level = common::wrappingAdd(level,
                                    globe->getAttenuationAtVertex(world_position, surface_normal));
    }
    return level;
}

// nocedit 0x0056e110
void CDemonSet::computeLighting(const CVector3i &world_position,
                                const std::optional<CVector3i> &surface_normal,
                                std::size_t start_vertex_index, std::size_t vertex_count) {
    const std::span<platform::SRenderVertex> buffer = owners_.renderer.getVertexBuffer();
    platform::SRenderVertex &lit = buffer[start_vertex_index];
    lightVertexColor(world_position, surface_normal, lit);
    for (std::size_t i = 1; i < vertex_count; ++i) {
        platform::SRenderVertex &vertex = buffer[start_vertex_index + i];
        vertex.r = lit.r;
        vertex.g = lit.g;
        vertex.b = lit.b;
    }
}

// The original's 0 to 255 per channel, in the vertex's 8.8: each omni light the camera sees adds
// its colour, less with the distance out to its reach; one without a reach adds nothing.
// nocedit 0x0056e3e0
void CDemonSet::computeVertexOmniLighting(const CVector3f &vertex_position,
                                          const CVector3f &position_offset,
                                          std::size_t vertex_index) const {
    CColor3f sum;
    for (const C3DSLight *omni : omni_lights_) {
        const float reach = omni->getAttenEnd();
        if (reach == 0.0F) {
            continue;
        }
        const CVector3f &at = omni->getPos();
        const double x = double{at.x} - (double{vertex_position.x} + double{position_offset.x});
        const double y = double{at.y} - (double{vertex_position.y} + double{position_offset.y});
        const double z = double{at.z} - (double{vertex_position.z} + double{position_offset.z});
        const double distance = roughDistance(((z * z) + (x * x)) + (y * y));
        if (distance > double{reach}) {
            continue;
        }
        const double share = 1.0 - (distance / double{reach});
        const CColor3f &color = omni->getColor();
        sum.r = static_cast<float>((double{color.r} * share) + double{sum.r});
        sum.g = static_cast<float>((double{color.g} * share) + double{sum.g});
        sum.b = static_cast<float>((double{color.b} * share) + double{sum.b});
    }
    if (omni_lights_.empty()) {
        sum = {.r = kUnlitOmniLevel, .g = kUnlitOmniLevel, .b = kUnlitOmniLevel};
    }
    const auto level = [](float channel) {
        return common::truncateToInt(double{std::min(channel, kBrightestOmniLevel)})
               << kOmniLevelShift;
    };
    platform::SRenderVertex &vertex = owners_.renderer.getVertexBuffer()[vertex_index];
    vertex.r = level(sum.r);
    vertex.g = level(sum.g);
    vertex.b = level(sum.b);
}

} // namespace nocturne::core
