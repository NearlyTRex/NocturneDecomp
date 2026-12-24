#include "common/error/error.h"
#include "common/math/vector3i.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/actorarchive.h"
#include "core/actor/savetext.h"
#include "core/bodypart/bodypart.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/gore/bloodtype.h"
#include "platform/mrglprimitivequad.h"
#include "platform/mrgltexturebasic.h"
#include "platform/mrglvertex.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <string>
#include <utility>

namespace nocturne::core {

namespace {

// The versions that first held each field after the geometry.
constexpr int kPhysicsVersion = 2;
constexpr int kLookVersion = 3;
constexpr int kBackgroundVersion = 4;
constexpr int kPickupVersion = 5;
constexpr std::size_t kCorners = 3;

std::size_t toSize(int count) {
    return static_cast<std::size_t>(std::max(count, 0));
}

} // namespace

// The original turned a part it read to lie closest along its z again, though its box was read as
// turned before, so one still falling jumped to the other turn; it was turned when it was made.
// It also lost the stakes and fires on it, which no version saves.
// nocedit 0x00419880
// nocturne 0x00416570
// bw1 0x004193c0
// bw2 0x00415f50
// bw3 0x00414fd0
void CBodyPart::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    auto vertex_count = static_cast<int>(vertices_.size());
    auto face_count = static_cast<int>(faces_.size());
    auto texture_count = static_cast<int>(textures_.size());
    actor_archive.archiveInteger(vertex_count, "vertexCount");
    actor_archive.archiveInteger(face_count, "triCount");
    actor_archive.archiveInteger(texture_count, "textureCount");
    if (actor_archive.isWriting()) {
        writeGeometry(actor_archive.getSave());
    } else {
        readGeometry(actor_archive.getScanner(), toSize(vertex_count), toSize(face_count),
                     toSize(texture_count));
    }
    const int version = actor_archive.getSavedVersion(kType);
    if (version >= kPhysicsVersion) {
        actor_archive.archiveBox(physics_box_, "simBox");
        actor_archive.archiveActor(carrier_, "carriedByActor");
    }
    if (version >= kLookVersion) {
        int blood_type = std::to_underlying(blood_type_);
        actor_archive.archiveInteger(blood_type, "bloodType");
        blood_type_ = toBloodType(blood_type);
        actor_archive.archiveFlag(dont_use_normals_, "dontUseNormals");
        actor_archive.archiveFlag(transparent_geometry_, "transparentGeometryFlag");
    }
    if (version >= kBackgroundVersion) {
        actor_archive.archiveEnum(background_, "renderInBackground");
    }
    if (version >= kPickupVersion) {
        actor_archive.archiveFlag(dont_pick_me_up_, "dontPickMeUp");
    }
}

// A vertex a line, a face a line, its texture then its corners, and a quoted texture a line. The
// original read past its tables for a face with a corner or a texture they don't hold.
void CBodyPart::readGeometry(common::CTextScanner &scanner, std::size_t vertex_count,
                             std::size_t face_count, std::size_t texture_count) {
    vertices_.assign(vertex_count, {});
    for (common::CVector3i &vertex : vertices_) {
        common::scanFormat(scanner, " %d,%d,%d\n", vertex.x, vertex.y, vertex.z);
    }
    platform::SMRGLPrimitiveQuad triangle;
    triangle.vertices.resize(kCorners);
    faces_.assign(face_count, triangle);
    face_textures_.assign(face_count, 0);
    for (std::size_t i = 0; i < face_count; ++i) {
        platform::SMRGLVertex &a = faces_[i].vertices[0];
        platform::SMRGLVertex &b = faces_[i].vertices[1];
        platform::SMRGLVertex &c = faces_[i].vertices[2];
        common::scanFormat(scanner, " %d, %d,%d,%d, %d,%d,%d, %d,%d,%d\n", face_textures_[i],
                           a.vertex_index, a.texture_u, a.texture_v, b.vertex_index, b.texture_u,
                           b.texture_v, c.vertex_index, c.texture_u, c.texture_v);
        const bool held =
            std::cmp_less(face_textures_[i], texture_count) &&
            std::min({face_textures_[i], a.vertex_index, b.vertex_index, c.vertex_index}) >= 0 &&
            std::cmp_less(std::max({a.vertex_index, b.vertex_index, c.vertex_index}), vertex_count);
        if (!held) {
            common::displayErrorAndQuit(
                std::format("Body part \"{}\" doesn't hold all of its face {}", getActorName(), i));
        }
    }
    textures_.assign(texture_count, {});
    for (platform::SMRGLTextureBasic &texture : textures_) {
        common::scanFormat(scanner, " \"%[^\"]\"\n", texture.texture_name);
    }
    if (!destroyIfEmpty()) {
        centreGeometry();
        calculateNormals();
        setupPhysicsBox();
    }
}

void CBodyPart::writeGeometry(CSaveText &save) const {
    for (const common::CVector3i &vertex : vertices_) {
        save.write(std::format("\t{},{},{}\n", vertex.x, vertex.y, vertex.z));
    }
    for (std::size_t i = 0; i < faces_.size(); ++i) {
        std::string line = std::format("\t{}", face_textures_[i]);
        for (const platform::SMRGLVertex &corner : faces_[i].vertices) {
            line +=
                std::format(", {},{},{}", corner.vertex_index, corner.texture_u, corner.texture_v);
        }
        save.write(line + "\n");
    }
    for (const platform::SMRGLTextureBasic &texture : textures_) {
        save.write(std::format("\t\"{}\"\n", texture.texture_name));
    }
}

} // namespace nocturne::core
