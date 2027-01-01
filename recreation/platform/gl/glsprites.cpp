#include "platform/gl/glsprites.h"

#include "common/image/premultiply.h"
#include "common/render/polygonbatch.h"
#include "platform/gl/gldevice.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace nocturne::platform::gl {
namespace {

// Between images on the sheet, so a smoothed edge stays off its neighbour.
constexpr int kSheetGap = 1;
constexpr float kHalfPixel = 0.5F;

// Round the rectangle from its top left, each corner as shares across and down.
struct SCorner {
    float across = 0.0F;
    float down = 0.0F;
};
constexpr std::array<SCorner, 4> kCorners = {{{.across = 0.0F, .down = 0.0F},
                                              {.across = 1.0F, .down = 0.0F},
                                              {.across = 1.0F, .down = 1.0F},
                                              {.across = 0.0F, .down = 1.0F}}};

common::SPipelineState getState(const SSprite &sprite, bool textured) {
    const common::ETextureFilter filter = sprite.filter == ESpriteFilter::Linear
                                              ? common::ETextureFilter::Linear
                                              : common::ETextureFilter::Nearest;
    common::SPipelineState state;
    state.texture_enabled = textured;
    state.modulate_texture_alpha = textured;
    state.blend_enabled = true;
    // The colours are scaled by their alpha already.
    state.source_blend = common::EBlendFactor::One;
    state.destination_blend = sprite.blend == ESpriteBlend::Add
                                  ? common::EBlendFactor::One
                                  : common::EBlendFactor::InverseSourceAlpha;
    state.min_filter = filter;
    state.mag_filter = filter;
    return state;
}

} // namespace

CGlSprites::CGlSprites(const SGlApi &gl, CGlDevice &device) : gl_(gl), device_(device) {}

CGlSprites::~CGlSprites() {
    release();
}

std::optional<SSpriteImage> CGlSprites::findImage(std::uint64_t key) {
    const auto found = kept_.find(key);
    if (found == kept_.end()) {
        return std::nullopt;
    }
    found->second.last_used = ++clock_;
    return found->second.image;
}

SSpriteImage CGlSprites::keepImage(std::uint64_t key, const common::SExtent &size,
                                   std::span<const std::uint32_t> pixels) {
    const GLuint texture = makeTexture(size, pixels);
    if (picture_count_ == kPictureCapacity) {
        letGoOfOldestPicture();
    }
    ++picture_count_;
    const auto width = static_cast<float>(size.width);
    const auto height = static_cast<float>(size.height);
    const SSpriteImage image{.texture = texture,
                             .left = 0.0F,
                             .top = 0.0F,
                             .width = width,
                             .height = height,
                             .texture_width = width,
                             .texture_height = height};
    kept_[key] = {.image = image, .on_sheet = false, .last_used = ++clock_};
    return image;
}

SSpriteImage CGlSprites::keepSmallImage(std::uint64_t key, const common::SExtent &size,
                                        std::span<const std::uint32_t> pixels) {
    if (size.width > kSheetSide || size.height > kSheetSide) {
        return keepImage(key, size, pixels);
    }
    if (sheet_.texture == 0) {
        sheet_.texture = makeTexture({.width = kSheetSide, .height = kSheetSide}, {});
    }
    const common::SPoint place = placeOnSheet(size);
    // The batch still draws with the binding this moves.
    device_.flush();
    gl_.ActiveTexture(GL_TEXTURE0);
    gl_.BindTexture(GL_TEXTURE_2D, sheet_.texture);
    gl_.PixelStorei(GL_UNPACK_ALIGNMENT, 4);
    gl_.TexSubImage2D(GL_TEXTURE_2D, 0, place.x, place.y, size.width, size.height, GL_BGRA,
                      GL_UNSIGNED_BYTE, pixels.data());
    device_.invalidate();
    const SSpriteImage image{.texture = sheet_.texture,
                             .left = static_cast<float>(place.x),
                             .top = static_cast<float>(place.y),
                             .width = static_cast<float>(size.width),
                             .height = static_cast<float>(size.height),
                             .texture_width = static_cast<float>(kSheetSide),
                             .texture_height = static_cast<float>(kSheetSide)};
    kept_[key] = {.image = image, .on_sheet = true, .last_used = ++clock_};
    return image;
}

void CGlSprites::drawSprite(const SSprite &sprite, const SSpriteImage &image) {
    openRun(sprite, image.texture);
    addQuad(sprite, image);
}

void CGlSprites::drawSolidSprite(const SSprite &sprite) {
    openRun(sprite, 0);
    addQuad(sprite, {.texture_width = 1.0F, .texture_height = 1.0F});
}

// A slanted strip a pixel thick across the way the line runs furthest, through the middles of its
// end pixels: it covers the middle of one pixel at each step, the one nearest the line.
void CGlSprites::drawLine(const SSpriteLine &line) {
    openRun({}, 0);
    const auto run_x = static_cast<float>(line.x2 - line.x1);
    const auto run_y = static_cast<float>(line.y2 - line.y1);
    const bool shallow = std::abs(run_x) > std::abs(run_y);
    // From the left end, or the upper.
    const bool backward = shallow ? run_x < 0.0F : run_y < 0.0F;
    const auto first_x = static_cast<float>(backward ? line.x2 : line.x1);
    const auto first_y = static_cast<float>(backward ? line.y2 : line.y1);
    const auto last_x = static_cast<float>(backward ? line.x1 : line.x2);
    const auto last_y = static_cast<float>(backward ? line.y1 : line.y2);
    const auto cut_first = static_cast<float>(backward ? line.left_out_last : line.left_out_first);
    const auto cut_last = static_cast<float>(backward ? line.left_out_first : line.left_out_last);
    const std::uint32_t color = common::premultiply(line.color);
    const auto corner = [color](float x, float y) {
        return common::SScreenVertex{
            .x = x, .y = y, .z = 0.0F, .rhw = 1.0F, .diffuse = color, .specular = 0};
    };
    if (shallow) {
        const float step = run_y / run_x;
        const float from = first_x + cut_first;
        const float to = last_x - cut_last + 1.0F;
        const float left = first_y + (step * (cut_first - kHalfPixel));
        const float right = last_y - (step * (cut_last - kHalfPixel));
        addCorners(std::array{corner(from, left), corner(to, right), corner(to, right + 1.0F),
                              corner(from, left + 1.0F)});
        return;
    }
    // A single pixel runs no way at all.
    const float step = run_y == 0.0F ? 0.0F : run_x / run_y;
    const float from = first_y + cut_first;
    const float to = last_y - cut_last + 1.0F;
    const float top = first_x + (step * (cut_first - kHalfPixel));
    const float bottom = last_x - (step * (cut_last - kHalfPixel));
    addCorners(std::array{corner(top, from), corner(top + 1.0F, from), corner(bottom + 1.0F, to),
                          corner(bottom, to)});
}

void CGlSprites::endRun() {
    run_.reset();
}

void CGlSprites::release() {
    for (const auto &[key, kept] : kept_) {
        if (!kept.on_sheet) {
            gl_.DeleteTextures(1, &kept.image.texture);
        }
    }
    if (sheet_.texture != 0) {
        gl_.DeleteTextures(1, &sheet_.texture);
    }
    kept_.clear();
    picture_count_ = 0;
    sheet_ = {};
    run_.reset();
}

GLuint CGlSprites::makeTexture(const common::SExtent &size, std::span<const std::uint32_t> pixels) {
    device_.flush();
    GLuint texture = 0;
    gl_.GenTextures(1, &texture);
    gl_.ActiveTexture(GL_TEXTURE0);
    gl_.BindTexture(GL_TEXTURE_2D, texture);
    gl_.PixelStorei(GL_UNPACK_ALIGNMENT, 4);
    gl_.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, size.width, size.height, 0, GL_BGRA,
                   GL_UNSIGNED_BYTE, pixels.data());
    // One level, said outright, or a sampler finds the texture incomplete.
    gl_.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
    gl_.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    device_.invalidate();
    return texture;
}

void CGlSprites::letGoOfOldestPicture() {
    // Everything on the sheet is newer than any picture here.
    const auto oldest = std::ranges::min_element(kept_, {}, [this](const auto &entry) {
        return entry.second.on_sheet ? clock_ + 1 : entry.second.last_used;
    });
    gl_.DeleteTextures(1, &oldest->second.image.texture);
    kept_.erase(oldest);
    --picture_count_;
}

common::SPoint CGlSprites::placeOnSheet(const common::SExtent &size) {
    if (sheet_.x + size.width > kSheetSide) {
        sheet_.y += sheet_.row_height;
        sheet_.x = 0;
        sheet_.row_height = 0;
    }
    if (sheet_.y + size.height > kSheetSide) {
        clearSheet();
    }
    const common::SPoint place{.x = sheet_.x, .y = sheet_.y};
    sheet_.x += size.width + kSheetGap;
    sheet_.row_height = std::max(sheet_.row_height, size.height + kSheetGap);
    return place;
}

void CGlSprites::clearSheet() {
    std::erase_if(kept_, [](const auto &entry) { return entry.second.on_sheet; });
    sheet_ = {.texture = sheet_.texture};
}

void CGlSprites::openRun(const SSprite &sprite, GLuint texture) {
    CGlPipeline &pipeline = device_.getPipeline();
    SRun run{
        .state = getState(sprite, texture != 0), .texture = texture, .epoch = pipeline.getEpoch()};
    if (run_ == run) {
        return;
    }
    device_.beginSprites();
    pipeline.apply(run.state);
    device_.bindTexture(texture);
    run.epoch = pipeline.getEpoch();
    run_ = run;
}

void CGlSprites::addQuad(const SSprite &sprite, const SSpriteImage &image) {
    const std::uint32_t color = common::premultiply(sprite.color);
    std::array<common::SScreenVertex, kCorners.size()> corners;
    std::ranges::transform(kCorners, corners.begin(), [&](const SCorner &corner) {
        return common::SScreenVertex{
            .x = sprite.x + (corner.across * sprite.width),
            .y = sprite.y + (corner.down * sprite.height),
            .z = 0.0F,
            .rhw = 1.0F,
            .diffuse = color,
            .specular = 0,
            .u = (image.left + (corner.across * image.width)) / image.texture_width,
            .v = (image.top + (corner.down * image.height)) / image.texture_height};
    });
    addCorners(corners);
}

void CGlSprites::addCorners(std::span<const common::SScreenVertex, 4> corners) {
    common::CPolygonBatch &batch = device_.getBatch();
    // The batch always has room for one more: it is drawn below while it still does.
    std::ranges::copy(corners, batch.addPolygon(corners.size()).begin());
    if (batch.shouldFlush()) {
        device_.flush();
    }
}

} // namespace nocturne::platform::gl
