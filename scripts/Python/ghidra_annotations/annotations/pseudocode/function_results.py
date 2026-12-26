# What the workers of an export made of each function: collected, written and summed up

import os
import time
from collections import Counter
from dataclasses import dataclass, field
from ghidra_annotations.util.annotations import make_dirs
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.function_post import recorded
from ghidra_annotations.annotations.pseudocode.output import write_batched_files
from ghidra_annotations.annotations.pseudocode.parallel import PROCESS_BATCH_SIZE

# A function's files: its code, the variants of it, its assembly, JSON and P-code
CONTENT_KINDS = ('cpp', 'mmx_cpp', 'byval_cpp', 'chunked_cpp', 'asm', 'json', 'pcode')


@dataclass
class Collected:
    """What the processed functions came to."""
    files_created: int = 0
    total_suspects: int = 0
    zero_suspect_count: int = 0
    # Virtual filename to the prototype entries of its functions
    function_groups: dict = field(default_factory=dict)
    # Each function's processed data, for its times
    timed: list = field(default_factory=list)
    process_errors: list = field(default_factory=list)
    write_errors: list = field(default_factory=list)


class Progress:
    """Logs how far a loop over many functions is, every 100."""

    def __init__(self, verb, total):
        self.verb, self.total = verb, total
        self.done, self.start = 0, time.time()

    def step(self):
        self.done += 1
        if self.done % 100 == 0:
            elapsed = time.time() - self.start
            rate = self.done / elapsed if elapsed > 0 else 0
            eta = (self.total - self.done) / rate if rate > 0 else 0
            log_info("%s: %d/%d (%.1f/sec, ETA: %.0fs)" % (self.verb, self.done, self.total, rate, eta))


def collect_results(decompile_results):
    """Write the files of each processed function, in batches, and sum up the rest in a Collected.

    The workers did the work; one function's failure is recorded and costs the others nothing.
    """
    log_info("Collecting %d processed functions..." % len(decompile_results))
    collected = Collected()
    pending_writes = []
    progress = Progress("Collected", len(decompile_results))
    for result in decompile_results:
        with recorded(collected.process_errors, "Process exception %s" % result.func_name):
            pending_writes += _collect(result, collected)
        # 4 files per function
        if len(pending_writes) >= PROCESS_BATCH_SIZE * 4:
            collected.write_errors += write_batched_files(pending_writes)
            pending_writes = []
        progress.step()

    if pending_writes:
        log_info("Writing final batch of %d files" % len(pending_writes))
        collected.write_errors += write_batched_files(pending_writes)
    return collected


def _collect(result, collected):
    """Add a worker's result to the sums. Returns the (path, content) of its files."""
    name, processed = result.func_name, result.processed
    if result.process_error is not None:
        collected.process_errors.append("Process exception %s: %s" % (name, result.process_error))
        return []
    if processed is None:
        collected.process_errors.append("Process missing for %s" % name)
        return []
    collected.process_errors += ["%s: %s" % (name, p) for p in processed['problems']]
    collected.timed.append(processed)
    if not processed['success']:
        collected.process_errors.append("Process failed: %s" % name)
        return []

    collected.files_created += 1
    collected.total_suspects += processed['suspect_count']
    if processed['suspect_count'] == 0:
        collected.zero_suspect_count += 1
    else:
        log_info("  Found %d suspect patterns in %s" % (processed['suspect_count'], name))
    if processed['function_group_entry']:
        collected.function_groups.setdefault(processed['virtual_filename'], []).append(processed['function_group_entry'])
    contents = processed['contents']
    return [(contents[kind + '_path'], contents[kind + '_content'])
            for kind in CONTENT_KINDS if contents.get(kind + '_content')]


ERROR_REPORT = "decompilation_errors.txt"


def write_error_report(reports_dir, sections):
    """Report what the export could not do; without errors, drop an earlier report.

    sections: (heading, errors) pairs. Returns the number of errors.
    """
    path = os.path.join(reports_dir, ERROR_REPORT)
    errors = [error for _, section in sections for error in section]
    if not errors:
        if os.path.exists(path):
            os.remove(path)
        return 0
    lines = ["=" * 80, "DECOMPILATION ERROR REPORT", "=" * 80, "", "Total errors: %d" % len(errors)]
    lines += ["  - %s: %d" % (heading, len(section)) for heading, section in sections]
    for heading, section in sections:
        lines += ["", "-" * 80, "%s (%d)" % (heading.upper(), len(section)), "-" * 80, ""] + section
    make_dirs(reports_dir)
    with open(path, 'w', encoding='utf-8') as f:
        f.write("\n".join(lines) + "\n")
    log_info("Encountered %d errors during processing" % len(errors))
    log_info("Error report written to: %s" % path)
    for error in errors[:10]:
        log_info("  %s" % error)
    if len(errors) > 10:
        log_info("  ... and %d more errors (see report for full list)" % (len(errors) - 10))
    return len(errors)


def log_function_times(collected, decompile_results, format_duration):
    """Log where the functions' time went, and which took the longest."""
    totals = Counter()
    for result in decompile_results:
        totals.update({"Decompilation": result.decompile_time, "Assembly generation": result.assembly_time,
                       "P-code extraction": result.pcode_time})
    for processed in collected.timed:
        totals.update({"Transforms": processed['transform_time'], "Output generation": processed['output_time']})

    log_info("")
    log_info("=" * 65)
    log_info("PER-FUNCTION TIMING BREAKDOWN (cumulative across all functions)")
    log_info("=" * 65)
    total_time = sum(totals.values())
    for label, seconds in totals.items() if total_time > 0 else ():
        log_info("  %-30s %12s  (%5.1f%%)" % (label, format_duration(seconds), seconds / total_time * 100))
    log_info("-" * 65)

    log_info("")
    log_info("=" * 65)
    log_info("TOP 20 SLOWEST FUNCTIONS")
    log_info("=" * 65)
    for processed in sorted(collected.timed, key=lambda p: p['total_time'], reverse=True)[:20]:
        name = processed['func_name']
        log_info("  %6.2fs  %-45s (decomp: %.2fs, asm: %.2fs)" % (
            processed['total_time'], name if len(name) <= 45 else name[:42] + "...",
            processed['decompile_time'], processed['assembly_time']))
    log_info("=" * 65)


def log_summary(collected):
    log_info("=" * 60)
    log_info("EXPORT SUMMARY")
    log_info("=" * 60)
    log_info("Total functions processed: %d" % collected.files_created)
    log_info("Total suspect patterns found: %d" % collected.total_suspects)
    log_info("Functions with zero suspects: %d (%.1f%%)" % (
        collected.zero_suspect_count, collected.zero_suspect_count * 100.0 / max(collected.files_created, 1)))
