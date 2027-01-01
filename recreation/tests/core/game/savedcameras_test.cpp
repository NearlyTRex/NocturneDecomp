#include "core/game/saveblocks.h"
#include "core/game/savedcameras.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "tests/mocks/core/setfilefixture.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <vector>

namespace nocturne::core {
namespace {

// A set of two cameras, each at the least ambient light, a quarter, in group 0.
class CSavedCamerasTest : public CSetFileFixture {
protected:
    CSavedCamerasTest() {
        load({.cameras = "2\n" + cameraText("first") + cameraText("second"), .pvs = "0\n0\n"});
    }

    void loadLines(const std::vector<std::string> &lines) {
        const std::vector<SSaveBlock> blocks = {{.label = "Other", .lines = {"1,1"}},
                                                {.label = "Cameras", .lines = lines}};
        loadCameras(blocks, set_);
    }

    void expectCamera(std::size_t index, float ambient, int group) {
        EXPECT_EQ(set_.getCameras()[index].getAmbientValue(), ambient) << index;
        EXPECT_EQ(set_.getCameras()[index].getCameraGroup(), group) << index;
    }
};

TEST_F(CSavedCamerasTest, ALoadedBlockIsPutBackOnTheCameras) {
    loadLines({"0.75,4", "0.1,3"});
    expectCamera(0, 0.75F, 4);
    expectCamera(1, 0.1F, 3);
}

// A line that can't be read leaves its camera, and one past the last is dropped.
TEST_F(CSavedCamerasTest, WhatDoesNotFitIsPassedOver) {
    loadLines({"bright", "0.5,2", "1,9"});
    expectCamera(0, 0.25F, 0);
    expectCamera(1, 0.5F, 2);
    loadLines({"0.75,4"});
    expectCamera(0, 0.75F, 4);
    expectCamera(1, 0.5F, 2);
}

TEST_F(CSavedCamerasTest, WithNoBlockTheCamerasAreLeft) {
    loadCameras({}, set_);
    expectCamera(0, 0.25F, 0);
}

} // namespace
} // namespace nocturne::core
