#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/math/matrix3x3f.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/bodypart/bodypart.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/location.h"
#include "core/xform/xform.h"
#include "engine/keyframe/keyframe.h"
#include "platform/clipplane.h"
#include "platform/mrglprimitivequad.h"
#include "platform/mrgltexturebasic.h"
#include "platform/mrglvertex.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <numbers>
#include <span>
#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;
using common::CVector3f;
using common::CVector3i;

// A 24.8 unit in the world's.
constexpr float kFixed8Unit = 1.0F / 256.0F;
constexpr float kFixed16One = 65536.0F;
constexpr double kNormalLength = 65535.0;
// The turns tried about each axis, a twelfth of a whole one apart.
constexpr int kTurnsTried = 12;
constexpr double kTurnApart = std::numbers::pi / 6.0;
// How fast a part spins as it is thrown, at most, about its x and z and about its y.
constexpr float kMostTumble = std::numbers::pi_v<float>;
constexpr float kMostTwist = std::numbers::pi_v<float> * 3.0F;

struct SFixedBounds {
    CVector3i min{.x = std::numeric_limits<int>::max(),
                  .y = std::numeric_limits<int>::max(),
                  .z = std::numeric_limits<int>::max()};
    CVector3i max{.x = -std::numeric_limits<int>::max(),
                  .y = -std::numeric_limits<int>::max(),
                  .z = -std::numeric_limits<int>::max()};

    void expand(const CVector3i &point) {
        min = {.x = std::min(min.x, point.x),
               .y = std::min(min.y, point.y),
               .z = std::min(min.z, point.z)};
        max = {.x = std::max(max.x, point.x),
               .y = std::max(max.y, point.y),
               .z = std::max(max.z, point.z)};
    }
};

// A rotation's transpose in 16.16, which turns points into the frame its angles turn out of.
class CFixedTurn {
public:
    explicit CFixedTurn(const CVector3f &angles) {
        common::CMatrix3x3f matrix;
        matrix.buildRotationMatrix(angles);
        std::ranges::transform(matrix.m, rows_.begin(), [](const CVector3f &row) {
            return CVector3i{.x = common::truncateToInt(row.x * kFixed16One),
                             .y = common::truncateToInt(row.y * kFixed16One),
                             .z = common::truncateToInt(row.z * kFixed16One)};
        });
    }

    [[nodiscard]] CVector3i turn(const CVector3i &point) const {
        return {.x = sum(point, &CVector3i::x),
                .y = sum(point, &CVector3i::y),
                .z = sum(point, &CVector3i::z)};
    }

private:
    [[nodiscard]] int sum(const CVector3i &point, int CVector3i::*column) const {
        return common::wrappingAdd(
            common::wrappingAdd(common::fixedMultiply(rows_[0].*column, point.x),
                                common::fixedMultiply(rows_[1].*column, point.y)),
            common::fixedMultiply(rows_[2].*column, point.z));
    }

    std::array<CVector3i, 3> rows_{};
};

void moveBy(CVector3f &point, const CVector3f &offset) {
    point.x += offset.x;
    point.y += offset.y;
    point.z += offset.z;
}

CVector3f toWorldUnits(const CVector3i &fixed) {
    return {.x = static_cast<float>(fixed.x) * kFixed8Unit,
            .y = static_cast<float>(fixed.y) * kFixed8Unit,
            .z = static_cast<float>(fixed.z) * kFixed8Unit};
}

// To a length of 65535, chopped; one of no length is left at none.
CVector3i normalize(const CVector3i &sum) {
    const CExtendedFloat x(sum.x);
    const CExtendedFloat y(sum.y);
    const CExtendedFloat z(sum.z);
    const double length = ((z * z) + (y * y) + (x * x)).sqrt().toDouble();
    if (length <= 0.0) {
        return {};
    }
    const CExtendedFloat scale = CExtendedFloat(kNormalLength) / CExtendedFloat(length);
    return {.x = (x * scale).truncateToInt(),
            .y = (y * scale).truncateToInt(),
            .z = (z * scale).truncateToInt()};
}

} // namespace

int CBodyPart::addVertex(const CVector3i &vertex) {
    vertices_.push_back(vertex);
    return static_cast<int>(vertices_.size()) - 1;
}

void CBodyPart::addFace(const platform::SMRGLPrimitiveQuad &face, int texture_index) {
    faces_.push_back(face);
    face_textures_.push_back(texture_index);
}

// nocedit 0x0041af90
// nocturne 0x00417c90
// bw1 0x0041ac60
// bw2 0x004177e0
// bw3 0x00416890
int CBodyPart::addTexture(std::string_view texture_name) {
    const auto found =
        std::ranges::find_if(textures_, [texture_name](const platform::SMRGLTextureBasic &texture) {
            return common::equalsIgnoringAsciiCase(texture.texture_name, texture_name);
        });
    if (found != textures_.end()) {
        return static_cast<int>(found - textures_.begin());
    }
    if (textures_.size() >= kMaxTextures) {
        common::displayErrorAndQuit("Too many body part textures!");
    }
    textures_.push_back({.texture_name = std::string(texture_name)});
    return static_cast<int>(textures_.size()) - 1;
}

// nocedit 0x0041add0
// nocturne 0x00417ac0
// bw1 0x0041aaa0
// bw2 0x00417610
// bw3 0x004166d0
void CBodyPart::addAttachedModel(std::string_view model_name, const CVector3f &position_offset,
                                 const CVector3f &euler_angles) {
    if (attached_models_.size() >= kMaxAttachedModels) {
        return;
    }
    CKeyFramedModelInstance &model =
        attached_models_
            .emplace_back(position_offset, euler_angles,
                          CKeyFramedModelInstance(classes_.getKeyFramedModels()))
            .model;
    model.setModelName(model_name);
    model.preCache();
}

// The spin's x is drawn before its z, and its y last.
// nocedit 0x0041a050
// nocturne 0x00416d40
// bw1 0x00419b90
// bw2 0x00416700
// bw3 0x004157c0
void CBodyPart::finalizeGeometry() {
    if (destroyIfEmpty()) {
        return;
    }
    optimizeBoundingBoxRotation();
    centreGeometry();
    calculateNormals();
    setupPhysicsBox();
    CVector3f spin;
    spin.x = classes_.getRandomFloatFromRange(-kMostTumble, kMostTumble);
    spin.z = classes_.getRandomFloatFromRange(-kMostTumble, kMostTumble);
    spin.y = classes_.getRandomFloatFromRange(-kMostTwist, kMostTwist);
    physics_box_.setupVelocities(initial_velocity_, spin);
}

// Of the turns about its y and x, the first to leave its box's longer side across z shortest.
// nocedit 0x0041aa40
// nocturne 0x00417730
// bw1 0x0041a700
// bw2 0x00417270
// bw3 0x00416330
void CBodyPart::optimizeBoundingBoxRotation() {
    int shortest = std::numeric_limits<int>::max();
    CVector3f best;
    for (int y = 0; y < kTurnsTried; ++y) {
        for (int x = 0; x < kTurnsTried; ++x) {
            const CVector3f angles{.x = static_cast<float>(x * kTurnApart),
                                   .y = static_cast<float>(y * kTurnApart)};
            const CFixedTurn turn(angles);
            SFixedBounds bounds;
            for (const CVector3i &vertex : vertices_) {
                bounds.expand(turn.turn(vertex));
            }
            const int side = std::max(common::wrappingSubtract(bounds.max.x, bounds.min.x),
                                      common::wrappingSubtract(bounds.max.y, bounds.min.y));
            if (side < shortest) {
                shortest = side;
                best = angles;
            }
        }
    }
    applyRotation(best);
}

// Its geometry and what is on it turned one way and the part the other, so nothing moves in the
// world.
// nocedit 0x0041a630
// nocturne 0x00417320
// bw1 0x0041a200
// bw2 0x00416d70
// bw3 0x00415e30
void CBodyPart::applyRotation(const CVector3f &angles) {
    const CFixedTurn turn(angles);
    std::ranges::transform(vertices_, vertices_.begin(),
                           [&turn](const CVector3i &vertex) { return turn.turn(vertex); });
    const common::CMatrix3x4f turned = buildMatrixFromEulerAndPosition({}, angles);
    setOrientation(matrixToEulerAnglesZYX(
        multiplyMatrix3x4(buildMatrixFromEulerAndPosition({}, getOrientation()), turned)));
    updateOrientationMatrix();
    common::CMatrix3x3f rotation;
    rotation.buildRotationMatrix(angles);
    for (SBodyPartFire &fire : fires_) {
        fire.local_position = rotation.transformVectorTranspose(fire.local_position);
        placeFire(fire);
    }
    for (SBodyPartModel &attached : attached_models_) {
        attached.position_offset = rotation.transformVectorTranspose(attached.position_offset);
        attached.euler_angles = matrixToEulerAngles(multiplyMatrix3x4(
            buildMatrixFromEulerAndPositionDirect({}, attached.euler_angles), turned));
    }
}

// Its middle moved to its origin, and the part moved so nothing moves in the world.
void CBodyPart::centreGeometry() {
    SFixedBounds bounds;
    for (const CVector3i &vertex : vertices_) {
        bounds.expand(vertex);
    }
    const CVector3i offset{.x = -((bounds.min.x + bounds.max.x) / 2),
                           .y = -((bounds.min.y + bounds.max.y) / 2),
                           .z = -((bounds.min.z + bounds.max.z) / 2)};
    const auto moved = [&offset](const CVector3i &point) {
        return CVector3i{.x = point.x + offset.x, .y = point.y + offset.y, .z = point.z + offset.z};
    };
    std::ranges::transform(vertices_, vertices_.begin(), moved);
    bounding_box_ = {.min = toWorldUnits(moved(bounds.min)),
                     .max = toWorldUnits(moved(bounds.max))};
    CVector3f world_offset = toWorldUnits(offset);
    CVector3f turned;
    transformVector(&turned, &world_offset);
    CLocation location = getLocation();
    location.position.x -= turned.x;
    location.position.y -= turned.y;
    location.position.z -= turned.z;
    setLocation(location);
    for (SBodyPartModel &attached : attached_models_) {
        moveBy(attached.position_offset, world_offset);
    }
    for (SBodyPartFire &fire : fires_) {
        moveBy(fire.local_position, world_offset);
        placeFire(fire);
    }
}

// Each vertex faces the way the triangles it is a corner of do between them.
void CBodyPart::calculateNormals() {
    normals_.assign(vertices_.size(), {});
    for (platform::SMRGLPrimitiveQuad &face : faces_) {
        face.surface_normal = engine::calculateSurfaceNormal(vertices_, face);
        const platform::SClipPlane &plane = face.surface_normal;
        for (const platform::SMRGLVertex &corner : face.vertices) {
            CVector3i &normal = normals_[static_cast<std::size_t>(corner.vertex_index)];
            normal.x += plane.a;
            normal.y += plane.b;
            normal.z += plane.c;
        }
    }
    std::ranges::transform(normals_, normals_.begin(), normalize);
}

std::span<const CVector3i> CBodyPart::getVertices() const {
    return vertices_;
}

std::span<const CVector3i> CBodyPart::getNormals() const {
    return normals_;
}

std::span<const platform::SMRGLPrimitiveQuad> CBodyPart::getFaces() const {
    return faces_;
}

std::span<const int> CBodyPart::getFaceTextures() const {
    return face_textures_;
}

std::span<const platform::SMRGLTextureBasic> CBodyPart::getTextures() const {
    return textures_;
}

} // namespace nocturne::core
