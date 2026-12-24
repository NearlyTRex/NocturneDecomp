#include "common/error/error.h"
#include "common/math/vector3i.h"
#include "core/bodypart/bodypart.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "platform/inputface.h"
#include "platform/mrglprimitivequad.h"
#include "platform/mrglvertex.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nocturne::core {
namespace {

// The most vertices a level a part comes off may have.
constexpr std::size_t kMostVertices = 4000;
constexpr int kNotTaken = -1;

// A face's 0.16 texture coordinate as a polygon's 8.24.
int toPolygonCoordinate(std::uint16_t coordinate) {
    constexpr int kWiden = 256;
    return coordinate * kWiden;
}

// Takes a level's faces onto a body part, each vertex they share taken once.
class CPartCutter {
public:
    CPartCutter(const SLodMesh &mesh, std::span<const common::CVector3i> skinned_vertices,
                std::span<const platform::SMRGLTextureBasic> textures, CBodyPart &body_part)
        : mesh_(mesh), skinned_vertices_(skinned_vertices), textures_(textures),
          body_part_(body_part), taken_as_(mesh.vertices.size(), kNotTaken) {}

    // The faces' vertices, in the level's order.
    void markVertices(std::size_t first, std::size_t count) {
        for (const platform::SInputFace &face : std::span(mesh_.faces).subspan(first, count)) {
            const platform::STrianglePackedIndices &corners = face.vertex_indices;
            for (const std::uint16_t corner :
                 {corners.vertex_index_0, corners.vertex_index_1, corners.vertex_index_2}) {
                taken_as_.at(corner) = 0;
            }
        }
    }

    void takeVertices() {
        for (std::size_t i = 0; i < taken_as_.size(); ++i) {
            if (taken_as_[i] != kNotTaken) {
                taken_as_[i] = body_part_.addVertex(skinned_vertices_[i]);
            }
        }
    }

    void takeFaces(std::size_t first, std::size_t count) {
        for (std::size_t i = first; i < first + count; ++i) {
            const platform::SInputFace &face = mesh_.faces[i];
            const platform::STrianglePackedIndices &corners = face.vertex_indices;
            platform::SMRGLPrimitiveQuad triangle;
            triangle.vertices = {
                takeCorner(corners.vertex_index_0, face.u_coord_0, face.v_coord_0),
                takeCorner(corners.vertex_index_1, face.u_coord_1, face.v_coord_1),
                takeCorner(corners.vertex_index_2, face.u_coord_2, face.v_coord_2)};
            const auto texture = static_cast<std::size_t>(mesh_.face_textures[i]);
            body_part_.addFace(triangle, body_part_.addTexture(textures_[texture].texture_name));
        }
    }

private:
    [[nodiscard]] platform::SMRGLVertex takeCorner(std::uint16_t corner, std::uint16_t u,
                                                   std::uint16_t v) const {
        return {.vertex_index = taken_as_[corner],
                .texture_u = toPolygonCoordinate(u),
                .texture_v = toPolygonCoordinate(v)};
    }

    const SLodMesh &mesh_;
    std::span<const common::CVector3i> skinned_vertices_;
    std::span<const platform::SMRGLTextureBasic> textures_;
    CBodyPart &body_part_;
    // What each of the level's vertices is on the body part.
    std::vector<int> taken_as_;
};

} // namespace

// The part's triangles, then the caps that close where it is cut, after what the body part has.
// The original also quit when its two counts of either disagreed, which one count can't.
// nocedit 0x0059c5e0
// nocturne 0x00519ec0
// bw1 0x00565b10
// bw2 0x00543490
// bw3 0x0054a6a0
void CDeformableModel::dismember(int lod_index, CBodyPart &body_part, int part_index,
                                 std::span<const common::CVector3i> skinned_vertices,
                                 int texture_set_index) const {
    const auto lod = static_cast<std::size_t>(lod_index);
    const SLodMesh &mesh = meshes_.at(lod);
    if (lods_.at(lod).shadow_only_flag) {
        common::displayErrorAndQuit("CDeformableModel::dismember - can't dismember shadow LOD.");
    }
    if (mesh.vertices.size() > kMostVertices) {
        common::displayErrorAndQuit("CDeformableModel::dismember - too many vertices!");
    }
    const auto part = static_cast<std::size_t>(part_index);
    std::size_t first = 0;
    auto first_cap = static_cast<std::size_t>(mesh.tri_count);
    for (const SPart &before : std::span(parts_).first(part)) {
        first += static_cast<std::size_t>(before.tri_counts.at(lod));
        first_cap += static_cast<std::size_t>(before.cap_tri_counts.at(lod));
    }
    const auto count = static_cast<std::size_t>(parts_.at(part).tri_counts.at(lod));
    const auto cap_count = static_cast<std::size_t>(parts_.at(part).cap_tri_counts.at(lod));
    CPartCutter cutter(mesh, skinned_vertices,
                       texture_sets_.at(static_cast<std::size_t>(texture_set_index)), body_part);
    cutter.markVertices(first, count);
    cutter.markVertices(first_cap, cap_count);
    cutter.takeVertices();
    cutter.takeFaces(first, count);
    cutter.takeFaces(first_cap, cap_count);
}

// It comes off at the second level of detail, or the first when that only casts the shadow.
// nocedit 0x005a1040
// nocturne 0x0051e8c0
// bw1 0x0056a7d0
// bw2 0x00548130
// bw3 0x0054f360
void CDeformableModelInstance::dismemberPart(CBodyPart &body_part, int part_index) {
    const CDeformableModel &model = *getModelPtr();
    const bool second = model.getLods().size() > 1 && !model.getLods()[1].shadow_only_flag;
    skinIfNeeded(second ? 1 : 0);
    const auto part = static_cast<std::size_t>(part_index);
    model.dismember(cached_skinned_lod_index_, body_part, part_index, skinned_vertices_,
                    getPartTextureSet(part));
    setPartVisibility(part, EPartVisibility::kHidden);
}

} // namespace nocturne::core
