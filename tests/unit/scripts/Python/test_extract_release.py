# Imports
import os
import runpy
import sys
import zipfile

# Third-party imports
import pytest

# Local imports
from repo_paths import SCRIPTS_DIR
import extract_release
from installer_images import (CabFolder, IsFile, build_cab, build_installshield, build_iso, build_msi,
                              msi_install_tables)
from pe_helpers import build_pe, version_resource

GAME = [IsFile("STARTUP.POD", b"startup pod"), IsFile("RENDER.INI", b"[render]", directory = 1),
        IsFile("_ISRes.dll", b"installer", directory = 0)]
GROUPS = [("Program Files", 0, 1), ("<Support>English Files", 2, 2)]
DIRECTORIES = ("", "SYSTEM")
SUPPORT = [IsFile("GERMAN.POD", b"deutsch"), IsFile("README.TXT", b"liesmich"),
           IsFile("ENGLISH.POD", b"english"), IsFile("README.TXT", b"read me"),
           IsFile("NOCTURNE.INI", b"[Graphics]"), IsFile("setup.bmp", b"billboard"),
           IsFile("value.shl", b"setup strings")]
SUPPORT_GROUPS = [("German OS Independent Files", 0, 1), ("English OS Independent Files", 2, 3),
                  ("Language Independent OS Independent Files", 4, 5), ("German String Tables", 6, 6)]


def write(folder, files):
    for path, data in files.items():
        target = folder / path
        target.parent.mkdir(parents = True, exist_ok = True)
        target.write_bytes(data)
    return str(folder)


def installshield_disc(folder, files = None, groups = None, directories = DIRECTORIES, support = None,
                       extra = None, prefix = ""):
    header, volumes = build_installshield(5, GAME if files is None else files,
                                          GROUPS if groups is None else groups, directories)
    disc = {prefix + "DATA1.HDR": header}
    disc.update({f"{prefix}DATA{number}.CAB": data for number, data in volumes.items()})
    if support is not None:
        support_header, support_volumes = build_installshield(5, *support)
        disc[prefix + "_USER1.HDR"] = support_header
        disc[prefix + "_USER1.CAB"] = support_volumes[1]
    disc.update(extra or {})
    return write(folder, disc)


def msi_disc(folder, files, cabinet_name = "Data.cab", embedded = False, cab_files = None):
    cab = build_cab([CabFolder(cab_files if cab_files is not None else
                               [(key, b"data of " + key.encode()) for key, *_ in files])])
    media = [(1, 100, "1", ("#" if embedded else "") + cabinet_name, "DISK1", None)]
    streams = {cabinet_name: cab} if embedded else None
    disc = {"Game.msi": build_msi(msi_install_tables(files, media = media), streams = streams)}
    if not embedded:
        disc[cabinet_name] = cab
    return write(folder, disc)


def run(capsys, *args):
    extract_release.main(list(args))
    return capsys.readouterr().out


def tree(folder):
    found = {}
    for root, _, files in os.walk(folder):
        for name in files:
            path = os.path.join(root, name)
            with open(path, "rb") as handle:
                found[os.path.relpath(path, folder).replace(os.sep, "/")] = handle.read()
    return found


def test_an_installshield_disc_is_written_as_installed(tmp_path, capsys):
    disc = installshield_disc(tmp_path / "disc", extra = {"AVI/NOC1.AVI": b"movie"})
    out = run(capsys, disc, "-o", str(tmp_path / "game"))
    assert tree(tmp_path / "game") == {"STARTUP.POD": b"startup pod", "SYSTEM/RENDER.INI": b"[render]",
                                       "video/NOC1.AVI": b"movie"}
    assert "Wrote 3 files" in out and "from DATA1.HDR" in out


def test_the_list_says_what_would_be_written_and_writes_nothing(tmp_path, capsys):
    disc = installshield_disc(tmp_path / "disc")
    out = run(capsys, "--list", disc)
    assert "STARTUP.POD" in out and "SYSTEM/RENDER.INI" in out
    assert out.strip().endswith("2 files, 0.0 MiB, from DATA1.HDR")
    assert not (tmp_path / "game").exists()


def test_a_multi_language_disc_installs_the_language_and_the_default_settings(tmp_path, capsys):
    disc = installshield_disc(tmp_path / "disc", support = (SUPPORT, SUPPORT_GROUPS))
    run(capsys, disc, "-o", str(tmp_path / "english"))
    assert tree(tmp_path / "english") == {
        "STARTUP.POD": b"startup pod", "SYSTEM/RENDER.INI": b"[render]", "ENGLISH.POD": b"english",
        "README.TXT": b"read me", "SYSTEM/nocturne.ini": b"[Graphics]"}
    run(capsys, "--language", "ger", disc, "-o", str(tmp_path / "german"))
    assert tree(tmp_path / "german")["GERMAN.POD"] == b"deutsch"
    with pytest.raises(SystemExit, match = "no Klingon; they have English, German"):
        extract_release.main(["--language", "Klingon", "--list", disc])


def test_settings_the_install_already_has_are_not_replaced(tmp_path, capsys):
    files = GAME[:2] + [IsFile("nocturne.ini", b"[shipped]", directory = 1)]
    disc = installshield_disc(tmp_path / "disc", files = files, groups = [("Program Files", 0, 2)],
                              support = (SUPPORT, SUPPORT_GROUPS))
    run(capsys, disc, "-o", str(tmp_path / "game"))
    assert tree(tmp_path / "game")["SYSTEM/nocturne.ini"] == b"[shipped]"


def test_a_language_needs_a_disc_that_offers_one(tmp_path):
    plain = installshield_disc(tmp_path / "plain")
    with pytest.raises(SystemExit, match = "only one language"):
        extract_release.main(["--language", "German", "--list", plain])
    settings_only = installshield_disc(tmp_path / "settings", support = (SUPPORT[4:6], [
        ("Language Independent OS Independent Files", 0, 1)]))
    with pytest.raises(SystemExit, match = "only one language"):
        extract_release.main(["--language", "German", "--list", settings_only])


def test_support_files_without_languages_still_bring_the_settings(tmp_path, capsys):
    disc = installshield_disc(tmp_path / "disc", support = (SUPPORT[4:6], [
        ("Language Independent OS Independent Files", 0, 1)]))
    run(capsys, disc, "-o", str(tmp_path / "game"))
    assert tree(tmp_path / "game")["SYSTEM/nocturne.ini"] == b"[Graphics]"


def test_a_set_spanning_discs_reads_its_later_cabinets_from_the_other_disc(tmp_path, capsys):
    files = [IsFile("first.pod", b"one"), IsFile("second.pod", b"two", volume = 2)]
    header, volumes = build_installshield(5, files, [("Program Files", 0, 1)])
    first = write(tmp_path / "cd1", {"DATA1.HDR": header, "DATA1.CAB": volumes[1]})
    second = write(tmp_path / "cd2", {"DATA2.CAB": volumes[2]})
    with pytest.raises(SystemExit, match = "data2.cab is missing"):
        extract_release.main(["--list", first])
    run(capsys, second, first, "-o", str(tmp_path / "game"))
    assert tree(tmp_path / "game") == {"first.pod": b"one", "second.pod": b"two"}


def test_a_disc_image_is_read_like_a_folder(tmp_path, capsys):
    header, volumes = build_installshield(5, GAME, GROUPS, DIRECTORIES)
    image = tmp_path / "disc.iso"
    image.write_bytes(build_iso({"DATA1.HDR": header, "DATA1.CAB": volumes[1]}, joliet = False).image)
    run(capsys, str(image), "-o", str(tmp_path / "game"))
    assert tree(tmp_path / "game")["STARTUP.POD"] == b"startup pod"


def test_a_first_volume_carrying_its_header_is_the_installer(tmp_path, capsys):
    header, _ = build_installshield(6, GAME, GROUPS, DIRECTORIES, header_in_volume = True)
    disc = write(tmp_path / "disc", {"Install/data1.cab": header})
    assert "from Install/data1.cab" in run(capsys, "--list", disc)


def test_a_windows_installer_package_installs_under_installdir(tmp_path, capsys):
    files = [("F1_game.exe", "Main", "GAME~1.EXE|game.exe", 13, None, 1),
             ("F2_render", "System", "RENDER.INI", 14, None, 2),
             ("F3_shared", "Shared", "shared.dll", 14, None, 3)]
    cab_files = [("F1_game.exe", b"data of game"), ("F2_render", b"data of render"),
                 ("F3_shared", b"data of shared"), ("F9_unlisted", b"x")]
    disc = msi_disc(tmp_path / "disc", files, cab_files = cab_files)
    run(capsys, disc, "-o", str(tmp_path / "game"))
    assert tree(tmp_path / "game") == {"game.exe": b"data of game", "SYSTEM/RENDER.INI": b"data of render"}
    embedded = msi_disc(tmp_path / "embedded", files, embedded = True, cab_files = cab_files)
    run(capsys, embedded, "-o", str(tmp_path / "from-stream"))
    assert tree(tmp_path / "from-stream")["game.exe"] == b"data of game"


def test_a_package_whose_cabinet_is_missing_or_short_is_refused(tmp_path):
    files = [("F1_game.exe", "Main", "game.exe", 4, None, 1), ("F2_more", "Main", "more.txt", 4, None, 2)]
    missing = msi_disc(tmp_path / "missing", files)
    os.remove(os.path.join(missing, "Data.cab"))
    with pytest.raises(SystemExit, match = "Data.cab is missing"):
        extract_release.main(["--list", missing])
    short = msi_disc(tmp_path / "short", files, cab_files = [("F1_game.exe", b"game")])
    with pytest.raises(SystemExit, match = "Data.cab lacks F2_more"):
        extract_release.main([short, "-o", str(tmp_path / "game")])


def test_a_package_has_no_languages_to_pick(tmp_path):
    disc = msi_disc(tmp_path / "disc", [("F1", "Main", "a.txt", 4, None, 1)])
    with pytest.raises(SystemExit, match = "only one language"):
        extract_release.main(["--language", "German", "--list", disc])


def test_the_installer_is_the_one_nearest_the_top_or_the_one_named(tmp_path, capsys):
    header, volumes = build_installshield(5, GAME, GROUPS, DIRECTORIES)
    disc = write(tmp_path / "disc", {"DATA1.HDR": header, "DATA1.CAB": volumes[1],
                                     "edytor/data1.hdr": header, "edytor/data1.cab": volumes[1]})
    assert run(capsys, "--list", disc).strip().endswith("from DATA1.HDR")
    assert run(capsys, "--list", "--installer", "EDYTOR\\DATA1.HDR", disc).strip().endswith(
        "from edytor/data1.hdr")
    with pytest.raises(SystemExit, match = "no installer gone.hdr on the discs; they have DATA1.HDR"):
        extract_release.main(["--list", "--installer", "gone.hdr", disc])


def test_discs_without_an_installer_or_with_two_level_ones_are_refused(tmp_path):
    empty = write(tmp_path / "empty", {"readme.txt": b"x"})
    with pytest.raises(SystemExit, match = "no installer on the discs"):
        extract_release.main(["--list", empty])
    with pytest.raises(SystemExit, match = "they have none"):
        extract_release.main(["--list", "--installer", "a.msi", empty])
    header, volumes = build_installshield(5, GAME, GROUPS, DIRECTORIES)
    two = write(tmp_path / "two", {"DATA1.HDR": header, "DATA1.CAB": volumes[1], "Other.msi": b"x"})
    with pytest.raises(SystemExit, match = "2 installers at the same level"):
        extract_release.main(["--list", two])


@pytest.mark.parametrize("directories, files, message", [
    (("..",), [IsFile("escape.pod", b"x")], "outside the install folder"),
    (("",), [IsFile("A.POD", b"x"), IsFile("a.pod", b"y")], "writes a.pod twice"),
])
def test_an_installer_writing_outside_or_twice_is_refused(tmp_path, directories, files, message):
    disc = installshield_disc(tmp_path / "disc", files = files, groups = [("Program Files", 0, len(files) - 1)],
                              directories = directories)
    with pytest.raises(SystemExit, match = message):
        extract_release.main(["--list", disc])


def test_files_already_there_are_kept_unless_forced(tmp_path, capsys):
    disc = installshield_disc(tmp_path / "disc")
    game = tmp_path / "game"
    write(game, {"STARTUP.POD": b"old"})
    with pytest.raises(SystemExit, match = "already has STARTUP.POD; --force"):
        extract_release.main([disc, "-o", str(game)])
    write(game, {"SYSTEM/RENDER.INI": b"old"})
    with pytest.raises(SystemExit, match = "and 1 more"):
        extract_release.main([disc, "-o", str(game)])
    run(capsys, "--force", disc, "-o", str(game))
    assert tree(game)["STARTUP.POD"] == b"startup pod"


def test_a_file_that_fails_leaves_no_part_behind(tmp_path):
    files = [IsFile("good.pod", b"good"), IsFile("bad.pod", b"bad", md5 = b"\x01" * 16)]
    disc = installshield_disc(tmp_path / "disc", files = files, groups = [("Program Files", 0, 1)])
    with pytest.raises(SystemExit, match = "bad.pod fails the cabinet's MD5"):
        extract_release.main([disc, "-o", str(tmp_path / "game")])
    assert tree(tmp_path / "game") == {"good.pod": b"good"}


def test_a_zip_is_sent_back_to_be_unzipped(tmp_path):
    archive = tmp_path / "disc.zip"
    with zipfile.ZipFile(archive, "w") as handle:
        handle.writestr("Nocturne.iso", b"image")
    with pytest.raises(SystemExit, match = "is a zip; unzip it"):
        extract_release.main(["--list", str(archive)])


def test_versions_are_read_from_the_executables_alone(tmp_path, capsys):
    game = build_pe(resources = {16: {1: {0x409: version_resource((2, 0, 1, 0), {"FileVersion": "1.00.47"})}}})
    files = [IsFile("nocturne.exe", game), IsFile("tridx7.dll", b"MZ no version"),
             IsFile("STARTUP.POD", b"startup pod")]
    disc = installshield_disc(tmp_path / "disc", files, [("Program Files", 0, 2)],
                              extra = {"AVI/NOC1.AVI": b"movie", "AVI/attract.exe": game})
    out = run(capsys, "--versions", disc)
    assert out.splitlines() == ["1.00.47       nocturne.exe", "-             tridx7.dll",
                                "1.00.47       video/attract.exe"]
    assert not (tmp_path / "game").exists()
    package = msi_disc(tmp_path / "package", [("F1_game", "Main", "game.exe", len(game), None, 1)],
                       cab_files = [("F1_game", game)])
    assert run(capsys, "--versions", package).splitlines() == ["1.00.47       game.exe"]


def test_a_capture_closed_twice_records_once():
    found = []
    capture = extract_release._Capture("a.exe", found)
    capture.close()
    capture.close()
    assert found == [("a.exe", None)]


def test_extras_in_a_folder_of_their_own_leave_the_disc_folders_alone(tmp_path, capsys):
    header, volumes = build_installshield(5, GAME, GROUPS, DIRECTORIES)
    disc = write(tmp_path / "disc", {"DATA1.HDR": header, "DATA1.CAB": volumes[1], "AVI/NOC1.AVI": b"movie",
                                     "misje/data1.hdr": header, "misje/data1.cab": volumes[1]})
    out = run(capsys, "--list", "--installer", "misje/data1.hdr", disc)
    assert "video/" not in out and out.strip().endswith("2 files, 0.0 MiB, from misje/data1.hdr")
    assert "video/NOC1.AVI" in run(capsys, "--list", disc)


def test_an_early_installshield_5_cabinet_is_written_as_installed(tmp_path, capsys):
    header, _ = build_installshield(5, GAME[:2], [("pods", 0, 1)], DIRECTORIES, header_in_volume = True,
                                    early = True)
    disc = write(tmp_path / "disc", {"data1.cab": header})
    run(capsys, disc, "-o", str(tmp_path / "game"))
    assert tree(tmp_path / "game") == {"STARTUP.POD": b"startup pod", "SYSTEM/RENDER.INI": b"[render]"}


def test_a_disc_that_cant_be_read_is_named(tmp_path):
    with pytest.raises(SystemExit, match = "extract_release.py: .*gone.iso"):
        extract_release.main(["--list", str(tmp_path / "gone.iso")])


def test_writing_needs_an_output_folder(tmp_path):
    with pytest.raises(SystemExit) as exit_info:
        extract_release.main([str(tmp_path)])
    assert exit_info.value.code == 2


def test_runs_as_a_script(tmp_path, capsys, monkeypatch):
    disc = installshield_disc(tmp_path / "disc")
    monkeypatch.setattr(sys, "argv", ["extract_release.py", "--list", disc])
    runpy.run_path(os.path.join(SCRIPTS_DIR, "extract_release.py"), run_name = "__main__")
    assert "STARTUP.POD" in capsys.readouterr().out
