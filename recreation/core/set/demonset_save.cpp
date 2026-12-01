#include "common/error/error.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/dlight/demonlight.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <memory>
#include <vector>

namespace nocturne::core {
namespace {

// The version saveStateInfo writes, BW1's and BW3's, which hold the cameras' ambient light and
// groups after whether each is enabled.
constexpr int kStateVersion = 3;
// The versions that first held the cameras' ambient light, and their groups.
constexpr int kAmbientVersion = 2;
constexpr int kGroupVersion = 3;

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

// The original read the states in loadGame into a buffer, which the session's start loaded.
std::vector<bool> CDemonSet::readMasterLightStates(common::CTextScanner &scanner) {
    scanner.skipLine();
    int count = 0;
    common::scanFormat(scanner, "%d\n", count);
    std::vector<bool> states;
    for (int index = 0; index < count; ++index) {
        int state = 0;
        common::scanFormat(scanner, "%d\n", state);
        states.push_back(state != 0);
    }
    return states;
}

// nocedit 0x00571130
// bw1 0x00555ca0
// bw2 0x00534990
// bw3 0x0053b660
void CDemonSet::loadMasterLightStates(const std::vector<bool> &states) {
    if (states.size() != master_lights_.size()) {
        return;
    }
    for (std::size_t index = 0; index < states.size(); ++index) {
        master_lights_[index]->setLightEnabled(states[index]);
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

// Every game reads all three versions, as BW1 and BW3 did; Nocturne's and BW2's read only the
// first. The caller warns of cameras that don't match, which the original's warned of here.
// nocedit 0x00571230
// bw1 0x00555e30
// bw2 0x00534a90
// bw3 0x0053b7f0
bool CDemonSet::loadStateInfo(common::CTextScanner &scanner) {
    scanner.skipLine();
    int version = 0;
    common::scanFormat(scanner, "%d\n", version);
    if (version < 1 || version > kStateVersion) {
        common::displayErrorAndQuit(
            std::format("Set saveState info is invalid version {}", version));
    }
    scanner.skipLine();
    int count = 0;
    common::scanFormat(scanner, "%d\n", count);
    const auto saved = static_cast<std::size_t>(std::max(count, 0));
    for (std::size_t index = 0; index < saved; ++index) {
        int enabled = 0;
        common::scanFormat(scanner, "%d\n", enabled);
        if (index < cameras_.size()) {
            cameras_[index].setEnabled(enabled != 0);
        }
    }
    if (version >= kAmbientVersion && saved > 0) {
        scanner.skipLine();
        for (std::size_t index = 0; index < saved; ++index) {
            float ambient = 0.0F;
            common::scanFormat(scanner, "%f\n", ambient);
            if (index < cameras_.size()) {
                cameras_[index].setAmbientValue(ambient);
            }
        }
    }
    if (version >= kGroupVersion && saved > 0) {
        scanner.skipLine();
        for (std::size_t index = 0; index < saved; ++index) {
            int group = 0;
            common::scanFormat(scanner, "%d\n", group);
            if (index < cameras_.size()) {
                cameras_[index].setCameraGroup(group);
            }
        }
    }
    return saved == cameras_.size();
}

} // namespace nocturne::core
