#include "common/text/ascii.h"
#include "common/text/path.h"
#include "common/text/scanformat.h"
#include "common/text/textlines.h"
#include "common/text/textscanner.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/dfont/dfont.h"
#include "core/event/eventlist.h"
#include "core/fire/fireeffect.h"
#include "core/game/automap.h"
#include "core/game/game.h"
#include "core/game/saveblocks.h"
#include "core/game/savedcameras.h"
#include "core/game/savedwalks.h"
#include "core/game/savefile.h"
#include "core/game/saveslots.h"
#include "core/gore/gore.h"
#include "core/hero/hero.h"
#include "core/level/levelloader.h"
#include "core/loadingscreen.h"
#include "core/mission/demonmission.h"
#include "core/npc/npc.h"
#include "core/script/script.h"
#include "core/set/demonset.h"
#include "engine/dosio/dosio.h"
#include "engine/keys/inputcodetype.h"
#include "engine/keys/keys.h"
#include "engine/package/gamecontent.h"
#include "shape/edittool/editortools.h"
#include "support/newmsg/newmsg.h"

#include <array>
#include <expected>
#include <format>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// What the file dialog lists in save\.
constexpr std::string_view kSaveFilePattern = "*.nsav;*.noc;*.sav";
// The frames the loading screen counts out for a save, in every game.
constexpr int kLoadingFrames = 9;
// What a save older than any that can be loaded starts with.
constexpr std::string_view kOldSaveStart = "CInventory";
constexpr int kOldestSaveVersion = 3;
// The one version that held the gore after the script, and those that first held the fire
// effects, the master lights, the game's stats and the set's state.
constexpr int kGoreSaveVersion = 4;
constexpr int kFireSaveVersion = 7;
constexpr int kLightSaveVersion = 6;
constexpr int kStatsSaveVersion = 8;
constexpr int kSetStateSaveVersion = 9;
// A hero's name when its line holds none.
constexpr std::string_view kCorruptHeroName = "(file corrupt)";
// The blocks the decomp wrote after the last section without a frame.
constexpr std::array kUnframedBlocks{CAutomap::kSaveLabel};

// The save's version, after the line before it; none for one too old to load.
std::optional<int> readSaveVersion(common::CTextScanner &scanner) {
    if (common::startsWithIgnoringAsciiCase(scanner.readLine(), kOldSaveStart)) {
        return std::nullopt;
    }
    int version = 0;
    common::scanFormat(scanner, "%d\n", version);
    if (version < kOldestSaveVersion) {
        return std::nullopt;
    }
    return version;
}

} // namespace

// The original decompressed the save through save\$$SAVE$$.TMP, removed before and after; here it
// is decompressed as it is read, which leaves none of that file's errors, nor the check that the
// whole stream was read. Its other mode, for the editor's actor import, read a save without
// playing it. Loading is over however the load ends, where the original's error boxes left it set.
// With no name the save is asked for, and asked for again after one too old to load. A named save
// too old to load, a hero not found or a fifth hero ends the load: the original went round again
// for the same file after an old one, read on from the file it had closed after a missing hero,
// and wrote past its list for a fifth. The local hero is the first, as getLocalHero has it,
// whatever the save's index says. The blocks after the last section follow, read once the mission
// has started: what the automap has seen (the decomp's NOCTURNE_AUTHENTIC_AUTOMAP). As in the
// enhanced game, the save is picked from the save list's rows, Ctrl giving the file dialog (the
// decomp's NOCTURNE_AUTHENTIC_SAVE_SLOTS; the NOCTURNE_AUTHENTIC_MENU its header also names gates
// the main menu's PLAY page, not the list), and the editor font is the menu font while loading and
// put back however the load ends (the decomp's NOCTURNE_AUTHENTIC_MENU_FONT). The walks scripts had
// characters on go on, and an NPC walking in a save that holds none stands
// (NOCTURNE_AUTHENTIC_LOAD_WALK). The cameras' ambient light and groups come back, in a game whose
// set state leaves them out too (NOCTURNE_AUTHENTIC_SET_STATE). The save is in the recreation's
// format or an original game's (NOCTURNE_AUTHENTIC_SAVE_FORMAT).
// dropped: CLZWDecompress::process, CLZWDecompress::finalize, CLZWDictionary::dtor and
//   CCodec::dtor, the temporary file's codec stream, which unpackSave's in-memory read has no need
//   of
// deferred: the light filters the script added before its first wait put back (the decomp's
//   NOCTURNE_AUTHENTIC_LIGHT_FILTER_LOAD), with the shim's nocturne_light_filter_load_replay
// deferred: BW1-3's field notes cleared before and after, and read, with CFieldNotes
// deferred: BW3's longer stats, and its JustLoadedGame event raised before the mission runs, with a
//   manifest key for it
// nocedit 0x004e12b0
// nocturne 0x004a4170
// bw1 0x004d6990
// bw2 0x004bbf70
// bw3 0x004bdfb0
void CGame::loadGame(const SChapterSelectOwners &owners,
                     std::optional<std::string_view> save_filename) {
    engine::CBitFont *const font = owners.editor_tools.getEditorFont();
    owners.editor_tools.setEditorFont(owners_.fonts.getMenuFont());
    is_loading = true;
    std::optional<std::string> name =
        save_filename ? std::optional<std::string>(*save_filename) : askForSave(owners.session);
    while (name) {
        const ESaveRead read = readSave(owners, *name);
        if (read == ESaveRead::Started) {
            playMission(owners);
            break;
        }
        name =
            !save_filename && read == ESaveRead::TooOld ? askForSave(owners.session) : std::nullopt;
    }
    is_loading = false;
    owners.editor_tools.setEditorFont(font);
}

// The save is picked from askForSave's save list, Ctrl giving the file dialog (the decomp's
// NOCTURNE_AUTHENTIC_SAVE_SLOTS; the NOCTURNE_AUTHENTIC_MENU its header also names gates the main
// menu's PLAY page, not the list). The saves of every format are listed together, BW3's .sav among
// them (NOCTURNE_AUTHENTIC_SAVE_FORMAT).
// nocedit 0x004e36f0
// nocturne 0x004a6570
// bw1 0x004d85f0
// bw2 0x004bdb10
// bw3 0x004bfa40
void CGame::promptLoadGame(const SGameSessionOwners &session) {
    chapter_reload_filename_ = askForSave(session);
}

// The decomp's save list is the way in (SAVE_SLOTS), which a pad can work; Ctrl reaches the
// original's file dialog.
std::optional<std::string> CGame::askForSave(const SGameSessionOwners &session) const {
    if (owners_.keys.getKeyState(engine::EInputCodeType::DIK_LCONTROL) == 0) {
        return session.save_slots.pickLoadSlot(session.pick_list, session.editor_tools,
                                               current_save_file_);
    }
    std::string name;
    if (isSaveFilename(current_save_file_)) {
        name = current_save_file_;
    }
    if (!session.editor_tools.showFileSelectionDialog(
            session.file_selection, session.messages.getLocalizedString("Select file to load"),
            kSaveDirectory, kSaveFilePattern, name, true)) {
        return std::nullopt;
    }
    return name;
}

void CGame::playMission(const SChapterSelectOwners &owners) {
    engine::CBitFont *const font = owners.editor_tools.getEditorFont();
    owners.mission.run(*this, owners.session);
    while (const std::optional<std::string> reload =
               std::exchange(chapter_reload_filename_, std::nullopt)) {
        owners.editor_tools.setEditorFont(owners_.fonts.getMenuFont());
        is_loading = true;
        if (readSave(owners, *reload) != ESaveRead::Started) {
            break;
        }
        owners.mission.run(*this, owners.session);
    }
    is_loading = false;
    owners.editor_tools.setEditorFont(font);
}

CGame::ESaveRead CGame::readSave(const SChapterSelectOwners &owners, std::string_view filename) {
    owners.session.events.resetGameFlags();
    owners.loading_screen.show(kLoadingFrames, false, CLevelLoader::kRandomImage);
    const std::optional<std::string> file = owners_.dosio.readFile(kSaveDirectory, filename);
    if (!file) {
        owners.editor_tools.showError(
            owners.messages.getLocalizedString("Can't open saved game file."));
        return ESaveRead::Failed;
    }
    const std::expected<std::string, std::string> unpacked =
        unpackSave(*file, getContent().save_format.value_or(engine::SSaveFormat{}).game);
    if (!unpacked) {
        owners.editor_tools.showError(
            std::format("Can't load saved game {}: {}", filename, unpacked.error()));
        return ESaveRead::Failed;
    }
    const bool keep_assets = common::equalsIgnoringAsciiCase(current_save_file_, filename);
    if (!keep_assets) {
        current_save_file_ = filename;
    }
    const std::string text = common::toTextMode(*unpacked);
    common::CTextScanner scanner(text);
    const std::optional<int> version = readSaveVersion(scanner);
    if (!version) {
        owners.editor_tools.showMessage(
            std::format("Can't load old save game file {}.  Sorry.", filename));
        return ESaveRead::TooOld;
    }
    owners.mission.readMissionFile(scanner, keep_assets);
    if (!readSaveHeroes(owners, scanner) || !owners.mission.startMission()) {
        return ESaveRead::Failed;
    }
    readSaveState(owners.session, scanner, *version);
    for (const std::unique_ptr<CDemonActor> &actor : owners.mission.getActors()) {
        if (auto *npc = castToClass<CNPC>(actor.get()); npc != nullptr) {
            npc->standUnlessSent();
        }
    }
    started_from_save_ = true;
    return ESaveRead::Started;
}

bool CGame::readSaveHeroes(const SChapterSelectOwners &owners, common::CTextScanner &scanner) {
    scanner.skipLine();
    int count = 0;
    // Which hero this machine played, which the first always is here.
    int saved_local_index = 0;
    common::scanFormat(scanner, "%d, %d\n", count, saved_local_index);
    std::vector<CHero *> heroes;
    for (int index = 0; index < count; ++index) {
        std::string name(kCorruptHeroName);
        common::scanFormat(scanner, "%[^\n]\n", name);
        auto *const hero = castToClass<CHero>(owners.mission.findActorByName(name));
        if (hero == nullptr || heroes.size() == CDemonMission::kMaxHeroes) {
            owners.editor_tools.showError(std::format("Can't find hero {}.  Sorry.", name));
            return false;
        }
        heroes.push_back(hero);
    }
    owners.mission.setHeroes(heroes);
    return true;
}

void CGame::readSaveState(const SGameSessionOwners &session, common::CTextScanner &scanner,
                          int version) {
    session.events.loadState(scanner);
    session.script.loadState(scanner);
    if (version <= kGoreSaveVersion) {
        session.gore.reset();
    }
    if (version == kGoreSaveVersion) {
        session.gore.load(scanner);
    }
    if (version >= kFireSaveVersion) {
        session.fire.load(scanner);
    } else {
        session.fire.init();
    }
    saved_light_states_.reset();
    if (version >= kLightSaveVersion) {
        saved_light_states_ = CDemonSet::readMasterLightStates(scanner);
    }
    if (version >= kStatsSaveVersion) {
        loadGameStats(scanner);
    }
    if (version >= kSetStateSaveVersion && !session.set.loadStateInfo(scanner)) {
        session.editor_tools.showWarning(
            "The set has changed since you saved you game last.\nThere "
            "might be problems with the virtual director.");
    }
    const std::vector<SSaveBlock> blocks = readSaveBlocks(scanner, kUnframedBlocks);
    session.automap.load(blocks);
    loadWalks(blocks, session.mission);
    loadCameras(blocks, session.set);
}

} // namespace nocturne::core
