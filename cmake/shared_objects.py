#!/usr/bin/env python3
"""
Finds the game sources whose objects another build already compiled, so a lane
that differs only in its authenticity toggles links those and compiles the rest.

A source can be shared when both builds compile it to the same thing:
    - the two builds use the same compiler and flags, toggles aside
    - nocturne.h, preprocessed under each build's toggles, reads the same, with
      the same macros
    - the source includes nothing else, and names no toggle that differs, nor a
      macro that expands to one

When the first two don't hold, nothing is shared and every source is compiled.

build.txt, which each build writes, has one key=value per line:
    compiler=<path>       flag=<argument for preprocessing nocturne.h>
    define=<NAME=VALUE>   identity=<anything else that must match>

Reads  <shared>/build.txt and <shared>/objects_<module>.txt
       <lists>/sources_<module>.txt, as collect_sources.py writes them
Writes <out>/sources_<module>.txt, what is left to compile
       <out>/objects.txt, the objects to link
"""

import argparse
import os
import posixpath
import re
import subprocess
import sys


INCLUDE = re.compile(r'^\s*#\s*include\s*(.*?)\s*$', re.MULTILINE)
DEFINE = re.compile(r'#define (\w+)(.*)')
WORD = re.compile(r'\w+')

HEADER = 'nocturne.h'


class NotShared(Exception):
    """Why no object of the other build can be used."""


def read_lines(path):
    with open(path, 'r', encoding='utf-8') as f:
        return [line.rstrip('\n') for line in f if line.strip()]


def write_lines(path, lines):
    with open(path, 'w', encoding='utf-8') as f:
        f.writelines('%s\n' % line for line in lines)


def read_build(path):
    """A build.txt as {key: [values]}."""
    if not os.path.exists(path):
        raise NotShared('%s does not exist' % path)
    build = {'compiler': [], 'flag': [], 'define': [], 'identity': []}
    for line in read_lines(path):
        key, _, value = line.partition('=')
        build[key].append(value)
    return build


def differing_toggles(ours, theirs):
    """The names defined in one build only, or with another value."""
    for key in ('compiler', 'flag', 'identity'):
        if ours[key] != theirs[key]:
            raise NotShared('the builds differ in %s: %s, not %s' % (key, ours[key], theirs[key]))
    return {define.partition('=')[0] for define in set(ours['define']) ^ set(theirs['define'])}


def preprocess(build, header, run=subprocess.run):
    """The header as this build sees it, macro definitions included."""
    command = build['compiler'] + build['flag'] + ['-D' + define for define in build['define']]
    result = run(command + ['-w', '-x', 'c++', '-E', '-P', '-dD', header],
                 capture_output=True, text=True, check=False)
    if result.returncode != 0:
        raise NotShared('%s could not be preprocessed: %s' % (header, result.stderr.strip()[-300:]))
    return result.stdout.splitlines()


def without_toggles(lines, toggles):
    """The lines that are not a definition of one of the toggles."""
    kept = []
    for line in lines:
        match = DEFINE.match(line)
        if not match or match.group(1) not in toggles:
            kept.append(line)
    return kept


def toggle_names(lines, toggles):
    """The toggles, and every macro that expands to one of them."""
    macros = [match.groups() for match in map(DEFINE.match, lines) if match]
    names, found = set(toggles), True
    while found:
        found = {name for name, body in macros if name not in names and names & set(WORD.findall(body))}
        names |= found
    return names


def is_shareable(text, names):
    """Whether a source with this text compiles the same whatever the toggles are."""
    includes = {include.strip('"<>') for include in INCLUDE.findall(text)}
    return includes <= {HEADER} and not names & set(WORD.findall(text))


def find_object(source, objects):
    """The object of this source: the one named after the longest part of its path."""
    for suffix in ('.o', '.obj'):
        parts = source.split('/')
        for start in range(1, len(parts)):
            found = objects.get('/'.join(parts[start:]) + suffix)
            if found:
                return found
    return None


def by_path(objects):
    """The objects by the source path CMake put after <target>.dir/."""
    return {posixpath.normpath(path.replace('\\', '/').partition('.dir/')[2]): path for path in objects}


def split_module(sources, objects, names):
    """(sources to compile, objects to link) for one module."""
    known = by_path(objects)
    compiled, linked = [], []
    for source in sources:
        with open(source, 'r', encoding='utf-8', errors='replace') as f:
            shared = find_object(source, known) if is_shareable(f.read(), names) else None
        if shared:
            linked.append(shared)
        else:
            compiled.append(source)
    return compiled, linked


def names_to_avoid(args):
    """What a shareable source must not name, once the builds are known to agree on the rest."""
    ours = read_build(args.build_info)
    theirs = read_build(os.path.join(args.shared, 'build.txt'))
    toggles = differing_toggles(ours, theirs)
    header = without_toggles(preprocess(ours, args.header), toggles)
    if header != without_toggles(preprocess(theirs, args.header), toggles):
        raise NotShared('%s does not read the same under both sets of toggles' % HEADER)
    return toggle_names(header, toggles)


def main(argv=None):
    ap = argparse.ArgumentParser(description='Find the game objects another build can share.')
    ap.add_argument('--shared',     required=True, help="The other build's object lists")
    ap.add_argument('--build-info', required=True, help="This build's build.txt")
    ap.add_argument('--header',     required=True, help='Path of nocturne.h')
    ap.add_argument('--lists',      required=True, help='Directory of the sources_<module>.txt files')
    ap.add_argument('--out-dir',    required=True)
    ap.add_argument('modules',      nargs='+')
    args = ap.parse_args(argv)

    try:
        names = names_to_avoid(args)
    except NotShared as reason:
        print('sharing no objects: %s' % reason, file=sys.stderr)
        names = None

    os.makedirs(args.out_dir, exist_ok=True)
    left, objects = 0, []
    for module in args.modules:
        name = 'sources_%s.txt' % module
        compiled, linked = read_lines(os.path.join(args.lists, name)), []
        theirs = os.path.join(args.shared, 'objects_%s.txt' % module)
        if names is not None and os.path.exists(theirs):
            compiled, linked = split_module(compiled, read_lines(theirs), names)
        write_lines(os.path.join(args.out_dir, name), compiled)
        left += len(compiled)
        objects += linked
    write_lines(os.path.join(args.out_dir, 'objects.txt'), objects)
    if names is not None and not objects:
        print('sharing no objects: none in %s match a source' % args.shared, file=sys.stderr)
    print('%d objects shared, %d sources to compile' % (len(objects), left))
    return 0


if __name__ == '__main__':
    sys.exit(main())
