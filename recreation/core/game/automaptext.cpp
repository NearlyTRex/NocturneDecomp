#include "core/game/automaptext.h"

#include <algorithm>
#include <format>

namespace nocturne::core {
namespace {

// Between the heading's place, its share and its complete label.
constexpr std::string_view kHeadingGap = "   ";

} // namespace

std::size_t getSharedPrefixLength(std::span<const std::string> names) {
    if (names.size() < 2) {
        return 0;
    }
    const std::string &first = names.front();
    std::size_t length = 0;
    const auto shared_at = [&](std::size_t at) {
        return std::ranges::all_of(names.subspan(1), [&](const std::string &name) {
            return at < name.size() && name[at] == first[at];
        });
    };
    while (length < first.size() && shared_at(length)) {
        ++length;
    }
    while (length > 0 && first[length - 1] != ' ') {
        --length;
    }
    while (length > 0 && first[length - 1] == ' ') {
        --length;
    }
    return length;
}

std::vector<SAutomapHelpRun> getHelpRuns(const SAutomapHelpControl &control) {
    std::vector<SAutomapHelpRun> runs{{.text = control.label, .is_name = false}};
    if (const std::size_t shared = getSharedPrefixLength(control.names); shared > 0) {
        runs.push_back({.text = control.names.front().substr(0, shared), .is_name = true});
        return runs;
    }
    for (const std::string &name : control.names) {
        if (runs.size() > 1) {
            runs.push_back({.text = " ", .is_name = false});
        }
        runs.push_back({.text = name, .is_name = true});
    }
    return runs;
}

SFlowedRows flowRows(std::span<const int> widths, int gap, int room) {
    SFlowedRows flowed;
    int pen = 0;
    for (std::size_t i = 0; i < widths.size(); ++i) {
        if (i == 0) {
            flowed.rows = 1;
        } else if (pen + gap + widths[i] > room) {
            ++flowed.rows;
            pen = 0;
        } else {
            pen += gap;
        }
        flowed.row.push_back(flowed.rows - 1);
        flowed.x.push_back(pen);
        pen += widths[i];
    }
    for (std::size_t first = 0; first < widths.size();) {
        std::size_t end = first;
        while (end < widths.size() && flowed.row[end] == flowed.row[first]) {
            ++end;
        }
        const int shift = std::max(0, (room - (flowed.x[end - 1] + widths[end - 1])) / 2);
        for (; first < end; ++first) {
            flowed.x[first] += shift;
        }
    }
    return flowed;
}

// The HUD's scale steps with the screen's height while the room grows with its width, so a block
// that fits at one height can overrun at the next; it gives up as little of its size as it must.
float getFittingScale(float hud_scale, int room, const std::function<int(float)> &width_at) {
    const int at_hud = width_at(hud_scale);
    if (at_hud <= room) {
        return hud_scale;
    }
    const float shrunk = hud_scale * static_cast<float>(room) / static_cast<float>(at_hud);
    if (shrunk >= 1.0F && width_at(shrunk) <= room) {
        return shrunk;
    }
    if (width_at(1.0F) <= room) {
        return 1.0F;
    }
    return hud_scale;
}

std::string getAutomapHeading(std::string_view place, int percent, std::string_view complete,
                              bool is_complete) {
    std::string heading = std::format("{}{}{}%", place, kHeadingGap, percent);
    if (is_complete) {
        heading += std::format("{}{}", kHeadingGap, complete);
    }
    return heading;
}

} // namespace nocturne::core
