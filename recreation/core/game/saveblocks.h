#pragma once

#include "common/fwd.h"
#include "core/fwd.h"

#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// What a feature adds to a save after its last section: a label of letters, digits and
// underscores, and the feature's own lines. Each is framed by a line of its own at either end,
// "//-- BEGIN <label> <line count>" and "//-- END <label>", so a game that doesn't know the label
// skips it by its count, and the shipped games, which stop at their last section, never reach it.
struct SSaveBlock {
    std::string label;
    std::vector<std::string> lines;

    bool operator==(const SSaveBlock &) const = default;
};

void writeSaveBlock(CSaveText &save, const SSaveBlock &block);
// The blocks from here to the save's end, in order. A block whose lines run past the end, or
// whose end line is missing or names another label, is damaged: it and every block after it are
// passed over, as is anything that isn't a block where one should begin. A line that is one of
// the unframed labels begins a block that holds every line after it, as the decomp wrote its
// automap.
[[nodiscard]] std::vector<SSaveBlock>
readSaveBlocks(common::CTextScanner &scanner, std::span<const std::string_view> unframed_labels);

} // namespace nocturne::core
