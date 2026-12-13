#!/usr/bin/env python3
"""Checks that the shims' own text is translated in every language.

A localised release translates through its language POD's msglist.txt, which
knows only the shipped game's strings. The text the shims add is translated by
translations/nocturne/<region>/msglist.txt instead, compiled in
(shims/core/message_lists.h). A string added to a menu without a line in each
of those shows in English on every localised release, and nothing said so.

  1. KEYS     every string literal the shims hand to the game's translation
              (localized, add_localized, append_localized, getLocalizedString)
              is in every region's list, unless the shipped binaries hold it,
              in which case the release's own msglist.txt has it
  2. REGIONS  every region's list has the same keys as the others

Text the shims translate from a table or a helper's answer (a key name, a cheat
label) is not a literal at the call, so check 1 cannot see it; check 2 still
holds it to the same keys in every region once one has it.

The shipped strings are the string constants of nocedit.exe and nocturne.exe,
from their generated include/constants/ headers.

Run from anywhere:
    python3 scripts/Python/check_translations.py
"""

import glob
import os
import re
import sys

from check_authentic_flags import strip_comments

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SHIMS = os.path.join(ROOT, 'annotations', 'nocedit.exe', 'pseudocode', 'shims')
TRANSLATIONS = os.path.join(ROOT, 'translations', 'nocturne')
CONSTANTS = [os.path.join(ROOT, 'annotations', program, 'pseudocode', 'include', 'constants')
             for program in ('nocedit.exe', 'nocturne.exe')]

SOURCE_EXT = ('.c', '.cpp', '.h')

# The calls that hand text to CMessageList::getLocalizedString: the engine's
# own, and the shims' wrappers around it.
CALL = re.compile(r'\b(?:localized|add_localized|append_localized|'
                  r'support_newmsg_cpp_getLocalizedString_FUN_005441f0)\s*\(')
LITERAL = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
# Two literals side by side, which C joins into one.
ADJACENT = re.compile(r'"\s*"')
# A list line: "key","text". Keys are ASCII in every codepage the lists use.
ENTRY = re.compile(r'^"([^"]*)",')


def unescape(literal):
    """A C literal's text, for the escapes a key can hold."""
    return literal.replace('\\"', '"').replace('\\\\', '\\')


def arguments(text, open_paren):
    """The text inside the parenthesis at `open_paren`, to its match."""
    depth = 0
    in_string = False
    i = open_paren
    while i < len(text):
        c = text[i]
        if in_string:
            if c == '\\':
                i += 1
            elif c == '"':
                in_string = False
        elif c == '"':
            in_string = True
        elif c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return text[open_paren + 1:i]
        i += 1
    return text[open_paren + 1:]


def keys_in(text):
    """The literal keys `text`'s translation calls hand over."""
    text = strip_comments(text)
    keys = set()
    for call in CALL.finditer(text):
        inside = ADJACENT.sub('', arguments(text, call.end() - 1))
        keys |= {unescape(s) for s in LITERAL.findall(inside)}
    return keys


def shim_keys():
    """Each literal key in the shims, with the files that use it."""
    found = {}
    for path in sorted(glob.glob(os.path.join(SHIMS, '**', '*'), recursive=True)):
        if not path.endswith(SOURCE_EXT):
            continue
        with open(path, encoding='latin-1') as f:
            for key in keys_in(f.read()):
                found.setdefault(key, []).append(os.path.relpath(path, ROOT))
    return found


def shipped_strings():
    """Every string constant of the shipped binaries."""
    strings = set()
    for folder in CONSTANTS:
        for path in glob.glob(os.path.join(folder, '*.h')):
            with open(path, encoding='latin-1') as f:
                strings |= {unescape(s) for s in LITERAL.findall(f.read())}
    return strings


def region_keys():
    """Each region's list, by region: the keys it translates."""
    regions = {}
    for path in sorted(glob.glob(os.path.join(TRANSLATIONS, '*', 'msglist.txt'))):
        with open(path, encoding='latin-1') as f:
            keys = {m.group(1) for m in map(ENTRY.match, f) if m}
        regions[os.path.basename(os.path.dirname(path))] = keys
    return regions


def main():
    regions = region_keys()
    if not regions:
        print(f'FATAL: no msglist.txt under {os.path.relpath(TRANSLATIONS, ROOT)}', file=sys.stderr)
        return 2
    keys = shim_keys()
    shipped = shipped_strings()
    failures = 0
    print(f'{len(keys)} literal keys in the shims, {len(regions)} regions: {", ".join(regions)}')

    print('\n[1] keys')
    ours = sorted(k for k in keys if k not in shipped)
    for key in ours:
        missing = [r for r, have in regions.items() if key not in have]
        if missing:
            print(f'  FAIL {key!r} ({", ".join(keys[key])}) is not in {", ".join(missing)}')
            failures += 1
    if not failures:
        print(f'  ok   all {len(ours)} keys the shipped game lacks are in every region')

    print('\n[2] regions')
    every = set().union(*regions.values())
    uneven = 0
    for region, have in regions.items():
        for key in sorted(every - have):
            print(f'  FAIL {region} lacks {key!r}, which another region has')
            uneven += 1
    if not uneven:
        print(f'  ok   every region has the same {len(every)} keys')
    failures += uneven

    print(f'\n{"FAIL" if failures else "PASS"}: {failures} problem(s)')
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
