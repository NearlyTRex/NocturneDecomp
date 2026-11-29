#include "core/actor/savetext.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/game.h"
#include "core/game/letterbox.h"
#include "core/hero/hero.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "engine/dosio/dosio.h"
#include "platform/file.h"
#include "platform/filesystem.h"
#include "shape/edittool/editortools.h"
#include "support/codec/lzwcompress.h"
#include "support/newmsg/newmsg.h"

#include <cstddef>
#include <format>
#include <memory>
#include <span>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

// The version saveGame writes.
constexpr int kSaveVersion = 9;
// Where the saves are.
constexpr std::string_view kSaveDirectory = "save";
// What a compressed save starts with, its terminator and all.
constexpr std::string_view kCompressedMagic{"EFD\0", 4};
// The compression's dictionary, and the bits of each value.
constexpr int kDictionarySize = 0x8000;
constexpr int kValueBits = 8;
// The hero this machine plays is the first, as getLocalHero has it.
constexpr int kLocalHeroIndex = 0;
// What a hero that is no longer there is written as.
constexpr std::string_view kNoHero = "(none)";

// The heroes' count, which is the local one, and their names.
void saveHeroes(const CDemonMission &mission, CSaveText &save) {
    const int count = mission.getHeroCount();
    save.write(std::format("// Hero count, local hero index, hero list\n{}, {}\n", count,
                           kLocalHeroIndex));
    for (int index = 0; index < count; ++index) {
        const CHero *hero = mission.getHero(static_cast<std::size_t>(index));
        save.write(std::format("{}\n", hero == nullptr ? kNoHero : hero->getActorName()));
    }
}

// The magic, then the text compressed; false when the file won't open or write.
bool writeCompressed(const engine::CDosIo &dosio, std::string_view filename,
                     std::string_view text) {
    const std::span<const std::byte> magic = std::as_bytes(std::span(kCompressedMagic));
    std::vector<std::byte> bytes(magic.begin(), magic.end());
    support::CLZWCompress compress(kDictionarySize, kValueBits);
    compress.init();
    compress.processBuffer(std::as_bytes(std::span(text)), bytes);
    compress.finalize(bytes);
    const std::unique_ptr<platform::IFile> file =
        dosio.getFile(kSaveDirectory, filename, platform::EFileMode::Write);
    return file != nullptr && file->write(bytes);
}

} // namespace

// The original wrote these in saveGame.
void CGame::saveGameStats(CSaveText &save) const {
    save.write(std::format("Game stats\n{:f},{:f},{},{}\n", static_cast<double>(total_play_time_),
                           static_cast<double>(total_game_time_), damageable_enemy_count_,
                           total_kill_count_));
}

// The original wrote the text to save\$$SAVE$$.TMP and compressed that into the save; here the
// text is compressed from where it is held. A hero no longer there is written as none.
// deferred: a save not given a name: the slot list, or with Ctrl the name typed, with
//   nocturne_save_pick_slot and showFilenameInputDialog
// deferred: the rooms the automap has seen (the decomp's AUTOMAP), with the automap
// deferred: BW1-3's field notes at version 10, and BW3's .SAV at version 12 with its longer
//   stats, with a manifest key for the save's layout
// nocedit 0x004e0cd0
// bw1 0x004d6420
// bw2 0x004bb9b0
// bw3 0x004bda10
void CGame::saveGame(const SGameSessionOwners &session, std::string_view filename) {
    const support::CNewMsg &messages = session.messages;
    if (letterbox_mode != ELetterbox::Off) {
        session.editor_tools.showError(
            messages.getLocalizedString("Unable to save during cinematic"));
        return;
    }
    CSaveText save;
    save.write(std::format("// .NOC file version\n{}\n", kSaveVersion));
    session.mission.writeFile(save);
    saveHeroes(session.mission, save);
    session.events.saveState(save);
    session.script.saveState(save);
    CFireEffect::save(save);
    session.set.saveMasterLightStates(save);
    saveGameStats(save);
    session.set.saveStateInfo(save);
    if (!writeCompressed(owners_.dosio, filename, save.getText())) {
        session.editor_tools.showError(
            messages.getLocalizedString("Warning!  Your game didn't save."));
        return;
    }
    current_save_file_ = filename;
}

} // namespace nocturne::core
