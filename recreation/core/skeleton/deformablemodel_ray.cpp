#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dtri/demontriangle.h"
#include "core/dtri/dtri.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::core {
namespace {

// A skinned vertex's 24.8 as units.
constexpr float kFromFixed8 = 1.0F / 256.0F;
// How many levels from the coarsest the one rays meet is.
constexpr int kLevelsFromCoarsest = 2;

} // namespace

// The parts' triangles follow one another, a hidden part's passed over. The original quit for a
// level of more than 5000 vertices, which its own list of them held.
// nocedit 0x0059cba0
// nocturne 0x0051a470
// bw1 0x005660c0
// bw2 0x00543a40
// bw3 0x0054ac50
std::optional<SModelRayHit>
CDeformableModel::exactRayTrace(int lod_index, const common::CVector3f &ray_origin,
                                const common::CVector3f &ray_direction,
                                std::span<const common::CVector3i> skinned_vertices,
                                std::span<const EPartVisibility> part_visibility) const {
    const auto lod = static_cast<std::size_t>(lod_index);
    const SLodMesh &mesh = meshes_.at(lod);
    std::vector<common::CVector3f> vertices;
    vertices.reserve(mesh.vertices.size());
    for (const common::CVector3i &vertex : skinned_vertices.first(mesh.vertices.size())) {
        vertices.push_back({.x = static_cast<float>(vertex.x) * kFromFixed8,
                            .y = static_cast<float>(vertex.y) * kFromFixed8,
                            .z = static_cast<float>(vertex.z) * kFromFixed8});
    }
    std::optional<SModelRayHit> nearest;
    std::size_t first = 0;
    for (std::size_t part = 0; part < parts_.size(); ++part) {
        const std::size_t end = first + static_cast<std::size_t>(parts_[part].tri_counts.at(lod));
        const std::size_t shown_end =
            part_visibility[part] == EPartVisibility::kShown ? end : first;
        for (std::size_t face = first; face < shown_end; ++face) {
            const platform::STrianglePackedIndices &corners = mesh.faces[face].vertex_indices;
            CDemonTriangle triangle;
            triangle.buildCollision(vertices.at(corners.vertex_index_0),
                                    vertices.at(corners.vertex_index_1),
                                    vertices.at(corners.vertex_index_2));
            const float along = rayTriangleIntersection(triangle, ray_origin, ray_direction);
            if (along >= 0.0F && (!nearest || along < nearest->along)) {
                nearest = SModelRayHit{.along = along,
                                       .normal = {.x = -triangle.normal.x,
                                                  .y = -triangle.normal.y,
                                                  .z = -triangle.normal.z},
                                       .part_index = static_cast<int>(part),
                                       .lod_index = lod_index,
                                       .triangle_index = static_cast<int>(face)};
            }
        }
        first = end;
    }
    return nearest;
}

// nocedit 0x0059dca0
// nocturne 0x0051b540
// bw1 0x00567250
// bw2 0x00544bb0
// bw3 0x0054bde0
int CDeformableModel::findMaxWeightBone(int lod_index, int triangle_index) const {
    const SLodMesh &mesh = meshes_.at(static_cast<std::size_t>(lod_index));
    const platform::STrianglePackedIndices &corners =
        mesh.faces.at(static_cast<std::size_t>(triangle_index)).vertex_indices;
    std::array<float, kMaxBones> weights{};
    for (const auto corner :
         {corners.vertex_index_0, corners.vertex_index_1, corners.vertex_index_2}) {
        const SVert &vertex = mesh.vertices.at(corner);
        for (std::size_t i = 0; i < vertex.num_bone_influences; ++i) {
            weights.at(vertex.bone_indices.at(i)) += vertex.bone_weights.at(i);
        }
    }
    return static_cast<int>(std::distance(weights.begin(), std::ranges::max_element(weights)));
}

// The level next to the coarsest is met, or the only one, skinned as the pose has it.
// nocedit 0x005a10e0
// nocturne 0x0051e960
// bw1 0x0056a870
// bw2 0x005481d0
// bw3 0x0054f400
std::optional<SModelRayHit>
CDeformableModelInstance::rayIntersect(const common::CVector3f &ray_origin,
                                       const common::CVector3f &ray_direction) {
    const CDeformableModel &model = *getModelPtr();
    skinIfNeeded(std::max(static_cast<int>(model.getLods().size()) - kLevelsFromCoarsest, 0));
    return model.exactRayTrace(cached_skinned_lod_index_, ray_origin, ray_direction,
                               skinned_vertices_, part_visibility_);
}

} // namespace nocturne::core
