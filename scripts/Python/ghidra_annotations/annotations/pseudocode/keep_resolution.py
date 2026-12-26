# Which of a function's suspects its hand-written .keep file has resolved, and which it introduces

import math
import re
from collections import Counter

# `for (...; i != 0; i = i + -1)`, and the same countdown as `while (true) { if (i == 0) break; ... }`
_COUNTDOWN_FOR_RE = re.compile(
    r'for\s*\([^;]*;[^;]*?\b\w+\s*!=\s*0\s*;'
    r'\s*\w+\s*=\s*\w+\s*\+\s*-1\s*\)')
_WHILE_TRUE_COUNTDOWN_RE = re.compile(
    r'while\s*\(\s*true\s*\)\s*\{[^{}]*?'
    r'\bif\s*\(\s*(\w+)\s*==\s*0\s*\)\s*break\s*;'
    r'\s*\1\s*=\s*\1\s*\+\s*-1\s*;')


def resolve_against_keep(suspects, sources, tracked):
    """(the suspects left with a keep in place, those the keep resolved).

    Suspects the keep *introduces* (keep-only matches) are added to those left,
    so they remain visible in reports.

    Args:
        suspects: The function's suspects
        sources: (its decompiled code, its keep's source)
        tracked: (the suspects a keep edit can fix, which are among `suspects`,
            what the same detectors find in the keep)
    """
    code, keep_source = sources
    code_counts, keep_counts = (Counter(_key(s) for s in found) for found in tracked)

    left, resolved = _split_tracked(suspects, tracked[0], code_counts, keep_counts)
    surplus = keep_counts - code_counts
    for s in tracked[1]:
        if surplus[_key(s)] > 0:
            surplus[_key(s)] -= 1
            left.append(dict(s, introduced_by='keep'))

    left, by_calls = _split_rep_sites(left, _rep_credits(code, keep_source, code_counts, keep_counts))
    by_name = [s for s in left if _names_intended_global(s, keep_source)]
    left = [s for s in left if not _names_intended_global(s, keep_source)]
    return left, [dict(s, resolution_source='keep') for s in resolved + by_calls + by_name]


def _key(suspect):
    return suspect.get('type'), suspect.get('match')


def _split_tracked(suspects, tracked, code_counts, keep_counts):
    """(the suspects the keep still has or that no keep edit can fix, the ones it fixed)."""
    # What the keep still carries, no more of each than the code has: a
    # duplicate the keep introduces is not one it left unresolved
    carried = code_counts & keep_counts
    # The tracked dicts are the ones in `suspects`, and two may be equal
    tracked_ids = {id(s) for s in tracked}
    left, resolved = [], []
    for s in suspects:
        if id(s) not in tracked_ids:
            left.append(s)
        elif carried[_key(s)] > 0:
            carried[_key(s)] -= 1
            left.append(s)
        else:
            resolved.append(s)
    return left, resolved


# Asm-anchored `unrolled_memcpy` / `unrolled_memset` suspects fire on REP
# MOVS/STOS in the binary's asm and bypass the source-side diff above. When the
# keep introduces explicit memcpy()/memset() calls beyond what the code had, each
# added call addresses one asm-side site.
#
# Special case: when the keep's body is essentially a single memcpy() (or
# memset()) call wrapping the entire function — e.g. `mmxOptimizedMemcpy`
# rewritten as just `memcpy(d,s,n)` — the binary's hand-rolled implementation may
# emit many REP MOVS (head bytes, dword bulk, tail bytes, MMX chunks). All of them
# serve the one logical copy, so none is left.
def _rep_credits(code, keep_source, code_counts, keep_counts):
    """{suspect type: how many of its REP sites the keep answers}."""
    memsets = _added_calls(code, keep_source, 'memset')
    memcpys = (_added_calls(code, keep_source, 'memcpy') + _collapsed_loops(code, keep_source, code_counts, keep_counts))
    if memcpys and _is_trivial_call_wrapper(keep_source, 'memcpy'):
        memcpys = math.inf
    if memsets and _is_trivial_call_wrapper(keep_source, 'memset'):
        memsets = math.inf
    return {'unrolled_memcpy': memcpys, 'unrolled_memset': memsets}


def _split_rep_sites(suspects, rep_credits):
    """(the suspects left, the asm-anchored ones the credits answer)."""
    prefixes = {'unrolled_memcpy': 'MOVS', 'unrolled_memset': 'STOS'}
    left, resolved = [], []
    for s in suspects:
        kind = s.get('type')
        if kind in prefixes and (s.get('match') or '').startswith(prefixes[kind]) and rep_credits[kind] > 0:
            rep_credits[kind] -= 1
            resolved.append(s)
        else:
            left.append(s)
    return left, resolved


def _collapsed_loops(code, keep_source, code_counts, keep_counts):
    """How many copy loops of the code the keep has collapsed.

    Each corresponds to one asm REP MOVS site whether the keep collapsed it via
    memcpy(), struct assignment, or by-value struct passing (Watcom lowers all
    three to REP MOVSD).
    """
    # The countdown loops the source-side detector matched
    detected = max(0, _detected_loops(code_counts) - _detected_loops(keep_counts))
    # And those it didn't (typically because the body uses arrow/index stores or
    # struct-field-decay pointer advances rather than `*ptr = *src` and `ptr =
    # ptr + 1`). A detected one is among them, and is credited once.
    #
    # The condition slot allows a leading comma-expression because Watcom folds
    # the per-iteration pointer advances into the loop header: `for (i = N; src =
    # src->f, dst = dst->f, i != 0; i = i + -1)`. Ghidra lowers a `current =
    # events` struct assignment (REP MOVSD in asm) to exactly this shape.
    countdowns = max(0, len(_COUNTDOWN_FOR_RE.findall(code)) - len(_COUNTDOWN_FOR_RE.findall(keep_source)))
    # The `while ( true ) { ...; if (N == 0) break; N = N + -1; ... }` form is
    # Watcom's REP MOVSD lowering with a pre-test countdown (the struct-copy
    # `name`-field walk in CDemonSet_deleteLight / cloneLight). The `[^{}]*?` gap
    # keeps the match inside the loop body, so the do/while strlen idiom
    # (`do { if (V==0) break; V=V+-1; ...} while`) can't match.
    whiles = len(_WHILE_TRUE_COUNTDOWN_RE.findall(code)) - len(_WHILE_TRUE_COUNTDOWN_RE.findall(keep_source))
    return max(detected, countdowns) + max(0, whiles)


def _detected_loops(counts):
    return sum(count for (kind, match), count in counts.items()
               if kind == 'unrolled_memcpy' and (match or '').startswith('for'))


def _code_only(text):
    """`text` without comments, and with string and char literals
    emptied, so neither can pass for a call or a brace."""
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.DOTALL)
    text = re.sub(r'//[^\n]*', '', text)
    text = re.sub(r'"[^"]*"', '""', text)
    return re.sub(r"'[^']*'", "''", text)


def _calls(text):
    """The name before each parenthesis."""
    return re.findall(r'(?<![A-Za-z0-9_])([A-Za-z_][A-Za-z0-9_]*)\s*\(', text)


def _added_calls(code, keep_source, name):
    return max(0, _calls(_code_only(keep_source)).count(name) - _calls(_code_only(code)).count(name))


def _is_trivial_call_wrapper(keep_source, name):
    """True if a keep is a single-statement wrapper whose body is essentially one name() call.
    Rejects bodies with control flow or other function calls."""
    body = _first_body(_code_only(keep_source))
    if re.search(r'\b(for|while|do|if|else|switch|case|goto)\b', body):
        return False
    calls = set(_calls(body))
    # sizeof, return and casts are fine
    return name in calls and calls <= {name, 'sizeof', 'return', '__cdecl', '__stdcall', '__watcallStack'}


def _first_body(text):
    """What the first braces hold, up to the brace that closes them; empty without."""
    start, depth = text.find('{'), 0
    for i, ch in enumerate(text[start:] if start >= 0 else "", start):
        depth += {'{': 1, '}': -1}.get(ch, 0)
        if depth == 0:
            return text[start + 1:i]
    return ""


def _names_intended_global(suspect, keep_source):
    """Whether the keep names the global a `displaced_global_access` suspect says was intended.

    These fire on an asm pattern ([reg*scale + disp] crossing global boundaries)
    regardless of how the source rendered the access. With the global named, the
    source-level bug is fixed even though the asm pattern is still present.
    """
    if suspect.get('type') != 'displaced_global_access':
        return False
    # The bare symbol name, without array-suffix annotations like `g_Array[2]`
    # that show up on sub-element entries
    bare = suspect.get('intended_global', '').split('[')[0].split('.')[0]
    return bool(bare) and re.search(r'(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])' % re.escape(bare), keep_source) is not None
