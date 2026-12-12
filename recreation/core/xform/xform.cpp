#include "core/xform/xform.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/matrix3x3f.h"
#include "core/vecdir/vecdir.h"

#include <array>
#include <cmath>
#include <cstddef>

namespace nocturne::core {
namespace {

using common::CExtendedFloat;
using Row3d = std::array<double, 3>;

// Beyond this the two rotations are too close for the arc to be measured, and the blend is linear.
constexpr double kNearlyParallel = 0.99999;
// orthonormalizeMatrix3x4 keeps this much of each row every round and adds the cross of the others.
constexpr double kKeptShare = 0.5;
constexpr int kSquaringRounds = 10;
constexpr double kHalf = 0.5;
// What quaternionToAxisAngle gives for a w of -1 or less.
constexpr float kFullTurn = 6.2831855F;
constexpr std::size_t kTranslation = 3;

double widen(float value) {
    return static_cast<double>(value);
}

CExtendedFloat extend(float value) {
    return CExtendedFloat(widen(value));
}

// Rows with no translation.
common::CMatrix3x4f fromRows(const std::array<float, 3> &row0, const std::array<float, 3> &row1,
                             const std::array<float, 3> &row2) {
    common::CMatrix3x4f out;
    out.m[0] = {row0[0], row0[1], row0[2], 0.0F};
    out.m[1] = {row1[0], row1[1], row1[2], 0.0F};
    out.m[2] = {row2[0], row2[1], row2[2], 0.0F};
    return out;
}

double squaredLength(const std::array<float, 4> &row) {
    return ((widen(row[2]) * row[2]) + (widen(row[1]) * row[1])) + (widen(row[0]) * row[0]);
}

// A row's length, summed and rooted at the x87's precision and stored as a double; a zero one
// counts as 1, a NaN stays.
double lengthOrOne(const std::array<float, 4> &row) {
    const auto square = [](float value) { return extend(value) * extend(value); };
    const double length = ((square(row[0]) + square(row[1])) + square(row[2])).sqrt().toDouble();
    return length <= 0.0 ? 1.0 : length;
}

CExtendedFloat reciprocal(double length) {
    return CExtendedFloat(1.0) / CExtendedFloat(length);
}

// The reciprocal as the original holds it on a stack slot.
CExtendedFloat storedReciprocal(double length) {
    return CExtendedFloat(reciprocal(length).toDouble());
}

// Each product stored as a double.
Row3d unitRow(const std::array<float, 4> &row, const CExtendedFloat &inverse_length) {
    const auto unit = [&inverse_length](float value) {
        return (extend(value) * inverse_length).toDouble();
    };
    return {unit(row[0]), unit(row[1]), unit(row[2])};
}

CExtendedFloat dot(const Row3d &u, const Row3d &v) {
    const auto x = [](double value) { return CExtendedFloat(value); };
    return ((x(u[0]) * x(v[0])) + (x(u[1]) * x(v[1]))) + (x(u[2]) * x(v[2]));
}

// Each row of the rotation over its length, a zero row left as it is.
common::Rows3x3d unitRows(const common::CMatrix3x4f &matrix) {
    common::Rows3x3d rows;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const std::array<float, 4> &row = matrix.m[i];
        const double length = std::sqrt(squaredLength(row));
        const double scale = length > 0.0 ? 1.0 / length : length;
        rows[i] = {row[0] * scale, row[1] * scale, row[2] * scale};
    }
    return rows;
}

Row3d cross(const Row3d &u, const Row3d &v) {
    return {(u[1] * v[2]) - (u[2] * v[1]), (u[2] * v[0]) - (u[0] * v[2]),
            (u[0] * v[1]) - (u[1] * v[0])};
}

Row3d normalised(const Row3d &v) {
    const double inverse_length = 1.0 / std::sqrt(((v[2] * v[2]) + (v[1] * v[1])) + (v[0] * v[0]));
    return {v[0] * inverse_length, v[1] * inverse_length, v[2] * inverse_length};
}

// Half of the row and the cross of the other two, made unit length.
Row3d squaredRow(const Row3d &row, const Row3d &next, const Row3d &after) {
    const Row3d turn = cross(next, after);
    return normalised({(row[0] * kKeptShare) + turn[0], (row[1] * kKeptShare) + turn[1],
                       (row[2] * kKeptShare) + turn[2]});
}

std::array<float, 4> narrowRow(const Row3d &row, double scale, float translation) {
    return {static_cast<float>(row[0] * scale), static_cast<float>(row[1] * scale),
            static_cast<float>(row[2] * scale), translation};
}

common::CQuaternion4f fromAngle(float angle_radians, std::size_t axis) {
    const double half = widen(angle_radians) * kHalf;
    std::array<float, 3> vector{};
    vector.at(axis) = static_cast<float>(std::sin(half));
    return {
        .w = static_cast<float>(std::cos(half)), .x = vector[0], .y = vector[1], .z = vector[2]};
}

} // namespace

// nocedit 0x005f4dc0
// bw1 0x005b5080
// bw2 0x00591530
// bw3 0x00583260
common::CVector3f transformVector3x4(const common::CVector3f &input_vector,
                                     const common::CMatrix3x4f &matrix) {
    const auto row = [&input_vector](const std::array<float, 4> &m) {
        return static_cast<float>(
            (((widen(input_vector.y) * m[1]) + (widen(input_vector.x) * m[0])) +
             (widen(input_vector.z) * m[2])) +
            m[3]);
    };
    return {.x = row(matrix.m[0]), .y = row(matrix.m[1]), .z = row(matrix.m[2])};
}

// nocedit 0x005f4e20
void transformVector3x4InPlace(common::CVector3f &input_output_vector,
                               const common::CMatrix3x4f &matrix) {
    const common::CVector3f &v = input_output_vector;
    const auto row = [&v](const std::array<float, 4> &m) {
        return ((((extend(v.y) * extend(m[1])) + (extend(v.x) * extend(m[0]))) +
                 (extend(v.z) * extend(m[2]))) +
                extend(m[3]))
            .toFloat();
    };
    input_output_vector = {.x = row(matrix.m[0]), .y = row(matrix.m[1]), .z = row(matrix.m[2])};
}

// nocedit 0x005f4eb0
common::CVector3f transformVector3x3(const common::CMatrix3x4f &matrix,
                                     const common::CVector3f &input_vector) {
    const common::CVector3f &v = input_vector;
    const auto row = [&v](const std::array<float, 4> &m) {
        return (((extend(v.y) * extend(m[1])) + (extend(v.x) * extend(m[0]))) +
                (extend(v.z) * extend(m[2])))
            .toFloat();
    };
    return {.x = row(matrix.m[0]), .y = row(matrix.m[1]), .z = row(matrix.m[2])};
}

// nocedit 0x005f4f10
common::CMatrix3x4f multiplyMatrix3x4(const common::CMatrix3x4f &matrix_a,
                                      const common::CMatrix3x4f &matrix_b) {
    common::CMatrix3x4f out;
    for (std::size_t r = 0; r < out.m.size(); ++r) {
        const std::array<float, 4> &b = matrix_b.m[r];
        for (std::size_t c = 0; c < 4; ++c) {
            const double sum =
                ((widen(b[2]) * matrix_a.m[2][c]) + (widen(b[0]) * matrix_a.m[0][c])) +
                (widen(b[1]) * matrix_a.m[1][c]);
            out.m[r][c] = static_cast<float>(c == 3 ? sum + b[3] : sum);
        }
    }
    return out;
}

// nocedit 0x005f50c0
void multiplyMatrix3x4InPlace(common::CMatrix3x4f &matrix_a, const common::CMatrix3x4f &matrix_b) {
    matrix_a = multiplyMatrix3x4(matrix_a, matrix_b);
}

// nocedit 0x005f5100
void setIdentityMatrix3x4(common::CMatrix3x4f &matrix) {
    matrix = fromRows({1.0F, 0.0F, 0.0F}, {0.0F, 1.0F, 0.0F}, {0.0F, 0.0F, 1.0F});
}

// The Blair Witch games square and sum each row in float.
// nocedit 0x005f51e0
// bw1 0x005b54d0
// bw2 0x00591980
// bw3 0x005836b0
void normalizeMatrix(common::CMatrix3x4f &matrix) {
    for (std::array<float, 4> &row : matrix.m) {
        const double length_squared = squaredLength(row);
        if (length_squared > 0.0 && length_squared != 1.0) {
            const double scale = 1.0 / std::sqrt(length_squared);
            for (std::size_t column = 0; column < kTranslation; ++column) {
                row.at(column) = static_cast<float>(row.at(column) * scale);
            }
        }
    }
}

// nocedit 0x005f5390
// bw1 0x005b5620
// bw2 0x00591ad0
// bw3 0x00583800
common::CMatrix3x4f buildMatrixFromEulerAndPosition(const common::CVector3f &position,
                                                    const common::CVector3f &euler_angles) {
    const double sx = std::sin(widen(euler_angles.x));
    const double cx = std::cos(widen(euler_angles.x));
    const double sz = std::sin(widen(euler_angles.z));
    const double cz = std::cos(widen(euler_angles.z));
    const double sy = std::sin(widen(euler_angles.y));
    const double cy = std::cos(widen(euler_angles.y));
    common::CMatrix3x4f out;
    out.m[0] = {static_cast<float>((cy * cz) + (sy * sx * sz)), static_cast<float>(sz * cx),
                static_cast<float>((-sy * cz) + (cy * sx * sz)), 0.0F};
    out.m[1] = {static_cast<float>((-cy * sz) + (sy * sx * cz)), static_cast<float>(cz * cx),
                static_cast<float>((sz * sy) + (cy * sx * cz)), 0.0F};
    out.m[2] = {static_cast<float>(sy * cx), static_cast<float>(-sx), static_cast<float>(cy * cx),
                0.0F};
    for (std::array<float, 4> &row : out.m) {
        row[3] =
            static_cast<float>(-(((widen(position.z) * row[2]) + (widen(position.x) * row[0])) +
                                 (widen(position.y) * row[1])));
    }
    return out;
}

// The Blair Witch games round each sine and product to float.
// nocedit 0x005f54c0
// bw1 0x005b5760
// bw2 0x00591c10
// bw3 0x00583940
common::CMatrix3x4f buildMatrixFromEulerAndPositionDirect(const common::CVector3f &position,
                                                          const common::CVector3f &euler_angles) {
    const double sx = std::sin(widen(euler_angles.x));
    const double cx = std::cos(widen(euler_angles.x));
    const double sz = std::sin(widen(euler_angles.z));
    const double cz = std::cos(widen(euler_angles.z));
    const double sy = std::sin(widen(euler_angles.y));
    const double cy = std::cos(widen(euler_angles.y));
    common::CMatrix3x4f out;
    out.m[0] = {static_cast<float>((cy * cz) + (sy * sx * sz)),
                static_cast<float>((-cy * sz) + (sy * sx * cz)), static_cast<float>(sy * cx),
                position.x};
    out.m[1] = {static_cast<float>(sz * cx), static_cast<float>(cz * cx), static_cast<float>(-sx),
                position.y};
    out.m[2] = {static_cast<float>((-sy * cz) + (cy * sx * sz)),
                static_cast<float>((sz * sy) + (cy * sx * cz)), static_cast<float>(cy * cx),
                position.z};
    return out;
}

// nocedit 0x005f61c0
double determinant(const common::CMatrix3x4f &matrix) {
    const auto &m = matrix.m;
    return (((widen(m[1][0]) * m[2][1]) - (widen(m[1][1]) * m[2][0])) * m[0][2]) +
           ((((widen(m[1][1]) * m[2][2]) - (widen(m[1][2]) * m[2][1])) * m[0][0]) -
            (((widen(m[1][0]) * m[2][2]) - (widen(m[1][2]) * m[2][0])) * m[0][1]));
}

// nocedit 0x005f6210
// bw1 0x005b6380
// bw2 0x00592830
// bw3 0x00584560
common::CMatrix3x4f inverse(const common::CMatrix3x4f &matrix_in) {
    const double det = determinant(matrix_in);
    if (det == 0.0) {
        common::displayErrorAndQuit("inverse() - Singular matrix");
    }
    const double scale = 1.0 / det;
    const auto &m = matrix_in.m;
    const auto cofactor = [scale](float a, float b, float c, float d, bool negate) {
        const double minor = (widen(a) * b) - (widen(c) * d);
        return static_cast<float>((negate ? -minor : minor) * scale);
    };
    common::CMatrix3x4f out;
    out.m[0] = {cofactor(m[1][1], m[2][2], m[1][2], m[2][1], false),
                cofactor(m[0][1], m[2][2], m[0][2], m[2][1], true),
                cofactor(m[0][1], m[1][2], m[0][2], m[1][1], false), 0.0F};
    out.m[1] = {cofactor(m[1][0], m[2][2], m[1][2], m[2][0], true),
                cofactor(m[0][0], m[2][2], m[0][2], m[2][0], false),
                cofactor(m[0][0], m[1][2], m[0][2], m[1][0], true), 0.0F};
    out.m[2] = {cofactor(m[1][0], m[2][1], m[1][1], m[2][0], false),
                cofactor(m[0][0], m[2][1], m[0][1], m[2][0], true),
                cofactor(m[0][0], m[1][1], m[0][1], m[1][0], false), 0.0F};
    // Each row takes z's term, then its own column's before the other's; the first row's own is 0.
    const auto translate = [&m](const std::array<float, 4> &row, std::size_t own,
                                std::size_t other) {
        return static_cast<float>(-(((widen(m[2][3]) * row[2]) + (widen(m[own][3]) * row[own])) +
                                    (widen(m[other][3]) * row[other])));
    };
    out.m[0][3] = translate(out.m[0], 0, 1);
    out.m[1][3] = translate(out.m[1], 1, 0);
    out.m[2][3] = translate(out.m[2], 1, 0);
    return out;
}

// The translation is left as it is.
// nocedit 0x005f5190
void setRotationScaleIdentity(common::CMatrix3x4f *matrix) {
    for (std::size_t row = 0; row < matrix->m.size(); ++row) {
        for (std::size_t column = 0; column < matrix->m.size(); ++column) {
            matrix->m.at(row).at(column) = row == column ? 1.0F : 0.0F;
        }
    }
}

// nocedit 0x005f5370
void clearTranslation(common::CMatrix3x4f &matrix) {
    for (std::array<float, 4> &row : matrix.m) {
        row[3] = 0.0F;
    }
}

// CMatrix3x3f's reading of the rotation once each row is unit length; a zero row is left as it is.
// The original also wraps the x angle past -pi, which asin never reaches.
// nocedit 0x005f5690
common::CVector3f matrixToEulerAngles(const common::CMatrix3x4f &matrix_in) {
    return common::eulerAnglesFromRows(unitRows(matrix_in));
}

// The original also wraps the x angle past -pi, which asin never reaches.
// nocedit 0x005f5bd0
common::CVector3f matrixToEulerAnglesZYX(const common::CMatrix3x4f &matrix_in) {
    const common::Rows3x3d rows = unitRows(matrix_in);
    common::Rows3x3d columns;
    for (std::size_t i = 0; i < columns.size(); ++i) {
        for (std::size_t j = 0; j < columns.size(); ++j) {
            columns.at(i).at(j) = rows.at(j).at(i);
        }
    }
    return common::eulerAnglesFromRows(columns);
}

// nocedit 0x005f6110
// bw1 0x005b6270
// bw2 0x00592720
// bw3 0x00584450
common::CVector3f getTranslation(const common::CMatrix3x4f &matrix) {
    return {.x = matrix.m[0][kTranslation],
            .y = matrix.m[1][kTranslation],
            .z = matrix.m[2][kTranslation]};
}

// nocedit 0x005f6140
// bw1 0x005b62b0
// bw2 0x00592760
// bw3 0x00584490
common::CVector3f invertAndGetTranslation(const common::CMatrix3x4f &matrix_in) {
    return getTranslation(inverse(matrix_in));
}

// nocedit 0x005f6190
void inverseInPlace(common::CMatrix3x4f &matrix) {
    matrix = inverse(matrix);
}

// nocedit 0x005f6460
float computeOrthogonalityError(const common::CMatrix3x4f &matrix) {
    const auto &m = matrix.m;
    // The first row's reciprocal stays on the x87's stack; the others' are stored first.
    const Row3d row0 = unitRow(m[0], reciprocal(lengthOrOne(m[0])));
    const Row3d row1 = unitRow(m[1], storedReciprocal(lengthOrOne(m[1])));
    const Row3d row2 = unitRow(m[2], storedReciprocal(lengthOrOne(m[2])));
    const CExtendedFloat cosine01 = dot(row0, row1);
    const CExtendedFloat cosine02 = dot(row0, row2);
    const CExtendedFloat cosine12 = dot(row1, row2);
    return (((cosine01 * cosine01) + (cosine02 * cosine02)) + (cosine12 * cosine12)).toFloat();
}

// nocedit 0x005f6690
void orthonormalizeMatrix3x4(common::CMatrix3x4f &matrix, bool preserve_scale) {
    auto &m = matrix.m;
    const std::array<double, 3> lengths = {lengthOrOne(m[0]), lengthOrOne(m[1]), lengthOrOne(m[2])};
    Row3d row0 = unitRow(m[0], reciprocal(lengths[0]));
    Row3d row1 = unitRow(m[1], reciprocal(lengths[1]));
    Row3d row2 = unitRow(m[2], reciprocal(lengths[2]));
    for (int round = 0; round < kSquaringRounds; ++round) {
        const Row3d next0 = squaredRow(row0, row1, row2);
        const Row3d next1 = squaredRow(row1, row2, row0);
        row2 = squaredRow(row2, row0, row1);
        row0 = next0;
        row1 = next1;
    }
    row0 = cross(row1, row2);
    const std::array<double, 3> scales =
        preserve_scale ? lengths : std::array<double, 3>{1.0, 1.0, 1.0};
    m[0] = narrowRow(row0, scales[0], m[0][kTranslation]);
    m[1] = narrowRow(row1, scales[1], m[1][kTranslation]);
    m[2] = narrowRow(row2, scales[2], m[2][kTranslation]);
}

// nocedit 0x005f6be0
bool hasNegativeDeterminant(const common::CMatrix3x4f &matrix) {
    const auto &m = matrix.m;
    const auto x = [](float value) { return extend(value); };
    const CExtendedFloat det =
        ((x(m[0][0]) * ((x(m[1][1]) * x(m[2][2])) - (x(m[1][2]) * x(m[2][1])))) +
         (x(m[0][1]) * ((x(m[1][2]) * x(m[2][0])) - (x(m[1][0]) * x(m[2][2]))))) +
        (x(m[0][2]) * ((x(m[1][0]) * x(m[2][1])) - (x(m[2][0]) * x(m[1][1]))));
    return det < CExtendedFloat(0.0);
}

// nocedit 0x005f6c40
common::CMatrix3x4f buildRotationX(float angle_radians) {
    const auto sine = static_cast<float>(std::sin(widen(angle_radians)));
    const auto cosine = static_cast<float>(std::cos(widen(angle_radians)));
    return fromRows({1.0F, 0.0F, 0.0F}, {0.0F, cosine, -sine}, {0.0F, sine, cosine});
}

// nocedit 0x005f6cc0
common::CMatrix3x4f buildRotationY(float angle_radians) {
    const auto sine = static_cast<float>(std::sin(widen(angle_radians)));
    const auto cosine = static_cast<float>(std::cos(widen(angle_radians)));
    return fromRows({cosine, 0.0F, sine}, {0.0F, 1.0F, 0.0F}, {-sine, 0.0F, cosine});
}

// nocedit 0x005f6d40
common::CMatrix3x4f buildRotationZ(float angle_radians) {
    const auto sine = static_cast<float>(std::sin(widen(angle_radians)));
    const auto cosine = static_cast<float>(std::cos(widen(angle_radians)));
    return fromRows({cosine, -sine, 0.0F}, {sine, cosine, 0.0F}, {0.0F, 0.0F, 1.0F});
}

// nocedit 0x005f6dc0
common::CMatrix3x4f buildTranslationMatrix(const common::CVector3f &translation) {
    common::CMatrix3x4f out;
    setIdentityMatrix3x4(out);
    out.m[0][kTranslation] = translation.x;
    out.m[1][kTranslation] = translation.y;
    out.m[2][kTranslation] = translation.z;
    return out;
}

// nocedit 0x005f6e20
common::CMatrix3x4f buildUniformScaleMatrix(float scale_factor) {
    return buildScaleMatrix({.x = scale_factor, .y = scale_factor, .z = scale_factor});
}

// nocedit 0x005f6e80
common::CMatrix3x4f buildScaleMatrix(const common::CVector3f &scale_vector) {
    return fromRows({scale_vector.x, 0.0F, 0.0F}, {0.0F, scale_vector.y, 0.0F},
                    {0.0F, 0.0F, scale_vector.z});
}

// nocedit 0x005f6ee0
common::CMatrix3x4f buildXFlipMatrix(float x_offset) {
    common::CMatrix3x4f out = fromRows({-1.0F, 0.0F, 0.0F}, {0.0F, 1.0F, 0.0F}, {0.0F, 0.0F, 1.0F});
    out.m[0][kTranslation] = x_offset * 2.0F;
    return out;
}

// nocedit 0x005f6f40
common::CMatrix3x4f buildYFlipMatrix(float y_offset) {
    common::CMatrix3x4f out = fromRows({1.0F, 0.0F, 0.0F}, {0.0F, -1.0F, 0.0F}, {0.0F, 0.0F, 1.0F});
    out.m[1][kTranslation] = y_offset * 2.0F;
    return out;
}

// nocedit 0x005f6fa0
common::CMatrix3x4f buildZFlipMatrix(float z_offset) {
    common::CMatrix3x4f out = fromRows({1.0F, 0.0F, 0.0F}, {0.0F, 1.0F, 0.0F}, {0.0F, 0.0F, -1.0F});
    out.m[2][kTranslation] = z_offset * 2.0F;
    return out;
}

// Into the frame whose z runs along the axis, mirrored in its z, and back out.
// nocedit 0x005f7000
common::CMatrix3x4f buildMirrorTransform(const common::CVector3f &axis_vector, float distance) {
    const common::CVector3f &a = axis_vector;
    const auto scale = static_cast<float>(
        distance / (((widen(a.z) * a.z) + (widen(a.x) * a.x)) + (widen(a.y) * a.y)));
    const common::CVector3f point = {.x = a.x * scale, .y = a.y * scale, .z = a.z * scale};
    const common::CMatrix3x4f into_frame =
        buildMatrixFromEulerAndPosition(point, convertDirectionVectorToEulerAngles(axis_vector));
    return multiplyMatrix3x4(multiplyMatrix3x4(into_frame, buildZFlipMatrix(0.0F)),
                             inverse(into_frame));
}

// The Blair Witch games compare t's bits with 1's, which tells only a negative NaN apart.
// nocedit 0x005f7140
// bw1 0x005b72c0
// bw2 0x00593770
// bw3 0x005854a0
common::CMatrix3x4f lerpMatrix3x4(const common::CMatrix3x4f &matrix_a,
                                  const common::CMatrix3x4f &matrix_b, float t) {
    if (t <= 0.0F) {
        return matrix_a;
    }
    if (!(t < 1.0F)) {
        return matrix_b;
    }
    common::CMatrix3x4f out;
    quaternionToMatrix3x3(
        out, slerpQuaternion(matrixToQuaternion(matrix_a), matrixToQuaternion(matrix_b), t));
    const double rest = 1.0 - t;
    for (std::size_t row = 0; row < out.m.size(); ++row) {
        out.m.at(row)[kTranslation] =
            static_cast<float>((widen(matrix_b.m.at(row)[kTranslation]) * t) +
                               (widen(matrix_a.m.at(row)[kTranslation]) * rest));
    }
    return out;
}

// A NaN trace takes the first branch, as the original's unordered compare does. The Blair Witch
// games store the trace as a float.
// nocedit 0x005f7420
// bw1 0x005b75a0
// bw2 0x00593a50
// bw3 0x00585780
common::CQuaternion4f matrixToQuaternion(const common::CMatrix3x4f &matrix_in) {
    const auto &m = matrix_in.m;
    const double first_two = widen(m[0][0]) + m[1][1];
    const double trace = first_two + m[2][2];
    const auto scaled = [](double value, double scale) {
        return static_cast<float>(value * scale);
    };
    if (!(trace <= 0.0)) {
        const double root = std::sqrt(trace + 1.0);
        const double scale = kHalf / root;
        return {.w = static_cast<float>(root * kHalf),
                .x = scaled(widen(m[2][1]) - m[1][2], scale),
                .y = scaled(widen(m[0][2]) - m[2][0], scale),
                .z = scaled(widen(m[1][0]) - m[0][1], scale)};
    }
    if (m[0][0] > m[1][1] && m[0][0] > m[2][2]) {
        const double root = std::sqrt((m[0][0] - (widen(m[1][1]) + m[2][2])) + 1.0);
        const double scale = kHalf / root;
        return {.w = scaled(widen(m[2][1]) - m[1][2], scale),
                .x = static_cast<float>(root * kHalf),
                .y = scaled(widen(m[1][0]) + m[0][1], scale),
                .z = scaled(widen(m[2][0]) + m[0][2], scale)};
    }
    if (!(m[0][0] > m[1][1]) && m[2][2] < m[1][1]) {
        const double root = std::sqrt((m[1][1] - (widen(m[2][2]) + m[0][0])) + 1.0);
        const double scale = kHalf / root;
        return {.w = scaled(widen(m[0][2]) - m[2][0], scale),
                .x = scaled(widen(m[0][1]) + m[1][0], scale),
                .y = static_cast<float>(root * kHalf),
                .z = scaled(widen(m[2][1]) + m[1][2], scale)};
    }
    const double root = std::sqrt((m[2][2] - widen(static_cast<float>(first_two))) + 1.0);
    const double scale = kHalf / root;
    return {.w = scaled(widen(m[1][0]) - m[0][1], scale),
            .x = scaled(widen(m[0][2]) + m[2][0], scale),
            .y = scaled(widen(m[1][2]) + m[2][1], scale),
            .z = static_cast<float>(root * kHalf)};
}

// nocedit 0x005f7280
// bw1 0x005b7410
// bw2 0x005938c0
// bw3 0x005855f0
void quaternionToMatrix3x3(common::CMatrix3x4f &matrix_out, const common::CQuaternion4f &quat_in) {
    const double w = quat_in.w;
    const double x = quat_in.x;
    const double y = quat_in.y;
    const double z = quat_in.z;
    const double s = 2.0 / ((z * z) + (y * y) + (w * w) + (x * x));
    auto &m = matrix_out.m;
    m[0][0] = static_cast<float>(1.0 - ((y * y * s) + (z * z * s)));
    m[0][1] = static_cast<float>((x * y * s) - (w * z * s));
    m[0][2] = static_cast<float>((x * z * s) + (w * y * s));
    m[1][0] = static_cast<float>((x * y * s) + (w * z * s));
    m[1][1] = static_cast<float>(1.0 - ((x * x * s) + (z * z * s)));
    m[1][2] = static_cast<float>((y * z * s) - (w * x * s));
    m[2][0] = static_cast<float>((x * z * s) - (w * y * s));
    m[2][1] = static_cast<float>((y * z * s) + (w * x * s));
    m[2][2] = static_cast<float>(1.0 - ((x * x * s) + (y * y * s)));
}

// nocedit 0x005f73e0
common::CMatrix3x4f quaternionToMatrix3x4(const common::CQuaternion4f &quat_in) {
    common::CMatrix3x4f matrix;
    quaternionToMatrix3x3(matrix, quat_in);
    clearTranslation(matrix);
    return matrix;
}

// nocedit 0x005f75e0
// bw1 0x005b7750
// bw2 0x00593c00
// bw3 0x00585930
common::CQuaternion4f negateFirstComponent(const common::CQuaternion4f &vector_in) {
    return {.w = -vector_in.w, .x = vector_in.x, .y = vector_in.y, .z = vector_in.z};
}

// nocedit 0x005f7620
void setIdentityQuaternion(common::CQuaternion4f &quaternion) {
    quaternion = {.w = 1.0F};
}

// Each component's products summed at the x87's precision in the original's order, then stored.
// nocedit 0x005f7640
// bw1 0x005b77b0
// bw2 0x00593c60
// bw3 0x00585990
common::CQuaternion4f multiplyQuaternion(const common::CQuaternion4f &quat1_in,
                                         const common::CQuaternion4f &quat2_in) {
    const auto x = [](float value) { return common::CExtendedFloat(value); };
    const common::CQuaternion4f &a = quat1_in;
    const common::CQuaternion4f &b = quat2_in;
    return {
        .w = ((x(b.w) * x(a.w)) - (((x(b.x) * x(a.x)) + (x(b.y) * x(a.y))) + (x(b.z) * x(a.z))))
                 .toFloat(),
        .x = ((((x(b.w) * x(a.x)) + (x(a.w) * x(b.x))) + (x(b.y) * x(a.z))) - (x(b.z) * x(a.y)))
                 .toFloat(),
        .y = ((((x(b.w) * x(a.y)) + (x(a.w) * x(b.y))) + (x(b.z) * x(a.x))) - (x(b.x) * x(a.z)))
                 .toFloat(),
        .z = ((((x(b.w) * x(a.z)) + (x(a.w) * x(b.z))) + (x(b.x) * x(a.y))) - (x(b.y) * x(a.x)))
                 .toFloat(),
    };
}

// nocedit 0x005f7700
// bw2 0x00593d20
void multiplyQuaternionInPlace(common::CQuaternion4f &quat1_inout,
                               const common::CQuaternion4f &quat2_in) {
    quat1_inout = multiplyQuaternion(quat1_inout, quat2_in);
}

// A NaN 1 - w^2 takes the axis's division, as the original's unordered compare does.
// nocedit 0x005f7730
// bw1 0x005b78a0
// bw2 0x00593d50
// bw3 0x00585a80
SAxisAngle quaternionToAxisAngle(const common::CQuaternion4f &quat_in) {
    SAxisAngle result;
    const double w = quat_in.w;
    if (!(w > -1.0)) {
        result.angle = kFullTurn;
    } else if (w < 1.0) {
        result.angle = static_cast<float>(std::acos(w) * 2.0);
    }
    const double rest = 1.0 - (w * w);
    if (!(rest <= 0.0)) {
        const double inverse_length = 1.0 / std::sqrt(rest);
        result.axis = {.x = static_cast<float>(quat_in.x * inverse_length),
                       .y = static_cast<float>(quat_in.y * inverse_length),
                       .z = static_cast<float>(quat_in.z * inverse_length)};
    }
    return result;
}

// As the original's unordered compares do, a NaN t gives the second rotation and a NaN cosine
// takes the arc.
// nocedit 0x005f77e0
// bw1 0x005b7940
// bw2 0x00593df0
// bw3 0x00585b20
common::CQuaternion4f slerpQuaternion(const common::CQuaternion4f &quat1_in,
                                      const common::CQuaternion4f &quat2_in, float t) {
    if (t <= 0.0F) {
        return quat1_in;
    }
    if (!(t < 1.0F)) {
        return quat2_in;
    }
    common::CQuaternion4f target = quat2_in;
    double cosine = (((widen(quat1_in.x) * quat2_in.x) + (widen(quat1_in.y) * quat2_in.y)) +
                     (widen(quat1_in.z) * quat2_in.z)) +
                    (widen(quat1_in.w) * quat2_in.w);
    if (cosine < 0.0) {
        target = {.w = -target.w, .x = -target.x, .y = -target.y, .z = -target.z};
        cosine = -cosine;
    }
    double from_weight = 1.0 - t;
    double to_weight = t;
    if (!(cosine > kNearlyParallel)) {
        const double sine = std::sqrt(1.0 - (cosine * cosine));
        const double angle = std::atan2(sine, cosine);
        const double inverse_sine = 1.0 / sine;
        from_weight = std::sin((1.0 - t) * angle) * inverse_sine;
        to_weight = std::sin(t * angle) * inverse_sine;
    }
    const auto blend = [from_weight, to_weight](float a, float b) {
        return static_cast<float>((a * from_weight) + (b * to_weight));
    };
    return {.w = blend(quat1_in.w, target.w),
            .x = blend(quat1_in.x, target.x),
            .y = blend(quat1_in.y, target.y),
            .z = blend(quat1_in.z, target.z)};
}

// nocedit 0x005f79b0
// bw1 0x005b7af0
// bw2 0x00593fa0
// bw3 0x00585cd0
common::CQuaternion4f quaternionFromAngleX(float angle_radians) {
    return fromAngle(angle_radians, 0);
}

// nocedit 0x005f79f0
// bw1 0x005b7b30
// bw2 0x00593fe0
// bw3 0x00585d10
common::CQuaternion4f quaternionFromAngleY(float angle_radians) {
    return fromAngle(angle_radians, 1);
}

// nocedit 0x005f7a30
// bw1 0x005b7b70
// bw2 0x00594020
// bw3 0x00585d50
common::CQuaternion4f quaternionFromAngleZ(float angle_radians) {
    return fromAngle(angle_radians, 2);
}

// nocedit 0x005f7a70
// bw1 0x005b7bb0
// bw2 0x00594060
// bw3 0x00585d90
common::CQuaternion4f quaternionFromAxisAngle(float angle_radians, const common::CVector3f &axis) {
    const double half = widen(angle_radians) * kHalf;
    const double sine = std::sin(half);
    return {.w = static_cast<float>(std::cos(half)),
            .x = static_cast<float>(axis.x * sine),
            .y = static_cast<float>(axis.y * sine),
            .z = static_cast<float>(axis.z * sine)};
}

// nocedit 0x005f7ac0
common::CVector3f quaternionToEulerAngles(const common::CQuaternion4f &quat_in) {
    return matrixToEulerAngles(quaternionToMatrix3x4(quat_in));
}

// nocedit 0x005f7af0
common::CVector3f quaternionToEulerAnglesZYX(const common::CQuaternion4f &quat_in) {
    return matrixToEulerAnglesZYX(quaternionToMatrix3x4(quat_in));
}

// nocedit 0x005f7b20
common::CQuaternion4f eulerToQuaternion(const common::CVector3f &euler_angles) {
    return matrixToQuaternion(buildMatrixFromEulerAndPositionDirect({}, euler_angles));
}

// nocedit 0x005f7b70
common::CQuaternion4f eulerToQuaternionIndirect(const common::CVector3f &euler_angles) {
    return matrixToQuaternion(buildMatrixFromEulerAndPosition({}, euler_angles));
}

} // namespace nocturne::core
