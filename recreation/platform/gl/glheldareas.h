#pragma once

#include "common/video/presentation.h"
#include "platform/fwd.h"
#include "platform/gl/glapi.h"

#include <map>

namespace nocturne::platform::gl {

// Parts of the scene's colour kept aside, each in a numbered place, and put back where they were:
// what a window drawn over the frame uncovers as it closes. Each call leaves the scene bound.
class CGlHeldAreas {
public:
    CGlHeldAreas(const SGlApi &gl, ILog &log);
    ~CGlHeldAreas();
    CGlHeldAreas(const CGlHeldAreas &) = delete;
    CGlHeldAreas &operator=(const CGlHeldAreas &) = delete;

    // The area counts from the scene's top, and scene_height turns it bottom-up. What the place
    // held before goes. False when GL cannot complete the copy.
    [[nodiscard]] bool hold(int place, GLuint scene, const common::SViewport &area,
                            int scene_height);
    [[nodiscard]] bool has(int place) const;
    // Only for a place that has one, which stays there.
    void giveBack(int place, GLuint scene, int scene_height) const;
    void drop(int place);
    void dropAll();

private:
    struct SHeld {
        GLuint framebuffer = 0;
        GLuint color = 0;
        common::SViewport area;
    };

    void destroy(const SHeld &held) const;

    const SGlApi &gl_;
    ILog &log_;
    std::map<int, SHeld> held_;
};

} // namespace nocturne::platform::gl
