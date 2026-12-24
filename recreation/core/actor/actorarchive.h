#pragma once

#include "common/fwd.h"
#include "core/fwd.h"

#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {

// What an archive finds each class's saved version in, makes and finds the actors fields name
// with, and draws the C library's random numbers from.
struct SActorArchiveOwners {
    CActor &actor_classes;
    IActorLookup &actors;
    common::CWatcomRandom &crt_random;
};

// What an actor's archive() reads its fields from, or writes them to: the mission or save file it
// is loaded from, or the save it is written into, which the original kept in actor.cpp's globals
// while an actor was read or saved. Each field is a value and its description, which runs to the
// end of the line; a field that can't be read is fatal. Written, a field is indented to the
// save's level and its description follows as a comment.
class CActorArchive {
public:
    CActorArchive(common::CTextScanner &scanner, const CDemonActor &actor,
                  const SActorArchiveOwners &owners);
    CActorArchive(CSaveText &save, const CDemonActor &actor, const SActorArchiveOwners &owners);

    [[nodiscard]] bool isWriting() const;
    // Only while reading.
    [[nodiscard]] common::CTextScanner &getScanner() const;
    // Only while writing.
    [[nodiscard]] CSaveText &getSave() const;
    // For fields that read actors of their own.
    [[nodiscard]] const SActorArchiveOwners &getOwners() const;
    // The version the file saved the class's fields in; written, the class's latest.
    [[nodiscard]] int getSavedVersion(const CDemonActorType &type) const;

    // "%d,%f,%f,%f": the area, then the point.
    void archiveLocation(CLocation &location, std::string_view description);
    // "%f,%f,%f": pitch, heading and bank, into x, z and y.
    void archiveOrientation(common::CVector3f &orientation, std::string_view description);
    void archiveVector(common::CVector3f &vector, std::string_view description);
    // "%f,%f,%f,%f": w, x, y and z.
    void archiveQuaternion(common::CQuaternion4f &quaternion, std::string_view description);
    void archiveFloat(float &value, std::string_view description);
    void archiveInteger(int &value, std::string_view description);
    // An integer that is any number but 0 for true.
    void archiveFlag(bool &value, std::string_view description);
    // An integer that is the enumeration's value.
    template <typename TEnum>
        requires std::is_enum_v<TEnum>
    void archiveEnum(TEnum &value, std::string_view description) {
        auto number = static_cast<int>(value);
        archiveInteger(number, description);
        value = static_cast<TEnum>(number);
    }
    // Quoted, after any whitespace; the quotes may hold nothing.
    void archiveString(std::string &value, std::string_view description);
    // A string marked for translation, which its description says.
    void archiveLocalizedString(std::string &value, std::string_view description);
    // Quoted by name, or "(none)" for no actor.
    void archiveActor(CDemonActor *&actor, std::string_view description);
    // As archiveActor, or a script's marker in place of an actor, an unquoted ffffffff.
    void archiveActorOrMarker(CDemonActor *&actor, bool &marked, std::string_view description);
    // A line, the count, then each file name quoted on its own line, and a closing line.
    void archiveClothList(CClothList &cloth_list, std::string_view description);
    // The model's file name, quoted.
    void archiveKeyframedModelInstance(CKeyFramedModelInstance &model,
                                       std::string_view description);
    // A line, the box, and a closing line.
    void archiveBox(CBox &box, std::string_view description);
    // A line, the count, then each rule's condition and event quoted with "=>" between them on a
    // line of its own, and a closing line.
    void archiveRules(CRuleList &rules, std::string_view description);
    // The model's file name, quoted.
    void archiveDeformableModelInstance(CDeformableModelInstance &model,
                                        std::string_view description);
    // A line, the motion and frame, and a closing line.
    void archiveMotionState(CMotionController &motion, std::string_view description);
    // A line, the count of parts, each part's visibility, then each one's texture set, and a
    // closing line. Every part is shown, with its first texture set, until the file says.
    void archivePartStatus(CDeformableModelInstance &model, std::string_view description);

private:
    // The rest of the line; the end of the file before its newline is fatal.
    void archiveDescription(std::string_view type, std::string_view description);
    // Written, the end of a line that names an actor, with its description if it has one.
    void writeActorDescription(std::string_view description);
    // Written, a line opening the field's block, its fields a level in.
    void openBlock(std::string_view description);
    void closeBlock();
    [[noreturn]] void handleActorPropertyParseError(std::string_view type,
                                                    std::string_view description) const;

    common::CTextScanner *scanner_ = nullptr;
    CSaveText *save_ = nullptr;
    const CDemonActor &actor_;
    SActorArchiveOwners owners_;
};

} // namespace nocturne::core
