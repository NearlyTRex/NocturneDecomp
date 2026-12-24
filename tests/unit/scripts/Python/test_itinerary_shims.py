# Local imports
import itinerary_shims as shims

TABLE = """\
// | Flag | Default | Why | What 0 does |
// | --- | --- | --- | --- |
// | `NOCTURNE_AUTHENTIC_WINDOWS` | 0 | host | keeps running unfocused |
// | `NOCTURNE_AUTHENTIC_PRESENT` | 0 | binary | presents as retail |
// | `NOCTURNE_AUTHENTIC_FADE` | 0 | defect | the fade finishes |
// | `NOCTURNE_AUTHENTIC_KEYS` | 0 | addition | the help lists every key |
// | `NOCTURNE_AUTHENTIC_NET` | 0 | choice | a network game |
// | `NOCTURNE_AUTHENTIC_SAVE` | 1 | defect | saves keep their slot |
#define NOCTURNE_AUTHENTIC_FADE 0
"""


def test_the_table_lists_the_kinds_the_recreation_carries_in_order(tmp_path):
    config = tmp_path / "config.h"
    config.write_text(TABLE)
    flags = shims.read_flags(str(config))
    assert [(f.name, f.kind, f.description) for f in flags] == [
        ("NOCTURNE_AUTHENTIC_FADE", "defect", "the fade finishes"),
        ("NOCTURNE_AUTHENTIC_KEYS", "addition", "the help lists every key"),
        ("NOCTURNE_AUTHENTIC_NET", "choice", "a network game"),
        ("NOCTURNE_AUTHENTIC_SAVE", "defect", "saves keep their slot")]


def test_a_flag_is_marked_by_the_item_it_is_named_in():
    lines = [
        "// deferred: the slots, with the save screen (NOCTURNE_AUTHENTIC_SAVE,",
        "//   and NOCTURNE_AUTHENTIC_NET)",
        "// nocedit 0x00000010",
        "// dropped: NOCTURNE_AUTHENTIC_KEYS, the bindings page lists them",
        "// It finishes (the decomp's NOCTURNE_AUTHENTIC_FADE).",
        "// deferred: more, with NOCTURNE_AUTHENTIC_FADE",
        "// dropped: NOCTURNE_AUTHENTIC_SAVE, never",
    ]
    assert shims.marks_in(lines) == {
        "NOCTURNE_AUTHENTIC_SAVE": shims.PENDING, "NOCTURNE_AUTHENTIC_NET": shims.PENDING,
        "NOCTURNE_AUTHENTIC_KEYS": shims.DROPPED, "NOCTURNE_AUTHENTIC_FADE": shims.PENDING}


def test_anything_still_deferred_keeps_a_flag_pending_however_much_is_carried():
    flag = shims.Flag("NOCTURNE_AUTHENTIC_FADE", "defect", "it fades", {"b.cpp": shims.DROPPED})
    assert flag.mark == shims.DROPPED
    flag.places["c.cpp"] = shims.CARRIED
    assert flag.mark == shims.CARRIED
    flag.places["a.cpp"] = shims.PENDING
    assert flag.mark == shims.PENDING
    assert shims.Flag("NOCTURNE_AUTHENTIC_NET", "choice", "").mark == shims.NOT_STARTED


def test_the_scan_reads_the_recreations_sources_but_not_its_tests(tmp_path):
    (tmp_path / "core").mkdir()
    (tmp_path / "tests").mkdir()
    (tmp_path / "core" / "fade.cpp").write_text("// (NOCTURNE_AUTHENTIC_FADE)\n")
    (tmp_path / "core" / "fade.h").write_text("// deferred: NOCTURNE_AUTHENTIC_UNLISTED, with it\n")
    (tmp_path / "core" / "notes.md").write_text("NOCTURNE_AUTHENTIC_NET\n")
    (tmp_path / "tests" / "fade_test.cpp").write_text("// NOCTURNE_AUTHENTIC_NET\n")
    flags = shims.scan([shims.Flag("NOCTURNE_AUTHENTIC_FADE", "defect", "it fades"),
                        shims.Flag("NOCTURNE_AUTHENTIC_NET", "choice", "a network game")],
                       str(tmp_path))
    assert [f.places for f in flags] == [{"core/fade.cpp": shims.CARRIED}, {}]


def test_a_shim_function_is_gated_by_the_flags_its_header_names(tmp_path):
    (tmp_path / "net").mkdir()
    (tmp_path / "net" / "net.h").write_text(
        "// Gated by `NOCTURNE_AUTHENTIC_NET`.\nint nocturne_net_send(int a);\n")
    (tmp_path / "net" / "net.c").write_text("// Gated by NOCTURNE_AUTHENTIC_FADE\n"
                                            "int nocturne_net_send(int a) { return a; }\n")
    (tmp_path / "plain.h").write_text("void nocturne_log(void);\n")
    assert shims.shim_call_flags(str(tmp_path)) == {
        "nocturne_net_send": {"NOCTURNE_AUTHENTIC_NET"}, "nocturne_log": set()}


def test_a_keeps_hooks_are_its_gates_and_its_gated_shim_calls(tmp_path):
    (tmp_path / "game").mkdir()
    (tmp_path / "game" / "game_cpp_run_FUN_00000010.keep.cpp").write_text(
        "#if !NOCTURNE_AUTHENTIC_FADE\nfade();\n#endif\n"
        "nocturne_net_send(1);\nnocturne_log();\n#if NOCTURNE_AUTHENTIC_UNLISTED\n#endif\n")
    (tmp_path / "game" / "game_cpp_stop_FUN_00000020.keep.cpp").write_text("stop();\n")
    (tmp_path / "game" / "game_cpp_go_FUN_00000030.cpp").write_text(
        "#if NOCTURNE_AUTHENTIC_FADE\n#endif\n")
    (tmp_path / "game" / "notes.keep.cpp").write_text("#if NOCTURNE_AUTHENTIC_FADE\n#endif\n")
    hooks = shims.keep_hooks(str(tmp_path), {"nocturne_net_send": {"NOCTURNE_AUTHENTIC_NET"}},
                             {"NOCTURNE_AUTHENTIC_FADE", "NOCTURNE_AUTHENTIC_NET"})
    assert hooks == {"00000010": {"NOCTURNE_AUTHENTIC_FADE": [shims.GATE_ONLY],
                                  "NOCTURNE_AUTHENTIC_NET": ["nocturne_net_send"]}}


def test_an_address_takes_the_comment_just_above_it_but_not_its_tests(tmp_path):
    # Stacked lines share the block, and a comment after them starts the next one.
    (tmp_path / "tests").mkdir()
    (tmp_path / "game.cpp").write_text(
        "// Fades (NOCTURNE_AUTHENTIC_FADE).\n// nocedit 0x00000010\n// bw1 0x00001010\n"
        "// nocedit 0x00000011\n// Gone.\n\nvoid stop();\n// nocedit 0x00000020\n")
    (tmp_path / "tests" / "game_test.cpp").write_text("// NOCTURNE_AUTHENTIC_NET\n"
                                                      "// nocedit 0x00000020\n")
    blocks, places = shims.comment_blocks(str(tmp_path))
    # 0x11 stands stacked with 0x10, so shares its comment; the next comment starts afresh.
    fades = "// Fades (NOCTURNE_AUTHENTIC_FADE)."
    assert blocks == {"00000010": fades, "00000011": fades, "00000020": ""}
    assert places == {"00000010": "game.cpp:2", "00000011": "game.cpp:4", "00000020": "game.cpp:8"}


def test_a_ported_hook_is_unaccounted_for_until_its_comment_names_its_flag():
    hooks = {"00000010": {"NOCTURNE_AUTHENTIC_FADE": ["#if"], "NOCTURNE_AUTHENTIC_NET": ["a"]},
             "00000020": {"NOCTURNE_AUTHENTIC_NET": ["b"]},
             "00000030": {"NOCTURNE_AUTHENTIC_NET": ["c"]}}
    blocks = {"00000010": "// deferred: it (NOCTURNE_AUTHENTIC_FADE)",
              "00000020": "// (NOCTURNE_AUTHENTIC_NET)"}
    assert shims.unaccounted_hooks(hooks, blocks, {"00000010", "00000020", "00000040"}) == {
        "00000010": [("NOCTURNE_AUTHENTIC_NET", ["a"])]}


def test_the_section_counts_the_flags_then_lists_each_with_its_places():
    flags = [shims.Flag("NOCTURNE_AUTHENTIC_FADE", "defect", "it fades",
                        {"b.cpp": shims.CARRIED, "a.cpp": shims.PENDING}),
             shims.Flag("NOCTURNE_AUTHENTIC_NET", "choice", "a network game")]
    lines = shims.render(flags)
    assert lines[0:2] == ["", "## Decompilation shim enhancements"]
    assert "| 2 | 0 | 1 | 0 | 1 |" in lines
    assert lines[-4:] == ["- [~] `NOCTURNE_AUTHENTIC_FADE` (defect): it fades",
                          "  - [~] `a.cpp`", "  - [x] `b.cpp`",
                          "- [ ] `NOCTURNE_AUTHENTIC_NET` (choice): a network game"]
