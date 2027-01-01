#include "common/text/path.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/automap.h"
#include "core/game/game.h"
#include "core/game/letterbox.h"
#include "core/game/saveblocks.h"
#include "core/game/savedwalks.h"
#include "core/game/savefile.h"
#include "core/game/saveslots.h"
#include "core/hero/hero.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "engine/dosio/dosio.h"
#include "engine/keys/inputcodetype.h"
#include "engine/keys/keys.h"
#include "engine/package/gamecontent.h"
#include "platform/file.h"
#include "platform/filesystem.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"

#include <cstddef>
#include <format>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

// The version saveGame writes.
constexpr int kSaveVersion = 9;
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

// False for a text that isn't a save's, before the file is touched, or a file that won't open or
// write.
bool writeSave(const engine::CDosIo &dosio, std::string_view filename, std::string_view text,
               const SSaveOrigin &origin) {
    const std::optional<std::string> packed = packSave(text, origin);
    if (!packed) {
        return false;
    }
    const std::unique_ptr<platform::IFile> file =
        dosio.getFile(kSaveDirectory, filename, platform::EFileMode::Write);
    return file != nullptr && file->write(std::as_bytes(std::span(*packed)));
}

} // namespace

// The original wrote these in saveGame.
void CGame::saveGameStats(CSaveText &save) const {
    save.write(std::format("Game stats\n{:f},{:f},{},{}\n", static_cast<double>(total_play_time_),
                           static_cast<double>(total_game_time_), damageable_enemy_count_,
                           total_kill_count_));
}

// The original read these in loadGame.
void CGame::loadGameStats(common::CTextScanner &scanner) {
    scanner.skipLine();
    common::scanFormat(scanner, "%f,%f,%d,%d\n", total_play_time_, total_game_time_,
                       damageable_enemy_count_, total_kill_count_);
}

// The original wrote the text to save\$$SAVE$$.TMP and compressed that into the save; here the
// text is made from where it is held into the recreation's own format
// (research/30-save_games/spec-recreation.md, the decomp's NOCTURNE_AUTHENTIC_SAVE_FORMAT), which
// exportSave turns into the game's. A hero no longer there is written as none. What the automap has
// seen follows the last section as a framed block (the decomp's NOCTURNE_AUTHENTIC_AUTOMAP), then
// where scripts have sent characters (its NOCTURNE_AUTHENTIC_LOAD_WALK); every camera's state is
// saved (its NOCTURNE_AUTHENTIC_SET_STATE). unpackSave reads a plain-text save as well.
// The overload below picks the file from the save list, Ctrl giving the typed name (the decomp's
// NOCTURNE_AUTHENTIC_SAVE_SLOTS; the NOCTURNE_AUTHENTIC_MENU its header also names gates the main
// menu's PLAY page, not the list).
// deferred: a setting to write the save as plain, uncompressed text, to read and compare while
//   debugging (the decomp's NOCTURNE_AUTHENTIC_SAVE at 0), with a developer save-format setting
// dropped: CLZWDictionary::dtor and CCodec::dtor, the temporary file's codec stream, which
//   packSave's in-memory compression has no need of
// deferred: BW1-3's field notes and BW3's longer stats, which the format has room for, with
//   CFieldNotes and BW3's stats
// nocedit 0x004e0cd0
// bw1 0x004d6420
// bw2 0x004bb9b0
// bw3 0x004bda10
bool CGame::saveGame(const SGameSessionOwners &session, std::string_view filename) {
    const support::CNewMsg &messages = session.messages;
    if (refuseCinematicSave(session)) {
        return false;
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
    if (const std::optional<SSaveBlock> map = session.automap.save()) {
        writeSaveBlock(save, *map);
    }
    if (const std::optional<SSaveBlock> walks = saveWalks(session.mission)) {
        writeSaveBlock(save, *walks);
    }
    const SSaveOrigin origin{.game = getContent().save_format.value_or(engine::SSaveFormat{}).game,
                             .packages = getContent().packages,
                             .writer = std::format("recreation {}", session.build_version)};
    if (!writeSave(owners_.dosio, filename, save.getText(), origin)) {
        session.editor_tools.showError(
            messages.getLocalizedString("Warning!  Your game didn't save."));
        return false;
    }
    current_save_file_ = filename;
    return true;
}

// The decomp's save list is the way in (SAVE_SLOTS), which a pad can work; Ctrl reaches the typed
// name the original asked for. The original split that name with _splitpath, so a '/' in it
// dropped what came before.
void CGame::saveGame(const SGameSessionOwners &session) {
    if (refuseCinematicSave(session)) {
        return;
    }
    if (owners_.keys.getKeyState(engine::EInputCodeType::DIK_LCONTROL) == 0) {
        if (const std::optional<std::string> slot =
                session.save_slots.pickSaveSlot(session.pick_list)) {
            saveGame(session, *slot);
        }
        return;
    }
    std::string name;
    if (isSaveFilename(current_save_file_)) {
        name = current_save_file_;
    }
    if (!session.editor_tools.showFilenameInputDialog(
            session.messages, session.messages.getLocalizedString("Save game"), kSaveDirectory,
            kSaveExtension.substr(1), name, true)) {
        return;
    }
    saveGame(session, std::format("{}{}", common::pathStem(name), kSaveExtension));
}

bool CGame::refuseCinematicSave(const SGameSessionOwners &session) const {
    if (letterbox_mode == ELetterbox::Off) {
        return false;
    }
    session.editor_tools.showError(
        session.messages.getLocalizedString("Unable to save during cinematic"));
    return true;
}

} // namespace nocturne::core
