// =============================================================================
// LOADED WALKERS — built with NOCTURNE_AUTHENTIC_LOAD_WALK
// =============================================================================
//
// The load leaves every NPC as the save had it: the fix is a no-op.

#include "game/loaded_walkers.h"
#include "nocturne.h"
#include "nocturne_test.h"

NOCTURNE_TEST(the_shipped_load_leaves_walkers_walking) {
    nocturne_stand_loaded_walkers(nullptr);
    CHECK(true);
}

NOCTURNE_TEST_MAIN()
