# Imports
import builtins
import importlib
import os
import runpy
import sys
import tomllib

# Third-party imports
import pytest

# Local imports
from repo_paths import SCRIPTS_DIR
import catalog_release

# XXH3-128 of the test PODs' contents, from xxhash.xxh3_128().hexdigest()
HASH_OF_POD_ONE = "fed9db5d545bd067ad07fcbefa9ebc16"
HASH_OF_POD_TWO = "8c28a73ffb0dadc1028ba4c38e6ca219"
HASH_OF_NOT_A_POD ="e610e7b99384b3945d9b530ef4c0cf71"

# The arguments every run needs, before any under test
RELEASE = ["--id", "x", "--name", "X", "--game", "nocturne"]


def install(tmp_path, files):
    for name, contents in files.items():
        (tmp_path / name).write_bytes(contents)
    return tmp_path


def run_main(capsys, *args):
    catalog_release.main(list(args))
    return capsys.readouterr().out


def test_prints_each_pod_by_name_ignoring_case_as_the_catalogue_reads_it(tmp_path, capsys):
    folder = install(tmp_path, {"b.pod": b"POD two", "STARTUP.POD": b"POD one",
                                "A.POD": b"POD one", "nocturne.exe": b"not a pod"})
    (tmp_path / "dir.pod").mkdir()
    text = run_main(capsys, "--id", "1999-de-nocturne", "--name", 'Nocturne (1999, "German")',
                    "--game", "nocturne", str(folder))
    catalogue = tomllib.loads(text)
    assert catalogue == {"release": [{
        "id": "1999-de-nocturne",
        "name": 'Nocturne (1999, "German")',
        "game": "nocturne",
        "required": ["STARTUP.POD"],
        "pod": [{"name": "A.POD", "size": 7, "xxh3": HASH_OF_POD_ONE},
                {"name": "b.pod", "size": 7, "xxh3": HASH_OF_POD_TWO},
                {"name": "STARTUP.POD", "size": 7, "xxh3": HASH_OF_POD_ONE}],
        "file": [{"path": "nocturne.exe", "size": 9, "xxh3": HASH_OF_NOT_A_POD}]}]}


def test_the_games_own_files_are_listed_by_path_but_hidden_and_excluded_ones(tmp_path, capsys):
    folder = install(tmp_path, {"A.POD": b"POD one", "Uninst.EXE": b"installer", ".hidden.dll": b"x",
                                "tridx7.DLL": b"POD two"})
    for folder_name in ("WORLD", "video", ".git", "Support"):
        (tmp_path / folder_name).mkdir()
    (tmp_path / "WORLD" / "camp.txt").write_bytes(b"POD two")
    (tmp_path / "video" / "opening.avi").write_bytes(b"POD one")
    (tmp_path / ".git" / "hook.exe").write_bytes(b"x")
    (tmp_path / "Support" / "setup.exe").write_bytes(b"an installer's")
    catalogue = tomllib.loads(run_main(capsys, *RELEASE, "--exclude", "uninst.exe", str(folder)))
    assert catalogue["release"][0]["file"] == [
        {"path": "tridx7.DLL", "size": 7, "xxh3": HASH_OF_POD_TWO},
        {"path": "video/opening.avi", "size": 7, "xxh3": HASH_OF_POD_ONE},
        {"path": "WORLD/camp.txt", "size": 7, "xxh3": HASH_OF_POD_TWO}]


def test_readmes_inis_and_other_installer_leavings_are_not_listed(tmp_path, capsys):
    folder = install(tmp_path, {"A.POD": b"POD one", "README.TXT": b"read me", "pod.ini": b"A.POD",
                                "video.txt": b"not in video/", "Uninst.isu": b"installer"})
    for folder_name in ("SYSTEM", "Support"):
        (tmp_path / folder_name).mkdir()
    (tmp_path / "SYSTEM" / "RENDER.INI").write_bytes(b"[render]")
    (tmp_path / "Support" / "logo.jpg").write_bytes(b"jpeg")
    assert "file" not in tomllib.loads(run_main(capsys, *RELEASE, str(folder)))["release"][0]


def test_the_entry_is_laid_out_as_the_catalogues_are(tmp_path, capsys):
    folder = install(tmp_path, {"A.POD": b"POD one"})
    assert run_main(capsys, *RELEASE, str(folder)) == (
        '[[release]]\nid = "x"\nname = "X"\ngame = "nocturne"\nrequired = []\n\n'
        f'[[release.pod]]\nname = "A.POD"\nsize = 7\nxxh3 = "{HASH_OF_POD_ONE}"\n')


def test_required_pods_can_be_named_in_place_of_startup(tmp_path, capsys):
    folder = install(tmp_path, {"HH_Startup.pod": b"POD one", "STARTUP.POD": b"POD two"})
    catalogue = tomllib.loads(run_main(capsys, *RELEASE, "--required", "hh_startup.POD", str(folder)))
    assert catalogue["release"][0]["required"] == ["HH_Startup.pod"]


def test_a_required_pod_the_install_lacks_is_refused(tmp_path):
    install(tmp_path, {"A.POD": b"POD one"})
    with pytest.raises(SystemExit, match = "no B.POD, C.POD here"):
        catalog_release.main([*RELEASE, "--required", "A.POD", "--required", "B.POD", "--required", "C.POD",
                              str(tmp_path)])


def test_a_pod_longer_than_a_block_is_hashed_whole(tmp_path):
    path = tmp_path / "long.pod"
    path.write_bytes(b"x" * ((1 << 20) + 5))
    assert catalog_release.hash_file(str(path)) == "b01f2fd1173860d2d077d9973862a107"


def test_the_folder_defaults_to_where_it_runs(tmp_path, capsys, monkeypatch):
    install(tmp_path, {"A.POD": b"POD one"})
    monkeypatch.chdir(tmp_path)
    assert 'name = "A.POD"' in run_main(capsys, *RELEASE)


def test_a_folder_without_pods_is_refused(tmp_path):
    with pytest.raises(SystemExit, match = "no .pod files here"):
        catalog_release.main([*RELEASE, str(tmp_path)])


def test_a_folder_that_cant_be_read_is_refused(tmp_path):
    with pytest.raises(SystemExit, match = "catalog_release.py: .*gone"):
        catalog_release.main([*RELEASE, str(tmp_path / "gone")])


@pytest.mark.parametrize("option, value", [
    ("--id", "1999 de"), ("--id", "1999/de"), ("--id", ""),
    ("--game", "no turne"), ("--game", "../nocturne"), ("--game", ""),
])
def test_an_id_or_game_must_be_plain(tmp_path, option, value):
    install(tmp_path, {"A.POD": b"POD one"})
    args = dict(zip(RELEASE[::2], RELEASE[1::2]), **{option: value})
    with pytest.raises(SystemExit, match = "an id or game is only letters"):
        catalog_release.main([*(part for pair in args.items() for part in pair), str(tmp_path)])


def test_a_release_must_name_its_game(tmp_path):
    with pytest.raises(SystemExit) as exit_info:
        catalog_release.main(["--id", "x", "--name", "X", str(tmp_path)])
    assert exit_info.value.code == 2


def test_without_xxhash_it_says_how_to_get_it(tmp_path, monkeypatch):
    real_import = builtins.__import__

    def no_xxhash(name, *args, **kwargs):
        if name == "xxhash":
            raise ImportError(name)
        return real_import(name, *args, **kwargs)

    monkeypatch.setattr(builtins, "__import__", no_xxhash)
    module = importlib.reload(catalog_release)
    try:
        assert module.xxhash is None
        with pytest.raises(RuntimeError, match = "pip install xxhash"):
            module.hash_file("game.pod")
        with pytest.raises(SystemExit, match = "pip install xxhash"):
            module.main([*RELEASE, str(tmp_path)])
    finally:
        monkeypatch.undo()
        importlib.reload(catalog_release)


def test_runs_as_a_script(tmp_path, capsys, monkeypatch):
    install(tmp_path, {"A.POD": b"POD one"})
    monkeypatch.setattr(sys, "argv", ["catalog_release.py", *RELEASE, str(tmp_path)])
    runpy.run_path(os.path.join(SCRIPTS_DIR, "catalog_release.py"), run_name = "__main__")
    assert HASH_OF_POD_ONE in capsys.readouterr().out
