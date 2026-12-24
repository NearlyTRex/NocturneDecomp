#include "core/box/box.h"

#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/savetext.h"

#include <array>
#include <cstddef>
#include <format>
#include <string_view>

namespace nocturne::core {
namespace {

// The version saveToFile writes.
constexpr int kVersion = 1;
// A box's mass to its volume.
constexpr double kDensity = 0.03125;
// A solid box's moment of inertia about an axis is its mass times the squares of its other two
// sides, over 12.
constexpr double kInertiaCoefficient = 1.0 / 12.0;

// Each corner's side of the centre along x, y and z: the four below, then the four above, each
// ring from +x +z round by -x to +x -z.
constexpr std::array<std::array<float, 3>, 8> kCornerSides{{
    {{1.0F, -1.0F, 1.0F}},
    {{-1.0F, -1.0F, 1.0F}},
    {{-1.0F, -1.0F, -1.0F}},
    {{1.0F, -1.0F, -1.0F}},
    {{1.0F, 1.0F, 1.0F}},
    {{-1.0F, 1.0F, 1.0F}},
    {{-1.0F, 1.0F, -1.0F}},
    {{1.0F, 1.0F, -1.0F}},
}};

// The moment of inertia about the axis whose other sides are these.
float inertiaAbout(float mass, float side_a, float side_b) {
    const common::CExtendedFloat a(side_a);
    const common::CExtendedFloat b(side_b);
    return (common::CExtendedFloat(mass) * common::CExtendedFloat(kInertiaCoefficient) *
            ((a * a) + (b * b)))
        .toFloat();
}

} // namespace

// The original left the turn, the momenta and the corners unset until the box is set up.
// nocedit 0x0041dc50
CBox::CBox() = default;

// nocedit 0x0041dd20
void CBox::setupCorners(common::CVector3f *position, common::CVector3f *orientation,
                        common::CVector3f *extents, float volume) {
    extents_ = *extents;
    constexpr float kHalf = 0.5F;
    for (std::size_t i = 0; i < kCornerCount; ++i) {
        const std::array<float, 3> &side = kCornerSides.at(i);
        scrape_points_.at(i).local_position = {.x = side[0] * extents_.x * kHalf,
                                               .y = side[1] * extents_.y * kHalf,
                                               .z = side[2] * extents_.z * kHalf};
    }
    scrape_point_count_ = kCornerCount;
    updateTransform(*position, *orientation, volume);
}

// The box comes to rest where it is put, its mass and how hard it is to spin from its size.
// nocedit 0x0041e0e0
// bw1 0x0041de90
// bw2 0x005b2050
// bw3 0x0041b1d0
void CBox::updateTransform(const common::CVector3f &position, const common::CVector3f &orientation,
                           float volume) {
    position_ = position;
    orientation_ = orientation;
    rotation_matrix_.buildRotationMatrix(orientation_);
    volume_ = volume;
    mass_ = static_cast<float>(static_cast<double>(volume) * kDensity);
    moment_of_inertia_ = {.x = inertiaAbout(mass_, extents_.z, extents_.y),
                          .y = inertiaAbout(mass_, extents_.z, extents_.x),
                          .z = inertiaAbout(mass_, extents_.y, extents_.x)};
    linear_momentum_ = {};
    angular_momentum_ = {};
    linear_velocity_local_ = {};
    angular_velocity_ = {};
    linear_velocity_ = {};
    placeCorners();
    validity_ = 1;
}

// Each read past the end leaves its field as it was, as the original's fscanf did, but for the
// velocities and validity, which setting the box up has cleared and made 1.
// nocedit 0x0041fe90
// bw1 0x00420140
// bw2 0x005b4300
// bw3 0x0041d480
void CBox::loadFromFile(common::CTextScanner &scanner) {
    scanner.skipLine();
    int version = 0;
    common::scanFormat(scanner, " %d\n", version);
    scanner.skipLine();
    common::CVector3f position = position_;
    common::CVector3f orientation = orientation_;
    common::CVector3f extents = extents_;
    common::scanFormat(scanner, " %f,%f,%f\n", position.x, position.y, position.z);
    common::scanFormat(scanner, " %f,%f,%f\n", orientation.x, orientation.z, orientation.y);
    common::scanFormat(scanner, " %f,%f,%f\n", extents.x, extents.y, extents.z);
    float volume = 0.0F;
    common::scanFormat(scanner, " %f\n", volume);
    setupCorners(&position, &orientation, &extents, volume);
    common::scanFormat(scanner, " %f,%f,%f\n", linear_velocity_local_.x, linear_velocity_local_.y,
                       linear_velocity_local_.z);
    common::scanFormat(scanner, " %f,%f,%f\n", angular_velocity_.x, angular_velocity_.y,
                       angular_velocity_.z);
    common::scanFormat(scanner, " %d\n", validity_);
    linear_velocity_ = rotation_matrix_.transformVector(linear_velocity_local_);
}

// The volume is the one the box was set up with; the original wrote its mass there, a 32nd of
// that, which the next load took for the volume, so each save and load lightened the box.
// nocedit 0x00420020
// bw1 0x004202f0
// bw2 0x005b44b0
// bw3 0x0041d630
void CBox::saveToFile(CSaveText &save) const {
    const std::string_view prefix = save.getPrefix();
    const auto triple = [prefix](float first, float second, float third) {
        return std::format("{}{:f},{:f},{:f}\n", prefix, static_cast<double>(first),
                           static_cast<double>(second), static_cast<double>(third));
    };
    save.write(
        std::format("{}boxVersion\n{}{}\n{}boxStateInfo\n", prefix, prefix, kVersion, prefix));
    save.write(triple(position_.x, position_.y, position_.z));
    save.write(triple(orientation_.x, orientation_.z, orientation_.y));
    save.write(triple(extents_.x, extents_.y, extents_.z));
    save.write(std::format("{}{:f}\n", prefix, static_cast<double>(volume_)));
    save.write(
        triple(linear_velocity_local_.x, linear_velocity_local_.y, linear_velocity_local_.z));
    save.write(triple(angular_velocity_.x, angular_velocity_.y, angular_velocity_.z));
    save.write(std::format("{}{}\n", prefix, validity_));
}

const common::CVector3f &CBox::getPosition() const {
    return position_;
}

const common::CVector3f &CBox::getOrientation() const {
    return orientation_;
}

const common::CVector3f &CBox::getExtents() const {
    return extents_;
}

const common::CVector3f &CBox::getLinearVelocity() const {
    return linear_velocity_;
}

const common::CVector3f &CBox::getLocalLinearVelocity() const {
    return linear_velocity_local_;
}

const common::CVector3f &CBox::getAngularVelocity() const {
    return angular_velocity_;
}

int CBox::getValidity() const {
    return validity_;
}

void CBox::setValidity(int validity) {
    validity_ = validity;
}

void CBox::setLinearVelocity(const common::CVector3f &velocity) {
    linear_velocity_local_ = rotation_matrix_.transformVectorTranspose(velocity);
    linear_velocity_ = velocity;
}

// The original left alone whichever velocity it wasn't given.
// nocedit 0x00420180
// nocturne 0x0041cb40
// bw1 0x00420450
// bw2 0x005b4610
// bw3 0x0041d790
void CBox::setupVelocities(const common::CVector3f &linear_velocity,
                           const common::CVector3f &angular_velocity) {
    setLinearVelocity(linear_velocity);
    angular_velocity_ = angular_velocity;
}

} // namespace nocturne::core
