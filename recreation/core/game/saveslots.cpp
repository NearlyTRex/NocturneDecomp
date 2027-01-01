#include "core/game/saveslots.h"

#include "common/text/ascii.h"
#include "common/text/path.h"
#include "core/frontend.h"
#include "core/game/savefile.h"
#include "engine/dosio/dosio.h"
#include "engine/dosio/filefinder.h"
#include "engine/package/gamecontent.h"
#include "platform/file.h"
#include "platform/filesystem.h"
#include "savegame/container.h"
#include "shape/edittool/editortools.h"
#include "shape/edittool/picklist.h"
#include "support/newmsg/newmsg.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <format>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

constexpr std::string_view kAutosaveStem =
    CSaveSlots::kAutosaveFile.substr(0, CSaveSlots::kAutosaveFile.find('.'));
constexpr std::string_view kSlotPrefix = "SLOT";
constexpr std::string_view kSlotExtension = ".NSAV";
constexpr int kAutosaveNumber = 0;
constexpr int kOtherSave = -1;
constexpr int kMaxSlotNumber = 99;
constexpr int kDecimal = 10;
// The new save's row, ahead of the listed saves'.
constexpr int kNewSaveRow = 0;
// No row picked out, as a list opens on none.
constexpr int kNoRow = -1;
// What a save's head is read for, which CDemonMission::writeFile writes in its first hundred bytes
// or so, and how much of the file is read for it: well short of the actors that follow.
constexpr std::string_view kMissionComment = "// Root name of mission";
constexpr std::size_t kHeadBytes = 4096;
// Room for a row's time, "11/29/26 09:05 PM", and more.
constexpr std::size_t kTimeLength = 32;

// Each save in save\, the game's own files before the original games'.
void forEachSave(platform::IFileSystem &file_system,
                 const std::function<void(const engine::CFileFinder &)> &visit) {
    for (const std::string_view extension : kSaveExtensions) {
        engine::CFileFinder finder(file_system);
        static_cast<void>(finder.openSearch(std::format("{}\\*{}", kSaveDirectory, extension)));
        while (!finder.getFilename().empty()) {
            visit(finder);
            finder.findNext();
        }
        finder.closeSearch();
    }
}

bool isOwnSave(std::string_view filename) {
    return common::equalsIgnoringAsciiCase(common::pathExtension(filename), kSaveExtension);
}

// The slot SLOTnn is, 0 for the autosave, -1 for any other name.
int getSlotNumber(std::string_view filename) {
    const std::string_view stem = common::pathStem(filename);
    if (common::equalsIgnoringAsciiCase(stem, kAutosaveStem)) {
        return kAutosaveNumber;
    }
    const std::size_t digits = kSlotPrefix.size();
    if (stem.size() != digits + 2 || !common::startsWithIgnoringAsciiCase(stem, kSlotPrefix)) {
        return kOtherSave;
    }
    const char tens = stem[digits];
    const char units = stem[digits + 1];
    if (tens < '0' || tens > '9' || units < '0' || units > '9') {
        return kOtherSave;
    }
    const int number = ((tens - '0') * kDecimal) + (units - '0');
    return number < 1 ? kOtherSave : number;
}

// The line after the one marker is on, without a carriage return; empty when there is none.
std::string getLineAfter(std::string_view text, std::string_view marker) {
    const std::size_t at = text.find(marker);
    if (at == std::string_view::npos) {
        return {};
    }
    std::size_t start = text.find('\n', at + marker.size());
    if (start == std::string_view::npos) {
        return {};
    }
    ++start;
    std::size_t end = std::min(text.find('\n', start), text.size());
    while (end > start && text[end - 1] == '\r') {
        --end;
    }
    return std::string(text.substr(start, end - start));
}

} // namespace

CSaveSlots::CSaveSlots(const SSaveSlotsOwners &owners) : owners_(owners) {}

// A save neither read nor kept before is read for its mission, an unreadable one kept as having
// none, so it isn't tried again until it changes.
void CSaveSlots::refresh() {
    slots_.clear();
    forEachSave(owners_.file_system, [this](const engine::CFileFinder &save) {
        SSlot slot{.filename = save.getFilename(),
                   .number = getSlotNumber(save.getFilename()),
                   .mission = {},
                   .timestamp = save.getTimestamp(),
                   .size = save.getFileSize()};
        const auto same_name = std::ranges::find_if(slots_, [&slot](const SSlot &listed) {
            return common::equalsIgnoringAsciiCase(common::pathStem(listed.filename),
                                                   common::pathStem(slot.filename));
        });
        if (same_name == slots_.end()) {
            if (slots_.size() < kMaxSlots) {
                slots_.push_back(std::move(slot));
            }
        } else if (same_name->timestamp < slot.timestamp) {
            *same_name = std::move(slot);
        }
    });
    for (SSlot &slot : slots_) {
        const std::string key = common::toUpperAscii(slot.filename);
        const auto kept = kept_.find(key);
        if (kept != kept_.end() && kept->second.timestamp == slot.timestamp &&
            kept->second.size == slot.size) {
            slot.mission = kept->second.mission;
            continue;
        }
        slot.mission = readMission(slot.filename);
        kept_[key] = {.timestamp = slot.timestamp, .size = slot.size, .mission = slot.mission};
    }
    std::ranges::stable_sort(slots_, [](const SSlot &a, const SSlot &b) {
        const bool a_auto = a.number == kAutosaveNumber;
        const bool b_auto = b.number == kAutosaveNumber;
        return a_auto != b_auto ? a_auto : a.timestamp > b.timestamp;
    });
}

const std::vector<CSaveSlots::SSlot> &CSaveSlots::getSlots() const {
    return slots_;
}

// A slot's word as well as its number, which alone reads as a letter in the theme font; a save of
// any other name is labelled with it.
std::string CSaveSlots::formatRow(const SSlot &slot) const {
    std::string label = slot.filename;
    if (slot.number == kAutosaveNumber) {
        label = owners_.messages.getLocalizedString("Autosave");
    } else if (slot.number > 0) {
        label = std::format("{} {}", owners_.messages.getLocalizedString("Slot"), slot.number);
    }
    const std::tm time = owners_.local_time(slot.timestamp);
    std::array<char, kTimeLength> written{};
    const std::size_t length =
        std::strftime(written.data(), written.size(), "%m/%d/%y %I:%M %p", &time);
    return std::format("{}\t{}\t{}", label, getPlace(slot.mission),
                       std::string_view(written.data(), length));
}

std::optional<std::string> CSaveSlots::pickSaveSlot(const shape::SPickListOwners &pick_list) {
    refresh();
    const int free_slot = findFreeSlot();
    shape::CPickList list(pick_list);
    list.add(owners_.messages.getLocalizedString("* NEW SAVE *"));
    for (const SSlot &slot : slots_) {
        list.add(formatRow(slot));
    }
    if (free_slot == 0) {
        list.enableItem(kNewSaveRow, false);
    }
    for (std::size_t index = 0; index < slots_.size(); ++index) {
        if (slots_[index].number == kAutosaveNumber) {
            list.enableItem(static_cast<int>(index) + 1, false);
        }
    }
    const int choice = list.displayChoicesAndWaitForInput(
        owners_.messages.getLocalizedString("Save game"), kNewSaveRow);
    if (choice < 0) {
        return std::nullopt;
    }
    if (choice == kNewSaveRow) {
        return std::format("{}{:02}{}", kSlotPrefix, free_slot, kSlotExtension);
    }
    if (!shape::CEditorTools::showDestructiveActionConfirmDialog(
            pick_list, owners_.messages, owners_.messages.getLocalizedString("Overwrite save"))) {
        return std::nullopt;
    }
    const std::string &filename = slots_[static_cast<std::size_t>(choice - 1)].filename;
    return isOwnSave(filename) ? filename
                               : std::format("{}{}", common::pathStem(filename), kSlotExtension);
}

std::optional<std::string> CSaveSlots::pickLoadSlot(const shape::SPickListOwners &pick_list,
                                                    shape::CEditorTools &editor_tools,
                                                    std::string_view current_save) {
    refresh();
    if (slots_.empty()) {
        editor_tools.showError(owners_.messages.getLocalizedString("No files found"));
        return std::nullopt;
    }
    shape::CPickList list(pick_list);
    int current = kNoRow;
    for (std::size_t index = 0; index < slots_.size(); ++index) {
        list.add(formatRow(slots_[index]));
        if (common::equalsIgnoringAsciiCase(slots_[index].filename, current_save)) {
            current = static_cast<int>(index);
        }
    }
    const int choice = list.displayChoicesAndWaitForInput(
        owners_.messages.getLocalizedString("Select file to load"), current);
    if (choice < 0) {
        return std::nullopt;
    }
    return slots_[static_cast<std::size_t>(choice)].filename;
}

std::optional<std::string> CSaveSlots::findNewestSave() const {
    std::optional<std::string> newest;
    std::time_t newest_time = 0;
    forEachSave(owners_.file_system, [&](const engine::CFileFinder &save) {
        if (!newest || newest_time < save.getTimestamp()) {
            newest = save.getFilename();
            newest_time = save.getTimestamp();
        }
    });
    return newest;
}

std::string CSaveSlots::readMission(std::string_view filename) const {
    const std::unique_ptr<platform::IFile> file =
        owners_.dosio.getFile(kSaveDirectory, filename, platform::EFileMode::Read);
    if (file == nullptr) {
        return {};
    }
    std::string head(kHeadBytes, '\0');
    head.resize(file->read(std::as_writable_bytes(std::span(head))));
    return getLineAfter(savegame::unpack(head), kMissionComment);
}

std::string CSaveSlots::getPlace(std::string_view mission) const {
    return getChapterPlace(owners_.content, owners_.messages, mission)
        .value_or(std::string(mission));
}

int CSaveSlots::findFreeSlot() const {
    for (int number = 1; number <= kMaxSlotNumber; ++number) {
        if (std::ranges::none_of(slots_,
                                 [number](const SSlot &slot) { return slot.number == number; })) {
            return number;
        }
    }
    return 0;
}

} // namespace nocturne::core
