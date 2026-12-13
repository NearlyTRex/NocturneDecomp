# Imports
import os
import runpy

# Third-party imports
import pytest

# Local imports
from repo_paths import SCRIPTS_DIR
import check_translations as ct


@pytest.fixture(name = "tree")
def fixture_tree(tmp_path, monkeypatch):
    """A repository root with shims, two regions' lists and one program's constants."""
    shims = tmp_path / "shims"
    translations = tmp_path / "translations"
    constants = tmp_path / "constants"
    for folder in (shims / "game", translations / "de", translations / "ja", constants):
        folder.mkdir(parents = True)
    monkeypatch.setattr(ct, "ROOT", str(tmp_path))
    monkeypatch.setattr(ct, "SHIMS", str(shims))
    monkeypatch.setattr(ct, "TRANSLATIONS", str(translations))
    monkeypatch.setattr(ct, "CONSTANTS", [str(constants), str(tmp_path / "absent")])
    (shims / "game" / "menu.cpp").write_text(
        'lines.add_localized(LINE, on ? "Capture : On" : "Capture : Off");\n'
        'title(localized("Options"));\n')
    (shims / "game" / "notes.txt").write_text('localized("Not source")\n')
    (constants / "constants_1.h").write_text('static TerminatedCString s_Options = "Options";\n')
    header = 'Version\n0\nDouble byte support\n0\nDouble byte font\n"Arial"\n'
    for region in ("de", "ja"):
        (translations / region / "msglist.txt").write_text(
            header + '"Capture : On","An"\n"Capture : Off","Aus"\n')
    return {"shims": shims, "translations": translations}


def run(capsys):
    code = ct.main()
    return code, capsys.readouterr()


def test_a_literal_key_is_its_text_after_escapes():
    assert ct.unescape('say \\"hi\\" \\\\ there') == 'say "hi" \\ there'


def test_the_arguments_run_to_the_matching_parenthesis():
    text = 'f(a, "(\\")", g(b)) tail'
    assert ct.arguments(text, 1) == 'a, "(\\")", g(b)'
    assert ct.arguments("f(unclosed", 1) == "unclosed"


def test_keys_are_the_literals_a_translation_call_is_handed():
    text = ('// localized("In a comment")\n'
            'localized("Joined " "text");\n'
            'append_localized(line, wide ? "Wide" : "Narrow");\n'
            'support_newmsg_cpp_getLocalizedString_FUN_005441f0((char *)"Engine\\"s");\n'
            'lines.add(LINE, "%s%d", localized("Rate : "), rate);\n'
            'not_localized("Other");\n')
    assert ct.keys_in(text) == {"Joined text", "Wide", "Narrow", 'Engine"s', "Rate : "}


def test_every_key_in_every_region_passes(tree, capsys):
    code, out = run(capsys)
    assert code == 0
    assert "3 literal keys in the shims, 2 regions: de, ja" in out.out
    assert "ok   all 2 keys the shipped game lacks are in every region" in out.out
    assert "ok   every region has the same 2 keys" in out.out
    assert out.out.endswith("PASS: 0 problem(s)\n")


def test_a_key_missing_from_a_region_fails(tree, capsys):
    menu = tree["shims"] / "game" / "menu.cpp"
    menu.write_text(menu.read_text() + 'localized("New line");\n')
    (tree["translations"] / "ja" / "msglist.txt").write_text('"Capture : On","x"\n"Capture : Off","x"\n"New line","x"\n')
    code, out = run(capsys)
    assert code == 1
    assert "FAIL 'New line' (shims/game/menu.cpp) is not in de" in out.out
    assert "FAIL de lacks 'New line', which another region has" in out.out
    assert out.out.endswith("FAIL: 2 problem(s)\n")


def test_without_lists_the_check_cannot_run(tree, capsys):
    for region in ("de", "ja"):
        os.remove(tree["translations"] / region / "msglist.txt")
    code, out = run(capsys)
    assert code == 2 and "FATAL: no msglist.txt under translations" in out.err


def test_the_script_runs_as_main(capsys):
    # The real shims and lists
    with pytest.raises(SystemExit) as exc:
        runpy.run_path(os.path.join(SCRIPTS_DIR, "check_translations.py"), run_name = "__main__")
    assert exc.value.code == 0
    assert "literal keys in the shims" in capsys.readouterr().out
