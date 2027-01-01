#pragma once

#include "common/render/renderstate.h"
#include "common/render/screenvertex.h"
#include "platform/gl/glapi.h"
#include "platform/spriterenderer.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <unordered_map>

namespace nocturne::platform::gl {

class CGlDevice;

// Sprites through the device's own polygon batch: a run sharing a texture and a way of drawing is
// one draw.
class CGlSprites final : public ISpriteRenderer {
public:
    // The pictures kept; past this the one longest undrawn goes. The menu's title is an
    // animation of thirty, and a screen shows a few more.
    static constexpr std::size_t kPictureCapacity = 48;
    // The small images' shared texture is this many texels each way.
    static constexpr int kSheetSide = 2048;

    CGlSprites(const SGlApi &gl, CGlDevice &device);
    ~CGlSprites() override;
    CGlSprites(const CGlSprites &) = delete;
    CGlSprites &operator=(const CGlSprites &) = delete;

    [[nodiscard]] std::optional<SSpriteImage> findImage(std::uint64_t key) override;
    SSpriteImage keepImage(std::uint64_t key, const common::SExtent &size,
                           std::span<const std::uint32_t> pixels) override;
    // One larger than the sheet is kept as a picture.
    SSpriteImage keepSmallImage(std::uint64_t key, const common::SExtent &size,
                                std::span<const std::uint32_t> pixels) override;
    void drawSprite(const SSprite &sprite, const SSpriteImage &image) override;
    void drawSolidSprite(const SSprite &sprite) override;
    void drawLine(const SSpriteLine &line) override;

    // The next sprite states its pipeline again: something else is about to state its own.
    void endRun();
    // Drops every image.
    void release();

private:
    struct SKept {
        SSpriteImage image;
        bool on_sheet = false;
        std::uint64_t last_used = 0;
    };
    struct SSheet {
        GLuint texture = 0;
        // The next place on the row being filled.
        int x = 0;
        int y = 0;
        int row_height = 0;
    };
    // What the batch holds, and the pipeline's epoch as it was stated.
    struct SRun {
        common::SPipelineState state;
        GLuint texture = 0;
        std::uint32_t epoch = 0;

        bool operator==(const SRun &) const = default;
    };

    // Lands what waits in the batch, then makes a texture of pixels, or an empty one of none.
    [[nodiscard]] GLuint makeTexture(const common::SExtent &size,
                                     std::span<const std::uint32_t> pixels);
    void letGoOfOldestPicture();
    // A place on the sheet, which starts again when full.
    [[nodiscard]] common::SPoint placeOnSheet(const common::SExtent &size);
    void clearSheet();
    void openRun(const SSprite &sprite, GLuint texture);
    void addQuad(const SSprite &sprite, const SSpriteImage &image);
    // Round the shape from its top left.
    void addCorners(std::span<const common::SScreenVertex, 4> corners);

    const SGlApi &gl_;
    CGlDevice &device_;
    std::unordered_map<std::uint64_t, SKept> kept_;
    std::size_t picture_count_ = 0;
    SSheet sheet_;
    std::uint64_t clock_ = 0;
    std::optional<SRun> run_;
};

} // namespace nocturne::platform::gl
