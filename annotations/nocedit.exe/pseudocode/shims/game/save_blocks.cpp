// =============================================================================
// SAVE BLOCKS — implementation
// =============================================================================
//
// See save_blocks.h.

#include "game/save_blocks.h"

#include "game/loaded_walkers.h"
#include "game/save_block_lines.h"
#include "nocturne.h"

#include <cstdio>
#include <map>
#include <string>

namespace {

const char *const kAutomap = "Automap";
const char *const kWalks = "Walks";
const char *const kCameras = "Cameras";

// The file's next line without its end; false at the end of the file.
bool read_line(_FILE *file, std::string &line) {
    line.clear();
    char part[256];
    while (_fgets(part, sizeof(part), file) != nullptr) {
        line += part;
        if (line.back() == '\n') {
            line.pop_back();
            return true;
        }
    }
    return !line.empty();
}

void write_block(_FILE *file, const char *label, const NocturneBlockLines &lines) {
    if (lines.empty())
        return;
    _fprintf(file, "//-- BEGIN %s %d\n", label, (int)lines.size());
    for (const std::string &line : lines)
        _fprintf(file, "%s\n", line.c_str());
    _fprintf(file, "//-- END %s\n", label);
}

typedef std::map<std::string, NocturneBlockLines> Blocks;

// The framed block `begin` opens, added to `blocks`; false, with nothing added,
// when it is damaged or `begin` opens none.
bool read_block(_FILE *file, const std::string &begin, Blocks &blocks) {
    char label[64];
    int count = 0;
    if (std::sscanf(begin.c_str(), "//-- BEGIN %63s %d", label, &count) != 2)
        return false;
    NocturneBlockLines lines;
    std::string line;
    for (int i = 0; i < count; i++) {
        if (!read_line(file, line))
            return false;
        lines.push_back(line);
    }
    if (!read_line(file, line) || line != std::string("//-- END ") + label)
        return false;
    blocks[label] = lines;
    return true;
}

// Every block to the end of the file, or to the first damaged one. A bare
// `Automap` line is the map as it was first saved: unframed, and every line
// left.
Blocks read_blocks(_FILE *file) {
    Blocks blocks;
    std::string line;
    while (read_line(file, line)) {
        if (line.empty())
            continue;
        if (line == kAutomap) {
            while (read_line(file, line))
                blocks[kAutomap].push_back(line);
        } else if (!read_block(file, line, blocks)) {
            break;
        }
    }
    return blocks;
}

} // namespace

extern "C" void nocturne_save_blocks_save(_FILE *file, CDemonSet *set) {
    write_block(file, kAutomap, nocturne_automap_save_lines());
    write_block(file, kWalks, nocturne_walks_save_lines(set));
    write_block(file, kCameras, nocturne_cameras_save_lines(set));
}

extern "C" void nocturne_save_blocks_load(_FILE *file, CDemonSet *set) {
    Blocks blocks = read_blocks(file);
    nocturne_automap_load_lines(blocks[kAutomap]);
    nocturne_walks_load_lines(blocks[kWalks]);
    nocturne_cameras_load_lines(blocks[kCameras], set);
    nocturne_stand_loaded_walkers(set);
}
