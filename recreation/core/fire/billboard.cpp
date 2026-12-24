#include "core/fire/billboard.h"

#include "common/error/error.h"
#include "common/math/fixed.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/actorrenderowners.h"
#include "core/color3i.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "engine/drender/demonrenderer.h"
#include "engine/special/special.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <array>
#include <cstddef>
#include <span>

namespace nocturne::core {
namespace {

// The normal toward the camera, back along the way it looks.
constexpr double kTowardCamera = -65536.0;
constexpr int kWholeShare = 0xffff;

// A corner of a square: which way it is from the centre along x and y.
struct SCorner {
    float x;
    float y;
};
constexpr std::array<SCorner, 4> kCorners{{{.x = -1.0F, .y = -1.0F},
                                           {.x = 1.0F, .y = -1.0F},
                                           {.x = 1.0F, .y = 1.0F},
                                           {.x = -1.0F, .y = 1.0F}}};

platform::SRenderVertex &transformToFirstVertex(const SActorRenderOwners &owners,
                                                const common::CVector3f &position) {
    platform::SRenderVertex &vertex = owners.renderer.getVertexBuffer().front();
    owners.special.transformPoint(vertex.projected_vertex, position.toFixed8());
    return vertex;
}

// Each corner at its point, by the way it is from the centre.
template <typename TPoint>
void placeSquare(const SActorRenderOwners &owners, const SBillboardTexture &texture,
                 const TPoint &to_point) {
    const std::span<platform::SRenderVertex> buffer = owners.renderer.getVertexBuffer();
    for (std::size_t i = 0; i < kCorners.size(); ++i) {
        const SCorner &corner = kCorners.at(i);
        const common::CVector3f point = to_point(corner);
        platform::SRenderVertex &vertex = buffer[i];
        owners.special.transformAndProjectPoint(vertex.projected_vertex, point.toFixed8());
        vertex.u = corner.x < 0.0F ? texture.left : texture.right;
        vertex.v = corner.y < 0.0F ? texture.bottom : texture.top;
    }
}

} // namespace

// The original kept the view in globals, worked out before each kind of particle was drawn, with
// the square and its texture coordinates, which placeBillboard gives.
// nocedit 0x004bf1f0
// nocturne 0x00482680
// bw1 0x004abdb0
// bw2 0x00493410
// bw3 0x00496c60
// nocedit 0x004c0300
// nocturne 0x004837a0
// bw1 0x004ad010
// bw2 0x00494670
// bw3 0x00497f70
SBillboardView getBillboardView(const SActorRenderOwners &owners) {
    const common::CVector3i turn = owners.renderer.getCameraRotationFixed();
    const common::CMatrix3x3f &camera = getSceneCamera(owners).getRotationMatrix();
    const auto toward = [](float along) {
        return common::truncateToInt(static_cast<double>(along) * kTowardCamera);
    };
    return {.angles = {.x = turn.x, .y = 0, .z = turn.z},
            .normal = {.x = toward(camera.m[0].z),
                       .y = toward(camera.m[1].z),
                       .z = toward(camera.m[2].z)}};
}

CDemonCamera &getSceneCamera(const SActorRenderOwners &owners) {
    CDemonCamera *const camera = owners.camera_tables.scene_camera;
    if (camera == nullptr) {
        common::displayErrorAndQuit("A billboard is drawn outside a scene");
    }
    return *camera;
}

bool isPointOnScreen(const SActorRenderOwners &owners, const common::CVector3f &position) {
    return transformToFirstVertex(owners, position).projected_vertex.screen_x >= 0;
}

bool isPointVisible(const SActorRenderOwners &owners, const common::CVector3f &position) {
    return owners.renderer.depthTest(transformToFirstVertex(owners, position));
}

int getShareThroughFog(const SActorRenderOwners &owners, const common::CVector3f &position) {
    common::CVector3f at = position;
    getSceneCamera(owners).setupPerspectiveAndFog(&at, nullptr);
    return kWholeShare - owners.camera_tables.perspective_reciprocal;
}

void placeBillboard(const SActorRenderOwners &owners, float reach,
                    const SBillboardTexture &texture) {
    placeSquare(owners, texture, [reach](const SCorner &corner) {
        return common::CVector3f{.x = corner.x * reach, .y = corner.y * reach};
    });
}

void placeGroundSquare(const SActorRenderOwners &owners, float reach) {
    placeSquare(owners, {}, [reach](const SCorner &corner) {
        return common::CVector3f{.x = corner.x * reach, .z = corner.y * reach};
    });
}

void colorBillboard(const SActorRenderOwners &owners, const CColor3i &color) {
    for (platform::SRenderVertex &corner :
         owners.renderer.getVertexBuffer().first(kCorners.size())) {
        corner.r = color.r;
        corner.g = color.g;
        corner.b = color.b;
    }
}

platform::SMRGLHeaderPrimitive getBillboardPrimitive(const common::CVector3i &normal) {
    return {.surface_normal = {.a = normal.x, .b = normal.y, .c = normal.z},
            .vertex_indices = {0, 1, 2, 3}};
}

} // namespace nocturne::core
