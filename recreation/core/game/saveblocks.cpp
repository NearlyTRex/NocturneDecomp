#include "core/game/saveblocks.h"

#include "common/text/ascii.h"
#include "common/text/textscanner.h"
#include "common/text/values.h"
#include "core/actor/savetext.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <optional>
#include <utility>

namespace nocturne::core {
namespace {

constexpr std::string_view kBeginMarker = "//-- BEGIN ";
constexpr std::string_view kEndMarker = "//-- END ";

// A block's label and how many lines it holds, as its begin line gives them.
struct SBlockHead {
    std::string_view label;
    std::size_t line_count = 0;
};

[[nodiscard]] bool isLabel(std::string_view label) {
    return !label.empty() &&
           std::ranges::all_of(label, [](char c) { return common::isAsciiAlnum(c) || c == '_'; });
}

[[nodiscard]] std::optional<SBlockHead> parseBeginLine(std::string_view line) {
    if (!line.starts_with(kBeginMarker)) {
        return std::nullopt;
    }
    line.remove_prefix(kBeginMarker.size());
    const std::size_t space = line.find(' ');
    if (space == std::string_view::npos || !isLabel(line.substr(0, space))) {
        return std::nullopt;
    }
    const std::optional<std::size_t> count =
        common::parseNumber<std::size_t>(line.substr(space + 1));
    if (!count) {
        return std::nullopt;
    }
    return SBlockHead{.label = line.substr(0, space), .line_count = *count};
}

// The block's lines and its end line; none for a damaged block.
[[nodiscard]] std::optional<SSaveBlock> readFramedBlock(common::CTextScanner &scanner,
                                                        const SBlockHead &head) {
    SSaveBlock block{.label = std::string(head.label), .lines = {}};
    for (std::size_t i = 0; i < head.line_count; ++i) {
        if (scanner.atEnd()) {
            return std::nullopt;
        }
        block.lines.emplace_back(scanner.readLine());
    }
    if (scanner.atEnd() || scanner.readLine() != std::format("{}{}", kEndMarker, head.label)) {
        return std::nullopt;
    }
    return block;
}

[[nodiscard]] SSaveBlock readUnframedBlock(common::CTextScanner &scanner, std::string_view label) {
    SSaveBlock block{.label = std::string(label), .lines = {}};
    while (!scanner.atEnd()) {
        block.lines.emplace_back(scanner.readLine());
    }
    return block;
}

} // namespace

void writeSaveBlock(CSaveText &save, const SSaveBlock &block) {
    save.write(std::format("{}{} {}\n", kBeginMarker, block.label, block.lines.size()));
    for (const std::string &line : block.lines) {
        save.write(std::format("{}\n", line));
    }
    save.write(std::format("{}{}\n", kEndMarker, block.label));
}

std::vector<SSaveBlock> readSaveBlocks(common::CTextScanner &scanner,
                                       std::span<const std::string_view> unframed_labels) {
    std::vector<SSaveBlock> blocks;
    while (true) {
        scanner.skipWhitespace();
        if (scanner.atEnd()) {
            return blocks;
        }
        const std::string_view line = scanner.readLine();
        if (std::ranges::contains(unframed_labels, line)) {
            blocks.push_back(readUnframedBlock(scanner, line));
            return blocks;
        }
        const std::optional<SBlockHead> head = parseBeginLine(line);
        if (!head) {
            return blocks;
        }
        std::optional<SSaveBlock> block = readFramedBlock(scanner, *head);
        if (!block) {
            return blocks;
        }
        blocks.push_back(*std::move(block));
    }
}

} // namespace nocturne::core
