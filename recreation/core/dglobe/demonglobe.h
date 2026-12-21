#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dglobe/globecorona.h"
#include "core/fwd.h"
#include "engine/fwd.h"
#include "engine/polygonstate.h"

#include <cstdint>
#include <optional>

namespace nocturne::core {

// A ball of light: what is within its radius is lit, the more the nearer its centre, and its
// corona drawn over the backdrop there.
class CDemonGlobe {
public:
    // Also in 24.8.
    void setPosition(const common::CVector3f &position);
    // Its radius, with its square and their reciprocals, in 24.8 and 16.16, and the corona's
    // falloff from its intensity; the 16.16 square is at least one.
    void precomputeAttenuation(float radius);
    // Its shape over the display into the outline. Seen from outside its radius, the ball at its
    // radius, the faces toward the eye drawn through the row routine, which fills the outline;
    // from within, the whole display.
    void renderCorona(engine::CDemonRenderer &renderer, const engine::CSpecial &special,
                      SCoronaOutline &outline, const engine::CustomScanlineDrawer &draw_row) const;
    void renderCoronaTextured();
    // Whether the ball takes in any of the box, in the box's own turn about the reference.
    [[nodiscard]] bool intersectAABB(const common::CVector3f &reference_position,
                                     const common::CMatrix3x3f &rotation_matrix,
                                     const common::CVector3f &aabb_min,
                                     const common::CVector3f &aabb_max) const;
    // The level its light gives the 24.8 point: its multiplier, less with the squared distance
    // out to its radius, none past it; with a normal, by how squarely the surface faces it, and
    // none for one facing away.
    [[nodiscard]] int
    getAttenuationAtVertex(const common::CVector3i &vertex_position,
                           const std::optional<common::CVector3i> &surface_normal) const;

    void setIntensity(std::uint8_t intensity);
    // The level its light gives at its centre, 0xffff a whole light.
    void setIntensityMultiplier(int intensity_multiplier);
    void setCoronaMode(EGlobeCorona corona_mode);

    [[nodiscard]] const common::CVector3f &getPosition() const;
    [[nodiscard]] const common::CVector3i &getPositionScaled() const;
    [[nodiscard]] float getRadius() const;
    [[nodiscard]] float getRadiusSquared() const;
    [[nodiscard]] float getInverseRadius() const;
    [[nodiscard]] float getInverseRadiusSquared() const;
    [[nodiscard]] int getLinearRadiusScaled() const;
    [[nodiscard]] int getQuadraticRadiusScaled() const;
    [[nodiscard]] int getFalloffValue() const;
    [[nodiscard]] std::uint8_t getIntensity() const;
    [[nodiscard]] int getIntensityMultiplier() const;
    [[nodiscard]] EGlobeCorona getCoronaMode() const;

private:
    common::CVector3i position_scaled_;
    int linear_radius_scaled_ = 0;
    int quadratic_radius_scaled_ = 0;
    int falloff_value_ = 0;
    float radius_squared_ = 0.0F;
    std::uint8_t intensity_ = 0;
    EGlobeCorona corona_mode_ = EGlobeCorona::kWithHalos;
    common::CVector3f position_;
    float radius_ = 0.0F;
    float inverse_radius_ = 0.0F;
    float inverse_radius_squared_ = 0.0F;
    int intensity_multiplier_ = 0;
};

} // namespace nocturne::core
