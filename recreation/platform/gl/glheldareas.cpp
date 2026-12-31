#include "platform/gl/glheldareas.h"

#include "platform/log.h"

namespace nocturne::platform::gl {

CGlHeldAreas::CGlHeldAreas(const SGlApi &gl, ILog &log) : gl_(gl), log_(log) {}

CGlHeldAreas::~CGlHeldAreas() {
    dropAll();
}

bool CGlHeldAreas::hold(int place, GLuint scene, const common::SViewport &area, int scene_height) {
    drop(place);
    SHeld held{.area = area};
    gl_.GenRenderbuffers(1, &held.color);
    gl_.BindRenderbuffer(GL_RENDERBUFFER, held.color);
    gl_.RenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, area.width, area.height);
    gl_.BindRenderbuffer(GL_RENDERBUFFER, 0);
    gl_.GenFramebuffers(1, &held.framebuffer);
    gl_.BindFramebuffer(GL_FRAMEBUFFER, held.framebuffer);
    gl_.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, held.color);
    if (gl_.CheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        gl_.BindFramebuffer(GL_FRAMEBUFFER, scene);
        destroy(held);
        log_.print(ELogSubsystem::Render, "held area incomplete at {}x{}", area.width, area.height);
        return false;
    }
    const GLint bottom = scene_height - (area.y + area.height);
    gl_.BindFramebuffer(GL_READ_FRAMEBUFFER, scene);
    gl_.BlitFramebuffer(area.x, bottom, area.x + area.width, bottom + area.height, 0, 0, area.width,
                        area.height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    gl_.BindFramebuffer(GL_FRAMEBUFFER, scene);
    held_.emplace(place, held);
    return true;
}

bool CGlHeldAreas::has(int place) const {
    return held_.contains(place);
}

void CGlHeldAreas::giveBack(int place, GLuint scene, int scene_height) const {
    const SHeld &held = held_.at(place);
    const common::SViewport &area = held.area;
    const GLint bottom = scene_height - (area.y + area.height);
    gl_.BindFramebuffer(GL_READ_FRAMEBUFFER, held.framebuffer);
    gl_.BindFramebuffer(GL_DRAW_FRAMEBUFFER, scene);
    gl_.BlitFramebuffer(0, 0, area.width, area.height, area.x, bottom, area.x + area.width,
                        bottom + area.height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    gl_.BindFramebuffer(GL_FRAMEBUFFER, scene);
}

void CGlHeldAreas::drop(int place) {
    const auto found = held_.find(place);
    if (found == held_.end()) {
        return;
    }
    destroy(found->second);
    held_.erase(found);
}

void CGlHeldAreas::dropAll() {
    for (const auto &[place, held] : held_) {
        destroy(held);
    }
    held_.clear();
}

void CGlHeldAreas::destroy(const SHeld &held) const {
    gl_.DeleteFramebuffers(1, &held.framebuffer);
    gl_.DeleteRenderbuffers(1, &held.color);
}

} // namespace nocturne::platform::gl
