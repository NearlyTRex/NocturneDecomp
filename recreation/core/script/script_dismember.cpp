#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/text/scanformat.h"
#include "core/actor/actor.h"
#include "core/actor/demonactor.h"
#include "core/charactr/character.h"
#include "core/script/commandchecks.h"
#include "core/script/script.h"
#include "core/script/script_functions.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <cstddef>
#include <expected>
#include <format>
#include <numbers>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

constexpr std::string_view kParmsError = "Error parsing dismember command parms";

// The character's model's parts named, between spaces, tabs, commas and parentheses, each once
// and in the model's order.
// nocedit 0x00559730
// nocturne 0x004fe3d0
// bw1 0x00543610
// bw2 0x00521500
// bw3 0x00528c20
std::expected<std::vector<int>, std::string> parseBodyPartMask(CCharacter &character,
                                                               std::string_view part_names) {
    const CDeformableModel &model = *character.getModel().getModelPtr();
    std::set<int> parts;
    std::string name;
    while (const std::optional<std::size_t> taken =
               common::scanPrefix(part_names, " %[^ \t),]", name)) {
        part_names.remove_prefix(*taken);
        const int part = model.findPartByName(name, false);
        if (part < 0) {
            return std::unexpected(std::format("Character {} model {} does not have a part '{}'",
                                               character.getActorName(), model.getModelFilename(),
                                               name));
        }
        parts.insert(part);
    }
    return std::vector<int>(parts.begin(), parts.end());
}

// ",x ,y ,z ,spread ": the velocity, turned by up to the spread in degrees about z and x. The
// two angles are drawn while checking too, as the original drew them.
std::expected<common::CVector3f, std::string> scanVelocity(SScriptStatement &statement) {
    constexpr float kRadiansPerDegree = std::numbers::pi_v<float> / 180.0F;
    common::CVector3f velocity;
    float spread = 0.0F;
    if (const ScriptCheckResult scanned =
            consumeScanned(statement,
                           common::scanPrefix(statement.rest, ",%f ,%f ,%f ,%f ", velocity.x,
                                              velocity.y, velocity.z, spread),
                           kParmsError);
        !scanned) {
        return std::unexpected(scanned.error());
    }
    if (!(0.0F < spread)) {
        return velocity;
    }
    const float most = spread * kRadiansPerDegree;
    CActor &actor = statement.owners.actor;
    common::CVector3f angles;
    angles.z = actor.getRandomFloatFromRange(-most, most);
    angles.x = actor.getRandomFloatFromRange(-most, most);
    common::CMatrix3x3f turn;
    turn.buildRotationMatrix(angles);
    return turn.transformVector(velocity);
}

} // namespace

// "(character, parts[, x, y, z, spread])": the character's model must have each part. Run, the
// parts come off together, at the velocity or thrown at random without one. The original's scan
// had to take five characters, which "(a,b" falls short of.
ScriptCheckResult checkDismember(CScript & /*script*/, SScriptStatement &statement) {
    constexpr std::size_t kMinScan = 5;
    std::string name;
    std::string part_names;
    const std::optional<std::size_t> taken =
        common::scanPrefix(statement.rest, "(%[^,], %[^,)]", name, part_names);
    if (!taken || *taken < kMinScan) {
        return std::unexpected(std::string(kParmsError));
    }
    statement.rest.remove_prefix(*taken);
    const std::string_view specifier = trimString(name);
    if (const std::optional<ScriptCheckResult> stop =
            missing(statement, specifier, CCharacter::kType)) {
        return *stop;
    }
    // It is there: missing found it.
    const SScriptOwners &owners = statement.owners;
    CDemonActor *actor =
        getActor(specifier, CCharacter::kType, owners.mission, owners.events).value();
    auto &character = static_cast<CCharacter &>(*actor);
    const std::expected<std::vector<int>, std::string> parts =
        parseBodyPartMask(character, trimString(part_names));
    if (!parts) {
        return std::unexpected(parts.error());
    }
    std::optional<common::CVector3f> velocity;
    if (statement.rest.starts_with(',')) {
        const std::expected<common::CVector3f, std::string> scanned = scanVelocity(statement);
        if (!scanned) {
            return std::unexpected(scanned.error());
        }
        velocity = *scanned;
    }
    if (!statement.rest.starts_with(')')) {
        return std::unexpected(std::format("{} near '{}'", kParmsError, statement.rest));
    }
    statement.rest.remove_prefix(1);
    if (statement.running) {
        character.detachTogether(*parts, velocity);
    }
    return {};
}

} // namespace nocturne::core
