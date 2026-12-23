#include "common/math/fixed.h"
#include "common/math/matrix3x3f.h"
#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/matrix/matrix.h"

#include <cstdint>

namespace nocturne::engine {
namespace {

using common::CVector3f;
using common::CVector3i;
using common::truncateToInt;

// World units to the 24.8 fixed point the software renderer works in.
constexpr double kWorldToFixed = 256.0;
constexpr double kFixedOne = 65536.0;
// Radians to the matrix code's 65536-to-a-turn angles: over pi, then half a turn. The original's
// 1/pi is off in the eleventh place.
constexpr double kInversePi = 0.318309886192889;
constexpr double kHalfTurn = 32768.0;
// The field of view that gives the unit projection scale.
constexpr double kUnitFieldOfView = 18.0;

int toAngle(float radians) {
    return truncateToInt(static_cast<double>(radians) * kInversePi * kHalfTurn);
}

CVector3i toFixed(const CVector3f &v) {
    return {.x = truncateToInt(static_cast<double>(v.x) * kWorldToFixed),
            .y = truncateToInt(static_cast<double>(v.y) * kWorldToFixed),
            .z = truncateToInt(static_cast<double>(v.z) * kWorldToFixed)};
}

CVector3i toFixedRow(const CVector3f &row) {
    return {.x = truncateToInt(static_cast<double>(row.x) * kFixedOne),
            .y = truncateToInt(static_cast<double>(row.y) * kFixedOne),
            .z = truncateToInt(static_cast<double>(row.z) * kFixedOne)};
}

} // namespace

// nocedit 0x0048c130
void CDemonRenderer::setCameraOrigin(const CVector3i &origin) {
    matrix_.setCameraOrigin(origin.x, origin.y, origin.z);
}

// nocedit 0x0048c150
void CDemonRenderer::setCameraOriginFromScaledPoint(const CVector3f &point) {
    const CVector3i origin = toFixed(point);
    matrix_.setCameraOrigin(origin.x, origin.y, origin.z);
}

// nocedit 0x0048c1d0
void CDemonRenderer::setupSceneRendering(const CVector3f &euler_angles) {
    common::CMatrix3x3f rotation;
    rotation.buildRotationMatrix(euler_angles);
    setupCameraAndProjection(rotation);
}

// nocedit 0x0048c200
// bw1 0x00483560
// bw2 0x0046b060
// bw3 0x0046cc40
void CDemonRenderer::setupCameraAndProjection(const common::CMatrix3x3f &transform_matrix) {
    const CVector3f angles = transform_matrix.getEulerAngles();
    common::CMatrix3x3i transform{.m = {toFixedRow(transform_matrix.m[0]),
                                        toFixedRow(transform_matrix.m[1]),
                                        toFixedRow(transform_matrix.m[2])}};
    matrix_.storeCameraRotation(
        {.x = toAngle(angles.x), .y = toAngle(angles.z), .z = toAngle(angles.y)});

    const std::int64_t scale = matrix_.getProjectionScale();
    const auto x_scale = static_cast<std::int32_t>((std::int64_t{1} << 32) / scale);
    const SClipRect clip = two_d_.getClipRect();
    // The width is shifted in 32 bits before the divide, as the original's SHL wraps it.
    const auto width =
        static_cast<std::int32_t>(static_cast<std::uint32_t>(clip.right - clip.left + 1) << 16U);
    const std::int32_t aspect =
        matrix_.getProjectionAspect().value_or(width / (clip.bottom - clip.top + 1));
    const auto y_scale = static_cast<std::int32_t>((std::int64_t{aspect} * 0x10000) / scale);
    for (CVector3i &row : transform.m) {
        row.x = common::fixedMultiply(x_scale, row.x);
        row.y = common::fixedMultiply(y_scale, row.y);
    }
    matrix_.setTransformMatrix(transform);
    matrix_.invertTransformMatrix();
}

// nocedit 0x0048c420
void CDemonRenderer::copyAndTransform3DPoint(const CVector3i &point) {
    three_d_.processCameraRelativePoint(point);
}

// nocedit 0x0048c450
void CDemonRenderer::processCameraRelativeVertex(const CVector3f &world_position) {
    three_d_.processCameraRelativePoint(toFixed(world_position));
}

// dropped: the translation, which every caller left out
// nocedit 0x0048c4a0
// nocturne 0x00460a50
// bw1 0x00483800
// bw2 0x0046b300
// bw3 0x0046cee0
void CDemonRenderer::applyDirectTransform(const CVector3i &angles) {
    matrix_.matrixPushAndTransform(angles.x, angles.y, angles.z, 0, 0, 0);
}

// The angles go to the matrix code as x, z, y.
// nocedit 0x0048c4f0
void CDemonRenderer::applyScaledTransform(const CVector3f &euler_angles,
                                          const CVector3f *translation) {
    const CVector3i move = translation != nullptr ? toFixed(*translation) : CVector3i{};
    matrix_.matrixPushAndTransform(toAngle(euler_angles.x), toAngle(euler_angles.z),
                                   toAngle(euler_angles.y), move.x, move.y, move.z);
}

// nocedit 0x0048c630
void CDemonRenderer::matrixPush() {
    matrix_.matrixPush();
}

// nocedit 0x0048c640
void CDemonRenderer::matrixPop() {
    matrix_.pop();
}

void CDemonRenderer::setTransform(const common::CMatrix3x3i &transform,
                                  const CVector3i &relative_origin) {
    matrix_.setTransformMatrix(transform);
    matrix_.setRelativeOrigin(relative_origin);
}

// nocedit 0x0048c650
void CDemonRenderer::setProjectionScale(float field_of_view) {
    matrix_.setProjectionScale(
        truncateToInt(kUnitFieldOfView / static_cast<double>(field_of_view) * kFixedOne));
}

// nocedit 0x0048c760
// bw1 0x00483ac0
// bw2 0x0046b5c0
// bw3 0x0046d1a0
CVector3i CDemonRenderer::getCameraOriginFixed() const {
    return matrix_.getCameraOrigin();
}

// The origin's 24.8 coordinates over 256.
// nocedit 0x0048c780
// bw1 0x00483ae0
// bw2 0x0046b5e0
// bw3 0x0046d1c0
CVector3f *CDemonRenderer::getCameraOriginWorld(CVector3f *output) {
    const CVector3i origin = matrix_.getCameraOrigin();
    const auto world = [](int fixed) {
        return static_cast<float>(static_cast<double>(fixed) / kWorldToFixed);
    };
    *output = {.x = world(origin.x), .y = world(origin.y), .z = world(origin.z)};
    return output;
}

// nocedit 0x0048c7e0
// nocturne 0x00460d90
// bw1 0x00483b50
// bw2 0x0046b650
// bw3 0x0046d230
CVector3i CDemonRenderer::getCameraRotationFixed() const {
    return matrix_.getCameraRotation();
}

// nocedit 0x0048c890
void CDemonRenderer::pushViewport(int x, int y, int width, int height) {
    matrix_.pushViewport(x, y, width, height);
}

// nocedit 0x0048c8c0
void CDemonRenderer::popViewport() {
    matrix_.popViewport();
}

// As setupCameraAndProjection works the clip's out, the rectangle one pixel wider and taller.
void CDemonRenderer::setProjectionShape(int width, int height) {
    const auto shifted = static_cast<std::int32_t>(static_cast<std::uint32_t>(width + 1) << 16U);
    matrix_.setProjectionAspect(shifted / (height + 1));
}

// The original's CDemonLight::beginScene stretched the transform itself.
void CDemonRenderer::scaleTransformY(int scale) {
    common::CMatrix3x3i transform = matrix_.getTransformMatrix();
    for (common::CVector3i &row : transform.m) {
        row.y = common::fixedMultiply(scale, row.y);
    }
    matrix_.setTransformMatrix(transform);
}

} // namespace nocturne::engine
