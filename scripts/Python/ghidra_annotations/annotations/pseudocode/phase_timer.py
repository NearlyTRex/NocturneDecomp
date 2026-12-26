# How long each phase of an export takes

import contextlib
import time
from ghidra_annotations.util.log import log_info


class PhaseTimer:
    """Simple timer for profiling export phases."""

    def __init__(self):
        self.phases = []
        self.current_phase = None
        self.current_start = None
        self.total_start = None

    def start_total(self):
        """Start the total export timer."""
        self.total_start = time.time()

    def start_phase(self, name):
        """Start timing a new phase."""
        if self.current_phase is not None:
            self.end_phase()
        self.current_phase = name
        self.current_start = time.time()

    def end_phase(self):
        """End the current phase and record its duration."""
        if self.current_phase is not None and self.current_start is not None:
            elapsed = time.time() - self.current_start
            self.phases.append((self.current_phase, elapsed))
            self.current_phase = None
            self.current_start = None

    @contextlib.contextmanager
    def phase(self, name):
        """Time a block as a phase."""
        self.start_phase(name)
        yield
        self.end_phase()

    def get_total_time(self):
        """Get total elapsed time since start_total()."""
        if self.total_start is None:
            return 0.0
        return time.time() - self.total_start

    def format_duration(self, seconds):
        """Format duration in human-readable form."""
        if seconds < 60:
            return "%.2fs" % seconds
        if seconds < 3600:
            mins = int(seconds // 60)
            secs = seconds % 60
            return "%dm %.1fs" % (mins, secs)
        hours = int(seconds // 3600)
        mins = int((seconds % 3600) // 60)
        secs = seconds % 60
        return "%dh %dm %.1fs" % (hours, mins, secs)

    def log_summary(self):
        """Log a summary of all phase timings."""
        total_time = self.get_total_time()
        log_info("=" * 65)
        log_info("TIMING PROFILE")
        log_info("=" * 65)

        # Calculate total tracked time
        tracked_time = sum(duration for _, duration in self.phases)

        # Log each phase
        for phase_name, duration in self.phases:
            percentage = (duration / total_time * 100) if total_time > 0 else 0
            formatted = self.format_duration(duration)
            log_info("  %-40s %12s  (%5.1f%%)" % (phase_name, formatted, percentage))

        # Log untracked time (overhead)
        untracked = total_time - tracked_time
        if untracked > 0.1:  # Only show if significant
            percentage = (untracked / total_time * 100) if total_time > 0 else 0
            formatted = self.format_duration(untracked)
            log_info("  %-40s %12s  (%5.1f%%)" % ("(overhead/untracked)", formatted, percentage))

        log_info("-" * 65)
        log_info("  %-40s %12s" % ("TOTAL", self.format_duration(total_time)))
        log_info("=" * 65)
        return total_time
