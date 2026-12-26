# Report of the arrays and structs the DAT_ globals are likely the fields of

import os
from collections import Counter, defaultdict
from dataclasses import dataclass
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.dat_globals import (
    best_hint, collect_globals, dat_instructions, find_nearby_named_globals, infer_type_from_asm, sort_dat_globals
)
from ghidra_annotations.annotations.pseudocode.report_common import banner, write_report


CONFIDENCE_LEVELS = ('high', 'medium', 'low')
# How many of the isolated globals are listed, and of a cluster's
ISOLATED_LISTED = 50
FIELDS_LISTED = 6


def detect_clusters(dat_addrs, max_gap=256):
    """Group DAT_ addresses into clusters where consecutive items are within max_gap bytes."""
    clusters = []
    for item in dat_addrs:
        if clusters and item[0] - clusters[-1][-1][0] <= max_gap:
            clusters[-1].append(item)
        else:
            clusters.append([item])
    return [cluster for cluster in clusters if len(cluster) >= 2]


def analyze_cluster_stride(cluster):
    """Analyze stride patterns in a cluster.

    Returns dict with:
      - strides: list of inter-element distances
      - uniform: bool if all strides are equal
      - stride: the uniform stride value (or None)
      - repeating_pattern, repeating_period, struct_size: the strides that repeat, how
        many and their sum, if they are not uniform ([4, 4, 80, 4, 4, 80] is a struct with 3 fields)
    """
    addrs = [c[0] for c in cluster]
    strides = [after - before for before, after in zip(addrs, addrs[1:])]
    uniform = len(set(strides)) == 1
    result = {'strides': strides, 'uniform': uniform, 'stride': strides[0] if uniform else None}
    if not uniform:
        for period in range(2, min(len(strides) // 2 + 1, 8)):
            pattern = strides[:period]
            if all(stride == pattern[i % period] for i, stride in enumerate(strides)):
                result.update(repeating_pattern=pattern, repeating_period=period, struct_size=sum(pattern))
                break
    return result


def _guess(classification, type_name, confidence, reason):
    return classification, {'type': type_name, 'confidence': confidence, 'reason': reason}


def _classify_uniform(size, stride, float_count):
    """What DAT_ globals the same distance apart are, or None."""
    reason = '%d elements at stride %d' % (size, stride)
    if stride == 1:
        # One more for a potential null terminator
        return _guess('char_array', 'char[%d]' % (size + 1), 'high', '%d consecutive bytes' % size)
    if stride == 4 and size >= 4:
        element = 'float' if float_count > size // 2 else 'int'
        return _guess('array', '%s[%d]' % (element, size), 'high' if size >= 8 else 'medium', reason)
    if stride == 12:
        return _guess('struct_array', 'CVector3f[%d] or CVector3i[%d]' % (size, size), 'medium',
                      reason + ' (sizeof CVector3)')
    if stride > 4 and size >= 3:
        return _guess('struct_array', 'struct_%dbytes[%d]' % (stride, size), 'medium', reason)
    return None


def _classify_repeating(size, stride_info):
    """What DAT_ globals whose distances repeat are: the fields of an array of structs."""
    pattern, struct_size = stride_info['repeating_pattern'], stride_info['struct_size']
    count = size // stride_info['repeating_period']
    # Three int/float fields and what follows them, up to the next struct
    if len(pattern) == 3 and pattern[:2] == [4, 4] and struct_size > 12:
        return _guess('struct_array', 'struct { int/float a,b,c; char pad[%d]; }[%d]' % (struct_size - 12, count),
                      'medium', 'repeating pattern %s, struct_size=%d' % (pattern, struct_size))
    return _guess('struct_array', 'struct_%dbytes[%d]' % (struct_size, count), 'low',
                  'repeating stride pattern %s' % pattern)


def _groups_of_three(strides):
    """How many runs of three ints lie apart from each other in a cluster: likely CVector3i/f."""
    groups = i = 0
    while i + 1 < len(strides):
        if strides[i] == strides[i + 1] == 4:
            groups += 1
            i += 3  # skip past the group
        else:
            i += 1
    return groups


def _classify_mixed(cluster, strides):
    """What DAT_ globals with no regular distances are."""
    size, span = len(cluster), cluster[-1][0] - cluster[0][0]
    groups_of_3 = _groups_of_three(strides)
    if groups_of_3 >= 2:
        return _guess('vector_groups', 'likely contains CVector3i/f fields', 'medium',
                      '%d groups of 3 consecutive ints found' % groups_of_3)
    if strides.count(1) > size // 2:
        return _guess('byte_blob', 'char[] or byte[]', 'medium',
                      '%d/%d strides are 1 byte' % (strides.count(1), len(strides)))
    if size >= 4:
        return _guess('struct', 'struct (%d bytes span, %d fields)' % (span, size), 'low',
                      'mixed strides, shared by %d functions' % len(_functions_using(cluster)))
    return _guess('unknown', 'unknown grouping', 'low', '%d items, span=%d bytes' % (size, span))


def _functions_using(cluster):
    return set().union(*(info['funcs'] for _, _, info in cluster))


def classify_cluster(cluster, stride_info, type_hints):
    """Classify what a cluster likely represents.

    Returns (classification, details) tuple.
    """
    size = len(cluster)
    if 'repeating_pattern' in stride_info:
        return _classify_repeating(size, stride_info)
    if stride_info['uniform']:
        float_count = sum(hint[0] == 'float' for _, name, _ in cluster for hint in type_hints.get(name, []))
        classified = _classify_uniform(size, stride_info['stride'], float_count)
        if classified:
            return classified
    return _classify_mixed(cluster, stride_info['strides'])


@dataclass(frozen=True)
class Findings:
    """What the report says of one program's DAT_ globals."""
    all_globals: dict
    # name -> [(type, confidence)]
    type_hints: dict
    # (its (address, name, info) items, classification, details) of each cluster
    clusters: list

    def hint(self, name, text):
        """A global's best type hint in `text`, or nothing without one."""
        return text % best_hint(self.type_hints[name])[0] if name in self.type_hints else ""

    def cluster_lines(self, cluster, classification, details):
        """One cluster: where it is, what it likely is and its first fields."""
        start, end = cluster[0][0], cluster[-1][0]
        lines = ["", "  0x%08x - 0x%08x  (%d items, %d bytes span)" % (start, end, len(cluster), end - start),
                 "    Classification: %s" % classification,
                 "    Likely type: %s" % details['type'],
                 "    Reason: %s" % details['reason'],
                 "    Referenced by: %d functions" % len(_functions_using(cluster))]
        nearby = find_nearby_named_globals(start, self.all_globals, range_bytes=1024)
        if nearby:
            lines.append("     near: %s (%s) at %+d" % nearby[0])
        lines += ["      0x%08x  %s  %s%s" % (addr, name, info['type'], self.hint(name, " [%s]"))
                  for addr, name, info in cluster[:FIELDS_LISTED]]
        if len(cluster) > FIELDS_LISTED:
            lines.append("      ... +%d more" % (len(cluster) - FIELDS_LISTED))
        return lines

    def confidence_lines(self, level):
        """The clusters whose classification has one confidence."""
        matching = [found for found in self.clusters if found[2]['confidence'] == level]
        if not matching:
            return []
        lines = banner("%s CONFIDENCE (%d clusters)" % (level.upper(), len(matching)), "-", 80)
        for found in matching:
            lines += self.cluster_lines(*found)
        return [*lines, ""]

    def isolated_lines(self, dat_globals):
        """The globals in no cluster, those most functions use first."""
        clustered = {name for cluster, _, _ in self.clusters for _, name, _ in cluster}
        isolated = sorted((item for item in dat_globals.items() if item[0] not in clustered),
                          key=lambda x: -len(x[1]['funcs']))
        lines = banner("ISOLATED DAT_ GLOBALS (%d - not part of any cluster)" % len(isolated), "-", 80)
        for name, info in isolated[:ISOLATED_LISTED]:
            nearby = find_nearby_named_globals(int(info['addr'], 16), self.all_globals)
            lines.append("  %-30s  addr=%-10s  type=%-14s  refs=%d%s%s" % (
                name, info['addr'], info['type'], len(info['funcs']), self.hint(name, " [likely %s]"),
                "  near: %s(%+d)" % nearby[0][::2] if nearby else ""))
        if len(isolated) > ISOLATED_LISTED:
            lines.append("  ... +%d more" % (len(isolated) - ISOLATED_LISTED))
        return [*lines, ""]


def _immediate_lines(dats, all_globals):
    """The DAT_ globals that are constants, with one instruction of each function using them."""
    if not dats.immediates:
        return []
    lines = banner("LIKELY IMMEDIATE CONSTANTS (%d)" % len(dats.immediates), "-", 80)
    lines += ["These DAT_ globals are never dereferenced as memory addresses.",
              "They appear only as inline constant values (e.g. MOV EDX,0xf80000).",
              "Consider removing the Ghidra label and leaving the raw number.",
              ""]
    for name, result in dats.immediates_most_used_first():
        value = int(all_globals[name]['addr'], 16)
        # Add decimal if it might be meaningful
        decimal = " (%d)" % value if value < 0x1000000 else ""
        lines.append("  %s  value=0x%X%s  refs=%d" % (name, value, decimal, result['immediate_count']))
        first_uses = {}
        for func_display, instruction in result['references']:
            first_uses.setdefault(func_display, instruction)
        for func_display, instruction in sorted(first_uses.items()):
            shown = instruction[:100] + '...' if len(instruction) > 100 else instruction
            lines += ["    %s" % func_display, "      %s" % shown]
        lines.append("")
    return lines


def _find_clusters(dat_globals, type_hints):
    """(items, classification, details) of each group of neighbouring DAT_ globals, the surest and largest first."""
    items = sorted(((int(info['addr'], 16), name, info) for name, info in dat_globals.items()), key=lambda i: i[:2])
    found = []
    for cluster in detect_clusters(items):
        classification, details = classify_cluster(cluster, analyze_cluster_stride(cluster), type_hints)
        found.append((cluster, classification, details))
    return sorted(found, key=lambda f: (CONFIDENCE_LEVELS.index(f[2]['confidence']), -len(f[0])))


def generate_struct_detection_report(pseudocode_src_dir, reports_dir):
    """Generate a report detecting likely arrays and structs among DAT_ globals."""
    all_globals = collect_globals(pseudocode_src_dir)
    dats = sort_dat_globals(pseudocode_src_dir, all_globals)

    type_hints = defaultdict(list)
    for name, mnemonic, operands in dat_instructions(pseudocode_src_dir):
        hint = infer_type_from_asm(mnemonic, operands, name)
        if name in dats.real and hint[0]:
            type_hints[name].append(hint)

    findings = Findings(all_globals, type_hints, _find_clusters(dats.real, type_hints))
    clusters = findings.clusters
    log_info("Found %d clusters of DAT_ globals" % len(clusters))

    lines = [*banner("DAT_ STRUCT/ARRAY DETECTION REPORT", width=80), "", *dats.count_lines(),
             "Clusters detected: %d" % len(clusters),
             "DAT_ globals in clusters: %d" % sum(len(cluster) for cluster, _, _ in clusters), "",
             "Classification summary:"]
    lines += ["  %-20s %d clusters" % row for row in Counter(found[1] for found in clusters).most_common()]
    lines.append("")
    lines += _immediate_lines(dats, all_globals)
    for level in CONFIDENCE_LEVELS:
        lines += findings.confidence_lines(level)
    lines += findings.isolated_lines(dats.real)
    lines += dats.outside_lines() + dats.inside_lines()

    write_report(os.path.join(reports_dir, "dat_struct_detection.txt"), '\n'.join(lines) + '\n',
                  "struct/array detection report")
    return len(clusters)
