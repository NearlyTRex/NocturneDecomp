#include "core/actor/savetext.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::core {

// nocedit 0x0040aee0
// bw1 0x0040ad60
// bw2 0x0040b050
// bw3 0x0040afa0
void CSaveText::indent(int levels) {
    const int depth = std::max(static_cast<int>(prefix_.size()) + levels, 0);
    prefix_.assign(static_cast<std::size_t>(depth), '\t');
}

std::string_view CSaveText::getPrefix() const {
    return prefix_;
}

void CSaveText::write(std::string_view text) {
    text_ += text;
}

const std::string &CSaveText::getText() const {
    return text_;
}

} // namespace nocturne::core
