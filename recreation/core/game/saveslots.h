#pragma once

#include "engine/fwd.h"
#include "platform/fwd.h"
#include "shape/edittool/strlist.h"
#include "shape/fwd.h"
#include "support/fwd.h"

#include <cstdint>
#include <ctime>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// What the slots list save\ with, read the saves' heads through, date their rows by, translate
// them with, and name their places from: the stories' chapters.
struct SSaveSlotsOwners {
    platform::IFileSystem &file_system;
    const engine::CDosIo &dosio;
    const shape::CStrList::LocalTime &local_time;
    const support::CNewMsg &messages;
    const engine::SGameContent &content;
};

// The saves in save\ as slots: SLOT01.NSAV to SLOT99.NSAV, the autosave AUTO.NSAV, and any other
// a typed name gave, with the original games' .noc and .sav files. Of two with one name the one
// written last is listed, or the .nsav of two written at once. Each knows the mission it is in,
// read from the head of the save and kept while its size and time stay as they were.
class CSaveSlots {
public:
    struct SSlot {
        std::string filename;
        // 1 to 99, 0 for the autosave, -1 for any other save.
        int number = -1;
        // Empty when the save couldn't be read.
        std::string mission;
        std::time_t timestamp = 0;
        std::int64_t size = 0;
    };

    // The most saves listed.
    static constexpr std::size_t kMaxSlots = 128;
    // The autosave's file in save\, which the game writes by itself.
    static constexpr std::string_view kAutosaveFile = "AUTO.NSAV";

    explicit CSaveSlots(const SSaveSlotsOwners &owners);

    // save\ listed again, the autosave first and then the newest, with the mission of each save
    // not kept at its size and time.
    void refresh();
    [[nodiscard]] const std::vector<SSlot> &getSlots() const;
    // The slot, the place its mission is set in, and when it was written, tab-separated.
    [[nodiscard]] std::string formatRow(const SSlot &slot) const;
    // The save list, from save\ as it is now: a new save in the lowest free slot, or a listed one
    // to overwrite once that is confirmed; nothing when backed out. An original game's file is
    // never overwritten: its name is given .nsav. With every slot taken, the new save can't be
    // picked, nor ever the autosave.
    [[nodiscard]] std::optional<std::string> pickSaveSlot(const shape::SPickListOwners &pick_list);
    // The load list, from save\ as it is now, on the save in play where it is listed; nothing
    // when backed out, or after an error box when there is no save.
    [[nodiscard]] std::optional<std::string> pickLoadSlot(const shape::SPickListOwners &pick_list,
                                                          shape::CEditorTools &editor_tools,
                                                          std::string_view current_save);
    // The save in save\ written last, which CONTINUE resumes; the first found of any written at
    // once. Nothing when there is none.
    [[nodiscard]] std::optional<std::string> findNewestSave() const;

private:
    struct SKept {
        std::time_t timestamp = 0;
        std::int64_t size = 0;
        std::string mission;
    };

    // What CDemonMission::writeFile wrote under its mission's root name comment.
    [[nodiscard]] std::string readMission(std::string_view filename) const;
    // The name the stories give the chapter of the mission, between its quotes; the mission
    // itself for one they don't list.
    [[nodiscard]] std::string getPlace(std::string_view mission) const;
    // The lowest number no slot has, or 0 with all taken.
    [[nodiscard]] int findFreeSlot() const;

    SSaveSlotsOwners owners_;
    std::vector<SSlot> slots_;
    // By filename in capitals.
    std::map<std::string, SKept> kept_;
};

} // namespace nocturne::core
