#include "core/actor/savetext.h"
#include "core/dlight/demonlight.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"

#include <format>
#include <memory>

namespace nocturne::core {
namespace {

// The version saveStateInfo writes, BW1's and BW3's, which hold the cameras' ambient light and
// groups after whether each is enabled.
constexpr int kStateVersion = 3;

} // namespace

// The original wrote the heading in saveGame, and the states through a buffer it then wrote.
// nocedit 0x00571170
// bw1 0x00555ce0
// bw2 0x005349d0
// bw3 0x0053b6a0
void CDemonSet::saveMasterLightStates(CSaveText &save) const {
    save.write(std::format("Light state\n{}\n", master_lights_.size()));
    for (const std::unique_ptr<CDemonLight> &light : master_lights_) {
        save.write(std::format("{}\n", light->isLightEnabled() ? 1 : 0));
    }
}

// Every game writes BW1's and BW3's version 3; Nocturne's and BW2's version 1 left out the
// cameras' ambient light and groups, which a script may change and a load then lost.
// nocedit 0x005711b0
// bw1 0x00555d20
// bw2 0x00534a10
// bw3 0x0053b6e0
void CDemonSet::saveStateInfo(CSaveText &save) const {
    save.write(std::format("// Set state version\n{}\n// Camera count, enabled list\n{}\n",
                           kStateVersion, cameras_.size()));
    for (const C3DSCamera &camera : cameras_) {
        save.write(std::format("{}\n", camera.getEnabled() ? 1 : 0));
    }
    save.write("// Camera ambient light\n");
    for (const C3DSCamera &camera : cameras_) {
        save.write(std::format("{:g}\n", static_cast<double>(camera.getAmbientValue())));
    }
    save.write("// Camera groups\n");
    for (const C3DSCamera &camera : cameras_) {
        save.write(std::format("{}\n", camera.getCameraGroup()));
    }
}

} // namespace nocturne::core
