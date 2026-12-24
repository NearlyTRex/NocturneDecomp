#include "common/error/error.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/savetext.h"
#include "core/gore/gore.h"
#include "core/hero/hero.h"
#include "core/inv/inventory.h"
#include "core/mission/demonmission.h"
#include "shape/edittool/editortools.h"

#include <cstddef>
#include <format>
#include <memory>
#include <string>

namespace nocturne::core {
namespace {

// The mission and actor format versions written, the newest the mission's reader takes.
constexpr int kSavedVersion = 7;
constexpr int kActorFormat = 4;
// The actors and carried items a file may name.
constexpr std::size_t kMaxNamedActors = 2000;

} // namespace

// Only the classes the game has ported are listed, where the original listed every class it had.
// The original also checked its heap first.
// deferred: each actor named kept in the table a script's numbered marker is written against,
//   with that marker's writing
// dropped: syncActorTypeIDs, CActorArchive::getSavedVersion answers each class's latest version
// dropped: CDemonMission::countActors, the actor list's size
// nocedit 0x00523600
// bw1 0x0051ac40
// bw2 0x004fbce0
// bw3 0x004f6410
void CDemonMission::writeFile(CSaveText &save) {
    if (!actors_prepared_) {
        owners_.editor_tools.displayCenteredStatusMessage("Preparing actors...");
        prepareAllActors();
    }
    mission_version_num_ = kSavedVersion;
    save.write(
        std::format("// mission version, actor version\n{},{}\n", kSavedVersion, kActorFormat));
    save.write(std::format("// Root name of mission\n{}\n", mission_name_));
    save.write(std::format("// setList\n{}\n", set_names_.size()));
    for (const std::string &set_name : set_names_) {
        save.write(std::format("{}\n", set_name));
    }
    const auto classes = owners_.actor.getActorClasses();
    save.write(std::format("// actorTypeList\n{}\n", classes.size()));
    for (const CDemonActorType *type : classes) {
        save.write(std::format("{} {}\n", type->class_name, type->latest_version));
    }
    save.write(std::format("// actor count\n{}\n", actors_.size()));
    std::size_t carried = 0;
    for (const std::unique_ptr<CDemonActor> &actor : actors_) {
        if (auto *hero = castToClass<CHero>(actor.get())) {
            carried += hero->getInventory().getItems().size();
        }
    }
    save.write(std::format("// inventory actor count\n{}\n// actor name list\n", carried));
    if (actors_.size() + carried > kMaxNamedActors) {
        common::displayErrorAndQuit("Too many actors");
    }
    for (const std::unique_ptr<CDemonActor> &actor : actors_) {
        save.write(std::format("{} \"{}\"\n", actor->getActorClassName(), actor->getActorName()));
    }
    for (const std::unique_ptr<CDemonActor> &actor : actors_) {
        if (auto *hero = castToClass<CHero>(actor.get())) {
            hero->getInventory().saveItems(save);
        }
    }
    save.write("// actor data list\n");
    const SActorArchiveOwners archive_owners{
        .actor_classes = owners_.actor, .actors = *this, .crt_random = owners_.crt_random};
    for (const std::unique_ptr<CDemonActor> &actor : actors_) {
        actor->save(save, archive_owners);
    }
    owners_.gore.save(save);
}

} // namespace nocturne::core
