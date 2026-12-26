"""Aligning functions of two builds by the order they lie in, with their shapes to vouch for it."""

import bisect


def shape_agreement(sha, shb):
    """How well a committed pair's two bodies actually resemble each other.

    Independent of *why* they were matched, so it is the natural gate for
    apply: a pair propagated through the call graph whose bodies differ wildly
    in size is the one worth a human look, whatever its confidence says.
    """
    if not sha or not shb:
        return "unshaped"
    if sha.strict == shb.strict:
        return "identical"
    if sha.relaxed == shb.relaxed:
        return "same_mnemonics"
    if abs(sha.ninsn - shb.ninsn) <= max(4, 0.25 * sha.ninsn):
        return "similar_size"
    return "size_mismatch"


def longest_increasing(values):
    """Indices of a longest strictly-increasing subsequence of `values`."""
    tails, tail_idx, prev = [], [], [None] * len(values)
    for i, v in enumerate(values):
        j = bisect.bisect_left(tails, v)
        if j == len(tails):
            tails.append(v)
            tail_idx.append(i)
        else:
            tails[j] = v
            tail_idx[j] = i
        prev[i] = tail_idx[j - 1] if j else None
    out, k = [], (tail_idx[-1] if tail_idx else None)
    while k is not None:
        out.append(k)
        k = prev[k]
    out.reverse()
    return out

# A multi-slot bracket's identity alignment is accepted only if at least this
# fraction of its measurable pairs corroborate on shape.
BRACKET_MIN_AGREEMENT = 0.5


def bracket_aligns(shapes_a, shapes_b, gap_a, gap_b):
    """Does a multi-slot bracket's identity alignment hold up on shape?

    Equal counts do not by themselves force the alignment: a function added
    and another removed inside the same bracket keeps the count equal while
    shifting every slot, which produces a run of confident, uniformly wrong
    matches -- the worst possible failure, because it looks orderly.

    Checking the bracket *as a whole* catches that without giving up what the
    signal is for. A single edited function inside an otherwise-corroborating
    bracket is still matched, because it is outvoted by its neighbours; only
    when the bracket as a whole fails to corroborate is the alignment itself
    rejected.

    `unshaped` pairs carry no information either way and are excluded rather
    than counted as agreement.
    """
    if len(gap_a) < 2:
        return True
    good = bad = 0
    for x, y in zip(gap_a, gap_b):
        verdict = shape_agreement(shapes_a.get(x), shapes_b.get(y))
        if verdict == "size_mismatch":
            bad += 1
        elif verdict != "unshaped":
            good += 1
    if good + bad == 0:
        return False
    return good >= BRACKET_MIN_AGREEMENT * (good + bad)
