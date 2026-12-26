#!/usr/bin/env python3
"""Diff a host/guest pair of netplay traces and name the first divergence.

Reads the files shims/sim_trace.cpp and shims/rng.cpp write in each machine's
logs folder:

  nocturne_simtrace.log   per-frame header + one line per character + the
                          actors whose position/area changed that frame
  nocturne_rngtrace.log   one line per sim-stream draw: frame, index, and the
                          caller's offset from generateRandomValue

and reports, separately, the first frame at which each kind of state parts. They
are separate on purpose - which one fires first says what kind of bug it is:

  RNG draws differ first        the two machines made different random draws:
                                a decision that reached the sim from something
                                machine-local (a camera, a mixer, a framerate).
                                Convert the site to the cosmetic stream (rng.h).

  state differs, RNG identical  the draws matched and the world still parted, so
                                nothing random caused it. Something is simulated
                                on one machine and not the other, or from
                                different inputs. This is the harder class and
                                the character/actor line names the object.

The actor lines are change-filtered by the writer, so they are replayed into a
per-index timeline rather than compared positionally: the two machines emit
different subsets by construction, and an actor that moves on one machine and
not the other is precisely the signal being looked for.

Usage:
    python3 scripts/Python/netplay_trace_diff.py [host_dir] [guest_dir]

Defaults to build/netplay/Host and build/netplay/Client.
"""
import os
import sys
from collections import defaultdict
from typing import NamedTuple


class SimFrame(NamedTuple):
    """One frame of a trace."""
    number: int
    header: str
    # Slot -> the line of each character
    chars: dict
    # Index -> (name, position, area) of every actor so far
    actors: dict
    events: list


def _actor(fields):
    """(name, pos, area) of an actor line's fields after its index."""
    tags = dict(field.split('=', 1) for field in fields if field.startswith(('pos=', 'area=')))
    return fields[0] if fields else '', tags.get('pos', ''), tags.get('area', '')


def _add_line(lines, kind, line):
    """Keep every line of a kind that repeats within a frame (D damage, B burn
    lines), numbered in order, not just the last."""
    key, n = kind, 1
    while key in lines:
        n += 1
        key = f"{kind}#{n}"
    lines[key] = line


def _trace_lines(path):
    """(sequence number, kind, line) of each line that has them."""
    with open(path, encoding='utf-8', errors='replace') as fh:
        for line in fh:
            parts = line.split(None, 2)
            if len(parts) < 2:
                continue
            try:
                seq = int(parts[0])
            except ValueError:
                continue
            yield seq, parts[1], line


def sim_frames(path):
    """Yield each frame of a trace.

    The actor dict is cumulative - the writer emits an actor only when it moved,
    so state carries forward until the next change. The event list is per-frame:
    raised events and flag/timer transitions, which is what names a scripted
    thing happening at a different time on the two machines.
    """
    actors = {}
    frame = None
    header = ''
    chars = {}
    events = []
    for seq, kind, line in _trace_lines(path):
        if kind == 'F':
            if frame is not None:
                yield SimFrame(frame, header, chars, actors, events)
            frame, header, chars, events = seq, line.rstrip('\n'), {}, []
        elif kind == 'E':
            events.append(' '.join(line.split()[2:]))
        elif kind == 'A':
            index, *fields = line.split()[2:] or [None]
            if fields:
                actors[index] = _actor(fields)
        elif frame is not None:
            _add_line(chars, kind, line.rstrip('\n'))
    if frame is not None:
        yield SimFrame(frame, header, chars, actors, events)


def _note_events(first_seen, frame):
    """Remember the frame an event line was first emitted on."""
    for event in frame.events:
        first_seen.setdefault(event, frame.number)


def common_frames(host, guest, host_first, guest_first):
    """(host frame, guest frame) for each frame number both traces have.

    host_first and guest_first are given each event line's first frame on that
    machine, so an event that happens on both but at different frames is reported
    as the skew it is rather than as two unrelated divergences. Once a trace ends
    the other's later frames only complete such a skew: an event of theirs the
    ended trace lacks may just not have happened there yet."""
    host_frame, guest_frame = next(host, None), next(guest, None)
    while host_frame is not None and guest_frame is not None:
        ahead = host_frame.number - guest_frame.number
        if ahead <= 0:
            _note_events(host_first, host_frame)
        if ahead >= 0:
            _note_events(guest_first, guest_frame)
        if ahead == 0:
            yield host_frame, guest_frame
        if ahead <= 0:
            host_frame = next(host, None)
        if ahead >= 0:
            guest_frame = next(guest, None)
    for frame, rest, own, other in ((host_frame, host, host_first, guest_first),
                                    (guest_frame, guest, guest_first, host_first)):
        while frame is not None:
            _note_events(own, frame._replace(events=[e for e in frame.events if e in other]))
            frame = next(rest, None)


def _differing_key(host, guest):
    """The first key both have with different values, or None."""
    return next((key for key in sorted(set(host) & set(guest)) if host[key] != guest[key]), None)


def _header_difference(host, guest):
    # without the frame number and the F; a trace cut off mid-line has nothing after them
    if host.header.split(None, 2)[2:] == guest.header.split(None, 2)[2:]:
        return None
    return host.header, guest.header


def _character_difference(host, guest):
    slot = _differing_key(host.chars, guest.chars)
    return None if slot is None else (host.chars[slot], guest.chars[slot])


def _actor_difference(host, guest):
    index = _differing_key(host.actors, guest.actors)
    if index is not None:
        return f"{index} {host.actors[index]}", f"{index} {guest.actors[index]}"
    one_sided = sorted(set(host.actors) ^ set(guest.actors))
    if not one_sided:
        return None
    side = 'host' if one_sided[0] in host.actors else 'guest'
    return f"{one_sided[0]} only on {side}", ''


DIFFERENCES = {'header': _header_difference, 'character': _character_difference, 'actor': _actor_difference}


def _print_events(host_first, guest_first):
    """The events whose first frame differs, and those only one machine had."""
    skewed = sorted(((guest_first[e] - host_first[e], e, host_first[e], guest_first[e])
                     for e in set(host_first) & set(guest_first)
                     if host_first[e] != guest_first[e]),
                    key=lambda r: min(r[2], r[3]))
    only = sorted([(host_first[e], 'host ', e) for e in set(host_first) - set(guest_first)] +
                  [(guest_first[e], 'guest', e) for e in set(guest_first) - set(host_first)])
    if skewed:
        print(f"\n  {len(skewed)} event(s) happen on both machines at DIFFERENT frames"
              f" - earliest first:")
        for delta, e, hfr, gfr in skewed[:12]:
            print(f"    host {hfr:6d}  guest {gfr:6d}  ({delta:+d} frames)  {e}")
    if only:
        print(f"\n  {len(only)} event(s) seen on one machine only - earliest first:")
        for fr, side, e in only[:12]:
            print(f"    frame {fr:6d}  {side} only  {e}")
    if not skewed and not only:
        print("  no event-list divergence")


def _print_difference(kind, difference):
    """The first divergence of one kind: (frame, host's side, guest's side), or None."""
    if difference is None:
        print(f"  no {kind} divergence")
        return
    frame, host, guest = difference
    print(f"\n  first {kind} divergence at frame {frame}")
    print(f"    host : {host}")
    if guest:
        print(f"    guest: {guest}")


def diff_sim(host_path, guest_path):
    if any(next(sim_frames(path), None) is None for path in (host_path, guest_path)):
        print("  one of the traces is empty")
        return
    host_first, guest_first, found = {}, {}, {}
    common = 0
    for host, guest in common_frames(sim_frames(host_path), sim_frames(guest_path), host_first, guest_first):
        common += 1
        for kind, difference_of in DIFFERENCES.items():
            difference = None if kind in found else difference_of(host, guest)
            if difference:
                found[kind] = (host.number, *difference)

    print(f"  frames compared: {common}")
    _print_events(host_first, guest_first)
    for kind in DIFFERENCES:
        _print_difference(kind, found.get(kind))


def diff_rng(host_path, guest_path):
    def load(path):
        per = defaultdict(list)
        with open(path, encoding='utf-8', errors='replace') as fh:
            for line in fh:
                p = line.split()
                if len(p) == 3:
                    per[int(p[0])].append(p[2])
        return per

    h, g = load(host_path), load(guest_path)
    print(f"  host draws {sum(len(v) for v in h.values())} in {len(h)} frames / "
          f"guest {sum(len(v) for v in g.values())} in {len(g)} frames")
    if not h or not g:
        print("  one of the traces has no draws")
        return

    # Walk the frame NUMBERS, not the keys: a frame in which one machine drew
    # nothing has no lines at all and so no key, and intersecting the keys drops
    # it. That frame is the most interesting one there is - one machine took a
    # branch to a draw the other never reached - and skipping it reports the
    # divergence several frames late - by however many frames pass before the
    # other machine next draws anything at all.
    lo, hi = max(min(h), min(g)), min(max(h), max(g))
    common = range(lo, hi + 1)
    differing = [f for f in common if h.get(f, []) != g.get(f, [])]
    if not differing:
        print(f"  no RNG divergence over {len(common)} common frames")
        return
    first = differing[0]
    print(f"  frames compared {len(common)}, differing {len(differing)}, first {first}")
    print(f"    host : {h.get(first, [])}")
    print(f"    guest: {g.get(first, [])}")
    print("  resolve the caller offsets against generateRandomValue with nm, e.g."
          "\n    nm -C --defined-only build/exe-linux-asan-x86_64/nocturne")


# Where each machine's game folder keeps its logs (shims/watcom/path.h).
LOG_FOLDER = 'logs'


def main(argv):
    host = argv[0] if len(argv) > 0 else 'build/netplay/Host'
    guest = argv[1] if len(argv) > 1 else 'build/netplay/Client'

    for label, name, fn in (('RNG stream', 'nocturne_rngtrace.log', diff_rng),
                            ('sim state', 'nocturne_simtrace.log', diff_sim)):
        hp, gp = os.path.join(host, LOG_FOLDER, name), os.path.join(guest, LOG_FOLDER, name)
        print(f"=== {label} ===")
        if not (os.path.exists(hp) and os.path.exists(gp)):
            print(f"  missing {name} on one side; skipped")
            continue
        fn(hp, gp)
        print()


if __name__ == '__main__':
    main(sys.argv[1:])
