#!/usr/bin/env python3
"""Linter for the build's authenticity toggles.

`shims/config/shim_config_authentic.h` is the fidelity dial board: one flag per
deviation from the shipped binary, each with a doc comment saying what the
original did and what the alternative does. Nothing enforces that the board
stays true, and it drifted:

  - NOCTURNE_AUTHENTIC_VOICE had a full doc comment describing a working
    dev-friendly path and ZERO gate sites anywhere in the tree.
  - NOCTURNE_AUTHENTIC_SHADER_LIGHTING gated a call whose only consumer had
    been deleted with the old GL shim, so both positions behaved identically.
  - NOCTURNE_AUTHENTIC_RESOLUTION_STEP's only gate sat inside the #else of
    NOCTURNE_AUTHENTIC_RESOLUTION_LIST, making it unreachable at the default.
  - docs/authenticity-flags.md claimed 39 flags and "every flag defaults to 0"
    while the header held 41 and four defaulted to 1.

Each check below exists because one of those got through review.

  1. UNGATED    every toggle has at least one gate site outside config/
  2. ORPHAN     every toggle referenced in the tree is defined in the header
  3. NESTED     toggles gated inside another toggle (review list, not an error)
  4. DOC SYNC   docs/authenticity-flags.md names exactly the header's toggles,
                and the header's own index table matches its #defines
  5. DOC SHAPE  every doc block has a "1:" line, a "0:" line and an override line
  6. COUNTS     docs/authenticity-flags.md's "N toggles." is the header's count,
                and docs/releasing.md shows what cmake/vanilla.cmake makes of
                the index table's kinds: how many it sets, and which host
                toggles it leaves

Checks 1, 2, 4, 5 and 6 fail the run. Check 3 only reports: a nested gate is
sometimes correct (CEdButton::paint scales the label of a button that only the
editor draws) and sometimes a dead flag (RESOLUTION_STEP). Reviewed-and-correct
nestings go in check_authentic_flags_skip.txt so the report stays actionable.

Run from anywhere:
    python3 scripts/Python/check_authentic_flags.py
"""

import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TREE = os.path.join(ROOT, 'annotations', 'nocedit.exe', 'pseudocode')
CONFIG_DIR = os.path.join(TREE, 'shims', 'config')
HEADER = os.path.join(CONFIG_DIR, 'shim_config_authentic.h')
DOC = os.path.join(ROOT, 'docs', 'authenticity-flags.md')
RELEASING = os.path.join(ROOT, 'docs', 'releasing.md')
SKIP = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                    'check_authentic_flags_skip.txt')

SOURCE_EXT = ('.c', '.cpp', '.h')
PRUNE_DIRS = {'build', '.git', '__pycache__'}

# A toggle is an `#ifndef X / #define X <0|1>` pair. That deliberately excludes
# the header's codegen macros (NOCTURNE_FMT_PTR, NOCTURNE_ARG_PTR), which are
# resolved from a toggle rather than being one.
TOGGLE_RE = re.compile(
    r'^#ifndef[ \t]+(NOCTURNE_[A-Z0-9_]+)[ \t]*\n'
    r'#define[ \t]+\1[ \t]+([01])[ \t]*$',
    re.M)

# Membership is whatever the header defines, so a peer like NOCTURNE_EDITOR_BUILD
# -- whose axis is "which binary", not "shipped or improved" -- counts without
# wearing the AUTHENTIC_ prefix. This prefix is only used to catch references to
# flags that look like ours but are defined nowhere (a typo, or a flag deleted
# out from under a gate).
POLICED_PREFIX = 'NOCTURNE_AUTHENTIC_'

CPP_IF = re.compile(r'^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b(.*)')
NOCT = re.compile(r'NOCTURNE_[A-Z0-9_]+')


# A comment, or a literal that may hold what looks like one. An ordinary literal
# ends with its line, so the apostrophe in `#error Can't` hides nothing below it.
_TOKENS = re.compile(
    r'''//[^\n]*|/\*.*?(?:\*/|\Z)|\bR"([^\s()\\]*)\(.*?\)\1"'''
    r'''|"(?:\\.|[^"\\\n])*"?|'(?:\\.|[^'\\\n])*'?''', re.S)
_NOT_NEWLINE = re.compile(r'[^\n]')


def strip_comments(text):
    """Blank out // and /* */ comments, preserving line structure.

    A flag named only in another flag's doc comment must not count as a gate
    site -- that is exactly how VOICE looked live for as long as it did.
    """
    return _TOKENS.sub(lambda m: _NOT_NEWLINE.sub(' ', m[0]) if m[0].startswith(('//', '/*')) else m[0], text)


def source_files():
    for dirpath, dirnames, filenames in os.walk(TREE):
        dirnames[:] = [d for d in dirnames if d not in PRUNE_DIRS]
        for fn in sorted(filenames):
            if fn.endswith(SOURCE_EXT):
                yield os.path.join(dirpath, fn)


def rel(path):
    return os.path.relpath(path, ROOT)


def read_toggles():
    with open(HEADER, encoding="utf-8") as f:
        text = f.read()
    toggles = {name: int(val) for name, val in TOGGLE_RE.findall(text)}
    return text, toggles


def aliases(name):
    """Every spelling the docs might use for a flag.

    The sibling doc writes flags bare (`HUD_SCALE`); the header writes them in
    full. Accept either, and the half-stripped form too.
    """
    out = {name}
    if name.startswith('NOCTURNE_'):
        out.add(name[len('NOCTURNE_'):])
    if name.startswith(POLICED_PREFIX):
        out.add(name[len(POLICED_PREFIX):])
    return out


def load_skips():
    """Reviewed exemptions, one per line, `kind:key`.

        nested:<relpath>:<FLAG>   this nesting was reviewed and is correct
        ungated:<FLAG>            this flag legitimately has no gate site

    Blank lines and # comments ignored.
    """
    skips = {'nested': set(), 'ungated': set()}
    if not os.path.exists(SKIP):
        return skips
    with open(SKIP, encoding="utf-8") as f:
        for lineno, line in enumerate(f, 1):
            line = line.split('#', 1)[0].strip()
            if not line:
                continue
            kind, _, key = line.partition(':')
            if kind in skips and key:
                skips[kind].add(key)
            else:
                print(f'  ! {rel(SKIP)}:{lineno}: unrecognised entry '
                      f'{line!r}', file=sys.stderr)
    return skips


def _nested_gates(code, is_ours):
    """(line, flag, the open gates around it) of each of our flags tested inside another's gate."""
    # One entry per open #if: its line and the family flags it tests. An
    # #elif's flag only matters once the branches above it are off, the
    # same as a gate inside their #else, so it nests in them too.
    stack = []
    for lineno, line in enumerate(code.split('\n'), 1):
        m = CPP_IF.match(line)
        kind, rest = m.group(1, 2) if m else (None, '')
        if kind in ('if', 'ifdef', 'ifndef', 'elif'):
            mine = [n for n in NOCT.findall(rest) if is_ours(n)]
            opened, chain = stack.pop() if kind == 'elif' and stack else (lineno, [])
            outer = [(ln, ns) for ln, ns in stack + [(opened, chain)] if ns]
            if outer:
                ctx = '; '.join(f'{",".join(ns)}@{ln}' for ln, ns in outer)
                yield from ((lineno, flag, ctx) for flag in mine)
            stack.append((opened, chain + mine))
        elif kind == 'endif' and stack:
            stack.pop()


def scan_tree(toggles):
    """Collect references and nested-gate findings from every source file.

    Returns (refs, nested) where refs maps every family identifier seen in code
    to the files naming it, in walk order, and nested is a list of
    (relpath, lineno, flag, context) tuples.
    """
    refs = {}
    nested = []

    def is_ours(name):
        return name in toggles or name.startswith(POLICED_PREFIX)

    for path in source_files():
        # config/ defines the toggles and cross-references them in prose; it is
        # never a gate site.
        if os.path.commonpath([os.path.abspath(path), CONFIG_DIR]) == CONFIG_DIR:
            continue
        try:
            with open(path, errors='replace', encoding='utf-8') as f:
                code = strip_comments(f.read())
        except OSError as exc:
            print(f'  ! cannot read {rel(path)}: {exc}', file=sys.stderr)
            continue
        for name in dict.fromkeys(filter(is_ours, NOCT.findall(code))):
            refs.setdefault(name, []).append(rel(path))
        nested += [(rel(path), lineno, flag, ctx) for lineno, flag, ctx in _nested_gates(code, is_ours)]

    return refs, nested


def parse_index_table(header_text):
    """Parse the header's index table, if it has one yet.

    Rows look like `| \\`FLAG\\` | 0 | ... |`. Extra columns are ignored so the
    table can grow a category or summary column without touching this parser.
    Returns {} when no table is present.
    """
    rows = {}
    row_re = re.compile(
        r'^//\s*\|\s*`(NOCTURNE_[A-Z0-9_]+)`\s*\|\s*([01])\s*\|', re.M)
    for name, val in row_re.findall(header_text):
        rows[name] = int(val)
    return rows


def index_kinds(header_text):
    """The index table's (flag, kind) pairs, in table order; [] before it has a
    kind column. cmake/vanilla.cmake reads the same column."""
    row_re = re.compile(
        r'^//\s*\|\s*`(NOCTURNE_[A-Z0-9_]+)`\s*\|\s*[01]\s*\|\s*([a-z]+)\s*\|', re.M)
    return row_re.findall(header_text)


def toggle_count_claim():
    """The "N toggles." docs/authenticity-flags.md opens its list with, or None."""
    if not os.path.exists(DOC):
        return None
    with open(DOC, encoding="utf-8") as f:
        found = re.search(r'^(\d+) toggles\.', f.read(), re.M)
    return int(found.group(1)) if found else None


def vanilla_claims():
    """What docs/releasing.md shows cmake/vanilla.cmake printing: the toggles it
    sets, and the host toggles it leaves, by short name in table order. None
    when the doc or its vanilla lines are missing."""
    if not os.path.exists(RELEASING):
        return None
    with open(RELEASING, encoding="utf-8") as f:
        text = f.read()
    count = re.search(r'^-- vanilla: (\d+) toggles set to the shipped behaviour', text, re.M)
    host = re.search(r'^-- vanilla: (\d+) left at their defaults \(host\):(.*?)^```', text,
                     re.M | re.S)
    if not count or not host:
        return None
    names = [n.strip() for n in host.group(2).split(',') if n.strip()]
    return int(count.group(1)), int(host.group(1)), names


def short_name(name):
    """A toggle as vanilla.cmake prints it: AUTHENTIC_ and NOCTURNE_ dropped."""
    return name.removeprefix('NOCTURNE_').removeprefix('AUTHENTIC_')


BACKTICKED = re.compile(r'`([A-Z][A-Z0-9_]*)`')


def doc_flags():
    """Flags named in docs/authenticity-flags.md, split by how sure we are.

    The doc writes them without the family prefix (`HUD_SCALE`), so backticked
    upper-case words are resolved against the header's names.

    Returns (named, claimed). `named` is every backticked candidate, used to
    decide which toggles the doc covers. `claimed` is the subset that must
    resolve to a real toggle: multi-word names anywhere, plus anything in a
    table row, where prose does not reach. That split is what lets a deleted
    single-word flag like `VOICE` be caught in the flag tables without
    `START` or `RAISE` being flagged in a sentence.
    """
    if not os.path.exists(DOC):
        return None, set()
    with open(DOC, encoding="utf-8") as f:
        lines = f.read().split('\n')
    named, claimed = set(), set()
    for line in lines:
        found = set(BACKTICKED.findall(line))
        named |= found
        in_table = line.lstrip().startswith('|')
        claimed |= {s for s in found
                    if in_table or re.fullmatch(r'[A-Z][A-Z0-9]*(_[A-Z0-9]+)+', s)}
    return named, claimed


def doc_blocks(header_text):
    """Map flag -> its doc comment body, from `// FLAG` to the next directive."""
    blocks = {}
    cur = None
    body = []
    for line in header_text.split('\n'):
        m = re.match(r'^// (NOCTURNE_[A-Z0-9_]+)\s*$', line)
        if m:
            if cur:
                blocks[cur] = '\n'.join(body)
            cur, body = m.group(1), []
        elif cur is not None:
            if line.startswith('#'):
                blocks[cur] = '\n'.join(body)
                cur, body = None, []
            else:
                body.append(line)
    if cur:
        blocks[cur] = '\n'.join(body)
    return blocks


def _check_gated(refs, family, exempted):
    """1 -- toggles with no gate site. Returns how many failed."""
    without = sorted(set(family) - set(refs))
    ungated = [name for name in without if name not in exempted]
    exempt = [name for name in without if name in exempted]
    print(f'\n[1] ungated toggles: {len(ungated)} '
          f'({len(exempt)} exempt)')
    for name in ungated:
        print(f'  FAIL {name} -- defined and documented, but no gate site '
              f'outside config/')
    for name in exempt:
        print(f'  ok   {name} -- exempt, see {rel(SKIP)}')
    return len(ungated)


def _check_defined(refs, family):
    """2 -- flags referenced but defined nowhere. Returns how many."""
    orphans = sorted(set(refs) - set(family))
    print(f'\n[2] undefined references: {len(orphans)}')
    for name in orphans:
        where = refs[name]
        print(f'  FAIL {name} -- referenced in {len(where)} file(s), '
              f'not defined in the header')
        for w in where[:5]:
            print(f'         {w}')
    return len(orphans)


def _report_nested(nested, reviewed):
    """3 -- nested gates. Informational: correct as often as not."""
    unreviewed = [(f, ln, flag, ctx) for f, ln, flag, ctx in nested if f'{f}:{flag}' not in reviewed]
    print(f'\n[3] nested gates: {len(nested)} '
          f'({len(unreviewed)} unreviewed) -- review, not failure')
    for f, ln, flag, ctx in unreviewed:
        print(f'  ?    {f}:{ln}  {flag}  inside {ctx}')
    if unreviewed:
        print(f'       once reviewed, record as "nested:<path>:<flag>" in '
              f'{rel(SKIP)}')


def _print_problems(problems, ok):
    """A FAIL line for each problem, or the ok line when there are none. Returns how many."""
    for problem in problems:
        print(f'  FAIL {problem}')
    if not problems:
        print(f'  ok   {ok}')
    return len(problems)


def _check_doc_names(family):
    """4 -- docs/authenticity-flags.md names every toggle and nothing else."""
    ok = f'{rel(DOC)} names all {len(family)} toggles'
    named, claimed = doc_flags()
    if named is None:
        return _print_problems([f'{rel(DOC)} not found'], ok)
    known = {alias: n for n in family for alias in aliases(n)}
    documented = {known[s] for s in named if s in known}
    # A claimed name that matches no toggle is either a stale entry or a
    # typo; both want reporting.
    return _print_problems(
        [f'{rel(DOC)} does not name {name}' for name in sorted(set(family) - documented)]
        + [f'{rel(DOC)} names `{s}`, which is not a toggle' for s in sorted(claimed - set(known))], ok)


def _check_index(header_text, family):
    """4 -- the header's own index table matches its #defines."""
    index = parse_index_table(header_text)
    if not index:
        print('  note the header has no index table yet; '
              'add one and this check starts verifying its defaults')
        return 0
    return _print_problems(
        [f'index table says {name} defaults to {listed}, #define says {family[name]}'
         for name, listed in index.items() if name in family and listed != family[name]]
        + [f'index table omits {name}' for name in sorted(set(family) - set(index))]
        + [f'index table lists {name}, which is not a toggle' for name in sorted(set(index) - set(family))],
        f'index table matches all {len(family)} #defines')


_SHAPE = (('"1:" line', re.compile(r'^//\s+1:', re.M)),
          ('"0:" line', re.compile(r'^//\s+0:', re.M)),
          ('override line', re.compile('Override with')))


def _shape_problem(name, body):
    """What a toggle's doc block lacks, None when it is well formed."""
    if body is None:
        return f'{name} has no doc block'
    missing = [part for part, pattern in _SHAPE if not pattern.search(body)]
    return f'{name} lacks {", ".join(missing)}' if missing else None


def _check_doc_blocks(header_text, family):
    """5 -- every doc block has its three lines. Returns how many do not."""
    print('\n[5] doc shape')
    blocks = doc_blocks(header_text)
    problems = [_shape_problem(name, blocks.get(name)) for name in sorted(family)]
    return _print_problems([p for p in problems if p], f'all {len(family)} doc blocks well formed')


def _check_vanilla(header_text):
    """6 -- docs/releasing.md shows what the index table's kinds come to."""
    kinds = index_kinds(header_text)
    if not kinds:
        print('  note the index table has no kind column; vanilla counts not checked')
        return 0
    host = [short_name(n) for n, kind in kinds if kind == 'host']
    shipped = sum(1 for _, kind in kinds if kind not in ('host', 'binary'))
    expected = (shipped, len(host), host)
    claims = vanilla_claims()
    return _print_problems(
        [] if claims == expected else [
            f'{rel(RELEASING)} shows vanilla setting {claims}, the index table gives {expected}'],
        f'{rel(RELEASING)} shows vanilla setting {shipped}, leaving {len(host)} host toggles')


def _check_counts(header_text, family):
    """6 -- the counts the docs give. Returns how many are wrong."""
    print('\n[6] counts')
    claimed = toggle_count_claim()
    return _print_problems(
        [] if claimed == len(family) else [f'{rel(DOC)} says {claimed} toggles, the header has {len(family)}'],
        f'{rel(DOC)} counts {len(family)} toggles') + _check_vanilla(header_text)


def main():
    if not os.path.exists(HEADER):
        print(f'FATAL: {rel(HEADER)} not found', file=sys.stderr)
        return 2

    header_text, family = read_toggles()
    if not family:
        print(f'FATAL: no toggles parsed from {rel(HEADER)}', file=sys.stderr)
        return 2

    refs, nested = scan_tree(family)
    skips = load_skips()
    print(f'{len(family)} toggles in {rel(HEADER)} '
          f'({sum(1 for v in family.values() if v == 1)} default to 1)')
    failures = _check_gated(refs, family, skips['ungated']) + _check_defined(refs, family)
    _report_nested(nested, skips['nested'])
    print('\n[4] doc sync')
    failures += _check_doc_names(family) + _check_index(header_text, family)
    failures += _check_doc_blocks(header_text, family) + _check_counts(header_text, family)
    print(f'\n{"FAIL" if failures else "PASS"}: {failures} problem(s)')
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
