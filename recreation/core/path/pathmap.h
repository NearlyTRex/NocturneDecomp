#pragma once

#include "common/fwd.h"
#include "core/fwd.h"

namespace nocturne::core {

class CPathMap {
public:
    CPathMap();
    ~CPathMap();

    void updateIfNeeded(common::CVector3f *source_position, int force_update);
    // The spread index, as the actor's place in the set's list, puts the destination 4 voxels off
    // in one of eight ways, or none, so actors heading for one place spread around it.
    int findPathWithRetry(common::CVector3f *dest_position, common::CVector3f *out_euler_angles,
                          int spread_index);
    void renderPathMap(int depth, int red, int green, int fog);
    void reset();
    void setupPathSearch();
};

} // namespace nocturne::core
