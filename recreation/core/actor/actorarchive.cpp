#include "core/actor/actorarchive.h"

#include "common/error/error.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorlookup.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/savetext.h"
#include "core/box/box.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/event/rulelist.h"
#include "core/location.h"
#include "core/motion/motioncontroller.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"

#include <cstddef>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

constexpr std::string_view kLocationType = "4D location";
constexpr std::string_view kOrientationType = "Euler PBH orientation";
constexpr std::string_view kVectorType = "3D vector";
constexpr std::string_view kQuaternionType = "Quaternion";
constexpr std::string_view kFloatType = "Floating point value";
constexpr std::string_view kIntegerType = "Integer value";
constexpr std::string_view kStringType = "String";
// What a reference to no actor is written as.
constexpr std::string_view kNoActor = "(none)";

[[nodiscard]] double wide(float value) {
    return static_cast<double>(value);
}

} // namespace

CActorArchive::CActorArchive(common::CTextScanner &scanner, const CDemonActor &actor,
                             const SActorArchiveOwners &owners)
    : scanner_(&scanner), actor_(actor), owners_(owners) {}

CActorArchive::CActorArchive(CSaveText &save, const CDemonActor &actor,
                             const SActorArchiveOwners &owners)
    : save_(&save), actor_(actor), owners_(owners) {}

bool CActorArchive::isWriting() const {
    return save_ != nullptr;
}

common::CTextScanner &CActorArchive::getScanner() const {
    return *scanner_;
}

CSaveText &CActorArchive::getSave() const {
    return *save_;
}

const SActorArchiveOwners &CActorArchive::getOwners() const {
    return owners_;
}

// The original set each class's version to its latest before writing, with syncActorTypeIDs.
int CActorArchive::getSavedVersion(const CDemonActorType &type) const {
    if (isWriting()) {
        return type.latest_version;
    }
    return owners_.actor_classes.getSavedVersion(type);
}

// nocedit 0x0040b480
void CActorArchive::archiveLocation(CLocation &location, std::string_view description) {
    if (isWriting()) {
        save_->write(std::format("{}{},{:g},{:g},{:g}", save_->getPrefix(), location.area_id,
                                 wide(location.position.x), wide(location.position.y),
                                 wide(location.position.z)));
    } else if (common::scanFormat(*scanner_, "%d,%f,%f,%f", location.area_id, location.position.x,
                                  location.position.y, location.position.z) != 4) {
        handleActorPropertyParseError(kLocationType, description);
    }
    archiveDescription(kLocationType, description);
}

// nocedit 0x0040b3e0
void CActorArchive::archiveOrientation(common::CVector3f &orientation,
                                       std::string_view description) {
    if (isWriting()) {
        save_->write(std::format("{}{:g},{:g},{:g}", save_->getPrefix(), wide(orientation.x),
                                 wide(orientation.z), wide(orientation.y)));
    } else if (common::scanFormat(*scanner_, "%f,%f,%f", orientation.x, orientation.z,
                                  orientation.y) != 3) {
        handleActorPropertyParseError(kOrientationType, description);
    }
    archiveDescription(kOrientationType, description);
}

// nocedit 0x0040b340
void CActorArchive::archiveVector(common::CVector3f &vector, std::string_view description) {
    if (isWriting()) {
        save_->write(std::format("{}{:g},{:g},{:g}", save_->getPrefix(), wide(vector.x),
                                 wide(vector.y), wide(vector.z)));
    } else if (common::scanFormat(*scanner_, "%f,%f,%f", vector.x, vector.y, vector.z) != 3) {
        handleActorPropertyParseError(kVectorType, description);
    }
    archiveDescription(kVectorType, description);
}

// nocedit 0x0040b520
void CActorArchive::archiveQuaternion(common::CQuaternion4f &quaternion,
                                      std::string_view description) {
    if (isWriting()) {
        save_->write(std::format("{}{:g},{:g},{:g},{:g}", save_->getPrefix(), wide(quaternion.w),
                                 wide(quaternion.x), wide(quaternion.y), wide(quaternion.z)));
    } else if (common::scanFormat(*scanner_, "%f,%f,%f,%f", quaternion.w, quaternion.x,
                                  quaternion.y, quaternion.z) != 4) {
        handleActorPropertyParseError(kQuaternionType, description);
    }
    archiveDescription(kQuaternionType, description);
}

// nocedit 0x0040b770
void CActorArchive::archiveFloat(float &value, std::string_view description) {
    if (isWriting()) {
        save_->write(std::format("{}{:g}", save_->getPrefix(), wide(value)));
    } else {
        const std::optional<float> read = scanner_->scanFloat();
        if (!read) {
            handleActorPropertyParseError(kFloatType, description);
        }
        value = *read;
    }
    archiveDescription(kFloatType, description);
}

// nocedit 0x0040b7f0
void CActorArchive::archiveInteger(int &value, std::string_view description) {
    if (isWriting()) {
        save_->write(std::format("{}{}", save_->getPrefix(), value));
    } else {
        const std::optional<int> read = scanner_->scanInteger();
        if (!read) {
            handleActorPropertyParseError(kIntegerType, description);
        }
        value = *read;
    }
    archiveDescription(kIntegerType, description);
}

void CActorArchive::archiveFlag(bool &value, std::string_view description) {
    auto number = static_cast<int>(value);
    archiveInteger(number, description);
    value = number != 0;
}

// The original's buffer took whatever length the quotes held.
// nocedit 0x0040b5c0
void CActorArchive::archiveString(std::string &value, std::string_view description) {
    if (isWriting()) {
        save_->write(std::format("{}\"{}\"", save_->getPrefix(), value));
        archiveDescription(kStringType, description);
        return;
    }
    scanner_->skipWhitespace();
    if (!scanner_->expect('"')) {
        handleActorPropertyParseError(kStringType, description);
    }
    if (scanner_->expect('"')) {
        value.clear();
    } else {
        const std::optional<std::string_view> text = scanner_->scanUntil('"');
        if (!text || !scanner_->expect('"')) {
            handleActorPropertyParseError(kStringType, description);
        }
        value = *text;
    }
    archiveDescription(kStringType, description);
}

// nocedit 0x0040b6e0
void CActorArchive::archiveLocalizedString(std::string &value, std::string_view description) {
    archiveString(value, std::string(description) + " !LOCALIZE!");
}

// Written, as the original's CDemonMission::saveActor wrote it, its description two tabs on.
// dropped: saveActor, this function writes the actor's quoted name (or the no-actor name) and
//   the description itself
// nocedit 0x0040b870
void CActorArchive::archiveActor(CDemonActor *&actor, std::string_view description) {
    if (!isWriting()) {
        actor = owners_.actors.loadActor(*scanner_, actor_, description);
        return;
    }
    const std::string_view name = actor == nullptr ? kNoActor : actor->getActorName();
    save_->write(std::format("{}\"{}\"", save_->getPrefix(), name));
    writeActorDescription(description);
}

// The original kept the marker in the actor's pointer, and wrote any pointer so high as a number.
// One without the end of its line is as fatal as any reference that can't be read.
void CActorArchive::archiveActorOrMarker(CDemonActor *&actor, bool &marked,
                                         std::string_view description) {
    constexpr std::string_view kMarker = "ffffffff";
    if (isWriting()) {
        if (!marked) {
            archiveActor(actor, description);
            return;
        }
        save_->write(std::format("{}{}", save_->getPrefix(), kMarker));
        writeActorDescription(description);
        return;
    }
    common::CTextScanner ahead = *scanner_;
    const bool is_marker = ahead.scanWord() == kMarker;
    static_cast<void>(ahead.scanUntil('\n'));
    marked = is_marker && ahead.expect('\n');
    if (!marked) {
        archiveActor(actor, description);
        return;
    }
    actor = nullptr;
    *scanner_ = ahead;
}

void CActorArchive::writeActorDescription(std::string_view description) {
    save_->write(description.empty() ? std::string("\n") : std::format("\t\t// {}\n", description));
}

// The original held ten names, which more overran.
// nocedit 0x0040be60
void CActorArchive::archiveClothList(CClothList &cloth_list, std::string_view description) {
    if (isWriting()) {
        openBlock(description);
        const auto filenames = cloth_list.getFilenames();
        save_->write(std::format("{}{} // clothCount\n", save_->getPrefix(), filenames.size()));
        for (const std::string &filename : filenames) {
            save_->write(std::format("{}\"{}\"\n", save_->getPrefix(), filename));
        }
        closeBlock();
        return;
    }
    archiveDescription("Cloth list opening brace", description);
    int count = 0;
    if (const std::optional<int> read = scanner_->scanInteger()) {
        count = *read;
    } else {
        handleActorPropertyParseError("cloth count", description);
    }
    archiveDescription("clothCount", description);
    std::vector<std::string> filenames;
    for (int i = 0; i < count; ++i) {
        std::string filename;
        if (common::scanFormat(*scanner_, " \"%[^\"]\"\n", filename) != 1) {
            handleActorPropertyParseError("cloth filename entry", description);
        }
        filenames.push_back(std::move(filename));
    }
    archiveDescription("Cloth list closing brace", description);
    cloth_list.setFilenames(std::move(filenames));
}

// nocedit 0x0040b8f0
void CActorArchive::archiveKeyframedModelInstance(CKeyFramedModelInstance &model,
                                                  std::string_view description) {
    std::string filename = isWriting() ? model.getModelName() : std::string();
    archiveString(filename, description);
    if (!isWriting()) {
        model.setModelName(filename);
    }
}

// nocedit 0x0040bd70
void CActorArchive::archiveBox(CBox &box, std::string_view description) {
    if (isWriting()) {
        openBlock(description);
        box.saveToFile(*save_);
        closeBlock();
        return;
    }
    archiveDescription("sim box state info opening brace", description);
    box.loadFromFile(*scanner_);
    archiveDescription("sim box state info closing brace", description);
}

// The original held five rules, which more overran.
// nocedit 0x0040c000
void CActorArchive::archiveRules(CRuleList &rules, std::string_view description) {
    if (isWriting()) {
        openBlock(description);
        const auto list = rules.getRules();
        save_->write(std::format("{}{} // ruleCount\n", save_->getPrefix(), list.size()));
        for (const SRule &rule : list) {
            save_->write(std::format("{}\"{}\" => \"{}\"\n", save_->getPrefix(), rule.condition,
                                     rule.event));
        }
        closeBlock();
        return;
    }
    archiveDescription("Rule list opening brace", description);
    const std::optional<int> count = scanner_->scanInteger();
    if (!count) {
        handleActorPropertyParseError("rule count", description);
    }
    archiveDescription("ruleCount", description);
    std::vector<SRule> read;
    for (int i = 0; i < *count; ++i) {
        SRule rule;
        if (common::scanFormat(*scanner_, " \"%[^\"]\" => \"%[^\"]\"\n", rule.condition,
                               rule.event) != 2) {
            handleActorPropertyParseError("rule", description);
        }
        read.push_back(std::move(rule));
    }
    archiveDescription("Rule list closing brace", description);
    rules.setRules(std::move(read));
}

// nocedit 0x0040b970
void CActorArchive::archiveDeformableModelInstance(CDeformableModelInstance &model,
                                                   std::string_view description) {
    std::string filename = isWriting() ? model.getModelName() : std::string();
    archiveString(filename, description);
    if (!isWriting()) {
        model.init(filename);
    }
}

// nocedit 0x0040b9f0
void CActorArchive::archiveMotionState(CMotionController &motion, std::string_view description) {
    if (isWriting()) {
        openBlock(description);
        motion.save(*save_);
        closeBlock();
        return;
    }
    archiveDescription("motion state info opening brace", description);
    motion.load(*scanner_);
    archiveDescription("motion state info closing brace", description);
}

// A part saved as any number but 0 is shown, which is all the original's readers asked of it. A
// bad entry names its field "description", as the original's did. The original took a count it
// couldn't read as whatever its stack held, and wrote a count past its parts beyond them. Written,
// every part is, each followed by a space.
// nocedit 0x0040bae0
void CActorArchive::archivePartStatus(CDeformableModelInstance &model,
                                      std::string_view description) {
    if (isWriting()) {
        openBlock(description);
        save_->write(
            std::format("{}{}\n", save_->getPrefix(), CDeformableModelInstance::kMaxParts));
        std::string visibility(save_->getPrefix());
        std::string texture_sets(save_->getPrefix());
        for (std::size_t part = 0; part < CDeformableModelInstance::kMaxParts; ++part) {
            visibility += std::format("{} ", static_cast<int>(model.getPartVisibility(part)));
            texture_sets += std::format("{} ", model.getPartTextureSet(part));
        }
        save_->write(visibility + "\n");
        save_->write(texture_sets + "\n");
        closeBlock();
        return;
    }
    archiveDescription("part status opening brace", description);
    const int count = scanner_->scanInteger().value_or(0);
    if (std::cmp_greater(count, CDeformableModelInstance::kMaxParts)) {
        common::displayErrorAndQuit(std::format(
            "CActorArchive::archivePartStatus - {} has {} parts", actor_.getActorName(), count));
    }
    const auto read_parts = [this, count](std::string_view type, auto set_part) {
        for (int i = 0; i < count; ++i) {
            const std::optional<int> value = scanner_->scanInteger();
            if (!value) {
                handleActorPropertyParseError(type, "description");
            }
            set_part(static_cast<std::size_t>(i), *value);
        }
        scanner_->skipWhitespace();
    };
    model.showAllParts();
    read_parts("part status entry", [&model](std::size_t part, int value) {
        model.setPartVisibility(part,
                                value == 0 ? EPartVisibility::kHidden : EPartVisibility::kShown);
    });
    model.clearAllTextureSetIndices();
    read_parts("part texture entry",
               [&model](std::size_t part, int value) { model.setPartTextureSet(part, value); });
    archiveDescription("part status info closing brace", description);
}

// The rest of the line; a last line without its newline is fatal, as the file's end was.
// Written, a field's line ends after its value. The original could end it with the description as
// a comment, which only nocedit's own files kept: retail and BW1-3 turned the comments off before
// writing a save (g_IncludeCommentsWhenWriting, retail 0x004a3c5d).
// nocedit 0x0040b290
void CActorArchive::archiveDescription(std::string_view type, std::string_view description) {
    if (isWriting()) {
        save_->write("\n");
        return;
    }
    static_cast<void>(scanner_->scanUntil('\n'));
    if (!scanner_->expect('\n')) {
        handleActorPropertyParseError(type, description);
    }
}

void CActorArchive::openBlock(std::string_view description) {
    save_->write(std::format("{}{{ // {}\n", save_->getPrefix(), description));
    save_->indent(1);
}

void CActorArchive::closeBlock() {
    save_->indent(-1);
    save_->write(std::format("{}}}\n", save_->getPrefix()));
}

// A field with no description is "(unknown)". The original named no actor when none was being
// read, which an archive always is. Writing to text can't fail, where the original's writes to
// its file could.
// nocedit 0x0040b210
void CActorArchive::handleActorPropertyParseError(std::string_view type,
                                                  std::string_view description) const {
    common::displayErrorAndQuit(
        std::format("Error loading actor property.\nActor name: {}\nActor type: {}\nProperty "
                    "description: {}\nProperty type: {}\n",
                    actor_.getActorName(), actor_.getActorClassName(),
                    description.empty() ? "(unknown)" : description, type));
}

} // namespace nocturne::core
