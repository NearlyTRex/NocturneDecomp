#include "core/dglobe/demonglobe.h"

#include "common/math/extendedfloat.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/cloth/cloth_functions.h"
#include "core/dcamera/dcamera.h"
#include "core/dglobe/coronaball.h"
#include "engine/drender/demonrenderer.h"
#include "engine/special/special.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace nocturne::core {
namespace {

// 24.8 and 16.16 fixed point, and a 24.8 coordinate or 16.16 normal back to a float.
constexpr double kOne248 = 256.0;
constexpr double kOne1616 = 65536.0;
constexpr float kFrom248 = 0.00390625F;
constexpr float kFrom1616 = 1.525879e-05F;
// The 16.16 squared radius is never below one.
constexpr int kLeastQuadraticRadius = 0x10000;
constexpr int kWholeShift = 16;

[[nodiscard]] int toFixed(double value, double one) {
    return static_cast<int>(std::nearbyint(value * one));
}

} // namespace

// nocedit 0x00471310
void CDemonGlobe::setPosition(const common::CVector3f &position) {
    position_ = position;
    position_scaled_ = {.x = toFixed(double{position.x}, kOne248),
                        .y = toFixed(double{position.y}, kOne248),
                        .z = toFixed(double{position.z}, kOne248)};
}

// nocedit 0x00471360
void CDemonGlobe::precomputeAttenuation(float radius) {
    const double squared = double{radius} * double{radius};
    radius_ = radius;
    quadratic_radius_scaled_ = toFixed(squared, kOne1616);
    linear_radius_scaled_ = toFixed(double{radius}, kOne248);
    quadratic_radius_scaled_ = std::max(quadratic_radius_scaled_, kLeastQuadraticRadius);
    radius_squared_ = static_cast<float>(squared);
    inverse_radius_ = static_cast<float>(1.0 / double{radius});
    inverse_radius_squared_ = static_cast<float>(1.0 / squared);
    falloff_value_ = static_cast<int>(
        std::nearbyint((static_cast<double>(intensity_) * kOne1616) /
                       static_cast<double>(quadratic_radius_scaled_ >> kWholeShift)));
}

// nocedit 0x00471400
void CDemonGlobe::renderCorona(engine::CDemonRenderer &renderer, const engine::CSpecial &special,
                               SCoronaOutline &outline,
                               const engine::CustomScanlineDrawer &draw_row) const {
    renderer.processCameraRelativeVertex(position_);
    common::CVector3f eye;
    renderer.getCameraOriginWorld(&eye);
    const common::CExtendedFloat to_x(eye.x - position_.x);
    const common::CExtendedFloat to_y(eye.y - position_.y);
    const common::CExtendedFloat to_z(eye.z - position_.z);
    if ((to_z * to_z) + (to_x * to_x) + (to_y * to_y) < common::CExtendedFloat(radius_squared_)) {
        initializeCoronaBuffers(outline);
        return;
    }
    const auto scale = double{radius_ * kFrom248};
    const std::span<platform::SRenderVertex> vertices = renderer.getVertexBuffer();
    for (std::size_t i = 0; i < kCoronaBallVertices.size(); ++i) {
        const common::CVector3i &corner = kCoronaBallVertices.at(i);
        special.transformAndProjectPoint(vertices[i].projected_vertex,
                                         {.x = toFixed(corner.x * scale, kOne248),
                                          .y = toFixed(corner.y * scale, kOne248),
                                          .z = toFixed(corner.z * scale, kOne248)});
    }
    for (const SCoronaBallFace &face : kCoronaBallFaces) {
        platform::SMRGLHeaderPrimitive prim{
            .surface_normal = face.plane,
            .vertex_indices = {face.corners.begin(),
                               face.corners.begin() +
                                   static_cast<std::ptrdiff_t>(face.corner_count)}};
        prim.surface_normal.d = static_cast<int>(
            std::nearbyint(double{static_cast<float>(face.plane.d)} * double{radius_}));
        renderer.renderCustomScanline(prim, draw_row);
    }
}

// nocedit 0x00471770
bool CDemonGlobe::intersectAABB(const common::CVector3f &reference_position,
                                const common::CMatrix3x3f &rotation_matrix,
                                const common::CVector3f &aabb_min,
                                const common::CVector3f &aabb_max) const {
    const common::CVector3f local =
        rotation_matrix.transformVectorTranspose({.x = position_.x - reference_position.x,
                                                  .y = position_.y - reference_position.y,
                                                  .z = position_.z - reference_position.z});
    const double reach = radius_;
    const auto within = [reach](float low, float point, float high) {
        return double{low} <= double{point} + reach && double{point} - reach <= double{high};
    };
    return within(aabb_min.x, local.x, aabb_max.x) && within(aabb_min.y, local.y, aabb_max.y) &&
           within(aabb_min.z, local.z, aabb_max.z);
}

// The distance's reciprocal is the rough one, from the squared distance as a float.
// nocedit 0x00471850
int CDemonGlobe::getAttenuationAtVertex(
    const common::CVector3i &vertex_position,
    const std::optional<common::CVector3i> &surface_normal) const {
    const float x = (static_cast<float>(vertex_position.x) * kFrom248) - position_.x;
    const float y = (static_cast<float>(vertex_position.y) * kFrom248) - position_.y;
    const float z = (static_cast<float>(vertex_position.z) * kFrom248) - position_.z;
    const auto distance_squared = static_cast<float>(
        (double{z} * double{z}) + (double{x} * double{x}) + (double{y} * double{y}));
    if (radius_squared_ < distance_squared) {
        return 0;
    }
    auto level = static_cast<float>(static_cast<double>(intensity_multiplier_) *
                                    (double{radius_squared_} - double{distance_squared}) *
                                    double{inverse_radius_squared_});
    if (surface_normal) {
        const double inverse = fastInvSqrt(distance_squared);
        const auto facing = [inverse](float along, int normal) {
            return double{along} * inverse * static_cast<double>(normal) * double{kFrom1616};
        };
        const double dot = facing(z, surface_normal->z) + facing(x, surface_normal->x) +
                           facing(y, surface_normal->y);
        if (dot > 0.0) {
            return 0;
        }
        level = static_cast<float>(-dot * double{level});
    }
    return static_cast<int>(std::nearbyint(level));
}

void CDemonGlobe::setIntensity(std::uint8_t intensity) {
    intensity_ = intensity;
}

void CDemonGlobe::setIntensityMultiplier(int intensity_multiplier) {
    intensity_multiplier_ = intensity_multiplier;
}

void CDemonGlobe::setCoronaMode(EGlobeCorona corona_mode) {
    corona_mode_ = corona_mode;
}

const common::CVector3f &CDemonGlobe::getPosition() const {
    return position_;
}

const common::CVector3i &CDemonGlobe::getPositionScaled() const {
    return position_scaled_;
}

float CDemonGlobe::getRadius() const {
    return radius_;
}

float CDemonGlobe::getRadiusSquared() const {
    return radius_squared_;
}

float CDemonGlobe::getInverseRadius() const {
    return inverse_radius_;
}

float CDemonGlobe::getInverseRadiusSquared() const {
    return inverse_radius_squared_;
}

int CDemonGlobe::getLinearRadiusScaled() const {
    return linear_radius_scaled_;
}

int CDemonGlobe::getQuadraticRadiusScaled() const {
    return quadratic_radius_scaled_;
}

int CDemonGlobe::getFalloffValue() const {
    return falloff_value_;
}

std::uint8_t CDemonGlobe::getIntensity() const {
    return intensity_;
}

int CDemonGlobe::getIntensityMultiplier() const {
    return intensity_multiplier_;
}

EGlobeCorona CDemonGlobe::getCoronaMode() const {
    return corona_mode_;
}

} // namespace nocturne::core
