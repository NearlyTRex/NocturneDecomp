#include "core/gore/gore.h"

#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "engine/drender/demonrenderer.h"
#include "platform/mrgltexturebasic.h"

#include <cstddef>
#include <format>
#include <span>

namespace nocturne::core {
namespace {

// A count, then each of that many into the pool, the last of them kept when it holds fewer; the
// text's end stops it early.
template <typename T, std::size_t Size>
void loadEach(common::CTextScanner &scanner, CRingPool<T, Size> &pool) {
    const int count = scanner.scanInteger().value_or(0);
    scanner.skipLine();
    for (int i = 0; i < count && !scanner.atEnd(); ++i) {
        pool.take().load(scanner);
    }
}

template <typename T>
void saveEach(CSaveText &save, std::span<const T> items) {
    save.write(std::format("{}\n", items.size()));
    for (const T &item : items) {
        item.save(save);
    }
}

} // namespace

// nocedit 0x004ed730
// nocturne 0x004afd80
// bw1 0x004e5bd0
// bw2 0x004c93c0
// bw3 0x004ce530
CGore::CGore(const SGoreOwners &owners) : owners_(owners) {
    for (std::size_t shape = 0; shape < CBloodSplat::kShapeCount; ++shape) {
        splat_textures_.at(shape).texture_name = std::format("BHSP{}.RAW", shape + 1);
        for (std::size_t frame = 0; frame < CBloodSplat::kFrameCount; ++frame) {
            splat_frame_textures_.at((shape * CBloodSplat::kFrameCount) + frame).texture_name =
                std::format("BVSP{}-{:02}.RAW", shape + 1, frame + 1);
        }
    }
    for (std::size_t shape = 0; shape < CBloodPool::kShapeCount; ++shape) {
        for (std::size_t frame = 0; frame < CBloodPool::kFrameCount; ++frame) {
            pool_frame_textures_.at((shape * CBloodPool::kFrameCount) + frame).texture_name =
                std::format("BPOL{}-{:02}.RAW", shape + 1, frame + 1);
        }
    }
}

// nocedit 0x004ede60
// nocturne 0x004b04b0
// bw1 0x004e6310
// bw2 0x004c9b00
// bw3 0x004cec70
void CGore::loadAssets() {
    engine::CDemonRenderer &renderer = owners_.renderer;
    renderer.captureTexture(blood_particle_texture_);
    for (platform::SMRGLTextureBasic &texture : splat_textures_) {
        renderer.captureTexture(texture);
    }
    for (platform::SMRGLTextureBasic &texture : splat_frame_textures_) {
        renderer.captureTexture(texture);
    }
    for (platform::SMRGLTextureBasic &texture : pool_frame_textures_) {
        renderer.captureTexture(texture);
    }
    renderer.captureTexture(footstep_texture_);
}

// nocedit 0x004ee290
// nocturne 0x004b08d0
// bw1 0x004e6730
// bw2 0x004c9f20
// bw3 0x004cf0c0
void CGore::save(CSaveText &save) const {
    save.write("--- Gore ---\n");
    saveEach(save, getPools());
    saveEach(save, getSplats());
}

// The original wrote past the end of its pools for a count larger than they hold, and gave the
// next blood made the place of the first it read.
// nocedit 0x004ee1e0
// nocturne 0x004b0820
// bw1 0x004e6680
// bw2 0x004c9e70
// bw3 0x004cf010
void CGore::load(common::CTextScanner &scanner) {
    scanner.skipLine();
    loadEach(scanner, pools_);
    loadEach(scanner, splats_);
}

std::span<const CBloodParticle> CGore::getParticles() const {
    return particles_.getUsed();
}

std::span<const CBloodSplat> CGore::getSplats() const {
    return splats_.getUsed();
}

std::span<const CBloodPool> CGore::getPools() const {
    return pools_.getUsed();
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
