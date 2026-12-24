#pragma once

#include "engine/fwd.h"

#include <string>
#include <vector>

namespace nocturne::core {

// Where the keys help's title and rows go on a screen, as the decomp's keys_help shim lays them
// out: the title 4 lines down, the rows from 6 lines down in columns a third of the screen across,
// all 4 characters in, a column ending within 4 lines of the bottom.
struct SKeysHelpLayout {
    float scale = 1.0F;
    int line = 0;
    int left = 0;
    int column = 0;
    int title = 0;
    int top = 0;
    int bottom = 0;
};

// The layout at the screen's text scale, or the largest half below it at which every row fits
// inside its column, three columns at most; 1 at the least.
[[nodiscard]] SKeysHelpLayout fitKeysHelp(const engine::CBitFont &font,
                                          const std::vector<std::string> &rows, int width,
                                          int height);

// Lays the rows out down the columns, a gap at a column's top dropped, handing each row and where
// it goes to place; how many columns that took.
template <typename Place>
int layOutKeysHelp(const std::vector<std::string> &rows, const SKeysHelpLayout &layout,
                   Place place) {
    int column = 0;
    int y = layout.top;
    for (const std::string &row : rows) {
        if (y + layout.line > layout.bottom) {
            ++column;
            y = layout.top;
        }
        if (row.empty() && y == layout.top) {
            continue;
        }
        place(row, layout.left + (column * layout.column), y);
        y += layout.line;
    }
    return column + 1;
}

} // namespace nocturne::core
