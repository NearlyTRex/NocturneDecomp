#include "core/gore/gore.h"

#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrgltexturebasic.h"

#include <cstddef>
#include <cstdint>
#include <format>
#include <span>

namespace nocturne::core {
namespace {

// The lines each blood pool and each splat is saved on.
constexpr int kPoolLines = 3;
constexpr int kSplatLines = 4;

// A count, then that many entries of so many lines, passed over; the text's end stops it early.
void skipEntries(common::CTextScanner &scanner, int lines_each) {
    const std::int64_t count = scanner.scanInteger().value_or(0);
    scanner.skipLine();
    for (std::int64_t line = 0; line < count * lines_each && !scanner.atEnd(); ++line) {
        scanner.skipLine();
    }
}

} // namespace

// deferred: the blood particles, splats, pools and footsteps emptied and their counts zeroed
//   (reset), with CGore::reset and the gore's spawners
// nocedit 0x004ed730
CGore::CGore(engine::CDemonRenderer &renderer) : renderer_(renderer) {
    for (std::size_t shape = 0; shape < kSplatShapeCount; ++shape) {
        splat_textures_.at(shape).texture_name = std::format("BHSP{}.RAW", shape + 1);
        for (std::size_t frame = 0; frame < kSplatFrameCount; ++frame) {
            splat_frame_textures_.at((shape * kSplatFrameCount) + frame).texture_name =
                std::format("BVSP{}-{:02}.RAW", shape + 1, frame + 1);
        }
        for (std::size_t frame = 0; frame < kPoolFrameCount; ++frame) {
            pool_frame_textures_.at((shape * kPoolFrameCount) + frame).texture_name =
                std::format("BPOL{}-{:02}.RAW", shape + 1, frame + 1);
        }
    }
}

// nocedit 0x004ede60
void CGore::loadAssets() {
    renderer_.captureTexture(blood_particle_texture_);
    for (platform::SMRGLTextureBasic &texture : splat_textures_) {
        renderer_.captureTexture(texture);
    }
    for (platform::SMRGLTextureBasic &texture : splat_frame_textures_) {
        renderer_.captureTexture(texture);
    }
    for (platform::SMRGLTextureBasic &texture : pool_frame_textures_) {
        renderer_.captureTexture(texture);
    }
    renderer_.captureTexture(footstep_texture_);
}

// There are none of either yet, so both counts are 0.
// deferred: each blood pool and splat (CBloodPool::save, CBloodSplat::save), with the gore's
//   spawners (createBloodPool, createGroundBloodSplat and createWallBloodSplat), which make them
// nocedit 0x004ee290
// bw1 0x004e6730
// bw2 0x004c9f20
// bw3 0x004cf0c0
void CGore::save(CSaveText &save) {
    save.write("--- Gore ---\n0\n0\n");
}

// No blood pool or splat is kept yet, so each is passed over. BW3's have one more number on their
// first line, which leaves their lines as many.
// deferred: each blood pool and splat, with CBloodPool::load, CBloodSplat::load and the gore's
//   spawners (createBloodPool, createGroundBloodSplat and createWallBloodSplat)
// nocedit 0x004ee1e0
// bw1 0x004e6680
// bw2 0x004c9e70
// bw3 0x004cf010
void CGore::load(common::CTextScanner &scanner) {
    scanner.skipLine();
    skipEntries(scanner, kPoolLines);
    skipEntries(scanner, kSplatLines);
}

const platform::SMRGLTextureBasic &CGore::getBloodParticleTexture() const {
    return blood_particle_texture_;
}

std::span<const platform::SMRGLTextureBasic> CGore::getSplatTextures() const {
    return splat_textures_;
}

std::span<const platform::SMRGLTextureBasic> CGore::getSplatFrameTextures() const {
    return splat_frame_textures_;
}

std::span<const platform::SMRGLTextureBasic> CGore::getPoolFrameTextures() const {
    return pool_frame_textures_;
}

const platform::SMRGLTextureBasic &CGore::getFootstepTexture() const {
    return footstep_texture_;
}

} // namespace nocturne::core
