#include "core/game/savedcameras.h"

#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/game/saveblocks.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"

#include <algorithm>
#include <cstddef>
#include <span>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr std::string_view kLabel = "Cameras";
constexpr int kFieldCount = 2;

} // namespace

void loadCameras(std::span<const SSaveBlock> blocks, CDemonSet &set) {
    const auto block = std::ranges::find(blocks, kLabel, &SSaveBlock::label);
    if (block == blocks.end()) {
        return;
    }
    const std::span<C3DSCamera> cameras = set.getCameras();
    for (std::size_t index = 0; index < std::min(cameras.size(), block->lines.size()); ++index) {
        common::CTextScanner scanner(block->lines[index]);
        float ambient = 0.0F;
        int group = 0;
        if (common::scanFormat(scanner, "%f,%d", ambient, group) == kFieldCount) {
            cameras[index].setAmbientValue(ambient);
            cameras[index].setCameraGroup(group);
        }
    }
}

} // namespace nocturne::core
