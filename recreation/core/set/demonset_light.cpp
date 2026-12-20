#include "common/error/error.h"
#include "common/math/fixed.h"
#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/text/ascii.h"
#include "core/cloth/cloth_functions.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/rect.h"
#include "core/set/demonset.h"
#include "core/set/set.h"
#include "engine/2d/2d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/matrix/matrix.h"
#include "engine/special/special.h"
#include "platform/inputface.h"
#include "platform/mrglprimitivequad.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <format>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using common::CVector3f;
using common::CVector3i;
using common::wrappingAdd;
using common::wrappingSubtract;
using platform::SRenderVertex;

// A normal's length in the fixed point the lighting dots it in.
constexpr double kUnitNormal = 65535.0;
constexpr int kBrightest = 0xffff;
// The most of the coronas' glow a surface takes by how it faces the camera.
constexpr int kMaxCoronaGlow = 0x1000;
// The largest whole part of a colour over the light without the normal.
constexpr std::uint32_t kMaxRatioWhole = 0x7fff;
constexpr unsigned kFixedShift = 16;
constexpr unsigned kSignShift = 31;
constexpr unsigned kWordBits = 32;
// The screen's positions are 16.16.
constexpr int kScreenFractionBits = 16;
// The most triangles a packed list's normals have room for.
constexpr std::size_t kMaxPackedFaces = 4000;

void checkVertexCount(std::string_view what, int vertex_count, std::size_t capacity) {
    if (std::cmp_greater(vertex_count, capacity)) {
        common::displayErrorAndQuit(
            std::format("CDemonSet::{} {} vertices, but GLOBAL_VERTEX_COUNT = {}", what,
                        vertex_count, capacity));
    }
}

// The face's normal, scaled to about 65535 by the rough reciprocal square root. The edges stay
// whole except where the original rounds a component to a float for one of the products.
CVector3f getFaceNormal(const CVector3i &p0, const CVector3i &p1, const CVector3i &p2) {
    const auto along = [](const CVector3i &to, const CVector3i &from) {
        return std::array{static_cast<double>(wrappingSubtract(to.x, from.x)),
                          static_cast<double>(wrappingSubtract(to.y, from.y)),
                          static_cast<double>(wrappingSubtract(to.z, from.z))};
    };
    const auto [ax, ay, az] = along(p1, p0);
    const auto [bx, by, bz] = along(p2, p1);
    const auto stored = [](double value) { return static_cast<double>(static_cast<float>(value)); };
    const double x = (ay * stored(bz)) - (by * az);
    const double y = (bx * az) - (ax * stored(bz));
    const double z = (ax * by) - (stored(bx) * stored(ay));
    const double scale =
        double{fastInvSqrt(static_cast<float>(((x * x) + (y * y)) + (z * z)))} * kUnitNormal;
    return {.x = static_cast<float>(x * scale),
            .y = static_cast<float>(y * scale),
            .z = static_cast<float>(z * scale)};
}

void addTo(CVector3f &sum, const CVector3f &normal) {
    sum.x += normal.x;
    sum.y += normal.y;
    sum.z += normal.z;
}

// The summed normal brought back to about 65535 long, and rounded to whole numbers by a bare
// FISTP: to nearest, ties to even.
CVector3i toUnitNormal(const CVector3f &sum) {
    const double scale =
        double{fastInvSqrt(static_cast<float>(((double{sum.y} * sum.y) + (double{sum.x} * sum.x)) +
                                              (double{sum.z} * sum.z)))} *
        kUnitNormal;
    const auto nearest = [scale](float component) {
        return static_cast<int>(std::nearbyint(static_cast<float>(component * scale)));
    };
    return {.x = nearest(sum.x), .y = nearest(sum.y), .z = nearest(sum.z)};
}

// A face's corners in the vertex buffer, the first `count` of them lit by its normal.
struct SFaceCorners {
    std::array<std::size_t, 4> corner{};
    std::size_t count = 0;
};

// The vertex's place in the world, back from its eye-space place.
CVector3i getWorldPosition(const SRenderVertex &vertex, const engine::CMatrix &matrix) {
    const platform::SProjectedVertex &point = vertex.projected_vertex;
    return transformToWorldSpace(
        {.x = point.transformed_x, .y = point.transformed_y, .z = point.transformed_z}, matrix);
}

std::vector<CVector3i> getWorldPositions(std::span<const SRenderVertex> vertices,
                                         const engine::CMatrix &matrix) {
    std::vector<CVector3i> world;
    world.reserve(vertices.size());
    for (const SRenderVertex &vertex : vertices) {
        world.push_back(getWorldPosition(vertex, matrix));
    }
    return world;
}

// The vector through the matrix's columns, each product's 16.16 kept apart as SHRD leaves it.
CVector3i turnByColumns(const common::CMatrix3x3i &matrix, const CVector3i &vector) {
    const auto column = [&](int CVector3i::*axis) {
        return wrappingAdd(wrappingAdd(common::fixedMultiply(matrix.m[0].*axis, vector.x),
                                       common::fixedMultiply(matrix.m[1].*axis, vector.y)),
                           common::fixedMultiply(matrix.m[2].*axis, vector.z));
    };
    return {.x = column(&CVector3i::x), .y = column(&CVector3i::y), .z = column(&CVector3i::z)};
}

// A model's normal turned into the world: through the model's transform into the eye, and back
// out by the camera's inverse.
CVector3i turnToWorld(const CVector3i &normal, const engine::CMatrix &matrix) {
    return turnByColumns(matrix.getInverseMatrix(),
                         turnByColumns(matrix.getTransformMatrix(), normal));
}

// The first `count` vertices' places in the world, and each one's normal: the faces' normals it
// is a corner of, summed, in world space.
struct SVertexNormals {
    std::vector<CVector3i> world;
    std::vector<CVector3i> normals;
};

SVertexNormals getVertexNormals(std::span<const SRenderVertex> buffer, std::size_t count,
                                std::span<const SFaceCorners> faces,
                                const engine::CMatrix &matrix) {
    SVertexNormals lit{.world = getWorldPositions(buffer.first(count), matrix), .normals = {}};
    std::vector<CVector3f> sums(count);
    for (const SFaceCorners &face : faces) {
        const CVector3f normal = getFaceNormal(lit.world[face.corner[0]], lit.world[face.corner[1]],
                                               lit.world[face.corner[2]]);
        for (std::size_t i = 0; i < face.count; ++i) {
            addTo(sums[face.corner.at(i)], normal);
        }
    }
    lit.normals.reserve(count);
    for (const CVector3f &sum : sums) {
        lit.normals.push_back(toUnitNormal(sum));
    }
    return lit;
}

// The colour over the level in 16.16, as the original divided it: the magnitude's whole part
// capped, its fraction from the remainder, and the sign put back by flipping the bits.
int divideByLevel(int colour, int level) {
    const std::uint32_t sign = static_cast<std::uint32_t>(colour) >> kSignShift == 0 ? 0U : ~0U;
    const std::uint32_t magnitude = static_cast<std::uint32_t>(colour) ^ sign;
    const auto divisor = static_cast<std::uint32_t>(level);
    const std::uint32_t whole = std::min(magnitude / divisor, kMaxRatioWhole);
    const auto fraction = static_cast<std::uint32_t>(
        ((std::uint64_t{magnitude % divisor} << kWordBits) / divisor) >> kFixedShift);
    return static_cast<int>(((whole << kFixedShift) | fraction) ^ sign);
}

[[nodiscard]] bool isSpotlightNamed(const C3DSLight &light, std::string_view light_name) {
    return light.getLightType() == C3DSLight::kSpotlightType &&
           common::equalsIgnoringAsciiCase(light.getName(), light_name);
}

} // namespace

// nocedit 0x0056e7c0
void CDemonSet::rotateVerticies(std::span<const CVector3i> input_vertices) {
    const std::span<SRenderVertex> buffer = owners_.renderer.getVertexBuffer();
    checkVertexCount("rotateVerticies - tried to rotate", static_cast<int>(input_vertices.size()),
                     buffer.size());
    owners_.renderer.enableFaceCapture(true);
    bool all_in_view = true;
    for (std::size_t i = 0; i < input_vertices.size(); ++i) {
        owners_.special.transformAndProjectPoint(buffer[i].projected_vertex, input_vertices[i]);
        all_in_view = all_in_view && buffer[i].projected_vertex.screen_x >= 0;
    }
    if (all_in_view) {
        owners_.renderer.enableFaceCapture(false);
    }
    pushScreenBoundsToCamera(static_cast<int>(input_vertices.size()));
}

// The box starts inside out, each side at the view's opposite edge, so with no vertex in it the
// rectangle is empty. A vertex out of view reaches where it projects along an axis it is in view
// on, and the view's edge on a side it is past.
// nocedit 0x0056e5d0
void CDemonSet::pushScreenBoundsToCamera(int vertex_count) const {
    CDemonCamera *const camera = owners_.light_owners.camera.tables.kept_camera;
    if (camera == nullptr) {
        return;
    }
    const engine::SProjectionParams &view = owners_.two_d.getProjection();
    int min_x = view.center_x_fixed + view.half_width_fixed;
    int max_x = view.center_x_fixed - view.half_width_fixed;
    int min_y = view.center_y_fixed - view.neg_half_height_fixed;
    int max_y = view.center_y_fixed + view.neg_half_height_fixed;
    const auto widen = [](int &low, int &high, int eye, int depth, int half, int centre) {
        if (-depth < eye && eye < depth) {
            const auto at = static_cast<int>((std::int64_t{eye} * half) / depth) + centre;
            high = std::max(high, at);
            low = std::min(low, at);
        }
    };
    const std::span<const SRenderVertex> buffer = owners_.renderer.getVertexBuffer();
    for (const SRenderVertex &vertex :
         buffer.first(static_cast<std::size_t>(std::max(vertex_count, 0)))) {
        const platform::SProjectedVertex &point = vertex.projected_vertex;
        if (point.screen_x >= 0) {
            min_x = std::min(min_x, point.screen_x);
            max_x = std::max(max_x, point.screen_x);
            min_y = std::min(min_y, point.screen_y);
            max_y = std::max(max_y, point.screen_y);
            continue;
        }
        const int depth = point.transformed_z;
        widen(min_x, max_x, point.transformed_x, depth, view.half_width_fixed, view.center_x_fixed);
        widen(min_y, max_y, point.transformed_y, depth, view.neg_half_height_fixed,
              view.center_y_fixed);
        if (depth <= point.transformed_x) {
            max_x = view.center_x_fixed + view.half_width_fixed;
        }
        if (point.transformed_x <= -depth) {
            min_x = view.center_x_fixed - view.half_width_fixed;
        }
        if (depth <= point.transformed_y) {
            min_y = view.center_y_fixed + view.neg_half_height_fixed;
        }
        if (point.transformed_y <= -depth) {
            max_y = view.center_y_fixed - view.neg_half_height_fixed;
        }
    }
    camera->pushRect({.x_min = min_x >> kScreenFractionBits,
                      .x_max = max_x >> kScreenFractionBits,
                      .y_min = min_y >> kScreenFractionBits,
                      .y_max = max_y >> kScreenFractionBits});
}

// The original used the polygons' planes as scratch space for the face normals, as floats.
// Nothing reads them as planes: every caller draws them with plane culling off or zeroes them.
// Nothing sets the original's third quality mode, which lit by full light and the flat colour.
// deferred: the quality modes the actors set, the flat colour alone for CGargoyle::renderOpaque
//   and full light for CMuzzleFlash::render, with those renders and a flat colour mode
// deferred: the cached mirror colour, with cacheMirrorLighting
// deferred: skipping small normals' normalisation while skip_normal_normalization is set, with
//   CSvetlana::renderOpaque
// deferred: packed quad face lists, with the callers that pass them
// nocedit 0x0056eac0
// bw1 0x00553440
// bw2 0x00532190
void CDemonSet::lightVerticies(int vertex_count,
                               std::span<const platform::SMRGLPrimitiveQuad> polygons,
                               std::span<const CVector3i> vertex_normals) {
    const std::span<SRenderVertex> buffer = owners_.renderer.getVertexBuffer();
    checkVertexCount("lightVerticies - tried to light", vertex_count, buffer.size());
    // The shadow pass draws only depths, so the colours are left alone.
    if (owners_.renderer.isShadowPass() != 0) {
        return;
    }
    const auto count = static_cast<std::size_t>(vertex_count);
    const std::span<SRenderVertex> vertices = buffer.first(count);
    if (lighting_quality_ != ELightingQuality::kNormal) {
        lightByQuality(vertices);
        return;
    }
    if (disable_directional_lighting_) {
        lightWithoutNormals(vertices);
        return;
    }
    if (!vertex_normals.empty()) {
        // The quick light takes the normals as they are, and needs no places.
        std::vector<CVector3i> world(count);
        const std::span<const CVector3i> given = vertex_normals.first(count);
        std::vector<CVector3i> normals(given.begin(), given.end());
        if (!quick_lighting_) {
            world = getWorldPositions(vertices, owners_.matrix);
            for (CVector3i &normal : normals) {
                normal = turnToWorld(normal, owners_.matrix);
            }
        }
        lightByNormals(vertices, world, normals);
        return;
    }
    if (polygons.empty()) {
        lightWithoutNormals(vertices);
        return;
    }
    std::vector<SFaceCorners> faces;
    faces.reserve(polygons.size());
    for (const platform::SMRGLPrimitiveQuad &poly : polygons) {
        // A quad's fourth corner shares the normal; a polygon of more only its first three do.
        SFaceCorners face{.count = poly.vertices.size() == 4 ? 4U : 3U};
        for (std::size_t i = 0; i < face.count; ++i) {
            face.corner.at(i) = static_cast<std::size_t>(poly.vertices[i].vertex_index);
        }
        faces.push_back(face);
    }
    const SVertexNormals lit = getVertexNormals(buffer, count, faces, owners_.matrix);
    lightByNormals(vertices, lit.world, lit.normals);
}

// The triangle list's branch of the function above, for a skinned model's packed triangles,
// lighting by the same modes.
// unverified: the face normals' float roundings, which reuse the quads' and may round an edge
//   the original kept whole, by running the test against nocedit's own code
// nocedit 0x0056eac0
void CDemonSet::lightVerticies(int vertex_count, std::span<const platform::SInputFace> faces) {
    const std::span<SRenderVertex> buffer = owners_.renderer.getVertexBuffer();
    checkVertexCount("lightVerticies - tried to light", vertex_count, buffer.size());
    if (owners_.renderer.isShadowPass() != 0) {
        return;
    }
    const auto count = static_cast<std::size_t>(vertex_count);
    const std::span<SRenderVertex> vertices = buffer.first(count);
    if (lighting_quality_ != ELightingQuality::kNormal) {
        lightByQuality(vertices);
        return;
    }
    if (disable_directional_lighting_ || faces.empty()) {
        lightWithoutNormals(vertices);
        return;
    }
    if (faces.size() > kMaxPackedFaces) {
        common::displayErrorAndQuit("Too many normals on this packed tri list");
    }
    std::vector<SFaceCorners> corners;
    corners.reserve(faces.size());
    for (const platform::SInputFace &face : faces) {
        const platform::STrianglePackedIndices &indices = face.vertex_indices;
        corners.push_back(
            {.corner = {indices.vertex_index_0, indices.vertex_index_1, indices.vertex_index_2, 0},
             .count = 3});
    }
    const SVertexNormals lit = getVertexNormals(buffer, count, corners, owners_.matrix);
    lightByNormals(vertices, lit.world, lit.normals);
}

// While the backdrop's depths are taken every vertex is black; otherwise white. The fog is
// cleared with the alpha.
void CDemonSet::lightByQuality(std::span<SRenderVertex> vertices) {
    const int level = lighting_black_ ? 0 : kBrightest;
    for (SRenderVertex &vertex : vertices) {
        vertex.r = level;
        vertex.g = level;
        vertex.b = level;
        vertex.a = 0;
    }
    owners_.light_owners.camera.tables.perspective_reciprocal = 0;
}

void CDemonSet::lightWithoutNormals(std::span<SRenderVertex> vertices) {
    for (SRenderVertex &vertex : vertices) {
        lightVertexColor(getWorldPosition(vertex, owners_.matrix), std::nullopt, vertex);
        vertex.a = owners_.light_owners.camera.tables.perspective_reciprocal;
    }
}

void CDemonSet::lightByNormals(std::span<SRenderVertex> vertices,
                               std::span<const CVector3i> world_positions,
                               std::span<const CVector3i> normals) {
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        lightVertexColor(world_positions[i], normals[i], vertices[i]);
        vertices[i].a = owners_.light_owners.camera.tables.perspective_reciprocal;
    }
}

// Outside the quick light, the spatial lights' level gains the coronas' glow on a surface facing
// the camera's side of the set, and is tinted by the omni lights reaching what is lit, or else
// takes the coronas' glow whole; while the backdrop is drawn each colour is taken over the
// light without the normal. The level picks its gamma-corrected value, black until a gamma is
// set as the original's table was. The original read before its table for a level below none,
// which is none here.
// nocedit 0x0056ddb0
// bw1 0x00552710
// bw2 0x00531460
// bw3 0x005380a0
void CDemonSet::lightVertexColor(const CVector3i &world_position,
                                 const std::optional<CVector3i> &surface_normal,
                                 SRenderVertex &vertex) {
    if (quick_lighting_) {
        if (!surface_normal) {
            common::displayErrorAndQuit(
                "CDemonSet::lightVertexColor - Quick light mode with no normal");
        }
        const int facing = wrappingSubtract(
            0,
            wrappingAdd(wrappingAdd(common::fixedMultiply(light_direction_.x, surface_normal->x),
                                    common::fixedMultiply(light_direction_.y, surface_normal->y)),
                        common::fixedMultiply(light_direction_.z, surface_normal->z)));
        const int level =
            std::min(wrappingAdd(std::max(facing, 0), ambient_base_quick_), kBrightest);
        vertex.r = common::fixedMultiply(flat_color_.r, level);
        vertex.g = common::fixedMultiply(flat_color_.g, level);
        vertex.b = common::fixedMultiply(flat_color_.b, level);
        vertex.a = owners_.light_owners.camera.tables.perspective_reciprocal;
        return;
    }
    int level = calculateSpatialLighting(world_position, surface_normal);
    const int glow = owners_.camera.getCoronaBlendFactor();
    if (glow > 0 && surface_normal) {
        const int facing_glow = std::min(glow, kMaxCoronaGlow);
        const CVector3i origin = owners_.matrix.getCameraOrigin();
        const int across = common::fixedMultiply(facing_glow, surface_normal->x);
        const int along = common::fixedMultiply(facing_glow, surface_normal->z);
        level = wrappingAdd(level, origin.x < 0 ? wrappingSubtract(0, across) : across);
        level = wrappingAdd(level, origin.z < 0 ? wrappingSubtract(0, along) : along);
        level = std::max(level, 0);
    }
    const auto tinted = [&](int tint) {
        return wrappingAdd(common::fixedMultiply(level, tint), glow);
    };
    const bool omni_lit = !lit_by_omni_lights_.empty();
    const int lit = wrappingAdd(level, glow);
    std::array<int, 3> colour{
        common::fixedMultiply(omni_lit ? tinted(omni_tint_.r) : lit, flat_color_.r),
        common::fixedMultiply(omni_lit ? tinted(omni_tint_.g) : lit, flat_color_.g),
        common::fixedMultiply(omni_lit ? tinted(omni_tint_.b) : lit, flat_color_.b)};
    if (directional_light_ratio_) {
        const int unfaced =
            wrappingAdd(calculateSpatialLighting(world_position, std::nullopt), glow);
        if (unfaced > 0) {
            for (int &channel : colour) {
                channel = divideByLevel(channel, unfaced);
            }
        }
    }
    const auto value = [this](int channel) {
        const auto index = static_cast<std::size_t>(std::clamp(channel, 0, kBrightest));
        return index < intensity_to_value_.size() ? intensity_to_value_[index] : 0;
    };
    vertex.r = value(colour[0]);
    vertex.g = value(colour[1]);
    vertex.b = value(colour[2]);
}

// nocedit 0x00570f10
std::optional<SSpotlight> CDemonSet::addLightFilter(std::string_view light_name) const {
    std::size_t index = 0;
    for (const C3DSLight &light : lights_) {
        if (light.getLightType() != C3DSLight::kSpotlightType) {
            continue;
        }
        if (isSpotlightNamed(light, light_name)) {
            return SSpotlight{.light = &light, .index = index};
        }
        ++index;
    }
    return std::nullopt;
}

// In mode 0, as the script's addLightFilter adds it.
void CDemonSet::addSpotlightFilter(std::string_view light_name, std::string_view filter_name,
                                   float duration) {
    for (C3DSLight &light : lights_) {
        if (isSpotlightNamed(light, light_name)) {
            light.addFilter(filter_name, duration, 0, owners_.filter_cache);
            return;
        }
    }
}

} // namespace nocturne::core
