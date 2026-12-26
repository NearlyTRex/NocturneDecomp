"""Rank the functions of one build as counterparts of another's by what survives an edited body."""

from collections import Counter

import sibling_match as sm

# How much each graded signal counts. The body, the call graph and strings
# survive a renamed variable or a reordered branch; constants and size are
# corroboration, since an edit changes them first.
RANK_WEIGHTS = {"body": 3, "calls": 3, "callers": 2, "strings": 3, "consts": 1, "size": 1}

# Mnemonic n-gram width for grading two bodies; short bodies fall back to
# single mnemonics so they still compare.
BODY_GRAM = 3


def dice(a, b):
    """Dice overlap of two multisets, or None when neither has anything."""
    total = sum(a.values()) + sum(b.values())
    if not total:
        return None
    return 2 * sum((a & b).values()) / total


def ngrams(seq, n=BODY_GRAM):
    if len(seq) < n:
        n = 1
    return Counter(tuple(seq[i:i + n]) for i in range(len(seq) - n + 1))


def link_overlap(mine, theirs, mapping, known):
    """How far two functions' neighbours correspond through pairs already made.

    Only the neighbours each side can place count: an unpaired callee says
    nothing either way. None when neither side has one.
    """
    ours = {mapping[c] for c in mine if c in mapping}
    other = {c for c in theirs if c in known}
    if not ours and not other:
        return None
    return len(ours & other) / max(len(ours), len(other))


class RankContext:
    """What grading reads from the two images, gathered once."""

    def __init__(self, sides):
        self.sides = sides
        a_img, b_img = self.a_img, self.b_img = sides.a_img, sides.b_img
        self.a2b, self.b2a = sides.a2b, sides.b2a
        # Every body, however small: the residue is mostly stubs and setters,
        # which are exactly what the hashing tier leaves out.
        self.shapes_a = sm.shapes_for(a_img, min_bytes=1)
        self.shapes_b = sm.shapes_for(b_img, min_bytes=1)
        self.calls_a, self.calls_b = a_img.callgraph, b_img.callgraph
        self.callers_a, self.callers_b = a_img.callers_of(), b_img.callers_of()
        self.strings_a, self.strings_b = a_img.string_refs(), b_img.string_refs()
        self._grams = {}

    def grams(self, side, addr, shape):
        key = (side, addr)
        if key not in self._grams:
            self._grams[key] = ngrams(shape.mnemonics)
        return self._grams[key]

    def features(self, x, y):
        sa, sb = self.shapes_a.get(x), self.shapes_b.get(y)
        out = {}
        if sa and sb:
            out["size"] = min(sa.ninsn, sb.ninsn) / max(sa.ninsn, sb.ninsn, 1)
            out["body"] = dice(self.grams("a", x, sa), self.grams("b", y, sb))
            out["consts"] = dice(Counter(sa.consts), Counter(sb.consts))
        out["calls"] = link_overlap(self.calls_a.get(x, ()), self.calls_b.get(y, ()),
                                    self.a2b, self.b2a)
        out["callers"] = link_overlap(self.callers_a.get(x, ()), self.callers_b.get(y, ()),
                                      self.a2b, self.b2a)
        out["strings"] = dice(Counter(self.strings_a.get(x, ())),
                              Counter(self.strings_b.get(y, ())))
        return {k: round(v, 3) for k, v in out.items() if v is not None}


def score(feats):
    """Weighted mean of the signals that could be measured; 0 when none."""
    weight = sum(RANK_WEIGHTS[k] for k in feats)
    if not weight:
        return 0.0
    return round(sum(RANK_WEIGHTS[k] * v for k, v in feats.items()) / weight, 3)


def rank(ctx, xs, ys):
    """Each of `xs` with every one of `ys` graded, best first.

    `margin` is the lead over the runner-up; `mutual` says the best candidate
    has this function as its own unique best in return.
    """
    table = {}
    for x in xs:
        for y in ys:
            feats = ctx.features(x, y)
            table[(x, y)] = (score(feats), feats)
    out = []
    for x in xs:
        cands = sorted(ys, key=lambda y, x=x: -table[(x, y)][0])
        top = table[(x, cands[0])][0]
        second = table[(x, cands[1])][0] if len(cands) > 1 else 0.0
        column = [table[(other, cands[0])][0] for other in xs]
        mutual = 0 < top == max(column) and top > second and column.count(top) == 1
        out.append({"a": x,
                    "candidates": [{"b": y, "score": table[(x, y)][0],
                                    "features": table[(x, y)][1]} for y in cands],
                    "margin": round(top - second, 3),
                    "mutual": mutual})
    return out
