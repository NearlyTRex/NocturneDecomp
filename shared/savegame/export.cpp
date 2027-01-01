#include "savegame/export.h"

#include "savegame/container.h"
#include "savegame/originalformat.h"
#include "savegame/recreationformat.h"
#include "savegame/save.h"

#include <string>
#include <string_view>

namespace nocturne::savegame {
namespace {

// As the games wrote them, in Windows' text mode.
std::string withWindowsLineEnds(std::string_view text) {
    std::string ended;
    for (const char letter : text) {
        if (letter == '\n') {
            ended += '\r';
        }
        ended += letter;
    }
    return ended;
}

} // namespace

SExport exportToOriginal(std::string_view bytes) {
    SExport made;
    if (!isRecreationSave(bytes)) {
        made.error = "it is an original game's save already";
        return made;
    }
    const SReadResult read = readRecreationText(unpack(bytes));
    if (!read.save) {
        made.error = read.error;
        return made;
    }
    const SOriginalLayout *const layout = findOriginalLayout(read.save->game);
    if (layout == nullptr) {
        made.error = "no original game is called " + read.save->game;
        return made;
    }
    made.bytes =
        pack(withWindowsLineEnds(writeOriginalText(*read.save, *layout)), EContainer::Original);
    made.extension = layout->extension;
    return made;
}

} // namespace nocturne::savegame
