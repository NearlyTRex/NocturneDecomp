#pragma once

#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/bodypart/bodypart.h"
#include "platform/mrglprimitivequad.h"

#include <string_view>
#include <vector>

namespace nocturne::core {

// A triangle of the width and height in 24.8, its right angle at the point, wound to face a
// camera looking along z.
inline void addTriangleOfSize(CBodyPart &part, std::string_view texture,
                              const common::CVector3i &at, int width, int height) {
    platform::SMRGLPrimitiveQuad face;
    face.vertices = {{.vertex_index = part.addVertex(at)},
                     {.vertex_index = part.addVertex({.x = at.x, .y = at.y + height, .z = at.z})},
                     {.vertex_index = part.addVertex({.x = at.x + width, .y = at.y, .z = at.z})}};
    part.addFace(face, part.addTexture(texture));
}

// One a unit wide and two high, too wide to swing.
inline void addTriangle(CBodyPart &part, std::string_view texture = "SKIN.RAW",
                        const common::CVector3i &at = {}) {
    addTriangleOfSize(part, texture, at, 256, 512);
}

// One half a unit wide and one and a half high, fit to strike with.
inline void addSliver(CBodyPart &part) {
    addTriangleOfSize(part, "SKIN.RAW", {}, 128, 384);
}

// Where its vertices are in the world.
inline std::vector<common::CVector3f> getWorldVertices(CBodyPart &part) {
    constexpr float kFixed8Unit = 1.0F / 256.0F;
    std::vector<common::CVector3f> placed;
    for (const common::CVector3i &vertex : part.getVertices()) {
        common::CVector3f local{.x = static_cast<float>(vertex.x) * kFixed8Unit,
                                .y = static_cast<float>(vertex.y) * kFixed8Unit,
                                .z = static_cast<float>(vertex.z) * kFixed8Unit};
        part.localToWorldPoint(&placed.emplace_back(), &local);
    }
    return placed;
}

} // namespace nocturne::core
