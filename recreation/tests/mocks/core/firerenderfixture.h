#pragma once

#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "platform/mrglprimitivequad.h"
#include "platform/mrgltexturebasic.h"
#include "platform/mrglvertex.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"
#include "tests/mocks/core/keyframedactorfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nocturne::core {

// A scene camera that fogs whatever it is asked about by the same amount, noting where.
class CEvenlyFoggedCamera : public CDemonCamera {
public:
    explicit CEvenlyFoggedCamera(const SDemonCameraOwners &owners)
        : CDemonCamera(owners), tables_(owners.tables) {
        common::CMatrix3x3f unturned;
        unturned.buildRotationMatrix({});
        setRotationMatrix(unturned);
    }

    void setupPerspectiveAndFog(common::CVector3f *position,
                                platform::SProjectedVertex * /*projected_vertex*/) override {
        fogged_at.push_back(*position);
        tables_.perspective_reciprocal = fog;
    }

    std::vector<common::CVector3f> fogged_at;
    int fog = 0;

private:
    SCameraTables &tables_;
};

// A polygon as the hardware renderer was given it, with what it was drawn with.
struct SDrawnPolygon {
    std::vector<platform::SRenderVertex> corners;
    int render_flags = 0;
    int blend_mode = 0;
    // The top byte of the render alpha.
    int alpha = 0;
    std::string texture;
};

// The fire effects' scene: the key-framed actor fixture's view, through the hardware renderer,
// with a scene camera of even fog, unturned, and every polygon drawn kept.
class CFireRenderFixture : public CKeyFramedActorFixture {
protected:
    static constexpr common::CVector3f kInView{.z = 2.0F};
    static constexpr int kFull = 0xffff;
    // The one-frame model with a part to draw, wound to face the camera: its corners are the
    // origin, a unit along y and a unit along x.
    static constexpr const char *kFacingModel =
        "/\n5\n;\n3,1,1,1,1\n;\n1\n;\n0,0,0\n256,0,0\n0,256,0\n"
        ";\n0,3, 0,0,0, 2,0,0, 1,0,0\n;\nSKIN.RAW\n;\n3,1\n";

    CFireRenderFixture() {
        const auto note_texture = [this](platform::SMRGLTextureBasic *texture, int /*dimension*/,
                                         std::uint8_t * /*data*/, std::uint8_t * /*palette*/,
                                         std::uint8_t * /*opacity*/) {
            texture_name_ = texture->texture_name;
            return 1;
        };
        ON_CALL(renderer_, selectTexture).WillByDefault(note_texture);
        ON_CALL(renderer_, updateTexture).WillByDefault(note_texture);
        ON_CALL(renderer_, drawPolygon)
            .WillByDefault([this](platform::SRenderVertex *corners, int count, int flags) {
                keep({corners, corners + count}, flags);
                return 1;
            });
        ON_CALL(renderer_, drawPolygon2)
            .WillByDefault([this](platform::SRenderVertex **corners, int count, int flags) {
                std::vector<platform::SRenderVertex> kept;
                for (int i = 0; i < count; ++i) {
                    kept.push_back(*corners[i]);
                }
                keep(std::move(kept), flags);
                return 1;
            });
        ON_CALL(renderer_, drawPolyList)
            .WillByDefault([this](platform::SRenderVertex *buffer,
                                  const platform::SMRGLPrimitiveQuad *const *polygons, int count,
                                  int flags) {
                for (const platform::SMRGLPrimitiveQuad *polygon :
                     std::span(polygons, static_cast<std::size_t>(count))) {
                    std::vector<platform::SRenderVertex> kept;
                    for (const platform::SMRGLVertex &corner : polygon->vertices) {
                        kept.push_back(buffer[corner.vertex_index]);
                    }
                    keep(std::move(kept), flags);
                }
                return 1;
            });
        givenFile("models\\facing.kfm", kFacingModel);
        classes_.getKeyFramedModel().load("facing.kfm");
        set_parts_.tables.scene_camera = &camera_;
        special_.setUseDirect3D(true);
        EXPECT_EQ(special_.setResolutionAndColorTable(kPixels, kPixels, 32), 1);
    }

    void keep(std::vector<platform::SRenderVertex> corners, int flags) {
        drawn_.push_back({.corners = std::move(corners),
                          .render_flags = flags,
                          .blend_mode = three_d_.getBlendMode(),
                          .alpha = three_d_.getCurrentAlphaValue(),
                          .texture = texture_name_});
    }

    // How far the polygon reaches across the eye's space, in 24.8.
    [[nodiscard]] static int getWidth(const SDrawnPolygon &polygon) {
        return polygon.corners.at(1).projected_vertex.transformed_x -
               polygon.corners.at(0).projected_vertex.transformed_x;
    }

    CEvenlyFoggedCamera camera_{
        set_parts_.light_parts.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_)
            .camera};
    std::vector<SDrawnPolygon> drawn_;
    std::string texture_name_;
};

} // namespace nocturne::core
