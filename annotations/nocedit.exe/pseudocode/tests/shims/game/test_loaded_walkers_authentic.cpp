// =============================================================================
// LOADED WALKERS — built with NOCTURNE_AUTHENTIC_LOAD_WALK
// =============================================================================
//
// The load leaves every NPC as the save had it, and no walk is saved.

#include "game/loaded_walkers.h"
#include "game/save_block_lines.h"
#include "nocturne.h"
#include "nocturne_test.h"

NOCTURNE_TEST(the_shipped_load_leaves_walkers_walking) {
    nocturne_stand_loaded_walkers(nullptr);
    nocturne_walks_load_lines({"\"A\",\"B\",\"(none)\",1,3,30,-1,0"});
    CHECK(nocturne_walks_save_lines(nullptr).empty());
}

NOCTURNE_TEST_MAIN()
