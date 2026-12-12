#include "common/math/vector3i.h"
#include "core/actor/actorrenderowners.h"
#include "core/box/boundingbox3d.h"
#include "core/dcamera/cameratables.h"
#include "core/set/demonset.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/partvisibility.h"
#include "engine/drender/demonrenderer.h"
#include "platform/inputface.h"
#include "platform/rendervertex.h"

#include <cmath>
#include <cstddef>
#include <span>
#include <vector>

namespace nocturne::core {
namespace {

// The render flag that draws with textures; a shadow-only level draws without.
constexpr int kTexturedFlag = 1;

// No texture made current yet for the part.
constexpr int kNoTexture = -1;

// Each run of the triangles sharing a texture drawn together, after making it current. A run's
// texture always differs from the one before it.
void renderTextureRuns(const SLodMesh &mesh, std::size_t first, std::size_t end,
                       std::vector<platform::SMRGLTextureBasic> &textures, int render_flags,
                       const SActorRenderOwners &owners) {
    while (first < end) {
        const int texture = mesh.face_textures.at(first);
        std::size_t run_end = first + 1;
        while (run_end < end && mesh.face_textures.at(run_end) == texture) {
            ++run_end;
        }
        owners.renderer.captureTexture(textures.at(static_cast<std::size_t>(texture)));
        owners.set.renderFaceListOrEnvMap(std::span(mesh.faces).subspan(first, run_end - first),
                                          render_flags);
        first = run_end;
    }
}

// A shown part's caps, each where the part it joins is hidden, making a texture current only as
// it changes.
void renderCaps(const SLodMesh &mesh, std::size_t first, std::size_t end,
                std::span<const EPartVisibility> part_visibility,
                std::vector<platform::SMRGLTextureBasic> &textures, int render_flags, bool capture,
                const SActorRenderOwners &owners) {
    int current_texture = kNoTexture;
    for (std::size_t face = first; face < end; ++face) {
        const auto joined = static_cast<std::size_t>(
            mesh.cap_parts.at(face - static_cast<std::size_t>(mesh.tri_count)));
        if (part_visibility[joined] == EPartVisibility::kShown) {
            continue;
        }
        const int texture = mesh.face_textures.at(face);
        if (capture && texture != current_texture) {
            owners.renderer.captureTexture(textures.at(static_cast<std::size_t>(texture)));
            current_texture = texture;
        }
        owners.set.renderFaceListOrEnvMap(std::span(mesh.faces).subspan(face, 1), render_flags);
    }
}

} // namespace

// The shadow pass draws the last level, which casts the shadow. Otherwise the smallest level, last
// first, that isn't shadow-only and is drawn at a height the box's looks below, or the first.
// nocedit 0x0059ce40
int CDeformableModel::selectLOD(const CBoundingBox3D &bounding_box,
                                const SActorRenderOwners &owners) const {
    const auto last = static_cast<int>(lods_.size()) - 1;
    if (owners.renderer.isShadowPass() != 0) {
        return last;
    }
    if (last < 1) {
        return 0;
    }
    const auto height =
        static_cast<int>(std::nearbyint(bounding_box.getBoundingBoxScreenSize(owners)));
    for (int lod = last; lod > 0; --lod) {
        const SLod &level = lods_[static_cast<std::size_t>(lod)];
        if (!level.shadow_only_flag && height < level.pixel_height) {
            return lod;
        }
    }
    return 0;
}

// nocedit 0x0059ab20
void CDeformableModel::rotateVertices(int lod_index, std::span<const common::CVector3i> skinned,
                                      CDemonSet &set) const {
    set.rotateVerticies(skinned.first(getVertexCount(lod_index)));
}

// Lit by the level's own triangles, not its caps.
// nocedit 0x0059ab50
void CDeformableModel::lightVertices(int lod_index, CDemonSet &set) const {
    const SLodMesh &mesh = meshes_.at(static_cast<std::size_t>(lod_index));
    set.lightVerticies(static_cast<int>(getVertexCount(lod_index)),
                       std::span(mesh.faces).first(static_cast<std::size_t>(mesh.tri_count)));
}

// Each vertex's alpha takes the fog's value at the point the scene last measured.
// nocedit 0x0059ab90
void CDeformableModel::initVertexWRecip(int lod_index, const SActorRenderOwners &owners) const {
    const std::span<platform::SRenderVertex> buffer = owners.renderer.getVertexBuffer();
    for (platform::SRenderVertex &vertex : buffer.first(getVertexCount(lod_index))) {
        vertex.a = owners.camera_tables.perspective_reciprocal;
    }
}

std::size_t CDeformableModel::getVertexCount(int lod_index) const {
    return meshes_.at(static_cast<std::size_t>(lod_index)).vertices.size();
}

// The shown parts' triangles, then the caps of each shown part where the part it joins is hidden.
// A shadow-only level draws without textures. Outside the shadow pass the textures go as each
// part's set has them: a model of one texture takes its set's first.
// deferred: a shadow-only level drawn outside the shadow pass, each triangle a solid colour from
//   its normal, with the callers that choose a level themselves
// nocedit 0x0059abf0
void CDeformableModel::renderParts(int lod_index, std::span<const EPartVisibility> part_visibility,
                                   std::span<const int> texture_set_indices, int render_flags,
                                   bool skip_texture_capture, const SActorRenderOwners &owners) {
    const auto lod = static_cast<std::size_t>(lod_index);
    const SLodMesh &mesh = meshes_.at(lod);
    const std::span<const platform::SInputFace> faces = mesh.faces;
    const bool shadow_only = lods_.at(lod).shadow_only_flag;
    const int flags = shadow_only ? (render_flags & ~kTexturedFlag) : render_flags;
    const bool capture =
        owners.renderer.isShadowPass() == 0 && !skip_texture_capture && !shadow_only;
    engine::CDemonRenderer &renderer = owners.renderer;
    renderer.setRenderingState(true);
    std::size_t first = 0;
    for (std::size_t part = 0; part < parts_.size(); ++part) {
        const std::size_t end = first + static_cast<std::size_t>(parts_[part].tri_counts.at(lod));
        if (part_visibility[part] == EPartVisibility::kShown) {
            std::vector<platform::SMRGLTextureBasic> &textures =
                texture_sets_.at(static_cast<std::size_t>(texture_set_indices[part]));
            if (num_textures_ == 1 || !capture) {
                if (capture) {
                    renderer.captureTexture(textures.front());
                }
                owners.set.renderFaceListOrEnvMap(faces.subspan(first, end - first), flags);
            } else {
                renderTextureRuns(mesh, first, end, textures, flags, owners);
            }
        }
        first = end;
    }
    for (std::size_t part = 0; part < parts_.size(); ++part) {
        const std::size_t end =
            first + static_cast<std::size_t>(parts_[part].cap_tri_counts.at(lod));
        if (part_visibility[part] == EPartVisibility::kShown) {
            renderCaps(mesh, first, end, part_visibility,
                       texture_sets_.at(static_cast<std::size_t>(texture_set_indices[part])), flags,
                       capture, owners);
        }
        first = end;
    }
    renderer.setRenderingState(false);
    renderer.enableFaceCapture(true);
}

} // namespace nocturne::core
