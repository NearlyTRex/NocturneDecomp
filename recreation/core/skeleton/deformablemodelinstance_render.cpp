#include "common/error/error.h"
#include "core/actor/actorrenderowners.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <cstdint>

namespace nocturne::core {
namespace {

// With the sign clear, the flag that keeps the alpha the buffer's vertices hold when unlit.
constexpr std::uint32_t kKeepAlphaFlag = 0x100;
constexpr std::uint32_t kSignFlag = 0x80000000U;

} // namespace

// Below 0 the level is the one the box's height on the screen picks. Lit, the vertices take the
// set's lights; unlit, their alpha takes the fog's value unless the flags keep it.
// nocedit 0x005a0150
void CDeformableModelInstance::renderWithOptions(int lod_index, std::uint32_t render_flags,
                                                 bool lit, bool skip_texture_capture,
                                                 const SActorRenderOwners &owners) {
    const int lod = lod_index < 0 ? getModelPtr()->selectLOD(bounding_box_, owners) : lod_index;
    skinAndRotateVertices(lod, owners.set);
    if (lit) {
        skinAndLightVertices(lod, owners.set);
    } else if ((render_flags & (kSignFlag | kKeepAlphaFlag)) != kKeepAlphaFlag) {
        skinAndInitWRecip(lod, owners);
    }
    renderPolygons(static_cast<int>(render_flags), skip_texture_capture, owners);
}

// nocedit 0x005a0250
void CDeformableModelInstance::skinAndRotateVertices(int lod_index, CDemonSet &set) {
    skinIfNeeded(lod_index);
    getModelPtr()->rotateVertices(cached_skinned_lod_index_, skinned_vertices_, set);
}

// nocedit 0x005a02a0
void CDeformableModelInstance::skinAndLightVertices(int lod_index, CDemonSet &set) {
    skinIfNeeded(lod_index);
    getModelPtr()->lightVertices(cached_skinned_lod_index_, set);
}

// nocedit 0x005a02f0
void CDeformableModelInstance::skinAndInitWRecip(int lod_index, const SActorRenderOwners &owners) {
    skinIfNeeded(lod_index);
    getModelPtr()->initVertexWRecip(cached_skinned_lod_index_, owners);
}

void CDeformableModelInstance::skinIfNeeded(int lod_index) {
    if (lod_index != cached_skinned_lod_index_) {
        skinVerticesForLOD(lod_index);
    }
}

// Fatal before a level is skinned.
// nocedit 0x005a0340
void CDeformableModelInstance::renderPolygons(int render_flags, bool skip_texture_capture,
                                              const SActorRenderOwners &owners) {
    if (cached_skinned_lod_index_ < 0) {
        common::displayErrorAndQuit(
            "CDeformableModelInstance::renderPolygons called but LOD is not set!");
    }
    getModelPtr()->renderParts(cached_skinned_lod_index_, part_visibility_, part_texture_sets_,
                               render_flags, skip_texture_capture, owners);
}

} // namespace nocturne::core
