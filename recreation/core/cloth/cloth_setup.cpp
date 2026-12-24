#include "common/error/error.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/cloth/cloth.h"
#include "core/cloth/cloth_functions.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/skeleton/skeleton.h"
#include "core/vecdir/vecdir.h"
#include "core/xform/xform.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <numeric>
#include <optional>
#include <ranges>
#include <span>
#include <utility>

namespace nocturne::core {
namespace {

// Farther than any vertex of a model.
constexpr float kFarthest = 1e30F;

float distanceSquared(const common::CVector3f &a, const common::CVector3f &b) {
    const auto dx = static_cast<double>(a.x - b.x);
    const auto dy = static_cast<double>(a.y - b.y);
    const auto dz = static_cast<double>(a.z - b.z);
    return static_cast<float>(((dz * dz) + (dx * dx)) + (dy * dy));
}

// The vertex the pose puts nearest the point; none of none.
std::optional<std::size_t> nearestVertex(const common::CVector3f &point,
                                         std::span<const SVert> vertices, const SPose &pose) {
    float nearest_distance = kFarthest;
    std::optional<std::size_t> nearest;
    for (std::size_t v = 0; v < vertices.size(); ++v) {
        const float distance = distanceSquared(point, skinVertex(vertices[v], pose));
        if (distance < nearest_distance) {
            nearest = v;
            nearest_distance = distance;
        }
    }
    return nearest;
}

// The bone's axis runs to its farthest child, turned and moved by the file's two angles; a length
// in the file overrides the child's distance.
// unverified: the children's lengths and the radii's reciprocals, worked in double here, not run
//   against the original with a model
// nocedit 0x0043a110
// bw1 0x0043fa20
// bw2 0x005af200
// bw3 0x0043d680
void orientBoneToChild(SClothBone &bone, CDeformableModelInstance &model) {
    const CSkeleton &skeleton = *model.getSkeletonPtr();
    bone.parent_bone_index = skeleton.findBone(bone.name, true);
    bone.child_distance = 0.0F;
    const std::span<const SBone> bones = skeleton.getBones();
    const std::span<const common::CVector3f> origins = model.getBoneOrigins();
    std::optional<std::size_t> child;
    for (std::size_t i = 0; i < bones.size(); ++i) {
        if (bones[i].parent_index != bone.parent_bone_index) {
            continue;
        }
        const common::CVector3f &o = origins[i];
        const auto length = static_cast<float>(
            std::sqrt(((static_cast<double>(o.z) * o.z) + (static_cast<double>(o.x) * o.x)) +
                      (static_cast<double>(o.y) * o.y)));
        if (bone.child_distance < length) {
            bone.child_distance = length;
            child = i;
        }
    }
    if (!child) {
        common::displayErrorAndQuit("Can't orient bone with no children!");
    }
    const common::CMatrix3x4f to_child =
        buildMatrixFromEulerAndPosition({}, convertDirectionVectorToEulerAngles(origins[*child]));
    bone.world_matrix =
        multiplyMatrix3x4(to_child, buildMatrixFromEulerAndPosition(bone.euler1, bone.euler2));
    bone.inv_radius1 = static_cast<float>(1.0 / static_cast<double>(bone.radius1));
    bone.inv_radius2 = static_cast<float>(1.0 / static_cast<double>(bone.radius2));
    if (bone.length > 0.0F) {
        bone.child_distance = bone.length;
    }
}

} // namespace

// Ties are taken again from the points at rest. No point is held by a bone's end, and its own wind
// is calm. Unsettled with no time unstepped, it comes to rest before it is next drawn, as the
// enhanced game's set-up does (the decomp's NOCTURNE_AUTHENTIC_CLOTH); time followed unseen is
// cleared by the process that follows set-up.
// unverified: the pins' skinned sums and distances, worked in double here, not run against the
//   original with a model
// nocedit 0x00439710
// bw1 0x0043eea0
// bw2 0x005ae680
// bw3 0x0043cb00
void CCloth::setup(const common::CVector3f &position, const common::CVector3f &euler,
                   CDeformableModelInstance *model_ptr) {
    orderFromTheTop();
    last_position_ = position;
    last_euler_ = euler;
    unstepped_time_ = 0.0F;
    settled_ = false;
    for (SClothVertex &vertex : vertices_) {
        vertex.position = vertex.offset_pos;
        vertex.previous_position = vertex.position;
        vertex.force = {};
        vertex.velocity = {};
        vertex.secondary_velocity = {};
    }
    initializeConnections();
    for (const int index : locked_vertex_indices_) {
        vertices_[static_cast<std::size_t>(index)].locked = true;
    }
    if (model_ptr != nullptr) {
        pinToModel(*model_ptr);
    }
    for (SClothVertex &vertex : vertices_) {
        vertex.collide_bone_index = -1;
    }
    wind_velocity_ = {};
}

// The original's own exchange sort, by the model's vertices as loaded.
void CCloth::orderFromTheTop() {
    const std::span<const common::CVector3i> model_vertices = model_.getFrameVertices(0);
    std::ranges::iota(vertex_order_, 0);
    const auto at = [&model_vertices](int index) {
        return model_vertices[static_cast<std::size_t>(index)];
    };
    for (std::size_t i = 0; i + 1 < vertex_order_.size(); ++i) {
        for (std::size_t j = i + 1; j < vertex_order_.size(); ++j) {
            const int first = vertex_order_[i];
            const int second = vertex_order_[j];
            if (at(first).y < at(second).y) {
                std::swap(vertex_order_[i], vertex_order_[j]);
            }
            if (at(first).y == at(second).y && std::abs(at(second).x) < std::abs(at(first).x)) {
                vertex_order_[i] = second;
                vertex_order_[j] = first;
            }
        }
    }
}

// The points take the model's bias, and the model is posed at rest to find each pin's vertex,
// then by its motion again. A model with no vertices leaves the pins on no bones, where the
// original read past its end.
void CCloth::pinToModel(CDeformableModelInstance &model) {
    CDeformableModel &mesh = *model.getModelPtr();
    static_cast<void>(mesh.getSkeletonPtr());
    const common::CVector3f &bias = mesh.getBias();
    for (SClothVertex &vertex : vertices_) {
        vertex.position = {.x = vertex.offset_pos.x + bias.x,
                           .y = vertex.offset_pos.y + bias.y,
                           .z = vertex.offset_pos.z + bias.z};
    }
    movePointsToModel();
    model.resetToRestPose();
    model.computeBoneTransforms();
    const std::span<const SLodMesh> lods = mesh.getLodMeshes();
    const std::span<const SVert> skinned =
        lods.empty() ? std::span<const SVert>{} : std::span<const SVert>(lods.front().vertices);
    for (const int index : locked_vertex_indices_) {
        SClothVertex &pin = vertices_[static_cast<std::size_t>(index)];
        const std::optional<std::size_t> nearest =
            nearestVertex(pin.position, skinned, model.getPose());
        if (!nearest) {
            continue;
        }
        const SVert &source = skinned[*nearest];
        pin.bone_influence_count = source.num_bone_influences;
        for (std::size_t k = 0; k < source.num_bone_influences; ++k) {
            pin.bone_index[k] = source.bone_indices[k];
            pin.bone_positions[k] = source.bone_offsets[k];
            pin.bone_weights[k] = source.bone_weights[k];
        }
    }
    for (SClothBone &bone : collide_bones_) {
        orientBoneToChild(bone, model);
    }
    joinToModel(lods, model.getPose());
    model.updateAnimationAndTransforms();
}

// A level with no vertices joins its first, where the original kept the one it found before.
void CCloth::joinToModel(std::span<const SLodMesh> lods, const SPose &pose) {
    static_assert(SClothJoin::kMaxLods == CDeformableModel::kMaxLods);
    for (std::size_t pin = 0; pin < joins_.size(); ++pin) {
        const SClothVertex &point =
            vertices_[static_cast<std::size_t>(locked_vertex_indices_[pin])];
        for (std::size_t lod = 0; lod < std::min(lods.size(), SClothJoin::kMaxLods); ++lod) {
            joins_[pin].body_vertex.at(lod) = static_cast<int>(
                nearestVertex(point.position, lods[lod].vertices, pose).value_or(0));
        }
    }
}

// The points in 24.8, as the model keeps its vertices.
void CCloth::movePointsToModel() {
    for (auto [point, vertex] : std::views::zip(vertices_, model_.getFrameVertices(0))) {
        vertex = point.position.toFixed8();
    }
}

void CCloth::movePointsToModelBetweenSteps(float along) {
    for (auto [point, vertex] : std::views::zip(vertices_, model_.getFrameVertices(0))) {
        if (point.locked) {
            vertex = point.position.toFixed8();
            continue;
        }
        const common::CVector3f &from = point.previous_position;
        const common::CVector3f &to = point.position;
        vertex = common::CVector3f{.x = from.x + ((to.x - from.x) * along),
                                   .y = from.y + ((to.y - from.y) * along),
                                   .z = from.z + ((to.z - from.z) * along)}
                     .toFixed8();
    }
}

} // namespace nocturne::core
