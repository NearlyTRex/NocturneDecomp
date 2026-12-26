#!/usr/bin/env python3
"""Write a release's game files out of its installer, without running the installer.

Reads the discs as images (.iso, or a raw .bin ripped with its .cue) or as folders (a mounted
or copied disc, or an unpacked download), finds the installer on them, and writes what it
would install into the output folder: the PODs, executable, DLLs and loose data, laid out as an
install is. Nocturne's attract movies, which stay on the disc, go into video/ beside the movie
the installer puts there.

    python3 scripts/Python/extract_release.py "Nocturne cd1.iso" "Nocturne cd2.iso" -o ~/Games/Nocturne

Every disc of a set is named, in any order: an installer spanning discs keeps its later
cabinets on them. It reads InstallShield 5 and 6 cabinets (data1.hdr and data1.cab on) and
Windows Installer packages (an .msi and its cabinet). On a disc whose setup offers a language
(Nocturne's v1.00.47 carries six), --language picks it, English when not given, and the
default settings file setup's own script writes comes too. When a disc carries more than one
installer, the one nearest the top is read; --installer names another. --list prints what
would be written without writing it, and --versions the version each executable and DLL in it
gives itself (its FileVersion, as 1.00.47), reading only those out of the installer. Files
already in the output folder are left alone and the run refused, unless --force.
"""

import argparse
import io
import os
import posixpath
import sys
import zipfile

from installer_formats import iscab, mscab, pe_version
from installer_formats.cfb import CompoundFile
from installer_formats.errors import FormatError
from installer_formats.msi import Database
from installer_formats.sources import DiscSet, open_source

INSTALLSHIELD_HEADER = "data1.hdr"
INSTALLSHIELD_FIRST_VOLUME = "data1.cab"
# InstallShield 5's support files, which setup's own script copies after the install: on the
# multi-language Nocturne disc (v1.00.47) each language's POD and readme in a group of their
# own, and the default settings file.
SUPPORT_HEADER = "_user1.hdr"
SUPPORT_VOLUME = "_user1.cab"
LANGUAGE_GROUP_SUFFIX = " OS Independent Files"
LANGUAGE_INDEPENDENT = "Language Independent"
DEFAULT_LANGUAGE = "English"
# The support files the script copies whatever the language, and where to.
SUPPORT_COPIES = {"nocturne.ini": "SYSTEM/nocturne.ini"}
WINDOWS_INSTALLER_SUFFIX = ".msi"
# InstallShield's own file groups (its engine, scripts and dialogs) are named "<Support>...",
# "<Engine>..." and "<Disk1>..."; the game's are not.
INSTALLER_GROUP_PREFIX = "<"
EMBEDDED_CABINET_PREFIX = "#"
# Folders a disc carries that the game reads but the installer leaves on the disc, and where
# they go in the install: Nocturne's attract movies, which the recreation plays from video/.
DISC_FOLDERS = {"AVI": "video"}
# The files --versions reads the version resource of
VERSIONED_SUFFIXES = (".exe", ".dll")
NO_VERSION = "-"
PART_SUFFIX = ".part"
COPY_BLOCK = 1 << 20
MEBIBYTE = 1 << 20


class Plan:
    """Files to write, by path under the install folder, and the pass that writes them:
    extract(open_output) calls open_output(path) for a handle, writes the file and closes it.
    A file open_output returns None for is skipped."""

    def __init__(self, files, extract):
        self.files = files
        self.extract = extract


def find_installers(discs):
    """Every installer on the discs, by path, nearest the top first."""
    found = []
    for _, path in discs.paths():
        folder, name = posixpath.split(path)
        name = name.lower()
        if name == INSTALLSHIELD_HEADER or name.endswith(WINDOWS_INSTALLER_SUFFIX):
            found.append(path)
        elif name == INSTALLSHIELD_FIRST_VOLUME \
                and discs.find(posixpath.join(folder, INSTALLSHIELD_HEADER)) is None:
            found.append(path)
    return sorted(found, key = lambda path: (path.count("/"), path.lower()))


def choose_installer(discs, wanted = None):
    installers = find_installers(discs)
    if wanted is not None:
        match = [path for path in installers if path.lower() == wanted.replace("\\", "/").lower()]
        if not match:
            raise ValueError(f"no installer {wanted} on the discs; they have "
                             f"{', '.join(installers) or 'none'}")
        return match[0]
    if not installers:
        raise ValueError("no installer on the discs (no data1.hdr, data1.cab or .msi)")
    nearest = [path for path in installers if path.count("/") == installers[0].count("/")]
    if len(nearest) > 1:
        raise ValueError(f"the discs have {len(nearest)} installers at the same level "
                         f"({', '.join(nearest)}); pick one with --installer")
    return installers[0]


def _cabinet_plan(cabinet, chosen):
    """chosen is [(cab_file, install path)]."""
    def extract(open_output):
        for cab_file, path in chosen:
            out = open_output(path)
            if out is not None:
                cabinet.extract(cab_file, out)
                out.close()

    return Plan([(path, cab_file.size) for cab_file, path in chosen], extract)


def installshield_plan(discs, header_path):
    folder = posixpath.dirname(header_path)
    with discs.open(header_path) as handle:
        header = handle.read()
    cabinet = iscab.Cabinet(header, lambda number: discs.open_beside(folder, f"data{number}.cab"))
    files = [cab_file for cab_file in cabinet.files if not cab_file.group.startswith(INSTALLER_GROUP_PREFIX)]
    cabinet.check_volumes(files)
    return _cabinet_plan(cabinet, [(cab_file, cab_file.path) for cab_file in files])


def _one_language(language):
    return f"the discs have only one language, so --language {language} has nothing to pick"


def support_languages(cabinet):
    """The languages a support cabinet carries files for, by name, each with its files."""
    languages = {}
    for cab_file in cabinet.files:
        if cab_file.group.endswith(LANGUAGE_GROUP_SUFFIX):
            name = cab_file.group[:-len(LANGUAGE_GROUP_SUFFIX)]
            if name != LANGUAGE_INDEPENDENT:
                languages.setdefault(name, []).append(cab_file)
    return languages


def support_plan(discs, header_path, language, installed):
    """What setup's script copies from its support files: the language's files, and each of
    SUPPORT_COPIES the install doesn't already have. None when the disc has no support files."""
    folder = posixpath.dirname(header_path)
    handle = discs.open_beside(folder, SUPPORT_HEADER)
    if handle is None:
        return None
    with handle:
        header = handle.read()
    cabinet = iscab.Cabinet(header, lambda number: discs.open_beside(folder, SUPPORT_VOLUME)
                            if number == 1 else None)
    chosen = []
    languages = support_languages(cabinet)
    if languages:
        wanted = DEFAULT_LANGUAGE if language is None else language
        match = [name for name in languages if name.lower().startswith(wanted.lower())]
        if not match:
            raise ValueError(f"the discs have no {wanted}; they have {', '.join(sorted(languages))}")
        chosen += [(cab_file, cab_file.path) for cab_file in languages[match[0]]]
    elif language is not None:
        raise ValueError(_one_language(language))
    have = {path.lower() for path in installed}
    for cab_file in cabinet.files:
        target = SUPPORT_COPIES.get(cab_file.path.lower())
        if target is not None and target.lower() not in have:
            chosen.append((cab_file, target))
    return _cabinet_plan(cabinet, chosen)


def extract_members(handle, paths, open_output):
    """Extract the cabinet's files named in `paths` (member name -> output path).

    Returns the names the cabinet lacks."""
    missing = set(paths)

    def open_member(cab_file):
        if cab_file.name not in paths:
            return None
        missing.discard(cab_file.name)
        return open_output(paths[cab_file.name])

    mscab.Cabinet(handle).extract(open_member)
    return sorted(missing)


def windows_installer_plan(discs, package_path):
    folder = posixpath.dirname(package_path)
    database = Database(CompoundFile(discs.open(package_path)))
    installed = [entry for entry in database.installed_files() if entry.path is not None]
    by_cabinet = {}
    for entry in installed:
        by_cabinet.setdefault(entry.cabinet, {})[entry.key] = "/".join(entry.path)

    def open_cabinet(name):
        if name.startswith(EMBEDDED_CABINET_PREFIX):
            return database.open_stream(name[len(EMBEDDED_CABINET_PREFIX):])
        return discs.open_beside(folder, name)

    for name in by_cabinet:
        handle = open_cabinet(name)
        if handle is None:
            raise FormatError(f"{name} is missing; name the disc that has it")
        handle.close()

    def extract(open_output):
        for name, paths in by_cabinet.items():
            with open_cabinet(name) as handle:
                missing = extract_members(handle, paths, open_output)
            if missing:
                raise FormatError(f"{name} lacks {', '.join(missing)}")

    return Plan([("/".join(entry.path), entry.size) for entry in installed], extract)


def disc_folder_plan(discs):
    """The files of the DISC_FOLDERS at the top of each disc, under their install folder."""
    copies = []
    for source, path in discs.paths():
        top, _, rest = path.partition("/")
        target = next((install for disc, install in DISC_FOLDERS.items() if disc.lower() == top.lower()), None)
        if target is not None and rest:
            copies.append((source, path, f"{target}/{rest}"))

    def extract(open_output):
        for source, path, target in copies:
            out = open_output(target)
            if out is None:
                continue
            with source.open(path) as handle:
                while block := handle.read(COPY_BLOCK):
                    out.write(block)
            out.close()

    return Plan([(target, source.size(path)) for source, path, target in copies], extract)


def plan_release(discs, installer = None, language = None):
    path = choose_installer(discs, installer)
    if path.lower().endswith(WINDOWS_INSTALLER_SUFFIX):
        plans = [windows_installer_plan(discs, path)]
    else:
        plans = [installshield_plan(discs, path)]
        support = support_plan(discs, path, language, [file_path for file_path, _ in plans[0].files])
        if support is not None:
            plans.append(support)
    if language is not None and len(plans) == 1:
        raise ValueError(_one_language(language))
    # The disc's own folders belong to the game its top installer puts in, not to the extras a
    # disc carries in folders of their own (the Polish disc's editor, missions and theme).
    if "/" not in path:
        plans.append(disc_folder_plan(discs))
    seen = {}
    for plan in plans:
        for file_path, _ in plan.files:
            parts = file_path.split("/")
            if any(part in ("", ".", "..") or ":" in part for part in parts):
                raise FormatError(f"the installer writes {file_path}, outside the install folder")
            if file_path.lower() in seen:
                raise FormatError(f"the installer writes {file_path} twice")
            seen[file_path.lower()] = file_path
    return path, plans


class _PartFile:
    """A file written under a temporary name: closed, it is renamed into place; abandoned, as
    one still open when the run stops is, it is removed."""

    def __init__(self, target):
        self.target = target
        self.handle = open(target + PART_SUFFIX, "wb")
        self.done = False

    def write(self, data):
        self.handle.write(data)

    def close(self):
        self.handle.close()
        os.replace(self.target + PART_SUFFIX, self.target)
        self.done = True

    def abandon(self):
        if not self.done:
            self.handle.close()
            os.remove(self.target + PART_SUFFIX)
            self.done = True


def write_release(plans, output, force = False, report = print):
    targets = {path: os.path.join(output, *path.split("/")) for plan in plans for path, _ in plan.files}
    existing = [path for path, target in targets.items() if os.path.exists(target)]
    if existing and not force:
        raise ValueError(f"{output} already has {existing[0]}"
                         f"{f' and {len(existing) - 1} more' if len(existing) > 1 else ''}; "
                         "--force replaces them")

    parts = []

    def open_output(path):
        report(path)
        os.makedirs(os.path.dirname(targets[path]), exist_ok = True)
        parts.append(_PartFile(targets[path]))
        return parts[-1]

    try:
        for plan in plans:
            plan.extract(open_output)
    finally:
        for part in parts:
            part.abandon()


class _Capture(io.BytesIO):
    """A versioned file read into memory; closed, it records the version it gives itself."""

    def __init__(self, path, found):
        super().__init__()
        self.path = path
        self.found = found

    def close(self):
        if not self.closed:
            self.found.append((self.path, pe_version.file_version(self.getvalue())))
        super().close()


def read_versions(plans):
    """Each executable and DLL the plans write, by path, with the version its version resource
    gives, or None when it has none. Only those files are read out of the installer."""
    found = []

    def open_output(path):
        return _Capture(path, found) if path.lower().endswith(VERSIONED_SUFFIXES) else None

    for plan in plans:
        plan.extract(open_output)
    return sorted(found, key = lambda entry: entry[0].lower())


def open_discs(paths):
    sources = []
    for path in paths:
        if os.path.isfile(path) and zipfile.is_zipfile(path):
            raise ValueError(f"{path} is a zip; unzip it and name what it held")
        sources.append(open_source(path))
    return DiscSet(sources)


def main(argv = None):
    parser = argparse.ArgumentParser(description = __doc__,
                                     formatter_class = argparse.RawDescriptionHelpFormatter)
    parser.add_argument("sources", nargs = "+", metavar = "DISC",
                        help = "a disc image or a folder holding a disc's files; every disc of a set")
    parser.add_argument("-o", "--output", help = "the folder to write the install into")
    parser.add_argument("--installer", metavar = "PATH",
                        help = "the installer to read, by its path on the disc, as edytor/data1.hdr")
    parser.add_argument("--language", metavar = "NAME",
                        help = "the language to install from a multi-language disc, as German "
                               "(English when not given)")
    parser.add_argument("--list", action = "store_true",
                        help = "print what would be written, and write nothing")
    parser.add_argument("--versions", action = "store_true",
                        help = "print the version each executable and DLL gives itself, and write nothing")
    parser.add_argument("--force", action = "store_true",
                        help = "replace files already in the output folder")
    args = parser.parse_args(argv)
    if not args.list and not args.versions and args.output is None:
        parser.error("--output is needed unless --list or --versions")
    try:
        discs = open_discs(args.sources)
        installer, plans = plan_release(discs, args.installer, args.language)
        files = [entry for plan in plans for entry in plan.files]
        total = sum(size for _, size in files)
        if args.versions:
            for path, version in read_versions(plans):
                print(f"{version or NO_VERSION:<12}  {path}")
            return
        if args.list:
            for path, size in files:
                print(f"{size:>12}  {path}")
            print(f"{len(files)} files, {total / MEBIBYTE:.1f} MiB, from {installer}")
            return
        write_release(plans, args.output, args.force)
        print(f"Wrote {len(files)} files, {total / MEBIBYTE:.1f} MiB, from {installer} to {args.output}")
    except (OSError, ValueError, FormatError) as error:
        sys.exit(f"extract_release.py: {error}")


if __name__ == "__main__":
    main()
