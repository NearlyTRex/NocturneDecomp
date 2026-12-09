#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/box/box.h"
#include "core/dtrace/raygeometry.h"

#include <cmath>
#include <cstddef>

// The original kept each step's sums and products in the x87's registers and stored floats where
// it wrote a field or a local; these work in double between those stores.
namespace nocturne::core {
namespace {

using common::CVector3f;

// The longest step the physics takes; a longer frame is halved until it fits.
constexpr double kMaxStep = 0.0125;
// The ground is looked for along a ray from a foot above the box's centre to 100 below it.
constexpr float kGroundRayRise = 1.0F;
constexpr float kGroundRayDrop = -100.0F;
constexpr float kNoGround = -9999.0F;
constexpr double kGravity = 32.0;
// Four turns a second.
constexpr double kMaxSpin = 25.132741228;
// A corner that moved less than this isn't traced.
constexpr double kMinTracedMove = 0.01;
// A corner below the ground is put back this far above it.
constexpr double kGroundClearance = 0.5;
// How far back out of the geometry a corner is pushed: past where it met it by a hundredth.
constexpr double kPushPast = 1.01;
// How much of its speed into the geometry the box bounces back with, by how many corners met it.
constexpr float kOneCornerBounce = 0.5F;
constexpr float kTwoCornerBounce = 0.25F;
constexpr float kManyCornerBounce = 0.2F;
// The share of a bounce that turns the box.
constexpr float kBounceTurn = 0.1F;
// The box rests once slower than this, half its corners this close to the ground.
constexpr double kRestingSpeed = 1.0;
constexpr double kRestingGap = 0.1;

CVector3f add(const CVector3f &a, const CVector3f &b) {
    return {.x = a.x + b.x, .y = a.y + b.y, .z = a.z + b.z};
}

CVector3f subtract(const CVector3f &a, const CVector3f &b) {
    return {.x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z};
}

CVector3f scale(const CVector3f &a, float factor) {
    return {.x = a.x * factor, .y = a.y * factor, .z = a.z * factor};
}

double product(float p, float q) {
    return static_cast<double>(p) * q;
}

// A cross product as the x87 holds it, before it is stored.
struct SWideVector {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

SWideVector wideCross(const CVector3f &a, const CVector3f &b) {
    return {.x = product(a.y, b.z) - product(a.z, b.y),
            .y = product(a.z, b.x) - product(a.x, b.z),
            .z = product(a.x, b.y) - product(a.y, b.x)};
}

CVector3f cross(const CVector3f &a, const CVector3f &b) {
    const SWideVector wide = wideCross(a, b);
    return {.x = static_cast<float>(wide.x),
            .y = static_cast<float>(wide.y),
            .z = static_cast<float>(wide.z)};
}

// The share of a torque a bounce turns the box by. The original stored x and y first but
// scaled z as it held it.
CVector3f bounceTurn(const SWideVector &torque) {
    return {.x = static_cast<float>(torque.x) * kBounceTurn,
            .y = static_cast<float>(torque.y) * kBounceTurn,
            .z = static_cast<float>(torque.z * kBounceTurn)};
}

double lengthOf(double x, double y, double z) {
    return std::sqrt((z * z) + (x * x) + (y * y));
}

// Twice the velocity's part along the normal, by which it is reflected.
float reflection(const CVector3f &normal, const CVector3f &velocity) {
    constexpr float kTwice = 2.0F;
    return static_cast<float>(((product(normal.y, velocity.y) + product(normal.x, velocity.x)) +
                               product(normal.z, velocity.z)) *
                              kTwice);
}

// The share of the corner's move it is pushed back by, from past where it met the geometry: away
// is how far past, its sign the way.
float pushBackShare(float intersection, double away) {
    return static_cast<float>((1.0 - static_cast<double>(intersection)) * away);
}

// How far a push back reaches: each part squared as the x87 held it times as it was stored.
double pushBackLength(const CVector3f &moved, float share) {
    const auto square = [share](float part) {
        const double held = product(part, share);
        return held * static_cast<float>(held);
    };
    return std::sqrt((square(moved.z) + square(moved.x)) + square(moved.y));
}

} // namespace

// A frame longer than an 80th of a second is halved until each half fits, and each half run in
// turn, as the original's recursion did.
// nocedit 0x0041e2f0
void CBox::process(float delta_time, const IRayGeometry &geometry) {
    float step = delta_time;
    std::size_t steps = 1;
    constexpr float kHalf = 0.5F;
    while (static_cast<double>(step) > kMaxStep) {
        step *= kHalf;
        steps *= 2;
    }
    for (std::size_t i = 0; i < steps; ++i) {
        processPhysics(step, geometry);
    }
}

// Gravity, then the bounces the last step's contacts gave, move and turn the box; its corners
// that met the geometry then push it back out and bounce it. Slow, and half its corners on the
// ground, it comes to rest and the physics no longer moves it.
// nocedit 0x0041e350
// bw1 0x0041e130
// bw2 0x005b22f0
// bw3 0x0041b470
void CBox::processPhysics(float delta_time, const IRayGeometry &geometry) {
    if (validity_ == 0) {
        return;
    }
    const float ground_height = findGroundHeight(geometry);
    for (SScrape &corner : scrape_points_) {
        corner.previous_position = corner.transformed_position;
    }
    integrate(delta_time);
    const SContacts contacts = findContacts(geometry, ground_height);
    respondToContacts(contacts, delta_time);
    if (contacts.count > 0 && hasSettled(ground_height)) {
        validity_ = 0;
    }
}

// The ground below the box's centre, kNoGround where there is none within reach.
float CBox::findGroundHeight(const IRayGeometry &geometry) const {
    CVector3f ray_start = position_;
    ray_start.y = position_.y + kGroundRayRise;
    CVector3f ray_end = position_;
    ray_end.y = position_.y + kGroundRayDrop;
    CVector3f normal;
    const float along = geometry.rayVoxelIntersection(ray_start, ray_end, &normal, nullptr);
    if (!(along > 0.0F) || !(along < 1.0F)) {
        return kNoGround;
    }
    return static_cast<float>(((static_cast<double>(ray_end.y) - ray_start.y) * along) +
                              ray_start.y);
}

// The momenta become how fast the box speeds up and spins up, its spin held to four turns a
// second, and it moves and turns by its velocities.
void CBox::integrate(float delta_time) {
    const CVector3f weight{.y = static_cast<float>(-static_cast<double>(mass_) * kGravity)};
    linear_momentum_ = add(rotation_matrix_.transformVectorTranspose(weight), linear_momentum_);
    const CVector3f acceleration{.x = linear_momentum_.x / mass_,
                                 .y = linear_momentum_.y / mass_,
                                 .z = linear_momentum_.z / mass_};
    const CVector3f spin_acceleration{.x = angular_momentum_.x / moment_of_inertia_.x,
                                      .y = angular_momentum_.y / moment_of_inertia_.y,
                                      .z = angular_momentum_.z / moment_of_inertia_.z};
    linear_momentum_ = {};
    angular_momentum_ = {};
    linear_velocity_ =
        add(linear_velocity_, scale(rotation_matrix_.transformVector(acceleration), delta_time));
    linear_velocity_local_ = rotation_matrix_.transformVectorTranspose(linear_velocity_);

    const CVector3f spin_change = scale(spin_acceleration, delta_time);
    angular_velocity_.x += spin_change.x;
    const double spun_y = static_cast<double>(angular_velocity_.y) + spin_change.y;
    angular_velocity_.y = static_cast<float>(spun_y);
    const double spun_z = static_cast<double>(angular_velocity_.z) + spin_change.z;
    angular_velocity_.z = static_cast<float>(spun_z);
    const auto spun_x = static_cast<double>(angular_velocity_.x);
    const double spin = std::sqrt(((spun_y * angular_velocity_.y) + (spun_x * spun_x)) +
                                  (spun_z * angular_velocity_.z));
    if (spin > kMaxSpin) {
        angular_velocity_ = scale(angular_velocity_, static_cast<float>(kMaxSpin / spin));
    }

    position_ = add(position_, scale(linear_velocity_, delta_time));
    common::CMatrix3x3f turn;
    turn.buildRotationMatrix(scale(angular_velocity_, delta_time));
    rotation_matrix_ = rotation_matrix_.multiply(turn);
    orientation_ = rotation_matrix_.getEulerAngles();
    placeCorners();
}

void CBox::placeCorners() {
    for (std::size_t i = 0; i < scrape_point_count_; ++i) {
        SScrape &corner = scrape_points_.at(i);
        corner.transformed_position =
            add(position_, rotation_matrix_.transformVector(corner.local_position));
    }
}

// A corner meets the geometry along its move, or is below the ground, when it is put back just
// above it, facing up.
CBox::SContacts CBox::findContacts(const IRayGeometry &geometry, float ground_height) {
    SContacts contacts;
    for (std::size_t i = 0; i < scrape_point_count_; ++i) {
        SScrape &corner = scrape_points_.at(i);
        const CVector3f &now = corner.transformed_position;
        CVector3f &before = corner.previous_position;
        if (ground_height <= now.y) {
            const double moved = lengthOf(static_cast<double>(now.x) - before.x,
                                          static_cast<double>(now.y) - before.y,
                                          static_cast<double>(now.z) - before.z);
            if (moved > kMinTracedMove) {
                corner.raytrace_intersection =
                    geometry.rayVoxelIntersection(before, now, &corner.raytrace_normal, nullptr);
                if (corner.raytrace_intersection > 0.0F && corner.raytrace_intersection < 1.0F) {
                    contacts.corners.at(contacts.count++) = i;
                }
            }
            continue;
        }
        before = now;
        before.y = static_cast<float>(static_cast<double>(ground_height) + kGroundClearance);
        corner.raytrace_normal = {.x = 0.0F, .y = 1.0F, .z = 0.0F};
        corner.raytrace_intersection =
            static_cast<float>((static_cast<double>(ground_height) - before.y) /
                               (static_cast<double>(now.y) - before.y));
        contacts.corners.at(contacts.count++) = i;
    }
    return contacts;
}

// The velocity along the box's axes it leaves the corner's geometry with: reflected off it and
// turned back, by the share it bounces with.
CVector3f CBox::bounceOff(const SScrape &corner, float restitution) const {
    const CVector3f normal = rotation_matrix_.transformVectorTranspose(corner.raytrace_normal);
    const CVector3f along_normal = scale(normal, reflection(normal, linear_velocity_local_));
    return scale(scale(subtract(along_normal, linear_velocity_local_), -1.0F), restitution);
}

// The push, along the box's axes, that turns its velocity into the one it leaves with. The
// original stored x's and y's impulse first but carried z's on as it held it.
CVector3f CBox::pushToward(const CVector3f &velocity, float delta_time) const {
    const CVector3f change = subtract(velocity, linear_velocity_local_);
    const CVector3f impulse = scale(change, mass_);
    const double per_second = 1.0 / static_cast<double>(delta_time);
    return {.x = static_cast<float>(impulse.x * per_second),
            .y = static_cast<float>(impulse.y * per_second),
            .z = static_cast<float>(product(change.z, mass_) * per_second)};
}

// Its weight on the corner it rests on turns the box about it.
void CBox::respondToOneContact(std::size_t corner, float delta_time) {
    const SScrape &contact = scrape_points_.at(corner);
    const CVector3f moved = subtract(contact.transformed_position, contact.previous_position);
    position_ =
        subtract(position_, scale(moved, pushBackShare(contact.raytrace_intersection, kPushPast)));
    const CVector3f push = pushToward(bounceOff(contact, kOneCornerBounce), delta_time);
    linear_momentum_ = add(linear_momentum_, push);
    angular_velocity_ = {};
    angular_momentum_ = add(angular_momentum_, bounceTurn(wideCross(contact.local_position, push)));
    const CVector3f support = rotation_matrix_.transformVectorTranspose(
        {.y = static_cast<float>(static_cast<double>(mass_) * kGravity)});
    angular_momentum_ = add(angular_momentum_, cross(contact.local_position, support));
}

// The box is pushed out by the corner further in; the bounce off that one turns it about both,
// and its weight shared between them turns it too.
void CBox::respondToTwoContacts(std::size_t first, std::size_t second, float delta_time) {
    const SScrape &first_corner = scrape_points_.at(first);
    const SScrape &second_corner = scrape_points_.at(second);
    const CVector3f first_moved =
        subtract(first_corner.transformed_position, first_corner.previous_position);
    const float first_share = pushBackShare(first_corner.raytrace_intersection, -kPushPast);
    const CVector3f second_moved =
        subtract(second_corner.transformed_position, second_corner.previous_position);
    const float second_share = pushBackShare(second_corner.raytrace_intersection, -kPushPast);
    const bool second_deeper =
        pushBackLength(first_moved, first_share) <= pushBackLength(second_moved, second_share);
    position_ = add(position_, second_deeper ? scale(second_moved, second_share)
                                             : scale(first_moved, first_share));
    const CVector3f push = pushToward(
        bounceOff(second_deeper ? second_corner : first_corner, kTwoCornerBounce), delta_time);
    linear_momentum_ = add(linear_momentum_, push);
    angular_velocity_ = {};
    angular_momentum_ =
        add(angular_momentum_, bounceTurn(wideCross(first_corner.local_position, push)));
    angular_momentum_ =
        add(angular_momentum_, scale(cross(second_corner.local_position, push), kBounceTurn));
    constexpr float kHalf = 0.5F;
    const CVector3f half_support =
        scale(rotation_matrix_.transformVectorTranspose(
                  {.y = static_cast<float>(static_cast<double>(mass_) * kGravity)}),
              kHalf);
    angular_momentum_ = add(angular_momentum_, cross(first_corner.local_position, half_support));
    angular_momentum_ = add(angular_momentum_, cross(second_corner.local_position, half_support));
}

// With three or more, the box is pushed out by the corner furthest in and bounces off it, without
// turning.
void CBox::respondToContacts(const SContacts &contacts, float delta_time) {
    if (contacts.count == 1) {
        respondToOneContact(contacts.corners[0], delta_time);
        return;
    }
    if (contacts.count == 2) {
        respondToTwoContacts(contacts.corners[0], contacts.corners[1], delta_time);
        return;
    }
    if (contacts.count == 0) {
        return;
    }
    std::size_t deepest = 0;
    float deepest_length = 0.0F;
    CVector3f deepest_back;
    for (std::size_t i = 0; i < contacts.count; ++i) {
        const SScrape &corner = scrape_points_.at(contacts.corners.at(i));
        const CVector3f moved = subtract(corner.transformed_position, corner.previous_position);
        const float share = pushBackShare(corner.raytrace_intersection, -kPushPast);
        const double length = pushBackLength(moved, share);
        if (static_cast<double>(deepest_length) < length) {
            deepest = contacts.corners.at(i);
            deepest_length = static_cast<float>(length);
            deepest_back = scale(moved, share);
        }
    }
    position_ = add(position_, deepest_back);
    linear_momentum_ =
        add(linear_momentum_,
            pushToward(bounceOff(scrape_points_.at(deepest), kManyCornerBounce), delta_time));
    angular_velocity_ = {};
}

// Slower than a unit a second, with at least half its corners on the ground.
bool CBox::hasSettled(float ground_height) const {
    const CVector3f &velocity = linear_velocity_local_;
    const double speed =
        std::sqrt((product(velocity.y, velocity.y) + product(velocity.x, velocity.x)) +
                  product(velocity.z, velocity.z));
    if (!(speed < kRestingSpeed)) {
        return false;
    }
    std::size_t grounded = 0;
    for (std::size_t i = 0; i < scrape_point_count_; ++i) {
        const double gap = static_cast<double>(scrape_points_.at(i).transformed_position.y) -
                           static_cast<double>(ground_height);
        if (std::abs(gap) < kRestingGap) {
            ++grounded;
        }
    }
    return scrape_point_count_ / 2 <= grounded;
}

} // namespace nocturne::core
