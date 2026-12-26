#!/usr/bin/env python3
# Apply a nocedit.exe -> nocturne.exe function mapping into the nocturne Ghidra
# program: names first, signatures only where independently verified.
#
# Consumes map_sibling_functions.py output (ideally after
# verify_sibling_signatures.py has annotated it with sig_verdict), and
# optionally wall_off_crt.py output so the CRT interior is left anonymous
# instead of being papered with runtime names nobody reads.
#
# Gating, because a wrong name is worse than no name -- it produces
# confident-looking decompiler output that is quietly false:
#
#   NAME_SIG    passes the name gate and the signature gate -> name & prototype
#   NAME        passes the name gate, but the signature is unverified/conflicting
#   SIG_ONLY    fails the name gate on confidence alone, yet the prototype is
#               independently supported -> prototype applied, name left as-is
#   ALREADY     nocturne already carries this name
#   SKIP_CONF   below --min-confidence, or flagged ambiguous by the matcher
#
# The name gate and the signature gate are deliberately separate, because
# --min-confidence answers "is this the same function?" and a prototype answers
# "what does it take?", and the evidence for the two is not the same evidence.
# See signature_supported().
#   SKIP_SHAPE  bodies disagree too much in size to trust the pairing
#   SKIP_CRT    CRT interior: reachable only from other CRT, deliberately walled off
#   SKIP_NAMED  nocturne already has a class/method core that differs; never
#               clobbered, reported for review instead. --upgrade-class-only
#               exempts the one case that is not a disagreement: nocturne holds
#               a bare CLASS with no method (`CDemonSet`) and nocedit offers
#               that same class plus a method (`CDemonSet_renderScene`). That
#               strictly adds information and cannot rename anything, so it
#               falls through to the ordinary gates. A different class, or a
#               method already present, still skips.
#   SKIP_TU     nocturne's hand-assigned unit disagrees with nocedit's, so the
#               pairing is suspect. Independent of everything the matcher used,
#               which is what makes it worth blocking on (--ignore-tu to allow)
#
# Only the class-and-method core transfers. nocturne's translation unit was
# assigned by hand and is authoritative, so it is preserved, and the name is
# re-suffixed with nocturne's own entry address.
#
# Usage:
#   python apply_sibling_annotations.py ./projects NocturneEdit --mapping verified.json
#   python apply_sibling_annotations.py ./projects NocturneEdit --mapping verified.json \
#          --crt-wall crt_wall.json --signatures --apply
#
#@author NearlyTRex
#@category Annotations

import argparse
import json
import re
from collections import Counter
from dataclasses import dataclass, field
from types import SimpleNamespace

import function_prototypes as prototypes
import sibling_match as sm
from thunk_names import derived_name_thunks, plan_thunk_names
from ghidra_session import java_error, run_on_program, save, transaction

# Shape verdicts that are too weak to hang a name on by themselves.
WEAK_SHAPES = frozenset(("size_mismatch",))

# Conventions whose storage Ghidra cannot allocate from the convention alone:
# the Watcom FPU family returns in ST0 and passes in ST0/ST1, and there is no
# rule for that. Asking for DYNAMIC_STORAGE_FORMAL_PARAMS throws, and the throw
# leaves the function *unreadable* rather than merely un-annotated -- every
# later getReturnType() raises IndexOutOfBounds, which aborts the annotation
# export outright.
#
# These are not un-transferable, they just belong to a different tool:
# transfer_custom_storage.py copies the source's ST0/ST1 varnodes across
# verbatim, which is both the faithful answer and the only one that works. So
# take the name here and leave the prototype to it.
FPU_CONV_PREFIX = "__fpu"


def needs_custom_storage(conv, spec):
    """Would this prototype have to be placed by hand rather than by rule?"""
    if conv and conv.startswith(FPU_CONV_PREFIX):
        return True
    # The source says so itself where its export records it. A register a
    # convention places by rule (`__stack3_esi`'s output pointer in ESI) shows
    # as register storage too, without the function having custom storage.
    if "custom_storage" in (spec or {}):
        return bool(spec["custom_storage"])
    for p in (spec or {}).get("params") or []:
        # A source parameter pinned to a register was pinned deliberately,
        # because allocating it from the convention was wrong.
        if (p.get("storage") or {}).get("reg"):
            return True
    return False


# Shape verdicts strong enough to stand in for a signature measurement: the
# bodies are byte-identical, or identical once relocated operands are
# normalised away. Same code, therefore same parameters.
PROVEN_SHAPES = frozenset(("identical", "same_mnemonics"))

# apply_row outcomes that leave the function as it was, besides the "skipped (...)" ones
UNCHANGED_OUTCOMES = frozenset(("prototype rejected",))

ORDER = ["NAME_SIG", "NAME", "SIG_ONLY", "ALREADY", "SKIP_LEDGER", "SKIP_NO_RECEIVER",
         "SKIP_CONF", "SKIP_SHAPE",
         "SKIP_CRT", "SKIP_NAMED", "SKIP_TU"]


def measured_despite_shape(shape, sig_verdict, pairing_ok, trust_measured):
    """--trust-measured-signature: the measured argument size stands in for the shape.

    `size_mismatch` says the build edited the body, not that it is another
    function, and a sampled read of such pairs (BW builds against nocedit)
    found every one the same function doing the same job, grown or trimmed.
    The argument size measured against the target's own bytes is the evidence
    about the prototype, so where it agrees and the pairing already passes the
    name gate, the shape does not get to veto. A conflict still does.
    """
    return bool(trust_measured and shape in WEAK_SHAPES and sig_verdict == "agree" and pairing_ok)


def structural_supported(sig_verdict, sig_structural, pairing_ok, trust_structural):
    """--trust-structural-signature: verify_sibling_signatures' structural match.

    For a pair nothing could measure (a virtual with no caller and no RET n):
    the target calls every mapped callee in order and both bodies read the
    same stack arguments, argument 0 among them. Scored on the measured pairs
    of the Blair Witch builds it accepted no conflict in 3461, and a hand-read
    sample of the unmeasured pairs it carries kept every prototype. Only for
    pairs that pass the name gate; a measured verdict, either way, wins.
    """
    return bool(trust_structural and sig_verdict == "unverifiable" and sig_structural and pairing_ok)


def signature_supported(shape, sig_verdict, confidence, min_confidence):
    """Is there enough evidence to hang nocedit's prototype on this pair?

    Two admissible proofs, either one sufficient:

      sig_verdict == agree   nocturne's *own* bytes were measured against
                             nocedit's prototype and the argument size matched.

      a proven body shape    byte-identical bodies take identical parameters.
                             This is strictly stronger evidence than the
                             argument-size check, not weaker: that check
                             returns `unverifiable` merely because there was no
                             `RET imm16` and no caller-side `ADD ESP, n` to
                             measure, which is a limit of the measurement, not
                             a finding about the function. It should not veto a
                             body that is provably the same code.

    A `conflict` vetoes both. It is the one positive finding that the two
    builds really do differ here, so an identical-looking shape must not talk
    us out of it -- hence the explicit `unverifiable` test rather than merely
    "not agree".

    The shape proof still asks for a confident pairing: an identical body
    proves the parameters match whatever it was paired *with*, so it says
    nothing if the pairing itself is a guess. The argument-size proof needs no
    such backing because it was measured against the target's own bytes.

    Independent of the name gate on purpose. --min-confidence protects the
    name, which is the expensive thing to get wrong; a wrong name is read by
    every future person who opens the function, while a prototype that fits
    the measured stack is self-limiting.
    """
    if shape in WEAK_SHAPES:
        return False
    if sig_verdict == "agree":
        return True
    return (sig_verdict == "unverifiable"
            and shape in PROVEN_SHAPES
            and confidence >= min_confidence)


def signature_evidence(p, pairing_ok, min_confidence, trust_measured=False, trust_structural=False):
    """Is the source's prototype supported for this pair, by any admissible proof?

    `pairing_ok` is whether the pairing passes the name gate. The one gate every
    tool that carries a prototype across uses, so they cannot drift apart.
    """
    shape = p.get("shape_agreement", "unshaped")
    verdict = p.get("sig_verdict", "unverifiable")
    return bool(not p.get("ambiguous")
                and (measured_despite_shape(shape, verdict, pairing_ok, trust_measured)
                     or structural_supported(verdict, p.get("sig_structural"), pairing_ok,
                                             trust_structural)
                     or signature_supported(shape, verdict, p["confidence"], min_confidence)))


def target_name(nocedit_name, nocturne_name, nocturne_addr):
    """Inject nocedit's class-and-method core into nocturne's own name.

    Only the core transfers. nocturne's translation unit was assigned by hand
    against nocturne's own layout and is authoritative, so it is preserved
    even where it disagrees with nocedit's; the address suffix is nocturne's
    by definition. nocedit's unit is used only as a fallback when nocturne has
    none, which happens for functions outside the hand-assigned set.

    Returns None when there is nothing to inject.
    """
    _, core = sm.split_qualified_name(nocedit_name)
    if not core:
        return None
    tu = sm.tu_of(nocturne_name)
    # A virtual unit only marks where the function sits; the sibling's real
    # unit replaces it.
    if not tu or sm.is_virtual_unit(tu):
        tu = sm.tu_of(nocedit_name)
    prefix = "%s_" % tu if tu else ""
    return "%s%s_FUN_%s" % (prefix, core, nocturne_addr.lower())


_CLASS_RE = re.compile(r'^(?:[a-z0-9_]+\.(?:cpp|c)_)?(C[A-Z]\w*?|S[A-Z]\w*?)_\w+_FUN_[0-9a-f]{8}$')


def claimed_class(want):
    """The class a `[<unit>_]<Class>_<method>_FUN_<addr>` name asserts as receiver.

    The unit is optional: a target with no unit of its own and a source with
    none either still gets a class name, and the receiver gate must see it.
    """
    if not want:
        return None
    m = _CLASS_RE.match(want)
    return m.group(1) if m else None


@dataclass(frozen=True)
class Gates:
    """What a pair must meet, as the command line sets it."""
    min_confidence: float
    # Transfer prototypes too, not only names
    signatures: bool
    require_tu_match: bool = True
    # Offer the prototype again to a function that already has its name
    refresh_signatures: bool = False
    # Name a method the target knows only the class of
    upgrade_class_only: bool = False
    # Kinds of prototype evidence that count without the usual shape agreement
    trust_measured: bool = False
    trust_structural: bool = False


@dataclass(frozen=True)
class TargetFunctions:
    """The target program's functions as they are, each by address."""
    names: dict[str, str]
    # The live parameter count: 0 means the function declares none at all
    params: dict[str, int] = field(default_factory=dict)
    # Parameter 0's declared type
    receivers: dict[str, str] = field(default_factory=dict)


class _PairReview:
    """What is known of one mapped pair, and the action that allows."""

    def __init__(self, pair, gates, target, review):
        self.pair, self.gates = pair, gates
        b = pair["b"].lower()
        self.current = target.names.get(b)
        self.want = target_name(pair["name"], self.current, b)
        self.unit, self.core = sm.split_qualified_name(self.current)
        self.source_unit = sm.tu_of(pair["name"])
        # Does the desired name assert a class receiver, and can the target
        # honour it?
        self.claimed = claimed_class(self.want)
        self.has_receiver = target.params.get(b, 0) > 0
        self.receiver = (target.receivers.get(b) or "").replace(" ", "")

        # An approved row bypasses the confidence gate but still faces every
        # other check (TU conflict, weak shape, already-named); a rejected row
        # is refused outright.
        self.approved = review.get("status") == "approve" and not pair.get("ambiguous")
        self.rejection = "rejected on review: %s" % review.get("note", "") if review.get("status") == "reject" else None

        # Independent of everything the name gate decides -- including the
        # confidence test that the name gate rejects on.
        self.shape = pair.get("shape_agreement", "unshaped")
        self.verdict = pair.get("sig_verdict", "unverifiable")
        pairing_ok = self.approved or pair["confidence"] >= gates.min_confidence
        # A measurement that outweighs a weak shape also lets the name past it
        self.measured = (measured_despite_shape(self.shape, self.verdict, pairing_ok, gates.trust_measured)
                         or structural_supported(self.verdict, pair.get("sig_structural"), pairing_ok,
                                                 gates.trust_structural))
        self.sig_ok = gates.signatures and signature_evidence(pair, pairing_ok, gates.min_confidence,
                                                              gates.trust_measured, gates.trust_structural)

    def is_class_only_upgrade(self):
        """Whether the new name only adds the method to a class already named.

        nocturne carrying a bare class with no method is not a competing
        name, it is an unnamed method on a known class -- every one of these
        came from an earlier transfer that could only recover the class. Only
        an exact `<class>_` extension qualifies: a different class, or a
        method already present, is a real disagreement and keeps its veto.
        """
        _, want_core = sm.split_qualified_name(self.want)
        return bool(self.gates.upgrade_class_only and self.core and want_core and "_" not in self.core
                    and want_core.startswith(self.core + "_"))

    def unit_conflict(self):
        """Whether the two builds put the function in different units.

        nocturne's CRT was never subdivided -- every runtime function carries
        the one catch-all unit, so comparing it against nocedit's specific
        crt_*.c would reject the whole runtime for a disagreement that is
        only a difference in labelling granularity.
        """
        return (self.gates.require_tu_match and self.unit and self.source_unit
                and self.unit != self.source_unit and not sm.is_placeholder_unit(self.unit))

    def settled(self):
        """(action, detail) of a function whose name is not this run's to set, else None."""
        if self.want is None:
            return "SKIP_NAMED", "source name carries no class/method core"
        # Ahead of the refresh below: a reviewer who rejects a pair whose
        # name is already in place is rejecting the prototype it would
        # bring, often the source's stream class where the target has its
        # own.
        if self.rejection:
            return "SKIP_LEDGER", self.rejection
        if self.current == self.want:
            # The name matching says nothing about whether the prototype was
            # ever applied -- a type the target lacked at the time would have
            # left the name in place and the signature behind. Re-offering
            # these is idempotent, so refresh sweeps up what has since become
            # applicable.
            #
            # Gated on the signature gate, which this branch sits above and so
            # must apply itself -- otherwise refresh would quietly signature
            # every already-named function on no evidence at all. The name
            # matching is not the evidence: it is the same transfer coming
            # round again, so it corroborates nothing on its own.
            return ("NAME_SIG" if self.gates.refresh_signatures and self.sig_ok else "ALREADY"), ""
        if self.core is not None and not self.is_class_only_upgrade():
            # A core already present is either hand-written or from an earlier
            # transfer; either way it is not this run's to overwrite.
            return "SKIP_NAMED", "already named %s" % self.current
        if self.unit_conflict():
            return "SKIP_TU", "unit disagrees: nocturne %s vs nocedit %s" % (self.unit, self.source_unit)
        return None

    def receiver_problem(self):
        """Why the target can't honour the receiver the name asserts, else None.

        `<tu>_<Class>_<method>_FUN_<addr>` ASSERTS that parameter 0 is
        `<Class> *this_ptr`. Applying such a name to a function with no
        parameters makes an assertion the program cannot satisfy, and the
        exporter enforces it downstream: check_this_ptr aborts the whole
        nocturne export with "N function(s) ... do not take this_ptr".
        A name-only transfer onto an UNSIGNATURED target hits this every
        time -- 24 of them blocked an export before this gate existed.
        The prototype is the missing half, and it is not ours to invent:
        without a supported signature, leave the function anonymous until
        it has a receiver. With one, the signature brings the receiver,
        and apply_row names the function only if that signature lands.

        Counting parameters is not enough. A target that already declares some
        OTHER class there satisfies the count while still contradicting the
        name. A base class is not close enough: CTeleportDest::getCollisionType
        named onto a receiver typed CDemonActor* killed a whole nocturne export.
        """
        if self.claimed is None:
            return None
        if not self.has_receiver:
            return ("name claims class %s but the target declares no "
                    "parameters; needs a signature first" % self.claimed)
        if self.receiver and self.receiver != self.claimed + "*":
            return ("name claims class %s but the target's parameter 0 "
                    "is %s, and no signature is being applied to "
                    "correct it" % (self.claimed, self.receiver))
        return None

    def withheld(self):
        """(action, detail) of a function whose new name the evidence does not carry, else None."""
        ambiguous, confidence = self.pair.get("ambiguous"), self.pair["confidence"]
        if not self.approved and (confidence < self.gates.min_confidence or ambiguous):
            # Too weak to name, but the prototype stands on its own evidence,
            # so take the half we can prove and leave the name alone.
            if self.sig_ok:
                return "SIG_ONLY", "confidence %.2f: prototype only, name withheld" % confidence
            return "SKIP_CONF", "ambiguous" if ambiguous else "confidence %.2f" % confidence
        # Applying the signature would fix parameter 0 on the way in; with
        # no signature to apply, naming it would plant the defect instead.
        problem = None if self.sig_ok else self.receiver_problem()
        if problem:
            return "SKIP_NO_RECEIVER", problem
        if self.shape in WEAK_SHAPES and not self.approved and not (self.measured and self.sig_ok):
            # A reviewed row overrides this one but NOT SKIP_TU above, and the
            # asymmetry is the point. `size_mismatch` is a heuristic *about the
            # shape*, and a review that read both bodies has already accounted
            # for why they differ -- one build doing more work is the normal
            # case, not a warning. A unit conflict is independent of everything
            # the review looked at, and it is the only check that catches an
            # identical-body shape collision between two unrelated functions
            # (an editor-only CMultiCram accessor mapped into game
            # core_stranger.cpp), so it keeps its veto.
            return "SKIP_SHAPE", self.shape
        return None

    def decide(self):
        """(action, detail) of the pair."""
        decision = self.settled() or self.withheld()
        if decision:
            return decision
        if self.sig_ok:
            return "NAME_SIG", ""
        return "NAME", "signature %s" % self.verdict if self.gates.signatures else ""


def plan(mapping, gates, target, crt_wall=None, ledger=None):
    """Decide an action per pair without touching Ghidra.

    `ledger` is an optional reviewed approval list keyed by nocturne address
    (see annotations/<to>/name_transfer_ledger.json). It is a per-row override
    of the confidence gate in BOTH directions: an approved row is named even
    below --min-confidence, and a rejected row is never named however high the
    mapper rated it. That distinction matters because the score is not
    monotonic below 0.99 -- a reviewed 0.78 pair can be better evidenced than
    an unreviewed 0.95 one, and a confidently-wrong pair is exactly the case a
    threshold cannot catch.
    """
    interior = {a.lower() for a in (crt_wall or {}).get("crt_interior", [])}

    rows = []
    for p in mapping["pairs"]:
        b = p["b"].lower()
        review = _PairReview(p, gates, target, (ledger or {}).get(b, {}))
        action, detail = ("SKIP_CRT", "") if b in interior else review.decide()
        row = {"a": p["a"], "b": b, "want": review.want, "current": review.current,
               "confidence": p["confidence"],
               "shape": review.shape,
               "sig_verdict": review.verdict,
               "sig_detail": p.get("sig_detail", ""),
               "evidence": p.get("evidence", []),
               "tu": review.unit, "tu_from": review.source_unit,
               # The name asserts a receiver only the signature can supply.
               "receiver_from_signature": review.claimed is not None and not review.has_receiver,
               "detail": detail, "action": action}
        if action == "ALREADY" or (action == "NAME_SIG" and review.current == review.want):
            row["refresh"] = action == "NAME_SIG"
        rows.append(row)

    rows.sort(key=lambda r: r["b"])
    return rows


def kept_prototype(row, func, rewritten):
    """Why the function's prototype stays as it is, or None if the row's is to replace it."""
    if prototypes.prototype_matches(func, row.get("conv"), row.get("sig")):
        return "prototype already matches"
    params = list(func.getParameters())
    if row["a"] in rewritten or not params:
        return None
    if prototypes.prototype_typed(func):
        return "prototype already typed"
    if len((row.get("sig") or {}).get("params") or []) != len(params):
        return "parameter count differs from the source's"
    return None


def keep_typed_prototypes(rows, funcs, rewritten):
    """Turn back to ALREADY the prototype rows with nothing to add or that would overwrite a typed prototype.

    These are the refreshes and the SIG_ONLY rows, which carry a prototype on
    every run. One already in place is no work, and counting it hides what a
    run changes; a SIG_ONLY row turned back is marked `withheld`, since its
    name was never the source's to give. A target whose
    parameters and return are all typed already has one, often a deliberate
    divergence from the source (its own stream class where the source has
    _ostream*), and one whose parameter count differs from the source's has
    changed shape between the builds. Neither is the source's to overwrite.
    A measured rewrite (`rewritten`, the sig_rewrite sources) is the exception:
    it corrects exactly the prototype the source got wrong for this target.
    """
    for r in rows:
        if not (r.get("refresh") or r["action"] == "SIG_ONLY") or r["b"] not in funcs:
            continue
        kept = kept_prototype(r, funcs[r["b"]], rewritten)
        if kept:
            r["withheld"] = r["action"] == "SIG_ONLY"
            r["action"] = "ALREADY"
            r["detail"] = kept


def defer_unbuildable_receivers(rows, funcs, dtm, cache):
    """Plan as SKIP_NO_RECEIVER the names apply_row would refuse.

    A NAME_SIG row whose `this_ptr` only its prototype supplies is named only
    if that prototype is built here, and apply_row builds none for a custom
    storage prototype (left to transfer_custom_storage.py) or one naming a type
    this program lacks. Without this the report promised those names on every
    run while the apply skipped them, so the counts overstated what would land.
    """
    for r in rows:
        if r["action"] != "NAME_SIG" or not r.get("receiver_from_signature") \
                or r["b"] not in funcs:
            continue
        if needs_custom_storage(r.get("conv"), r.get("sig")):
            why = "it needs custom storage (transfer_custom_storage.py)"
        elif not r.get("sig") or prototypes.build_signature(dtm, funcs[r["b"]], r["sig"], cache) is None:
            why = "it names a type this program lacks"
        else:
            continue
        r["action"] = "SKIP_NO_RECEIVER"
        r["detail"] = ("name claims class %s and only its prototype supplies this_ptr, "
                       "but %s" % (claimed_class(r["want"]), why))


def apply_row(func, row, want_signatures, dtm=None, cache=None):
    """Set the name, and the full prototype where the signature is supported.

    Returns what was actually applied, so the report distinguishes a signature
    that transferred from one that was skipped for an unresolvable type.
    """
    from ghidra.program.model.symbol import SourceType

    # A SIG_ONLY row is here *because* the pairing was not confident enough to
    # name. Renaming is the one thing it must not do.
    sig_only = row["action"] == "SIG_ONLY"
    spec = row.get("sig")
    built = None
    if want_signatures and row["action"] in ("NAME_SIG", "SIG_ONLY") \
            and not needs_custom_storage(row.get("conv"), spec):
        built = (prototypes.build_signature(dtm, func, spec, cache if cache is not None else {})
                 if (spec and dtm is not None) else None)
    if row.get("receiver_from_signature") and not sig_only and built is None:
        # The name claims a `this_ptr` that only this signature would supply,
        # and it cannot be built: naming the function now would plant the
        # very defect the receiver gate exists to keep out.
        return "skipped (no receiver)"
    if not sig_only:
        func.setName(row["want"], SourceType.USER_DEFINED)
    if not (want_signatures and row["action"] in ("NAME_SIG", "SIG_ONLY")):
        return "name"

    if needs_custom_storage(row.get("conv"), spec):
        # Left to transfer_custom_storage.py; see FPU_CONV_PREFIX.
        return "skipped (custom storage)" if sig_only else "name (custom storage)"
    if built is None:
        # SIG_ONLY exists only to carry a prototype. With no prototype to carry
        # there is nothing left worth doing -- pinning a calling convention
        # onto a function this run declined to even name adds no readability
        # and can only misinform.
        if sig_only:
            return "skipped (no prototype)"
        if row.get("conv"):
            func.setCallingConvention(row["conv"])
        return "name+conv"

    ret_var, params = built
    from ghidra.program.model.listing import Function
    try:
        # Return and parameters go in together; storage is recomputed from the
        # calling convention rather than copied, because the two builds lay
        # their stacks out independently.
        func.updateFunction(row.get("conv"), ret_var, params,
                            Function.FunctionUpdateType.DYNAMIC_STORAGE_FORMAL_PARAMS,
                            True, SourceType.USER_DEFINED)
        # updateFunction returning is not proof the result can be read back:
        # storage can land half-assigned and only fail for later readers.
        if not prototypes.signature_readable(func):
            ok = prototypes.make_readable(func)
            undo_receiver_name(func, row)
            return ("unreadable, reset" if ok else "UNREADABLE")
        return "signature" if sig_only else "name+signature"
    except java_error():
        # A failed updateFunction can leave storage half-assigned, and anything
        # that later enumerates parameters then throws as well -- the function
        # becomes unreadable rather than merely un-annotated, which aborts the
        # annotation export outright. Do NOT then set the convention: that
        # pins a convention onto storage which does not match it, and is what
        # locked seven `crt_math.c` functions into a broken state.
        ok = prototypes.make_readable(func)
        # Put the old name back first, readable or not: a class name left on a
        # function with no `this_ptr` aborts the next export on its own.
        undone = undo_receiver_name(func, row)
        if not ok:
            return "UNREADABLE"
        if undone:
            return "skipped (prototype rejected, no receiver)"
        return "prototype rejected" if sig_only else "name (prototype rejected)"


def undo_receiver_name(func, row):
    """Put back the old name when the signature that was to carry its receiver failed."""
    from ghidra.program.model.symbol import SourceType
    if not row.get("receiver_from_signature") or row["action"] == "SIG_ONLY":
        return False
    func.setName(row["current"], SourceType.USER_DEFINED)
    return True


def build_parser():
    ap = argparse.ArgumentParser(description="Apply sibling-mapped names/signatures into nocturne.")
    ap.add_argument("project_path")
    ap.add_argument("project_name")
    ap.add_argument("program_name", nargs="?", default="nocturne.exe")
    ap.add_argument("--mapping", required=True, help="map_sibling_functions.py output (optionally verified)")
    ap.add_argument("--crt-wall", help="wall_off_crt.py output; skips CRT interior")
    ap.add_argument("--min-confidence", type=float, default=0.90)
    ap.add_argument("--upgrade-class-only", action="store_true",
                    help="let a pair name a target whose existing core is a bare "
                         "class with no method, when the proposed core is that "
                         "same class plus a method (CDemonSet -> "
                         "CDemonSet_renderScene). Adds information; never renames. "
                         "A different class or an existing method still skips.")
    ap.add_argument("--signatures", action="store_true",
                    help="also transfer prototypes where the signature gate is "
                         "satisfied (see signature_supported)")
    ap.add_argument("--trust-measured-signature", action="store_true",
                    help="let a measured argument-size agreement (sig_verdict agree) "
                         "carry the prototype past a size_mismatch shape, for pairs "
                         "that pass the name gate. A conflict still vetoes.")
    ap.add_argument("--trust-structural-signature", action="store_true",
                    help="for a pair nothing could measure, let verify_sibling_signatures' "
                         "structural match (callees in order, same stack arguments "
                         "read) carry the prototype, for pairs that pass the name gate")
    ap.add_argument("--refresh-signatures", action="store_true",
                    help="also (re)apply signatures to already-named functions, "
                         "for prototypes blocked earlier by a missing type; a typed "
                         "or reshaped target prototype is kept unless verify measured "
                         "a rewrite for it")
    ap.add_argument("--ignore-tu", action="store_true",
                    help="do not block on nocturne/nocedit translation-unit disagreement")
    ap.add_argument("--ledger",
                    help="reviewed approval list (name_transfer_ledger.json): "
                         "per-row approve/reject that overrides --min-confidence "
                         "in both directions")
    ap.add_argument("--limit", type=int, default=0, help="apply at most N rows; use for a first small batch")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--out", default=None)
    return ap


def load_ledger(path):
    """The reviewed approval list by target address."""
    with open(path, encoding="utf-8") as fh:
        blob = json.load(fh)
    ledger = {e["b"].lower(): e for e in blob["entries"]}
    # Counted per status: a row with neither status is neither, and plan()
    # treats it as unreviewed.
    statuses = Counter(e.get("status") for e in ledger.values())
    print("Ledger: %d reviewed row(s) -- %d approved, %d rejected"
          % (len(ledger), statuses["approve"], statuses["reject"]))
    return ledger


def source_records(mapping, signatures):
    """(convention, prototype) by source address, for the signature step."""
    # nocedit's convention per pair, for the signature step -- or the one
    # verify_sibling_signatures measured in its place, where the target passes
    # nocedit's output pointer in ESI (its `sig_rewrite`).
    conv_by_a = {p["a"]: (p.get("sig_rewrite") or {}).get("conv") or p.get("conv")
                 for p in mapping["pairs"]}

    if not signatures:
        return conv_by_a, {}

    # Parameters live in the source annotations, not in the mapping, so load
    # them here: the mapping records only what identifies a pair, and a
    # prototype is not part of that. A rewrite carries its own parameter list.
    sig_by_a = {}
    src = sm.Image(mapping.get("from", "nocedit.exe"))
    for p in mapping["pairs"]:
        rec = src.by_addr.get(p["a"])
        if not rec:
            continue
        params = (p.get("sig_rewrite") or {}).get("params") \
            or (rec.get("vars") or {}).get("params") or []
        sig_by_a[p["a"]] = {"ret": rec.get("ret"), "params": params,
                            # A rewrite's convention places its storage by rule.
                            "custom_storage": bool(rec.get("custom_storage"))
                            and not p.get("sig_rewrite")}
    print("Loaded prototypes for %d source functions" % len(sig_by_a))
    return conv_by_a, sig_by_a


def plan_program(args, inputs, funcs, dtm):
    """The rows to transfer into the program's functions, by the gates `args` sets."""
    # The parameter counts and parameter 0's type let the receiver gate tell an
    # unsignatured target, or one with a wrong-class receiver, from one that
    # can actually hold `this`.
    receivers = {}
    for a, f in funcs.items():
        ps = f.getParameters()
        if len(ps):
            receivers[a] = str(ps[0].getDataType().getName())
    target = TargetFunctions({a: f.getName() for a, f in funcs.items()},
                             {a: f.getParameterCount() for a, f in funcs.items()}, receivers)
    gates = Gates(args.min_confidence, args.signatures, require_tu_match=not args.ignore_tu,
                  refresh_signatures=args.refresh_signatures, upgrade_class_only=args.upgrade_class_only,
                  trust_measured=args.trust_measured_signature, trust_structural=args.trust_structural_signature)
    rows = plan(inputs.mapping, gates, target, inputs.crt_wall, inputs.ledger)
    for r in rows:
        r["conv"] = inputs.conv_by_a.get(r["a"])
        r["sig"] = inputs.sig_by_a.get(r["a"])
        if r["b"] not in funcs:
            r["action"] = "SKIP_NAMED"
            r["detail"] = "no function at this address in the program"
    keep_typed_prototypes(rows, funcs, {p["a"] for p in inputs.mapping["pairs"] if p.get("sig_rewrite")})
    defer_unbuildable_receivers(rows, funcs, dtm, {})
    return rows


def report_lines(args, mapping, rows):
    """The report: each action's rows under a heading."""
    counts = Counter(r["action"] for r in rows)
    lines = ["Sibling annotation report: %s <- %s"
             % (args.program_name, mapping.get("from", "?")),
             "mapping: %s   min-confidence: %.2f   signatures: %s"
             % (args.mapping, args.min_confidence, bool(args.signatures)),
             "mode: %s   %s"
             % ("APPLY" if args.apply else "report",
                "  ".join("%s=%d" % (k, counts[k]) for k in ORDER if counts[k])),
             ""]
    for action in ORDER:
        sub = [r for r in rows if r["action"] == action]
        if not sub:
            continue
        lines.append("== %s (%d) ==" % (action, len(sub)))
        for r in sub:
            extra = ("  <- %s" % r["detail"]) if r["detail"] else ""
            # SIG_ONLY keeps nocturne's name, so showing the name it
            # declined to apply would read as though it had applied it.
            shown = (r["current"] if action == "SIG_ONLY" or r.get("withheld") else r["want"])
            lines.append("  %s <- %s  %.2f  %-14s %s%s"
                         % (r["b"], r["a"], r["confidence"], r["shape"],
                            shown, extra))
        lines.append("")
    return lines


def rows_to_apply(rows, funcs, limit):
    """The rows that change a function; the first `limit` when it is set."""
    to_apply = [r for r in rows
                if r["action"] in ("NAME", "NAME_SIG", "SIG_ONLY")
                and r["b"] in funcs]
    if limit:
        # Prefer rows that exercise the signature path when sampling.
        to_apply.sort(key=lambda r: r["action"] not in ("NAME_SIG",
                                                        "SIG_ONLY"))
        to_apply = to_apply[:limit]
        print("[limit] applying only %d row(s)" % len(to_apply))
    return to_apply


def plan_thunks(mapping, funcs, to_apply):
    """The names thunks get once every row of to_apply has landed."""
    final_names = {a: f.getName() for a, f in funcs.items()}
    for r in to_apply:
        if r["action"] != "SIG_ONLY":
            final_names[r["b"]] = r["want"]
    return plan_thunk_names(
        derived_name_thunks(funcs), final_names,
        {p["b"].lower(): p["name"] for p in mapping["pairs"]})


def report_thunks(out_path, thunk_rows):
    with open(out_path, "a", encoding="utf-8") as fh:
        fh.write("== THUNK (%d) ==\n" % len(thunk_rows))
        for t in thunk_rows:
            fh.write("  %s -> %s  %s%s\n" % (
                t["b"], t["target"], t["want"],
                "  <- no unit found" if t["unidentified"] else ""))
    print("  %-11s %d (%d with no unit found)"
          % ("THUNK", len(thunk_rows),
             sum(1 for t in thunk_rows if t["unidentified"])))


def apply_rows(program, args, funcs, to_apply):
    """Apply each row by itself. Returns (outcomes, failures, types tried by name)."""
    outcomes = Counter()
    dtm = program.getDataTypeManager()
    type_cache: dict = {}
    failures = []
    for r in to_apply:
        try:
            outcome = apply_row(funcs[r["b"]], r,
                                args.signatures, dtm, type_cache)
            outcomes[outcome] += 1
        except java_error() as e:
            # One prototype Ghidra will not accept must not
            # cost the other two thousand: record it, leave
            # that function as it was, and carry on.
            outcomes["FAILED"] += 1
            failures.append((r["b"], r.get("conv"),
                             str(e).split("\n", maxsplit=1)[0][:90]))
    return outcomes, failures, type_cache


def name_landed_thunks(mapping, funcs):
    """Name the thunks after the targets that took their name. Returns how many.

    The report planned them from the names this run meant to give. Some never
    land (no receiver, rejected prototype), and a thunk must not claim a name
    its target lacks.
    """
    from ghidra.program.model.symbol import SourceType
    landed = plan_thunk_names(
        derived_name_thunks(funcs),
        {a: f.getName() for a, f in funcs.items()},
        {p["b"].lower(): p["name"] for p in mapping["pairs"]})
    for t in landed:
        funcs[t["b"]].setName(t["want"], SourceType.USER_DEFINED)
    return len(landed)


def report_outcomes(outcomes, failures, type_cache):
    for what, n in outcomes.most_common():
        print("  %-16s %d" % (what, n))
    if failures:
        print("  %d function(s) Ghidra refused; left unchanged:"
              % len(failures))
        for addr, conv, msg in failures[:12]:
            print("      %s  conv=%s  %s" % (addr, conv, msg))
    unresolved = [t for t, dt in type_cache.items() if dt is None]
    if unresolved:
        print("  %d type(s) the target does not have, so those "
              "signatures were left alone:" % len(unresolved))
        for t in sorted(unresolved)[:15]:
            print("      %s" % t)


def write_plan(out_path, args, mapping, rows):
    """Write the report, and print what it counts."""
    with open(out_path, "w", encoding="utf-8") as fh:
        fh.write("\n".join(report_lines(args, mapping, rows)) + "\n")
    counts = Counter(r["action"] for r in rows)
    print("\n=== plan ===")
    for a in ORDER:
        if counts[a]:
            print("  %-11s %d" % (a, counts[a]))
    print("Report written to: %s" % out_path)


def transfer(program, args, mapping, funcs, to_apply):
    """Apply the rows and name the thunks in one transaction, then save."""
    print("\n[apply] %d function(s)..." % len(to_apply))
    with transaction(program, "Apply sibling annotations"):
        outcomes, failures, type_cache = apply_rows(program, args, funcs, to_apply)
        # A skipped row, or a SIG_ONLY row whose prototype was refused,
        # changed nothing: it is not "applied".
        done = sum(n for what, n in outcomes.items()
                   if what != "FAILED" and what not in UNCHANGED_OUTCOMES and not what.startswith("skipped"))
        thunks = name_landed_thunks(mapping, funcs)
    if thunks:
        outcomes["thunk name"] = thunks
    if done + thunks:
        report_outcomes(outcomes, failures, type_cache)
        print("Applied %d. Saving..." % (done + thunks))
        save(program)


def run(program, args, inputs):
    """Report, and with --apply transfer and save."""
    out_path = args.out or ("%s_sibling_annotations.txt" % args.program_name)
    funcs = {"%08x" % f.getEntryPoint().getOffset(): f
             for f in program.getFunctionManager().getFunctions(True)}
    print("Program has %d functions" % len(funcs))
    rows = plan_program(args, inputs, funcs, program.getDataTypeManager())
    write_plan(out_path, args, inputs.mapping, rows)
    to_apply = rows_to_apply(rows, funcs, args.limit)
    thunk_rows = plan_thunks(inputs.mapping, funcs, to_apply)
    report_thunks(out_path, thunk_rows)
    if not args.apply:
        print("\n[dry-run] re-run with --apply to execute.")
    elif to_apply or thunk_rows:
        transfer(program, args, inputs.mapping, funcs, to_apply)


def main(argv=None):
    args = build_parser().parse_args(argv)
    with open(args.mapping, encoding="utf-8") as fh:
        mapping = json.load(fh)
    crt_wall = None
    if args.crt_wall:
        with open(args.crt_wall, encoding="utf-8") as fh:
            crt_wall = json.load(fh)
    ledger = load_ledger(args.ledger) if args.ledger else None
    print("Loaded %d pairs from %s" % (len(mapping["pairs"]), args.mapping))
    if crt_wall:
        print("CRT wall: %d interior functions will be left anonymous"
              % len(crt_wall.get("crt_interior", [])))
    conv_by_a, sig_by_a = source_records(mapping, args.signatures)
    inputs = SimpleNamespace(mapping=mapping, crt_wall=crt_wall, ledger=ledger,
                             conv_by_a=conv_by_a, sig_by_a=sig_by_a)
    run_on_program(args.project_path, args.project_name, args.program_name,
                   lambda program: run(program, args, inputs))


if __name__ == "__main__":
    main()
