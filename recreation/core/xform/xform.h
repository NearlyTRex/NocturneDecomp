#pragma once

#include "common/fwd.h"
#include "common/math/matrix3x4f.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "platform/fwd.h"

#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::core {

[[nodiscard]] common::CVector3f transformVector3x4(const common::CVector3f &input_vector,
                                                   const common::CMatrix3x4f &matrix);
// As transformVector3x4, summed at the x87's precision.
void transformVector3x4InPlace(common::CVector3f &input_output_vector,
                               const common::CMatrix3x4f &matrix);
// Turned by the rotation alone; the translation plays no part.
[[nodiscard]] common::CVector3f transformVector3x3(const common::CMatrix3x4f &matrix,
                                                   const common::CVector3f &input_vector);
// The second after the first: a point taken through the result is taken through a, then b.
[[nodiscard]] common::CMatrix3x4f multiplyMatrix3x4(const common::CMatrix3x4f &matrix_a,
                                                    const common::CMatrix3x4f &matrix_b);
void multiplyMatrix3x4InPlace(common::CMatrix3x4f &matrix_a, const common::CMatrix3x4f &matrix_b);
void setIdentityMatrix3x4(common::CMatrix3x4f &matrix);
void setRotationScaleIdentity(common::CMatrix3x4f *matrix);
// Each row of the rotation made unit length; a zero row is left as it is.
void normalizeMatrix(common::CMatrix3x4f &matrix);
void clearTranslation(common::CMatrix3x4f &matrix);
// Into the frame at the position turned by the angles about x, y and z: the rotation's transpose,
// then the position taken back through it.
[[nodiscard]] common::CMatrix3x4f
buildMatrixFromEulerAndPosition(const common::CVector3f &position,
                                const common::CVector3f &euler_angles);
// Out of the frame: the turn by the angles about x, y and z, then the move to the position.
[[nodiscard]] common::CMatrix3x4f
buildMatrixFromEulerAndPositionDirect(const common::CVector3f &position,
                                      const common::CVector3f &euler_angles);
// Angles in radians about x, y and z, read from the rotation with each row's scale taken out.
[[nodiscard]] common::CVector3f matrixToEulerAngles(const common::CMatrix3x4f &matrix_in);
// As matrixToEulerAngles, read from the rotation's transpose: the angles
// buildMatrixFromEulerAndPosition built it from.
[[nodiscard]] common::CVector3f matrixToEulerAnglesZYX(const common::CMatrix3x4f &matrix_in);
// Where the matrix moves the origin to.
[[nodiscard]] common::CVector3f getTranslation(const common::CMatrix3x4f &matrix);
// Where the inverse moves the origin to.
[[nodiscard]] common::CVector3f invertAndGetTranslation(const common::CMatrix3x4f &matrix_in);
// Of the rotation; the translation plays no part.
[[nodiscard]] double determinant(const common::CMatrix3x4f &matrix);
// Fatal for a rotation whose determinant is zero.
[[nodiscard]] common::CMatrix3x4f inverse(const common::CMatrix3x4f &matrix_in);
void inverseInPlace(common::CMatrix3x4f &matrix);
// How far the rotation's rows are from square to one another: the sum of the squared cosines
// between each pair. A zero row counts as square to the others.
[[nodiscard]] float computeOrthogonalityError(const common::CMatrix3x4f &matrix);
// The rotation's rows pulled square to one another over ten rounds, the first then remade from the
// other two. They come out unit length, or at their old lengths when preserve_scale is set.
void orthonormalizeMatrix3x4(common::CMatrix3x4f &matrix, bool preserve_scale);
// Whether the rotation mirrors.
[[nodiscard]] bool hasNegativeDeterminant(const common::CMatrix3x4f &matrix);
// Each with no translation.
[[nodiscard]] common::CMatrix3x4f buildRotationX(float angle_radians);
[[nodiscard]] common::CMatrix3x4f buildRotationY(float angle_radians);
[[nodiscard]] common::CMatrix3x4f buildRotationZ(float angle_radians);
[[nodiscard]] common::CMatrix3x4f buildTranslationMatrix(const common::CVector3f &translation);
[[nodiscard]] common::CMatrix3x4f buildUniformScaleMatrix(float scale_factor);
[[nodiscard]] common::CMatrix3x4f buildScaleMatrix(const common::CVector3f &scale_vector);
// Each mirrors in the plane square to its axis at the offset along it.
[[nodiscard]] common::CMatrix3x4f buildXFlipMatrix(float x_offset);
[[nodiscard]] common::CMatrix3x4f buildYFlipMatrix(float y_offset);
[[nodiscard]] common::CMatrix3x4f buildZFlipMatrix(float z_offset);
// Mirrors in the plane square to the axis, the distance over the axis's length from the origin.
[[nodiscard]] common::CMatrix3x4f buildMirrorTransform(const common::CVector3f &axis_vector,
                                                       float distance);
// The first at t of 0 or less, the second at 1 or more or a NaN t. Between, the rotations are
// blended along the shorter arc and the translations along the line.
[[nodiscard]] common::CMatrix3x4f lerpMatrix3x4(const common::CMatrix3x4f &matrix_a,
                                                const common::CMatrix3x4f &matrix_b, float t);
// The turn of a rotation without scale.
[[nodiscard]] common::CQuaternion4f matrixToQuaternion(const common::CMatrix3x4f &matrix_in);
// Writes the rotation and leaves the translation as it was. The quaternion need not be unit.
void quaternionToMatrix3x3(common::CMatrix3x4f &matrix_out, const common::CQuaternion4f &quat_in);
[[nodiscard]] common::CMatrix3x4f quaternionToMatrix3x4(const common::CQuaternion4f &quat_in);
// The opposite turn: w negated.
[[nodiscard]] common::CQuaternion4f negateFirstComponent(const common::CQuaternion4f &vector_in);
void setIdentityQuaternion(common::CQuaternion4f &quaternion);
// Hamilton's product of the second and the first, in that order.
[[nodiscard]] common::CQuaternion4f multiplyQuaternion(const common::CQuaternion4f &quat1_in,
                                                       const common::CQuaternion4f &quat2_in);
void multiplyQuaternionInPlace(common::CQuaternion4f &quat1_inout,
                               const common::CQuaternion4f &quat2_in);

struct SAxisAngle {
    float angle = 0.0F;
    common::CVector3f axis;
};

// The turn of a unit quaternion, in radians about its axis. A w of 1 or more turns by nothing about
// no axis; one of -1 or less, or a NaN, by a whole turn.
[[nodiscard]] SAxisAngle quaternionToAxisAngle(const common::CQuaternion4f &quat_in);
// The first at t of 0 or less, the second at 1 or more, along the shorter arc between.
[[nodiscard]] common::CQuaternion4f slerpQuaternion(const common::CQuaternion4f &quat1_in,
                                                    const common::CQuaternion4f &quat2_in, float t);
[[nodiscard]] common::CQuaternion4f quaternionFromAngleX(float angle_radians);
[[nodiscard]] common::CQuaternion4f quaternionFromAngleY(float angle_radians);
[[nodiscard]] common::CQuaternion4f quaternionFromAngleZ(float angle_radians);
// The axis is taken as unit length.
[[nodiscard]] common::CQuaternion4f quaternionFromAxisAngle(float angle_radians,
                                                            const common::CVector3f &axis);
// Angles in radians about x, y and z, as matrixToEulerAngles reads them from the turn.
[[nodiscard]] common::CVector3f quaternionToEulerAngles(const common::CQuaternion4f &quat_in);
// As matrixToEulerAnglesZYX reads them from the turn.
[[nodiscard]] common::CVector3f quaternionToEulerAnglesZYX(const common::CQuaternion4f &quat_in);
// The turn buildMatrixFromEulerAndPositionDirect builds from the angles.
[[nodiscard]] common::CQuaternion4f eulerToQuaternion(const common::CVector3f &euler_angles);
// The turn buildMatrixFromEulerAndPosition builds from the angles: the opposite one.
[[nodiscard]] common::CQuaternion4f
eulerToQuaternionIndirect(const common::CVector3f &euler_angles);
// Each writes the vertex where the edge from vertex_a, inside, to vertex_b, past the plane, meets
// it, and carries red along when the flags ask for smooth shading. Fields it does not carry keep
// what vertex_out held. Right clips at x equal to the depth, left at minus it, top at y equal to
// it, bottom at minus it.
void clipInterpolateRightPlane(const platform::SRenderVertex &vertex_a,
                               const platform::SRenderVertex &vertex_b, std::uint32_t render_flags,
                               platform::SRenderVertex &vertex_out);
void clipInterpolateLeftPlane(const platform::SRenderVertex &vertex_a,
                              const platform::SRenderVertex &vertex_b, std::uint32_t render_flags,
                              platform::SRenderVertex &vertex_out);
void clipInterpolateTopPlane(const platform::SRenderVertex &vertex_a,
                             const platform::SRenderVertex &vertex_b, std::uint32_t render_flags,
                             platform::SRenderVertex &vertex_out);
void clipInterpolateBottomPlane(const platform::SRenderVertex &vertex_a,
                                const platform::SRenderVertex &vertex_b, std::uint32_t render_flags,
                                platform::SRenderVertex &vertex_out);
// Each puts in output the polygon cut at its side of the view: right, left, top, then bottom.
void clipPolygonStage1(std::span<const platform::SRenderVertex> input, std::uint32_t render_flags,
                       std::vector<platform::SRenderVertex> &output);
void clipPolygonStage2(std::span<const platform::SRenderVertex> input, std::uint32_t render_flags,
                       std::vector<platform::SRenderVertex> &output);
void clipPolygonStage3(std::span<const platform::SRenderVertex> input, std::uint32_t render_flags,
                       std::vector<platform::SRenderVertex> &output);
void clipPolygonStage4(std::span<const platform::SRenderVertex> input, std::uint32_t render_flags,
                       std::vector<platform::SRenderVertex> &output);
// A point at no depth goes to the centre one step out. Otherwise x is pulled onto the view, and y
// too when x was already on it.
void clampClippedVertices(std::span<platform::SRenderVertex> vertices);
// The polygon through the indexed vertices, clipped to the four sides of the view into clipped.
// One with no vertex outside the view is copied whole. Otherwise fewer than three left after a
// side gives none, and what is left has its points pulled onto the view.
void transformAndClipGeometry(std::span<const platform::SRenderVertex> vertices,
                              std::span<const int> vertex_indices, std::uint32_t render_flags,
                              std::vector<platform::SRenderVertex> &clipped);

} // namespace nocturne::core
