#pragma once

#include "common/fwd.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/fwd.h"

#include <array>
#include <cstddef>

namespace nocturne::core {

// A box the physics moves: where it is, how it is turned, its size, and how fast it goes and
// spins. Its eight corners stop it against the geometry, and it falls until it comes to rest.
class CBox {
public:
    CBox();
    // nocedit 0x0041dd00
    // bw1 0x0041dab0
    // bw2 0x005b1c70
    // bw3 0x0041adf0
    ~CBox() = default;

    void setupCorners(common::CVector3f *position, common::CVector3f *orientation,
                      common::CVector3f *extents, float volume);
    // Moves the box on, in steps of at most an 80th of a second.
    void process(float delta_time, const IRayGeometry &geometry);
    // A line, the box's version, a line, then its position, orientation as x, z and y, extents,
    // volume, velocity along its own axes, spin, and whether it is valid, a line each.
    void loadFromFile(common::CTextScanner &scanner);
    // As loadFromFile reads it, each line at the save's level.
    void saveToFile(CSaveText &save) const;
    // How fast it goes in world space, and how fast it spins.
    void setupVelocities(const common::CVector3f &linear_velocity,
                         const common::CVector3f &angular_velocity);

    [[nodiscard]] const common::CVector3f &getPosition() const;
    [[nodiscard]] const common::CVector3f &getOrientation() const;
    [[nodiscard]] const common::CVector3f &getExtents() const;
    [[nodiscard]] const common::CVector3f &getLinearVelocity() const;
    [[nodiscard]] const common::CVector3f &getLocalLinearVelocity() const;
    [[nodiscard]] const common::CVector3f &getAngularVelocity() const;
    // 1 for a box the physics moves, 0 for none, -1 for one still to be set up from its actor.
    [[nodiscard]] int getValidity() const;
    void setValidity(int validity);
    // In world space; the box keeps it along its own axes too.
    void setLinearVelocity(const common::CVector3f &velocity);

private:
    static constexpr std::size_t kCornerCount = 8;

    // A corner, which the geometry stops.
    struct SScrape {
        // From the box's centre, along its axes.
        common::CVector3f local_position;
        common::CVector3f transformed_position;
        // Where it was as the step began.
        common::CVector3f previous_position;
        // How far along its move from there it met the geometry, and the geometry's facing.
        float raytrace_intersection = 0.0F;
        common::CVector3f raytrace_normal;
    };

    // The corners that met the geometry this step, as indices, in turn.
    struct SContacts {
        std::array<std::size_t, kCornerCount> corners{};
        std::size_t count = 0;
    };

    void updateTransform(const common::CVector3f &position, const common::CVector3f &orientation,
                         float volume);
    void processPhysics(float delta_time, const IRayGeometry &geometry);
    [[nodiscard]] float findGroundHeight(const IRayGeometry &geometry) const;
    void integrate(float delta_time);
    void placeCorners();
    [[nodiscard]] SContacts findContacts(const IRayGeometry &geometry, float ground_height);
    [[nodiscard]] common::CVector3f bounceOff(const SScrape &corner, float restitution) const;
    [[nodiscard]] common::CVector3f pushToward(const common::CVector3f &velocity,
                                               float delta_time) const;
    void respondToOneContact(std::size_t corner, float delta_time);
    void respondToTwoContacts(std::size_t first, std::size_t second, float delta_time);
    void respondToContacts(const SContacts &contacts, float delta_time);
    [[nodiscard]] bool hasSettled(float ground_height) const;

    common::CVector3f position_;
    common::CVector3f orientation_;
    common::CMatrix3x3f rotation_matrix_;
    common::CVector3f linear_velocity_;
    common::CVector3f linear_velocity_local_;
    // What the last step's bounces push and turn the box by, on its own axes.
    common::CVector3f linear_momentum_;
    common::CVector3f angular_velocity_;
    common::CVector3f angular_momentum_;
    float mass_ = 0.0F;
    common::CVector3f moment_of_inertia_;
    common::CVector3f extents_;
    std::array<SScrape, kCornerCount> scrape_points_{};
    // None until the box is set up.
    std::size_t scrape_point_count_ = 0;
    // As the box was last set up with, which its mass is a 32nd of.
    float volume_ = 0.0F;
    int validity_ = 0;
};

} // namespace nocturne::core
