// =============================================================================
// SCREENSHOT SUPPORT — implementation
// =============================================================================

#include "screenshot_support.h"

#include "core/png_write.h"
#include "gl/gl_present.h"

#include <cstdio>
#include <cstdlib>

namespace screenshot_support {

Stand stand;

} // namespace screenshot_support

using screenshot_support::stand;

extern "C" int nocturne_gl_read_front(unsigned char **out_rgb, int *out_width, int *out_height) {
    if (stand.read_fails)
        return -1;
    *out_rgb = static_cast<unsigned char *>(std::calloc(size_t(stand.width) * 3, stand.height));
    *out_width = stand.width;
    *out_height = stand.height;
    return 0;
}

bool nocturne_png_write(std::FILE *out, const unsigned char *, int width, int height) {
    ++stand.writes;
    stand.written_width = width;
    stand.written_height = height;
    std::fputs("png", out);
    return !stand.write_fails;
}
