// =============================================================================
// SET STATE — built with NOCTURNE_AUTHENTIC_SET_STATE
// =============================================================================
//
// The shipped game reads version 1 alone, and keeps no camera's light or group.

#include "game/save_block_lines.h"
#include "game/set_state.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <memory>

NOCTURNE_TEST(only_version_one_is_read_and_no_block_is_kept) {
    CHECK_EQ(nocturne_set_state_reads(1), 1);
    CHECK_EQ(nocturne_set_state_reads(3), 0);
    std::unique_ptr<CDemonSet> set(new CDemonSet());
    set->camera_count = 1;
    CHECK(nocturne_cameras_save_lines(set.get()).empty());
    nocturne_cameras_load_lines({"0.5,2"}, set.get());
    nocturne_set_state_cameras(set.get(), nullptr, 3, 1);
    CHECK_EQ(set->cameras[0].ambient_value, 0.0f);
    CHECK_EQ(set->cameras[0].camera_group, 0);
}

NOCTURNE_TEST_MAIN()
