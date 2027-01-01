// =============================================================================
// SAVE BLOCKS — what the additions keep in a save
// =============================================================================
//
// Blocks written to and read from a real file through the Watcom runtime, with
// the automap and the walks stood in for by what they were handed.

#include "game/loaded_walkers.h"
#include "game/save_block_lines.h"
#include "game/save_blocks.h"
#include "game/set_state.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "system/crt.h"

#include <cstdio>
#include <memory>
#include <string>
#include <vector>

namespace {

const char *const kSave = "save_blocks_test.txt";

NocturneBlockLines s_automap; // what each has to save, or was handed to load
NocturneBlockLines s_walks;
std::vector<std::string> s_calls;

void write_file(const std::string &text) {
    FILE *f = std::fopen(kSave, "wb");
    std::fputs(text.c_str(), f);
    std::fclose(f);
}

// The set saved and loaded, with no cameras but where a test gives it some.
CDemonSet &the_set() {
    static std::unique_ptr<CDemonSet> set(new CDemonSet());
    return *set;
}

std::string saved() {
    _FILE *out = _fopen(kSave, "w");
    nocturne_save_blocks_save(out, &the_set());
    _fclose(out);
    std::string text;
    FILE *f = std::fopen(kSave, "r");
    for (int c = std::fgetc(f); c != EOF; c = std::fgetc(f))
        text += (char)c;
    std::fclose(f);
    std::remove(kSave);
    return text;
}

void load(const std::string &text) {
    write_file(text);
    s_automap = s_walks = {"stale"};
    s_calls.clear();
    _FILE *f = _fopen(kSave, "r");
    nocturne_save_blocks_load(f, &the_set());
    _fclose(f);
    std::remove(kSave);
}

typedef NocturneBlockLines Lines;

} // namespace

NocturneBlockLines nocturne_automap_save_lines() {
    return s_automap;
}
void nocturne_automap_load_lines(const NocturneBlockLines &lines) {
    s_automap = lines;
    s_calls.push_back("automap");
}
NocturneBlockLines nocturne_walks_save_lines(const CDemonSet *) {
    return s_walks;
}
void nocturne_walks_load_lines(const NocturneBlockLines &lines) {
    s_walks = lines;
    s_calls.push_back("walks");
}
extern "C" void nocturne_stand_loaded_walkers(CDemonSet *) {
    s_calls.push_back("stand");
}

NOCTURNE_TEST(each_feature_with_something_to_keep_has_a_block) {
    s_automap = {"A.GEO", "4,2,4,0", "0 32"};
    s_walks = {"walk"};
    const std::string both = saved();
    CHECK_EQ(both, std::string("//-- BEGIN Automap 3\nA.GEO\n4,2,4,0\n0 32\n//-- END Automap\n"
                               "//-- BEGIN Walks 1\nwalk\n//-- END Walks\n"));
    s_automap.clear();
    s_walks.clear();
    CHECK(saved().empty());

    load(both);
    CHECK(s_automap == Lines({"A.GEO", "4,2,4,0", "0 32"}));
    CHECK(s_walks == Lines({"walk"}));
}

// The walks are taken up before anyone is told to stand.
NOCTURNE_TEST(a_save_with_no_block_starts_each_feature_empty) {
    load("");
    CHECK(s_automap.empty());
    CHECK(s_walks.empty());
    CHECK(s_calls == std::vector<std::string>({"automap", "walks", "stand"}));
}

// In any order, past blank lines and a block not known here, with either end of
// line, however long the line, and with no end to the last.
NOCTURNE_TEST(blocks_are_found_wherever_they_are) {
    const std::string wide(600, 'w');
    load("\n//-- BEGIN Later 2\n//-- END Later\nx\n//-- END Later\n\r\n"
         "//-- BEGIN Walks 1\r\n" +
         wide + "\r\n//-- END Walks\r\n//-- BEGIN Automap 0\n//-- END Automap");
    CHECK(s_walks == Lines({wide}));
    CHECK(s_automap.empty());
}

NOCTURNE_TEST(a_damaged_block_is_dropped_with_all_after_it) {
    const std::string walks = "//-- BEGIN Walks 1\nwalk\n//-- END Walks\n";
    const std::string after = "//-- BEGIN Automap 1\nmap\n//-- END Automap\n";
    for (const char *damaged : {
             "//-- BEGIN Later 1\nx\ny\n//-- END Later\n", // more lines than it says
             "//-- BEGIN Later 1\nx\n//-- END Other\n",    // another's end
             "//-- BEGIN Later\nx\n//-- END Later\n",      // no count
             "Notes\n",                                    // not a block
         }) {
        load(walks + damaged + after);
        CHECK(s_walks == Lines({"walk"}));
        CHECK_AT(s_automap.empty(), damaged);
    }
    // The file ends in its lines, or before its end.
    load(walks + "//-- BEGIN Automap 5\nmap\n");
    CHECK(s_walks == Lines({"walk"}));
    CHECK(s_automap.empty());
    load("//-- BEGIN Automap 1\nmap\n");
    CHECK(s_automap.empty());
}

// The map as it was first saved: no frame, and every line left its own.
NOCTURNE_TEST(an_unframed_automap_is_read) {
    load("Automap\nA.GEO\n4,2,4,0\n0 32 \n");
    CHECK(s_automap == Lines({"A.GEO", "4,2,4,0", "0 32 "}));
    CHECK(s_walks.empty());
}

// The cameras' light and groups, which the set state written leaves out.
NOCTURNE_TEST(each_cameras_light_and_group_is_a_line) {
    s_automap.clear();
    s_walks.clear();
    CDemonSet &set = the_set();
    set.camera_count = 2;
    set.cameras[0].ambient_value = 0.25f;
    set.cameras[0].camera_group = 0;
    set.cameras[1].ambient_value = 0.1f;
    set.cameras[1].camera_group = 3;
    const std::string text = saved();
    CHECK_EQ(text, std::string("//-- BEGIN Cameras 2\n0.25,0\n0.100000001,3\n//-- END Cameras\n"));

    set.cameras[0].ambient_value = set.cameras[1].ambient_value = 0.0f;
    set.cameras[1].camera_group = 0;
    load(text);
    CHECK_EQ(set.cameras[0].ambient_value, 0.25f);
    CHECK_EQ(set.cameras[1].ambient_value, 0.1f);
    CHECK_EQ(set.cameras[1].camera_group, 3);

    // A line that can't be read leaves its camera, one past the last is
    // dropped, and a camera with no line is left.
    load("//-- BEGIN Cameras 3\nbright\n0.5,2\n1,9\n//-- END Cameras\n");
    CHECK_EQ(set.cameras[0].ambient_value, 0.25f);
    CHECK_EQ(set.cameras[1].ambient_value, 0.5f);
    CHECK_EQ(set.cameras[2].camera_group, 0);
    load("//-- BEGIN Cameras 1\n0.75,4\n//-- END Cameras\n");
    CHECK_EQ(set.cameras[0].camera_group, 4);
    CHECK_EQ(set.cameras[1].camera_group, 2);
    set.camera_count = 0;
}

namespace {

// What follows the enabled cameras of a set saved with three, over a set of two.
void load_cameras(CDemonSet &set, int version, int count) {
    write_file("// Camera ambient light\n0.5\n0.25\n0.75\n// Camera groups\n4\n5\n6\nnext\n");
    set.camera_count = 2;
    set.cameras[2].ambient_value = 9.0f;
    set.cameras[2].camera_group = 9;
    _FILE *f = _fopen(kSave, "r");
    nocturne_set_state_cameras(&set, f, version, count);
    char rest[64] = "";
    _fgets(rest, sizeof(rest), f);
    s_calls = {rest};
    _fclose(f);
    std::remove(kSave);
}

} // namespace

NOCTURNE_TEST(set_state_versions_one_to_three_are_read) {
    CHECK_EQ(nocturne_set_state_reads(0), 0);
    CHECK_EQ(nocturne_set_state_reads(1), 1);
    CHECK_EQ(nocturne_set_state_reads(3), 1);
    CHECK_EQ(nocturne_set_state_reads(4), 0);
}

NOCTURNE_TEST(version_three_brings_each_cameras_light_and_group) {
    std::unique_ptr<CDemonSet> set(new CDemonSet());
    load_cameras(*set, 3, 3);
    CHECK_EQ(set->cameras[0].ambient_value, 0.5f);
    CHECK_EQ(set->cameras[1].ambient_value, 0.25f);
    CHECK_EQ(set->cameras[0].camera_group, 4);
    CHECK_EQ(set->cameras[1].camera_group, 5);
    // A camera the set no longer has is dropped, and the file is left after it.
    CHECK_EQ(set->cameras[2].ambient_value, 9.0f);
    CHECK_EQ(set->cameras[2].camera_group, 9);
    CHECK_EQ(s_calls[0], std::string("next\n"));
}

NOCTURNE_TEST(an_earlier_version_reads_only_what_it_has) {
    std::unique_ptr<CDemonSet> set(new CDemonSet());
    load_cameras(*set, 2, 3);
    CHECK_EQ(set->cameras[1].ambient_value, 0.25f);
    CHECK_EQ(set->cameras[0].camera_group, 0);
    CHECK_EQ(s_calls[0], std::string("// Camera groups\n"));

    set.reset(new CDemonSet());
    load_cameras(*set, 1, 3);
    CHECK_EQ(set->cameras[0].ambient_value, 0.0f);
    CHECK_EQ(s_calls[0], std::string("// Camera ambient light\n"));
    // Nor is anything written for a set with no cameras.
    load_cameras(*set, 3, 0);
    CHECK_EQ(s_calls[0], std::string("// Camera ambient light\n"));
}

// A list cut off by the end of the file leaves the rest as they were.
NOCTURNE_TEST(a_short_set_state_changes_only_what_it_has) {
    std::unique_ptr<CDemonSet> set(new CDemonSet());
    set->camera_count = 2;
    set->cameras[1].ambient_value = 7.0f;
    set->cameras[1].camera_group = 7;
    write_file("// Camera ambient light\n0.5\n");
    _FILE *f = _fopen(kSave, "r");
    nocturne_set_state_cameras(set.get(), f, 3, 2);
    _fclose(f);
    std::remove(kSave);
    CHECK_EQ(set->cameras[0].ambient_value, 0.5f);
    CHECK_EQ(set->cameras[1].ambient_value, 7.0f);
    CHECK_EQ(set->cameras[1].camera_group, 7);
}

NOCTURNE_TEST_MAIN()
