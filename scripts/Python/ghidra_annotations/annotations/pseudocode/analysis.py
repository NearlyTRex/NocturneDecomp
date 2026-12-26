# Analysis report generation for pseudocode export
# Provides statistics, complexity analysis, and comprehensive report generation
#
# Generates the following reports:
# - analysis_report.txt - Overall summary and statistics
# - virtual_file_completion.txt - Virtual file completion status
# - function_suspect_breakdown.txt - Function-by-function suspect breakdown
# - suspect_type_analysis.txt - Analysis by suspect type
# - suspect_by_function.txt - All suspects grouped per function (knock-out list)
# - easy_wins.txt - Prioritized action list
# - stack_pattern_analysis.txt - Stack pattern correlation
# - param_mismatch_analysis.txt - Parameter count mismatch analysis
# - pass_by_value_report.txt - Pass-by-value struct argument detection
# - annotation_quality.txt - Annotation quality issues (unnamed funcs/params, type issues)
# - wrong_global_resolution.txt - Watcom 1-based indexing wrong global detection
# - vtable_union_mismatches.txt - Wrong vtable union member accesses in pseudocode
# - static_analysis_summary.txt - Static analysis tool summary (clang-sa, cppcheck, clang-tidy)
# - static_analysis_detailed.txt - All static analysis diagnostics by tool and check type
# - static_analysis_by_function.txt - Static analysis diagnostics organized by function
# - virtual_files.csv - CSV for graphing
# - functions.csv - CSV for analysis
# - completion_pie.svg - Overall completion pie chart
# - suspect_breakdown.svg - Suspect types pie chart

import csv
import glob
import io
import json
import math
import os
import re
from collections import Counter, defaultdict
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.annotation_quality import generate_annotation_quality_report
from ghidra_annotations.annotations.pseudocode.movsd_report import generate_movsd_report
from ghidra_annotations.annotations.pseudocode.pass_by_value import analyze_single_file, format_report
from ghidra_annotations.annotations.pseudocode.report_common import (
    fmt_num, is_crt_or_entry, pseudocode_base, write_report
)
from ghidra_annotations.annotations.pseudocode.vtable_union_report import generate_vtable_union_mismatch_report
from ghidra_annotations.annotations.pseudocode.suspects import has_only_safe_suspects
from ghidra_annotations.annotations.pseudocode.struct_report import generate_struct_report


# =============================================================================
# SVG Graph Generation (no external dependencies)
# =============================================================================

def create_pie_chart_svg(data, title, filename, output_path, colors=None):
    """Generate an SVG pie chart.

    Args:
        data: List of (label, value) tuples
        title: Chart title
        filename: Output filename (without path)
        output_path: Directory to write to
        colors: Optional list of colors for each slice
    """
    if not data or sum(v for _, v in data) == 0:
        return

    # Default color palette
    default_colors = [
        '#4CAF50',  # Green
        '#F44336',  # Red
        '#2196F3',  # Blue
        '#FF9800',  # Orange
        '#9C27B0',  # Purple
        '#00BCD4',  # Cyan
        '#FFEB3B',  # Yellow
        '#795548',  # Brown
        '#607D8B',  # Blue Grey
        '#E91E63',  # Pink
    ]
    colors = colors or default_colors

    # Chart dimensions
    width = 500
    height = 400
    cx, cy = 180, 180  # Center of pie
    radius = 140

    total = sum(v for _, v in data)

    # Build SVG
    svg_parts = []
    svg_parts.append('<?xml version="1.0" encoding="UTF-8"?>')
    svg_parts.append('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d">' % (width, height, width, height))
    svg_parts.append('  <style>')
    svg_parts.append('    .title { font: bold 16px sans-serif; }')
    svg_parts.append('    .label { font: 12px sans-serif; }')
    svg_parts.append('    .value { font: bold 12px sans-serif; }')
    svg_parts.append('  </style>')

    # Background
    svg_parts.append('  <rect width="100%%" height="100%%" fill="white"/>')

    # Title
    svg_parts.append('  <text x="%d" y="25" class="title" text-anchor="middle">%s</text>' % (width // 2, title))

    # Draw pie slices
    start_angle = -90  # Start from top
    for i, (label, value) in enumerate(data):
        if value == 0:
            continue

        percentage = value / total
        angle = percentage * 360
        end_angle = start_angle + angle

        # Calculate arc path
        large_arc = 1 if angle > 180 else 0

        # Convert angles to radians
        start_rad = math.radians(start_angle)
        end_rad = math.radians(end_angle)

        # Calculate start and end points
        x1 = cx + radius * math.cos(start_rad)
        y1 = cy + radius * math.sin(start_rad)
        x2 = cx + radius * math.cos(end_rad)
        y2 = cy + radius * math.sin(end_rad)

        color = colors[i % len(colors)]

        # Create path for pie slice
        if angle >= 359.9:
            # Full circle - need two arcs
            svg_parts.append('  <circle cx="%d" cy="%d" r="%d" fill="%s" stroke="white" stroke-width="2"/>' % (cx, cy, radius, color))
        else:
            path = 'M %d,%d L %.2f,%.2f A %d,%d 0 %d,1 %.2f,%.2f Z' % (
                cx, cy, x1, y1, radius, radius, large_arc, x2, y2
            )
            svg_parts.append('  <path d="%s" fill="%s" stroke="white" stroke-width="2"/>' % (path, color))

        start_angle = end_angle

    # Draw legend
    legend_x = 350
    legend_y = 60
    for i, (label, value) in enumerate(data):
        if value == 0:
            continue
        percentage = value / total * 100
        color = colors[i % len(colors)]

        # Legend color box
        svg_parts.append('  <rect x="%d" y="%d" width="15" height="15" fill="%s"/>' % (legend_x, legend_y + i * 25, color))

        # Legend text
        display_label = label[:15] + '...' if len(label) > 15 else label
        svg_parts.append('  <text x="%d" y="%d" class="label">%s</text>' % (legend_x + 20, legend_y + i * 25 + 12, display_label))
        svg_parts.append('  <text x="%d" y="%d" class="value">%.1f%%</text>' % (legend_x + 20, legend_y + i * 25 + 24, percentage))

        if i >= 8:  # Limit legend items
            break

    svg_parts.append('</svg>')

    write_report(os.path.join(output_path, filename), '\n'.join(svg_parts), "SVG pie chart")


# The width of the bars in the overall progress SVG
OVERALL_BAR_WIDTH = 450


def _svg_progress_bar(x, y, height, percent, color, radius):
    """A grey bar OVERALL_BAR_WIDTH wide, filled up to a percentage."""
    rect = '  <rect x="%d" y="%d" width="%d" height="%d" fill="%s" rx="%d"/>'
    parts = [rect % (x, y, OVERALL_BAR_WIDTH, height, '#E0E0E0', radius)]
    filled = int(percent / 100.0 * OVERALL_BAR_WIDTH)
    if filled > 0:
        parts.append(rect % (x, y, filled, height, color, radius))
    return parts


def create_overall_progress_svg(functions, compilation_results, output_path):
    """Generate SVG showing combined decompilation + compilation progress.

    Shows:
    - Main progress bar: functions that are both clean AND compile successfully
    - Detail bars: separate decompilation and compilation progress
    - Summary statistics

    Args:
        functions: List of function data dicts with 'name' and 'complexity' fields
        compilation_results: Dict from compile_all_functions() mapping func_name -> result
        output_path: Path to write the SVG file
    """
    if not functions:
        return

    # Filter out CRT and entry functions
    functions = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]
    total = len(functions)

    # Calculate decompilation stats (effectively clean = zero suspects or only safe intrinsics)
    clean_funcs = set()
    for f in functions:
        if _is_effectively_clean(f):
            clean_funcs.add(f.get('function', {}).get('name', ''))

    # Calculate compilation stats, over the same functions as `total`: the
    # results also hold the CRT/entry functions filtered out above
    in_scope = set(f.get('function', {}).get('name', '') for f in functions)
    compiled_funcs = set()
    if compilation_results:
        for func_name, result in compilation_results.items():
            if result.get('success', False) and func_name in in_scope:
                compiled_funcs.add(func_name)

    fully_complete = clean_funcs & compiled_funcs  # Both clean AND compiles

    decompiled_count = len(clean_funcs)
    compiled_count = len(compiled_funcs)
    complete_count = len(fully_complete)

    decompiled_pct = (decompiled_count * 100.0 / total) if total > 0 else 0
    compiled_pct = (compiled_count * 100.0 / total) if total > 0 else 0
    complete_pct = (complete_count * 100.0 / total) if total > 0 else 0

    # SVG dimensions
    width = 750
    height = 200
    bar_height = 30
    small_bar_height = 16
    margin_left = 120
    margin_top = 50

    # Colors
    complete_color = '#2E7D32'    # Dark green - fully done
    decompile_color = '#4CAF50'  # Green - clean decompilation
    compile_color = '#2196F3'    # Blue - compiles

    svg_parts = []
    svg_parts.append('<?xml version="1.0" encoding="UTF-8"?>')
    svg_parts.append('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d">' % (
        width, height, width, height))
    svg_parts.append('  <style>')
    svg_parts.append('    .title { font: bold 16px sans-serif; }')
    svg_parts.append('    .label { font: 12px sans-serif; fill: #333; }')
    svg_parts.append('    .small-label { font: 10px sans-serif; fill: #666; }')
    svg_parts.append('    .percent { font: bold 14px sans-serif; fill: #333; }')
    svg_parts.append('    .small-percent { font: bold 11px sans-serif; fill: #333; }')
    svg_parts.append('    .summary { font: 11px sans-serif; fill: #666; }')
    svg_parts.append('  </style>')

    # Background
    svg_parts.append('  <rect width="100%%" height="100%%" fill="white"/>')

    # Title
    svg_parts.append('  <text x="%d" y="25" class="title" text-anchor="middle">Decompilation Progress</text>' % (width // 2))

    # Main progress bar - "Complete" (clean + compiles)
    y = margin_top
    svg_parts.append('  <text x="%d" y="%d" class="label" text-anchor="end">Complete</text>' % (
        margin_left - 10, y + bar_height // 2 + 5))

    svg_parts += _svg_progress_bar(margin_left, y, bar_height, complete_pct, complete_color, 4)

    # Percentage label
    svg_parts.append('  <text x="%d" y="%d" class="percent">%.1f%% (%s/%s)</text>' % (
        margin_left + OVERALL_BAR_WIDTH + 10, y + bar_height // 2 + 5, complete_pct, fmt_num(complete_count), fmt_num(total)))

    # Detail bars
    detail_y = y + bar_height + 25

    # Decompilation bar
    svg_parts.append('  <text x="%d" y="%d" class="small-label" text-anchor="end">Decompiled</text>' % (
        margin_left - 10, detail_y + small_bar_height // 2 + 4))
    svg_parts += _svg_progress_bar(margin_left, detail_y, small_bar_height, decompiled_pct, decompile_color, 3)
    svg_parts.append('  <text x="%d" y="%d" class="small-percent">%.1f%%</text>' % (
        margin_left + OVERALL_BAR_WIDTH + 10, detail_y + small_bar_height // 2 + 4, decompiled_pct))

    # Compilation bar
    compile_y = detail_y + small_bar_height + 8
    svg_parts.append('  <text x="%d" y="%d" class="small-label" text-anchor="end">Compiles</text>' % (
        margin_left - 10, compile_y + small_bar_height // 2 + 4))
    svg_parts += _svg_progress_bar(margin_left, compile_y, small_bar_height, compiled_pct, compile_color, 3)
    svg_parts.append('  <text x="%d" y="%d" class="small-percent">%.1f%%</text>' % (
        margin_left + OVERALL_BAR_WIDTH + 10, compile_y + small_bar_height // 2 + 4, compiled_pct))

    # Summary footer
    summary_y = height - 15
    svg_parts.append('  <text x="%d" y="%d" class="summary" text-anchor="middle">' % (width // 2, summary_y))
    svg_parts.append('    %s functions total | %s clean | %s compile | %s fully complete' % (
        fmt_num(total), fmt_num(decompiled_count), fmt_num(compiled_count), fmt_num(complete_count)))
    svg_parts.append('  </text>')

    svg_parts.append('</svg>')

    write_report(output_path, '\n'.join(svg_parts), "overall progress SVG")


def create_all_files_decompilation_svg(files, output_path):
    """Generate SVG showing decompilation status for ALL virtual files.

    Args:
        files: Dict of virtual file name -> {clean_count, suspect_count, total_count, clean_percent}
        output_path: Path to write the SVG file
    """
    if not files:
        return

    # Filter out CRT and entry files
    files = {k: v for k, v in files.items() if not is_crt_or_entry(k)}

    # Sort by clean percentage (descending), then by name
    sorted_files = sorted(
        files.items(),
        key=lambda x: (-x[1].get('clean_percent', 0), x[0])
    )

    # SVG dimensions - dynamic height based on file count
    bar_height = 18
    bar_spacing = 3
    label_width = 300
    bar_max_width = 300
    count_width = 100
    margin_top = 60
    margin_bottom = 40
    margin_left = 20
    margin_right = 20

    height = margin_top + len(sorted_files) * (bar_height + bar_spacing) + margin_bottom
    width = margin_left + label_width + bar_max_width + count_width + margin_right

    # Colors
    clean_color = '#4CAF50'  # Green
    suspect_color = '#F44336'  # Red

    # Build SVG
    svg_parts = []
    svg_parts.append('<?xml version="1.0" encoding="UTF-8"?>')
    svg_parts.append('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d">' % (
        width, height, width, height))
    svg_parts.append('  <style>')
    svg_parts.append('    .title { font: bold 14px sans-serif; }')
    svg_parts.append('    .label { font: 10px monospace; }')
    svg_parts.append('    .count { font: 9px sans-serif; fill: #666; }')
    svg_parts.append('  </style>')

    # Background
    svg_parts.append('  <rect width="100%%" height="100%%" fill="white"/>')

    # Title
    svg_parts.append('  <text x="%d" y="20" class="title" text-anchor="middle">Virtual File Decompilation Status (All %d Files)</text>' % (
        width // 2, len(sorted_files)))

    # Legend
    legend_y = 40
    svg_parts.append('  <rect x="%d" y="%d" width="12" height="12" fill="%s"/>' % (
        width // 2 - 100, legend_y - 10, clean_color))
    svg_parts.append('  <text x="%d" y="%d" class="count">Clean</text>' % (
        width // 2 - 85, legend_y))
    svg_parts.append('  <rect x="%d" y="%d" width="12" height="12" fill="%s"/>' % (
        width // 2 + 20, legend_y - 10, suspect_color))
    svg_parts.append('  <text x="%d" y="%d" class="count">Has Suspects</text>' % (
        width // 2 + 35, legend_y))

    # Bars
    for i, (vfile, stats) in enumerate(sorted_files):
        y = margin_top + i * (bar_height + bar_spacing)
        total = stats.get('total_count', 0)
        clean = stats.get('clean_count', 0)
        # Number of functions with suspects (not the count of suspect patterns)
        with_suspects = total - clean

        if total == 0:
            continue

        clean_rate = clean / total
        suspect_rate = with_suspects / total

        clean_width = int(clean_rate * bar_max_width)
        suspect_width = int(suspect_rate * bar_max_width)

        # Truncate label if too long
        display_label = vfile
        if len(display_label) > 42:
            display_label = '...' + display_label[-39:]

        # File label
        svg_parts.append('  <text x="%d" y="%d" class="label" text-anchor="end">%s</text>' % (
            margin_left + label_width - 5, y + bar_height - 4, display_label))

        bar_x = margin_left + label_width

        # Background bar
        svg_parts.append('  <rect x="%d" y="%d" width="%d" height="%d" fill="#E0E0E0" rx="2"/>' % (
            bar_x, y, bar_max_width, bar_height))

        # Clean portion
        if clean_width > 0:
            svg_parts.append('  <rect x="%d" y="%d" width="%d" height="%d" fill="%s" rx="2"/>' % (
                bar_x, y, clean_width, bar_height, clean_color))

        # Suspect portion (stacked after clean)
        if suspect_width > 0:
            svg_parts.append('  <rect x="%d" y="%d" width="%d" height="%d" fill="%s"/>' % (
                bar_x + clean_width, y, suspect_width, bar_height, suspect_color))

        # Count label
        svg_parts.append('  <text x="%d" y="%d" class="count">%s/%s (%.0f%%)</text>' % (
            bar_x + bar_max_width + 5, y + bar_height - 4, fmt_num(clean), fmt_num(total), clean_rate * 100))

    # Summary at bottom
    total_funcs = sum(s.get('total_count', 0) for s in files.values())
    total_clean = sum(s.get('clean_count', 0) for s in files.values())
    overall_rate = (total_clean * 100.0 / total_funcs) if total_funcs > 0 else 0

    summary_y = height - 15
    svg_parts.append('  <text x="%d" y="%d" class="count" text-anchor="middle">' % (width // 2, summary_y))
    svg_parts.append('    %s files | %s/%s functions clean (%.1f%%)' % (
        fmt_num(len(files)), fmt_num(total_clean), fmt_num(total_funcs), overall_rate))
    svg_parts.append('  </text>')

    svg_parts.append('</svg>')

    write_report(output_path, '\n'.join(svg_parts), "all files decompilation SVG")


def _compiled_by_file(results, src_dir):
    """{virtual file: its counts of functions that compile, fail and in all}, CRT and entry files left out.

    A virtual file is the parent directory of its functions' .cpp files."""
    virtual_files = {}
    for result in results.values():
        cpp_path = result.get('cpp_path', '')
        if not cpp_path:
            continue

        # Get relative path from src_dir
        try:
            rel_path = os.path.relpath(os.path.dirname(cpp_path), src_dir)
        except ValueError:
            rel_path = os.path.dirname(cpp_path)

        counts = virtual_files.setdefault(rel_path, {'success': 0, 'failed': 0, 'total': 0})
        counts['total'] += 1
        counts['success' if result.get('success', False) else 'failed'] += 1

    return {k: v for k, v in virtual_files.items() if not is_crt_or_entry(k)}


def create_all_files_compilation_svg(results, src_dir, output_path):
    """Generate SVG showing compilation status for ALL virtual files.

    Args:
        results: Dict from compile_all_functions() mapping func_name -> result dict
        src_dir: Source directory to calculate relative paths
        output_path: Path to write the SVG file
    """
    if not results:
        return

    virtual_files = _compiled_by_file(results, src_dir)
    if not virtual_files:
        return

    # Sort by success rate (descending), then by name
    sorted_files = sorted(
        virtual_files.items(),
        key=lambda x: (-x[1]['success'] / max(x[1]['total'], 1), x[0])
    )

    # SVG dimensions - dynamic height based on file count
    bar_height = 18
    bar_spacing = 3
    label_width = 300
    bar_max_width = 300
    count_width = 100
    margin_top = 60
    margin_bottom = 40
    margin_left = 20
    margin_right = 20

    height = margin_top + len(sorted_files) * (bar_height + bar_spacing) + margin_bottom
    width = margin_left + label_width + bar_max_width + count_width + margin_right

    # Colors
    success_color = '#4CAF50'  # Green
    failed_color = '#F44336'  # Red

    # Build SVG
    svg_parts = []
    svg_parts.append('<?xml version="1.0" encoding="UTF-8"?>')
    svg_parts.append('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d">' % (
        width, height, width, height))
    svg_parts.append('  <style>')
    svg_parts.append('    .title { font: bold 14px sans-serif; }')
    svg_parts.append('    .label { font: 10px monospace; }')
    svg_parts.append('    .count { font: 9px sans-serif; fill: #666; }')
    svg_parts.append('  </style>')

    # Background
    svg_parts.append('  <rect width="100%%" height="100%%" fill="white"/>')

    # Title
    svg_parts.append('  <text x="%d" y="20" class="title" text-anchor="middle">Virtual File Compilation Status (All %d Files)</text>' % (
        width // 2, len(sorted_files)))

    # Legend
    legend_y = 40
    svg_parts.append('  <rect x="%d" y="%d" width="12" height="12" fill="%s"/>' % (
        width // 2 - 100, legend_y - 10, success_color))
    svg_parts.append('  <text x="%d" y="%d" class="count">Success</text>' % (
        width // 2 - 85, legend_y))
    svg_parts.append('  <rect x="%d" y="%d" width="12" height="12" fill="%s"/>' % (
        width // 2 + 20, legend_y - 10, failed_color))
    svg_parts.append('  <text x="%d" y="%d" class="count">Failed</text>' % (
        width // 2 + 35, legend_y))

    # Bars
    for i, (vfile, stats) in enumerate(sorted_files):
        y = margin_top + i * (bar_height + bar_spacing)
        total = stats['total']
        success = stats['success']
        failed = stats['failed']

        success_rate = success / total if total > 0 else 0
        failed_rate = failed / total if total > 0 else 0

        success_width = int(success_rate * bar_max_width)
        failed_width = int(failed_rate * bar_max_width)

        # Truncate label if too long
        display_label = vfile
        if len(display_label) > 42:
            display_label = '...' + display_label[-39:]

        # File label
        svg_parts.append('  <text x="%d" y="%d" class="label" text-anchor="end">%s</text>' % (
            margin_left + label_width - 5, y + bar_height - 4, display_label))

        bar_x = margin_left + label_width

        # Background bar
        svg_parts.append('  <rect x="%d" y="%d" width="%d" height="%d" fill="#E0E0E0" rx="2"/>' % (
            bar_x, y, bar_max_width, bar_height))

        # Success portion
        if success_width > 0:
            svg_parts.append('  <rect x="%d" y="%d" width="%d" height="%d" fill="%s" rx="2"/>' % (
                bar_x, y, success_width, bar_height, success_color))

        # Failed portion (stacked after success)
        if failed_width > 0:
            svg_parts.append('  <rect x="%d" y="%d" width="%d" height="%d" fill="%s"/>' % (
                bar_x + success_width, y, failed_width, bar_height, failed_color))

        # Count label
        svg_parts.append('  <text x="%d" y="%d" class="count">%s/%s (%.0f%%)</text>' % (
            bar_x + bar_max_width + 5, y + bar_height - 4, fmt_num(success), fmt_num(total), success_rate * 100))

    # Summary at bottom
    total_funcs = sum(s['total'] for s in virtual_files.values())
    total_success = sum(s['success'] for s in virtual_files.values())
    overall_rate = (total_success * 100.0 / total_funcs) if total_funcs > 0 else 0

    summary_y = height - 15
    svg_parts.append('  <text x="%d" y="%d" class="count" text-anchor="middle">' % (width // 2, summary_y))
    svg_parts.append('    %s files | %s/%s functions compile (%.1f%%)' % (
        fmt_num(len(virtual_files)), fmt_num(total_success), fmt_num(total_funcs), overall_rate))
    svg_parts.append('  </text>')

    svg_parts.append('</svg>')

    write_report(output_path, '\n'.join(svg_parts), "all files compilation SVG")


def create_compilation_overview_svg(results, output_path):
    """Generate SVG visualization of compilation status.

    Creates:
    - Pie chart showing success/fail ratios
    - Horizontal bar chart by error category with labels inside bars

    Args:
        results: Dict from compile_all_functions() mapping func_name -> result dict
        output_path: Path to write compilation_progress.svg
    """
    # Filter out CRT and entry functions by cpp_path
    def _is_crt_or_entry_path(cpp_path):
        parts = cpp_path.replace('\\', '/').split('/')
        return 'crt' in parts or 'entry' in parts
    results = {k: v for k, v in results.items()
               if not _is_crt_or_entry_path(v.get('cpp_path', ''))}

    # Calculate statistics
    total = len(results)
    if total == 0:
        return

    successful = sum(1 for r in results.values() if r.get('success', False))
    failed = total - successful

    # Count errors by category
    error_counts = {}
    for result in results.values():
        for error in result.get('errors', []):
            category = error.get('category', 'other')
            error_counts[category] = error_counts.get(category, 0) + 1

    # Sort error categories by count
    sorted_categories = sorted(error_counts.items(), key=lambda x: -x[1])[:8]

    # Format category names for display
    def format_category(cat):
        return cat.replace('_', ' ').title()

    # SVG dimensions
    width = 700
    height = 480
    pie_cx, pie_cy = 150, 180
    pie_radius = 100

    # Color palette
    colors = {
        'success': '#4CAF50',  # Green
        'failed': '#F44336',   # Red
    }
    bar_colors = [
        '#E53935', '#FB8C00', '#FDD835', '#43A047',
        '#1E88E5', '#5E35B1', '#D81B60', '#00ACC1',
    ]

    # Build SVG
    svg_parts = []
    svg_parts.append('<?xml version="1.0" encoding="UTF-8"?>')
    svg_parts.append('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d">' % (
        width, height, width, height))
    svg_parts.append('  <style>')
    svg_parts.append('    .title { font: bold 18px sans-serif; }')
    svg_parts.append('    .subtitle { font: bold 13px sans-serif; fill: #444; }')
    svg_parts.append('    .label { font: 12px sans-serif; }')
    svg_parts.append('    .bar-label { font: bold 11px sans-serif; fill: white; }')
    svg_parts.append('    .bar-label-dark { font: bold 11px sans-serif; fill: #333; }')
    svg_parts.append('    .count { font: bold 12px sans-serif; fill: #333; }')
    svg_parts.append('    .summary { font: 12px sans-serif; fill: #666; }')
    svg_parts.append('  </style>')

    # Background
    svg_parts.append('  <rect width="100%%" height="100%%" fill="white"/>')

    # Main title
    svg_parts.append('  <text x="%d" y="30" class="title" text-anchor="middle">Function Compilation Status</text>' % (
        width // 2))

    # === PIE CHART (left side) ===
    svg_parts.append('  <text x="%d" y="60" class="subtitle" text-anchor="middle">Results</text>' % pie_cx)

    pie_data = [
        ('Successful', successful, colors['success']),
        ('Failed', failed, colors['failed']),
    ]

    start_angle = -90
    for label, value, color in pie_data:
        if value == 0:
            continue

        percentage = value / total
        angle = percentage * 360
        end_angle = start_angle + angle
        large_arc = 1 if angle > 180 else 0

        start_rad = math.radians(start_angle)
        end_rad = math.radians(end_angle)

        x1 = pie_cx + pie_radius * math.cos(start_rad)
        y1 = pie_cy + pie_radius * math.sin(start_rad)
        x2 = pie_cx + pie_radius * math.cos(end_rad)
        y2 = pie_cy + pie_radius * math.sin(end_rad)

        if angle >= 359.9:
            svg_parts.append('  <circle cx="%d" cy="%d" r="%d" fill="%s" stroke="white" stroke-width="2"/>' % (
                pie_cx, pie_cy, pie_radius, color))
        else:
            path = 'M %d,%d L %.2f,%.2f A %d,%d 0 %d,1 %.2f,%.2f Z' % (
                pie_cx, pie_cy, x1, y1, pie_radius, pie_radius, large_arc, x2, y2
            )
            svg_parts.append('  <path d="%s" fill="%s" stroke="white" stroke-width="2"/>' % (path, color))

        start_angle = end_angle

    # Pie legend (below pie)
    legend_y = 300
    for i, (label, value, color) in enumerate(pie_data):
        if value == 0:
            continue
        percentage = value / total * 100
        svg_parts.append('  <rect x="%d" y="%d" width="14" height="14" fill="%s" rx="2"/>' % (
            pie_cx - 70, legend_y + i * 24, color))
        svg_parts.append('  <text x="%d" y="%d" class="label">%s: %d (%.1f%%)</text>' % (
            pie_cx - 50, legend_y + i * 24 + 11, label, value, percentage))

    # === BAR CHART (right side) ===
    if sorted_categories:
        bar_section_x = 320
        bar_y_start = 70
        bar_max_width = 280
        bar_height = 32
        bar_spacing = 12

        svg_parts.append('  <text x="%d" y="60" class="subtitle">Error Categories</text>' % bar_section_x)

        max_count = sorted_categories[0][1] if sorted_categories else 1

        for i, (category, count) in enumerate(sorted_categories):
            y = bar_y_start + i * (bar_height + bar_spacing)
            width_pct = (count / max_count) if max_count > 0 else 0
            actual_width = max(int(width_pct * bar_max_width), 2)  # Min width of 2px

            # Background bar
            svg_parts.append('  <rect x="%d" y="%d" width="%d" height="%d" fill="#EEEEEE" rx="4"/>' % (
                bar_section_x, y, bar_max_width, bar_height))

            # Filled bar
            color = bar_colors[i % len(bar_colors)]
            svg_parts.append('  <rect x="%d" y="%d" width="%d" height="%d" fill="%s" rx="4"/>' % (
                bar_section_x, y, actual_width, bar_height, color))

            # Category label inside bar (or outside if bar too small)
            display_label = format_category(category)
            label_x = bar_section_x + 8
            text_y = y + bar_height // 2 + 4

            if actual_width > 120:
                # Label inside bar (white text)
                svg_parts.append('  <text x="%d" y="%d" class="bar-label">%s</text>' % (
                    label_x, text_y, display_label))
            else:
                # Label outside bar (dark text)
                svg_parts.append('  <text x="%d" y="%d" class="bar-label-dark">%s</text>' % (
                    bar_section_x + actual_width + 8, text_y, display_label))

            # Count at end of bar area
            svg_parts.append('  <text x="%d" y="%d" class="count" text-anchor="end">%s</text>' % (
                bar_section_x + bar_max_width + 50, text_y, format(count, ',')))

    # Summary stats at bottom
    summary_y = height - 25
    success_rate = (successful * 100.0 / total) if total > 0 else 0
    svg_parts.append('  <text x="%d" y="%d" class="summary" text-anchor="middle">' % (width // 2, summary_y))
    svg_parts.append('    %s functions total | %s successful | %.1f%% success rate' % (
        format(total, ','), format(successful, ','), success_rate))
    svg_parts.append('  </text>')

    svg_parts.append('</svg>')

    write_report(output_path, '\n'.join(svg_parts), "compilation progress SVG")


def generate_graphs(functions, files, output_path):
    """Generate all SVG graphs for README embedding.

    Args:
        functions: List of function data dicts
        files: Dict of virtual file analysis data
        output_path: Directory to write graphs to
    """
    # 0. Overall progress bar (combined decompilation + compilation)
    # Extract compilation results from function data.
    # Build from the full list (so compilation_results keys match the set
    # create_overall_progress_svg iterates after its own CRT filter).
    compilation_results = {}
    for func in functions:
        func_name = func.get('function', {}).get('name', '')
        comp_status = func.get('compilation_status', {})
        # Check if compilation was run (has success field)
        if 'success' in comp_status:
            compilation_results[func_name] = {
                'success': comp_status.get('success', False),
                'skipped': comp_status.get('skipped', False),
            }

    overall_svg_path = os.path.join(output_path, 'overall_progress.svg')
    create_overall_progress_svg(functions, compilation_results, overall_svg_path)

    # For the remaining per-function charts, drop CRT/entry — they're not
    # part of the reverse-engineering scope and their suspects skew the
    # remaining-work view.
    functions = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]

    # 1. Overall completion pie chart
    total_funcs = len(functions)
    clean_funcs = sum(1 for f in functions if _is_effectively_clean(f))
    suspect_funcs = total_funcs - clean_funcs

    completion_data = [
        ('Clean', clean_funcs),
        ('Has Suspects', suspect_funcs),
    ]
    create_pie_chart_svg(
        completion_data,
        'Function Completion Status (%s total)' % fmt_num(total_funcs),
        'completion_pie.svg',
        output_path,
        colors=['#4CAF50', '#F44336']  # Green, Red
    )

    # 2. Suspect type breakdown pie chart
    suspect_counts = defaultdict(int)
    for func in functions:
        for suspect in func.get('suspects', []):
            suspect_counts[suspect.get('type', 'unknown')] += 1

    # Sort by count and take top 8
    suspect_data = sorted(suspect_counts.items(), key=lambda x: -x[1])[:8]
    if suspect_data:
        create_pie_chart_svg(
            suspect_data,
            'Suspect Types Distribution',
            'suspect_breakdown.svg',
            output_path
        )

    # 4. All files decompilation status
    all_files_svg_path = os.path.join(output_path, 'all_files_decompilation.svg')
    create_all_files_decompilation_svg(files, all_files_svg_path)


def load_function_data(pseudocode_src_dir):
    """Load all function JSON data from pseudocode directory."""
    functions = []

    for root, _dirs, files in os.walk(pseudocode_src_dir):
        for filename in files:
            if filename.endswith('.json'):
                json_path = os.path.join(root, filename)
                with open(json_path, 'r', encoding='utf-8') as f:
                    data = json.load(f)

                    # Extract virtual filename from path
                    rel_path = os.path.relpath(root, pseudocode_src_dir)
                    if rel_path.startswith('src' + os.sep):
                        rel_path = rel_path[4:]  # Remove 'src/'

                    data['_json_path'] = json_path
                    data['_virtual_file'] = rel_path
                    data['_func_dir'] = root
                    # Check for source files - prefer .keep > .cpp/.c
                    # .mmx/.byval variants are generated but not compiled
                    base_path = json_path[:-5]  # Remove '.json'
                    if os.path.exists(base_path + '.keep.cpp'):
                        data['_cpp_path'] = base_path + '.keep.cpp'
                    elif os.path.exists(base_path + '.keep.c'):
                        data['_cpp_path'] = base_path + '.keep.c'
                    elif os.path.exists(base_path + '.cpp'):
                        data['_cpp_path'] = base_path + '.cpp'
                    elif os.path.exists(base_path + '.c'):
                        data['_cpp_path'] = base_path + '.c'
                    else:
                        data['_cpp_path'] = base_path + '.cpp'  # Default
                    data['_asm_path'] = base_path + '.asm'
                    functions.append(data)

    # Return in a deterministic order. os.walk yields entries in arbitrary OS
    # order, and the downstream reports sort by non-unique keys (line count,
    # complexity score, suspect count) relying on Python's stable sort, so any
    # ties — and the insertion order of the count dicts built from this list —
    # would otherwise vary run-to-run and produce spurious report diffs. Sort
    # by the unique function address (json_path as final tiebreak).
    functions.sort(key=lambda d: (
        d.get('function', {}).get('address', ''),
        d.get('_json_path', ''),
    ))

    return functions


def analyze_by_virtual_file(functions):
    """Group and analyze functions by virtual file."""
    files = defaultdict(lambda: {
        'functions': [],
        'total_count': 0,
        'clean_count': 0,
        'suspect_count': 0,
        'suspect_types': defaultdict(int),
        'total_lines': 0,
    })

    for func in functions:
        vfile = func.get('_virtual_file', 'unknown')
        complexity = func.get('complexity', {})
        suspects = func.get('suspects', [])

        files[vfile]['functions'].append(func)
        files[vfile]['total_count'] += 1
        files[vfile]['total_lines'] += complexity.get('pseudocode_lines', 0)

        if complexity.get('suspect_count', 0) == 0 or has_only_safe_suspects(suspects):
            files[vfile]['clean_count'] += 1
        else:
            files[vfile]['suspect_count'] += complexity.get('suspect_count', 0)
            for suspect in suspects:
                stype = suspect.get('type', 'unknown')
                files[vfile]['suspect_types'][stype] += 1

    # Calculate percentages
    for vfile, data in files.items():
        total = data['total_count']
        clean = data['clean_count']
        data['clean_percent'] = (clean * 100.0 / total) if total > 0 else 0
        data['remaining'] = total - clean

    return dict(files)


def _is_effectively_clean(func):
    """Check if a function is clean for reporting purposes.

    A function is effectively clean if it has zero suspects, or if all its
    suspects are safe decompiler intrinsics (e.g. ADJ, ROUND) or benign Ghidra
    warnings (an inlined callee, a removed unreachable block).
    """
    suspects = func.get('suspects', [])
    if func.get('complexity', {}).get('suspect_count', 0) == 0:
        return True
    return has_only_safe_suspects(suspects)


def _remaining_function_lines(vfile, data):
    """A source file's share of clean functions, and each function that is not."""
    lines = ["  %5.1f%% | %s" % (data['clean_percent'], vfile),
             "         %d/%d clean, %d remaining" % (data['clean_count'], data['total_count'], data['remaining'])]
    for func in data['functions']:
        if not _is_effectively_clean(func):
            func_info = func.get('function', {})
            complexity = func.get('complexity', {})
            lines.append("           - %s (%d lines) [%s]" % (
                func_info.get('name', 'unknown'),
                complexity.get('pseudocode_lines', 0),
                ', '.join(complexity.get('suspect_types', []))))
    return lines


def generate_virtual_file_report(files, output_path):
    """Generate report showing virtual file completion status."""

    # Filter out CRT and entry files
    files = {k: v for k, v in files.items() if not is_crt_or_entry(k)}

    lines = []
    lines.append("=" * 100)
    lines.append("VIRTUAL FILE COMPLETION REPORT")
    lines.append("=" * 100)
    lines.append("")

    # Sort by completion percentage (highest first)
    sorted_files = sorted(files.items(), key=lambda x: (-x[1]['clean_percent'], x[0]))

    # Summary stats
    total_funcs = sum(f['total_count'] for f in files.values())
    total_clean = sum(f['clean_count'] for f in files.values())
    files_100 = sum(1 for f in files.values() if f['clean_percent'] == 100)
    files_90_plus = sum(1 for f in files.values() if f['clean_percent'] >= 90)
    files_50_plus = sum(1 for f in files.values() if f['clean_percent'] >= 50)

    lines.append("SUMMARY")
    lines.append("-" * 50)
    lines.append("Total virtual files: %d" % len(files))
    lines.append("Total functions: %d" % total_funcs)
    lines.append("Clean functions: %d (%.1f%%)" % (total_clean, total_clean*100.0/total_funcs if total_funcs else 0))
    lines.append("Files at 100%%: %d" % files_100)
    lines.append("Files at 90%%+: %d" % files_90_plus)
    lines.append("Files at 50%%+: %d" % files_50_plus)
    lines.append("")

    # Files at 100%
    lines.append("=" * 100)
    lines.append("FILES AT 100% (COMPLETE)")
    lines.append("=" * 100)
    complete_files = [(k, v) for k, v in sorted_files if v['clean_percent'] == 100]
    for vfile, data in complete_files:
        lines.append("  %s: %d functions, %d lines" % (vfile, data['total_count'], data['total_lines']))
    lines.append("")
    lines.append("Total: %d files" % len(complete_files))
    lines.append("")

    # Files 90-99% (almost done)
    lines.append("=" * 100)
    lines.append("FILES AT 90-99% (ALMOST COMPLETE)")
    lines.append("=" * 100)
    almost_files = [(k, v) for k, v in sorted_files if 90 <= v['clean_percent'] < 100]
    for vfile, data in almost_files:
        lines += _remaining_function_lines(vfile, data)
        lines.append("")
    lines.append("Total: %d files" % len(almost_files))
    lines.append("")

    # Files 50-89%
    lines.append("=" * 100)
    lines.append("FILES AT 50-89%")
    lines.append("=" * 100)
    mid_files = [(k, v) for k, v in sorted_files if 50 <= v['clean_percent'] < 90]
    for vfile, data in mid_files:
        lines += _remaining_function_lines(vfile, data)
    lines.append("")
    lines.append("Total: %d files" % len(mid_files))
    lines.append("")

    # Files below 50%
    lines.append("=" * 100)
    lines.append("FILES BELOW 50%")
    lines.append("=" * 100)
    low_files = [(k, v) for k, v in sorted_files if v['clean_percent'] < 50]
    for vfile, data in low_files:
        lines += _remaining_function_lines(vfile, data)
    lines.append("")
    lines.append("Total: %d files" % len(low_files))

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "virtual_file_completion.txt"), report_text,
                  "virtual file completion report")

    return report_text


def generate_function_breakdown(functions, output_path):
    """Generate detailed function-by-function breakdown."""
    # Exclude CRT and entry functions — we're not reversing those, so their
    # suspects are noise in the remaining-work breakdown.
    functions = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]

    lines = []
    lines.append("=" * 120)
    lines.append("FUNCTION SUSPECT BREAKDOWN")
    lines.append("=" * 120)
    lines.append("")

    # Group by suspect count
    by_suspect_count = defaultdict(list)
    for func in functions:
        count = func.get('complexity', {}).get('suspect_count', 0)
        by_suspect_count[count].append(func)

    # Summary
    lines.append("SUSPECT COUNT DISTRIBUTION")
    lines.append("-" * 50)
    for count in sorted(by_suspect_count.keys()):
        funcs = by_suspect_count[count]
        lines.append("  %d suspects: %d functions" % (count, len(funcs)))
    lines.append("")

    # Functions with 1 suspect (easy wins)
    lines.append("=" * 120)
    lines.append("EASY WINS: FUNCTIONS WITH 1 SUSPECT")
    lines.append("=" * 120)
    one_suspect = by_suspect_count.get(1, [])
    one_suspect.sort(key=lambda x: x.get('complexity', {}).get('pseudocode_lines', 0))

    # Group by suspect type
    by_type = defaultdict(list)
    for func in one_suspect:
        suspects = func.get('suspects', [])
        if suspects:
            stype = suspects[0].get('type', 'unknown')
            by_type[stype].append(func)

    for stype in sorted(by_type.keys(), key=lambda x: -len(by_type[x])):
        funcs = by_type[stype]
        lines.append("")
        lines.append("  [%s] (%d functions)" % (stype, len(funcs)))
        lines.append("  " + "-" * 60)
        for func in funcs:
            func_info = func.get('function', {})
            complexity = func.get('complexity', {})
            suspects = func.get('suspects', [])
            suspect_text = suspects[0].get('text', '')[:60] if suspects else ''
            name = func_info.get('name', 'unknown')[:50]
            lines.append("    %-50s (%3d lines)" % (name, complexity.get('pseudocode_lines', 0)))
            lines.append("      %s..." % suspect_text)
    lines.append("")

    # Functions with 2-3 suspects
    lines.append("=" * 120)
    lines.append("FUNCTIONS WITH 2-3 SUSPECTS")
    lines.append("=" * 120)
    few_suspects = by_suspect_count.get(2, []) + by_suspect_count.get(3, [])
    few_suspects.sort(key=lambda x: (x.get('complexity', {}).get('suspect_count', 0),
                                      x.get('complexity', {}).get('pseudocode_lines', 0)))
    for func in few_suspects:
        func_info = func.get('function', {})
        complexity = func.get('complexity', {})
        suspect_types = complexity.get('suspect_types', [])
        vfile = func.get('_virtual_file', '')
        lines.append("  %s" % func_info.get('name', 'unknown')[:60])
        lines.append("    File: %s, Lines: %d, Types: %s" % (vfile, complexity.get('pseudocode_lines', 0), suspect_types))

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "function_suspect_breakdown.txt"), report_text,
                  "function breakdown report")

    return report_text


def generate_suspect_type_analysis(functions, output_path):
    """Analyze suspects by type across all functions."""
    # Exclude CRT and entry functions — they're out of scope for RE work.
    functions = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]

    lines = []
    lines.append("=" * 100)
    lines.append("SUSPECT TYPE ANALYSIS")
    lines.append("=" * 100)
    lines.append("")

    # Collect all suspects
    all_suspects = []
    for func in functions:
        for suspect in func.get('suspects', []):
            all_suspects.append({
                'type': suspect.get('type', 'unknown'),
                'match': suspect.get('match', ''),
                'text': suspect.get('text', ''),
                'line': suspect.get('line', 0),
                'func': func.get('function', {}).get('name', 'unknown'),
                'vfile': func.get('_virtual_file', ''),
            })

    # Count by type
    by_type = defaultdict(list)
    for s in all_suspects:
        by_type[s['type']].append(s)

    lines.append("SUSPECT TYPE COUNTS")
    lines.append("-" * 50)
    for stype in sorted(by_type.keys(), key=lambda x: -len(by_type[x])):
        count = len(by_type[stype])
        pct = count * 100.0 / len(all_suspects) if all_suspects else 0
        lines.append("  %-30s %5d (%5.1f%%)" % (stype, count, pct))
    lines.append("")

    # For each type, show examples and patterns
    for stype in sorted(by_type.keys(), key=lambda x: -len(by_type[x])):
        suspects = by_type[stype]
        lines.append("=" * 100)
        lines.append("TYPE: %s (%d occurrences)" % (stype, len(suspects)))
        lines.append("=" * 100)

        # Count unique match patterns
        match_counts = defaultdict(int)
        for s in suspects:
            match_counts[s['match']] += 1

        lines.append("")
        lines.append("Unique patterns:")
        for match, count in sorted(match_counts.items(), key=lambda x: -x[1])[:20]:
            lines.append("  %4dx  %s" % (count, match))

        # Show functions (deduped, alphabetical)
        lines.append("")
        lines.append("Functions:")
        for fname in sorted(set(s['func'] for s in suspects)):
            lines.append("  %s" % fname)

        lines.append("")

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "suspect_type_analysis.txt"), report_text,
                  "suspect type analysis")

    return report_text


def _unclean_functions(data):
    """The functions of one virtual file that still need work."""
    return [f for f in data['functions'] if not _is_effectively_clean(f)]


def generate_easy_wins_list(functions, files, output_path):
    """Generate prioritized list of easy wins."""

    # Filter out CRT and entry functions and files
    non_crt_functions = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]
    non_crt_files = {k: v for k, v in files.items() if not is_crt_or_entry(k)}

    lines = []
    lines.append("=" * 100)
    lines.append("EASY WINS - PRIORITIZED ACTION LIST")
    lines.append("=" * 100)
    lines.append("")

    lines.append("This list shows the easiest paths to improving decompilation quality,")
    lines.append("sorted by effort required (lowest effort first).")
    lines.append("(CRT functions are excluded)")
    lines.append("")

    # Track files shown in priority sections
    shown_files = set()

    # 1. Files with only 1-2 functions remaining
    lines.append("=" * 100)
    lines.append("PRIORITY 1: Files with 1-2 functions remaining")
    lines.append("=" * 100)
    almost_done = [(k, v) for k, v in non_crt_files.items() if 0 < v['remaining'] <= 2]
    almost_done.sort(key=lambda x: x[1]['remaining'])
    for vfile, data in almost_done:
        shown_files.add(vfile)
        lines.append("")
        lines.append("  %s (%d remaining of %d)" % (vfile, data['remaining'], data['total_count']))
        # List the remaining functions
        for func in _unclean_functions(data):
            func_info = func.get('function', {})
            suspects = func.get('suspects', [])
            suspect_types = [s.get('type', '?') for s in suspects]
            lines.append("    - %s" % func_info.get('name', 'unknown'))
            lines.append("      Suspects: %s" % ', '.join(suspect_types))
    lines.append("")

    # 2. Simple functions with 1 suspect (under 50 lines)
    lines.append("=" * 100)
    lines.append("PRIORITY 2: Small functions with 1 suspect (<50 lines)")
    lines.append("=" * 100)
    small_one_suspect = [
        f for f in non_crt_functions
        if not _is_effectively_clean(f)
        and f.get('complexity', {}).get('suspect_count', 0) == 1
        and f.get('complexity', {}).get('pseudocode_lines', 0) < 50
    ]
    small_one_suspect.sort(key=lambda x: x.get('complexity', {}).get('pseudocode_lines', 0))

    # A function that is not effectively clean has at least one suspect listed
    by_type = defaultdict(list)
    for func in small_one_suspect:
        by_type[func['suspects'][0].get('type', 'unknown')].append(func)

    for stype in sorted(by_type.keys(), key=lambda x: -len(by_type[x])):
        funcs = by_type[stype]
        lines.append("")
        lines.append("  [%s] - %d functions" % (stype, len(funcs)))
        for func in funcs:
            func_info = func.get('function', {})
            complexity = func.get('complexity', {})
            name = func_info.get('name', 'unknown')
            lines.append("    %-70s (%3d lines)" % (name, complexity.get('pseudocode_lines', 0)))
    lines.append("")

    # 3. Files at 90%+ that could be completed
    lines.append("=" * 100)
    lines.append("PRIORITY 3: Files at 90%+ (finish them off!)")
    lines.append("=" * 100)
    high_pct = [(k, v) for k, v in non_crt_files.items() if 90 <= v['clean_percent'] < 100]
    high_pct.sort(key=lambda x: -x[1]['clean_percent'])
    for vfile, data in high_pct:
        shown_files.add(vfile)
        lines.append("")
        lines.append("  %s (%.1f%% complete)" % (vfile, data['clean_percent']))
        lines.append("    %d functions remaining:" % data['remaining'])
        for func in _unclean_functions(data):
            func_info = func.get('function', {})
            complexity = func.get('complexity', {})
            suspect_types = complexity.get('suspect_types', [])
            lines.append("      %s (%d lines)" % (func_info.get('name', 'unknown'), complexity.get('pseudocode_lines', 0)))
            lines.append("        Types: %s" % suspect_types)
    lines.append("")

    # 4. All remaining files with incomplete functions
    lines.append("=" * 100)
    lines.append("ALL REMAINING FILES")
    lines.append("=" * 100)
    remaining = [
        (k, v) for k, v in non_crt_files.items()
        if k not in shown_files and v['remaining'] > 0
    ]
    remaining.sort(key=lambda x: -x[1]['clean_percent'])
    for vfile, data in remaining:
        lines.append("  %-60s %5.1f%%  (%d/%d clean, %d remaining)" % (
            vfile, data['clean_percent'],
            data['total_count'] - data['remaining'], data['total_count'],
            data['remaining']))

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "easy_wins.txt"), report_text, "easy wins list")

    return report_text


def generate_stack_pattern_report(functions, output_path):
    """Generate report on functions with stack manipulation patterns."""
    lines = []
    lines.append("=" * 100)
    lines.append("STACK PATTERN ANALYSIS")
    lines.append("=" * 100)
    lines.append("")
    lines.append("Functions with stack manipulation patterns that affect decompilation quality.")
    lines.append("These patterns cause Ghidra to hallucinate parameters or misidentify locals.")
    lines.append("")

    # Collect functions with stack patterns
    funcs_with_patterns = []
    pattern_counts = defaultdict(int)

    for func in functions:
        stack_patterns = func.get('stack_patterns')
        if stack_patterns and stack_patterns.get('patterns'):
            funcs_with_patterns.append(func)
            for p in stack_patterns.get('patterns', []):
                pattern_counts[p.get('pattern_id', 'unknown')] += 1

    if not funcs_with_patterns:
        lines.append("No functions with stack manipulation patterns detected.")
    else:
        # Summary
        lines.append("SUMMARY")
        lines.append("-" * 50)
        lines.append("Functions with stack patterns: %d / %d" % (len(funcs_with_patterns), len(functions)))
        lines.append("")
        lines.append("Pattern type counts:")
        for pattern_id, count in sorted(pattern_counts.items(), key=lambda x: -x[1]):
            lines.append("  %-30s %5d" % (pattern_id, count))
        lines.append("")

        # Group by severity
        by_severity = {'high': [], 'medium': [], 'low': []}
        for func in funcs_with_patterns:
            severity = func.get('stack_patterns', {}).get('severity', 'unknown')
            if severity in by_severity:
                by_severity[severity].append(func)

        # High severity functions
        if by_severity['high']:
            lines.append("=" * 100)
            lines.append("HIGH SEVERITY - Severe decompilation impact")
            lines.append("=" * 100)
            for func in by_severity['high']:
                func_info = func.get('function', {})
                stack_patterns = func.get('stack_patterns', {})
                suspects = func.get('complexity', {}).get('suspect_count', 0)
                lines.append("")
                lines.append("  %s" % func_info.get('name', 'unknown'))
                lines.append("    Address: %s" % func_info.get('address', '?'))
                lines.append("    Suspect count: %d" % suspects)
                lines.append("    Note: %s" % stack_patterns.get('note', ''))
                for p in stack_patterns.get('patterns', []):
                    lines.append("    - [%s] at %s: %s" % (p.get('pattern_id'), p.get('address', '?'), p.get('instruction', '')))
            lines.append("")

        # Medium severity functions
        if by_severity['medium']:
            lines.append("=" * 100)
            lines.append("MEDIUM SEVERITY - May cause decompiler artifacts")
            lines.append("=" * 100)
            for func in by_severity['medium'][:50]:  # Limit to 50
                func_info = func.get('function', {})
                stack_patterns = func.get('stack_patterns', {})
                suspects = func.get('complexity', {}).get('suspect_count', 0)
                vfile = func.get('_virtual_file', '')
                lines.append("")
                lines.append("  %s" % func_info.get('name', 'unknown'))
                lines.append("    File: %s, Suspects: %d" % (vfile, suspects))
                for p in stack_patterns.get('patterns', []):
                    lines.append("    - [%s] at %s: %s" % (p.get('pattern_id'), p.get('address', '?'), p.get('instruction', '')))
            if len(by_severity['medium']) > 50:
                lines.append("")
                lines.append("  ... and %d more functions" % (len(by_severity['medium']) - 50))
            lines.append("")

        # Correlation analysis
        lines.append("=" * 100)
        lines.append("CORRELATION: Stack patterns vs suspect counts")
        lines.append("=" * 100)
        lines.append("")
        lines.append("Functions with stack patterns tend to have more suspects:")
        lines.append("")

        # Calculate average suspects for functions with vs without patterns
        with_patterns_suspects = [f.get('complexity', {}).get('suspect_count', 0) for f in funcs_with_patterns]
        without_patterns_suspects = [f.get('complexity', {}).get('suspect_count', 0)
                                     for f in functions if not f.get('stack_patterns') or not f.get('stack_patterns', {}).get('patterns')]

        avg_with = sum(with_patterns_suspects) / len(with_patterns_suspects) if with_patterns_suspects else 0
        avg_without = sum(without_patterns_suspects) / len(without_patterns_suspects) if without_patterns_suspects else 0

        lines.append("  With stack patterns:    avg %.1f suspects/function" % avg_with)
        lines.append("  Without stack patterns: avg %.1f suspects/function" % avg_without)

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "stack_pattern_analysis.txt"), report_text,
                  "stack pattern analysis")

    return report_text


def generate_param_mismatch_report(functions, output_path):
    """Generate report on functions with mismatched parameter counts.

    Compares declared parameter count with estimated count from call site analysis.
    """
    lines = []
    lines.append("=" * 100)
    lines.append("PARAMETER COUNT MISMATCH ANALYSIS")
    lines.append("=" * 100)
    lines.append("")
    lines.append("This report identifies functions where the declared parameter count differs")
    lines.append("from the estimated count based on call site analysis.")
    lines.append("")
    lines.append("Mismatches may indicate:")
    lines.append("  - Incorrect function signature in Ghidra")
    lines.append("  - Calling convention misidentification")
    lines.append("  - Variadic functions")
    lines.append("  - Functions called with wrong number of arguments (bugs)")
    lines.append("")

    # Collect functions with param estimates
    funcs_with_estimates = []
    mismatches = {'high': [], 'medium': [], 'low': []}
    no_callers = []

    for func in functions:
        param_est = func.get('param_estimates')
        if not param_est:
            continue

        func_info = func.get('function', {})
        declared = param_est.get('declared_params', 0)
        estimated = param_est.get('estimated_params', 0)
        confidence = param_est.get('confidence', 'unknown')
        call_site_count = param_est.get('call_site_count', 0)

        funcs_with_estimates.append(func)

        if call_site_count == 0:
            no_callers.append(func)
            continue

        if declared != estimated:
            # Check if estimated stack bytes match declared stack bytes
            # This filters false positives from doubles (8 bytes) and structs
            declared_stack_bytes = param_est.get('declared_stack_bytes', declared * 4)
            # Get the most common estimated stack bytes from call sites
            sites = param_est.get('call_sites', [])
            est_stack_bytes_list = [s.get('stack_bytes', 0) for s in sites if s.get('stack_bytes')]
            if est_stack_bytes_list:
                est_stack_bytes = Counter(est_stack_bytes_list).most_common(1)[0][0]
            else:
                est_stack_bytes = estimated * 4

            # Skip if stack bytes match (handles doubles/structs taking multiple slots)
            if est_stack_bytes == declared_stack_bytes and est_stack_bytes > 0:
                continue

            mismatch_info = {
                'func': func,
                'declared': declared,
                'estimated': estimated,
                'confidence': confidence,
                'diff': estimated - declared,
                'call_sites': call_site_count,
                'declared_stack_bytes': declared_stack_bytes,
                'estimated_stack_bytes': est_stack_bytes
            }
            if confidence in mismatches:
                mismatches[confidence].append(mismatch_info)
            else:
                mismatches['low'].append(mismatch_info)

    # Summary statistics
    total_with_estimates = len(funcs_with_estimates)
    total_mismatches = sum(len(m) for m in mismatches.values())
    total_no_callers = len(no_callers)

    lines.append("SUMMARY")
    lines.append("-" * 50)
    lines.append("Functions with parameter estimates: %d" % total_with_estimates)
    lines.append("Functions with no callers: %d" % total_no_callers)
    lines.append("Parameter mismatches detected: %d" % total_mismatches)
    if total_with_estimates > 0:
        match_rate = (total_with_estimates - total_mismatches - total_no_callers) * 100.0 / (total_with_estimates - total_no_callers) if (total_with_estimates - total_no_callers) > 0 else 0
        lines.append("Signature accuracy rate: %.1f%%" % match_rate)
    lines.append("")
    lines.append("Mismatches by confidence:")
    lines.append("  High confidence:   %d (multiple call sites agree)" % len(mismatches['high']))
    lines.append("  Medium confidence: %d (some agreement)" % len(mismatches['medium']))
    lines.append("  Low confidence:    %d (limited data)" % len(mismatches['low']))
    lines.append("")

    # High confidence mismatches (most likely to be real issues)
    if mismatches['high']:
        lines.append("=" * 100)
        lines.append("HIGH CONFIDENCE MISMATCHES - Likely signature issues")
        lines.append("=" * 100)
        lines.append("")

        # Sort by absolute difference
        mismatches['high'].sort(key=lambda x: (-abs(x['diff']), x['func'].get('function', {}).get('name', '')))

        for m in mismatches['high']:
            func_info = m['func'].get('function', {})
            vfile = m['func'].get('_virtual_file', 'unknown')
            signature = func_info.get('signature', 'unknown')

            diff_str = "+%d" % m['diff'] if m['diff'] > 0 else str(m['diff'])
            lines.append("  %s" % func_info.get('name', 'unknown'))
            lines.append("    Declared: %d params (%d bytes), Estimated: %d stack slots (%d bytes) [%s]" % (
                m['declared'], m.get('declared_stack_bytes', m['declared'] * 4),
                m['estimated'], m.get('estimated_stack_bytes', m['estimated'] * 4), diff_str))
            lines.append("    Call sites: %d, Confidence: %s" % (m['call_sites'], m['confidence']))
            lines.append("    File: %s" % vfile)
            lines.append("    Signature: %s" % signature)

            # Show sample call site details
            call_sites = m['func'].get('param_estimates', {}).get('call_sites', [])
            if call_sites:
                lines.append("    Sample call sites:")
                for site in call_sites[:3]:
                    reg_params = ', '.join(site.get('reg_params', []))
                    method = site.get('method', 'push_count')
                    stack_bytes = site.get('stack_bytes', 0)
                    lines.append("      %s at %s: %d reg [%s], %d stack (%d bytes, via %s)" % (
                        site.get('caller', '?')[:30],
                        site.get('call_addr', '?'),
                        len(site.get('reg_params', [])),
                        reg_params,
                        site.get('stack_params', 0),
                        stack_bytes,
                        method
                    ))
            lines.append("")

    # Medium confidence mismatches
    if mismatches['medium']:
        lines.append("=" * 100)
        lines.append("MEDIUM CONFIDENCE MISMATCHES")
        lines.append("=" * 100)
        lines.append("")

        mismatches['medium'].sort(key=lambda x: (-abs(x['diff']), x['func'].get('function', {}).get('name', '')))

        for m in mismatches['medium'][:50]:
            func_info = m['func'].get('function', {})
            diff_str = "+%d" % m['diff'] if m['diff'] > 0 else str(m['diff'])
            lines.append("  %-50s declared:%d est:%d (%s) [%d calls]" % (
                func_info.get('name', 'unknown')[:50],
                m['declared'], m['estimated'], diff_str, m['call_sites']))

        if len(mismatches['medium']) > 50:
            lines.append("")
            lines.append("  ... and %d more" % (len(mismatches['medium']) - 50))
        lines.append("")

    # Low confidence mismatches (informational)
    if mismatches['low']:
        lines.append("=" * 100)
        lines.append("LOW CONFIDENCE MISMATCHES (limited data)")
        lines.append("=" * 100)
        lines.append("")

        # Just show count and a few examples
        lines.append("  %d functions with low-confidence mismatches" % len(mismatches['low']))
        lines.append("  Sample:")
        for m in mismatches['low'][:10]:
            func_info = m['func'].get('function', {})
            diff_str = "+%d" % m['diff'] if m['diff'] > 0 else str(m['diff'])
            lines.append("    %-45s declared:%d est:%d (%s)" % (
                func_info.get('name', 'unknown')[:45],
                m['declared'], m['estimated'], diff_str))
        lines.append("")

    # Summary of mismatch directions
    lines.append("=" * 100)
    lines.append("MISMATCH DIRECTION ANALYSIS")
    lines.append("=" * 100)
    lines.append("")

    all_mismatches = mismatches['high'] + mismatches['medium'] + mismatches['low']
    over_declared = [m for m in all_mismatches if m['diff'] < 0]  # Declared > Estimated
    under_declared = [m for m in all_mismatches if m['diff'] > 0]  # Declared < Estimated

    lines.append("Functions where declaration has MORE params than estimated: %d" % len(over_declared))
    lines.append("  (May indicate: extra params not being passed, or params in globals)")
    lines.append("")
    lines.append("Functions where declaration has FEWER params than estimated: %d" % len(under_declared))
    lines.append("  (May indicate: missing params in signature, or calling convention issue)")
    lines.append("")

    # Group by difference amount
    diff_counts = defaultdict(int)
    for m in all_mismatches:
        diff_counts[m['diff']] += 1

    lines.append("Distribution of differences (estimated - declared):")
    for diff in sorted(diff_counts.keys()):
        diff_str = "+%d" % diff if diff > 0 else str(diff)
        lines.append("  %s params: %d functions" % (diff_str, diff_counts[diff]))

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "param_mismatch_analysis.txt"), report_text,
                  "parameter mismatch analysis")

    return report_text


def _compilation_totals(funcs_with_status):
    """The summary heading a compilation report."""
    total = len(funcs_with_status)
    successful = sum(1 for f in funcs_with_status
                     if f['compilation_status'].get('success', False))
    success_rate = (successful * 100.0 / total) if total > 0 else 0
    return ["SUMMARY", "-" * 50,
            "Total functions compiled: %d" % total,
            "Successful: %d (%.1f%%)" % (successful, success_rate),
            "Failed: %d" % (total - successful), ""]


def _errors_by_category(funcs_with_status):
    """{category: [{func, message, line}]} over the functions that failed."""
    error_categories = defaultdict(list)
    for func in funcs_with_status:
        status = func.get('compilation_status', {})
        if status.get('success'):
            continue
        for error in status.get('errors', []):
            error_categories[error.get('category', 'other')].append({
                'func': func.get('function', {}).get('name', 'unknown'),
                'message': error.get('message', ''),
                'line': error.get('line', 0),
            })
    return error_categories


def _category_table(error_categories):
    """How many errors each category has, the most first."""
    counts = [(category, len(errors)) for category, errors in error_categories.items()]
    return ["ERROR CATEGORIES", "-" * 50,
            *("  %-30s %5d" % row for row in sorted(counts, key=lambda row: -row[1])), ""]


def _first_error_per_function(errors):
    """Each function's first error, those with the same message together."""
    first = {}
    for error in errors:
        first.setdefault(error['func'], error)
    return sorted(first.values(), key=lambda e: (e['message'], e['func']))


def _category_sections(funcs_with_status, limit=None):
    """The table of error categories, then each one's functions with their first error.

    With a limit, so many functions of each, their messages cut short."""
    error_categories = _errors_by_category(funcs_with_status)
    if not error_categories:
        return []
    lines = _category_table(error_categories)
    for category, errors in sorted(error_categories.items(), key=lambda item: -len(item[1])):
        lines += ["=" * 100, "CATEGORY: %s (%d errors)" % (category, len(errors)), "=" * 100, ""]
        unique_errors = _first_error_per_function(errors)
        for error in unique_errors[:limit]:
            lines.append("  %s" % error['func'])
            if error['message']:
                message = error['message'] if limit is None else error['message'][:80] + "..."
                lines.append("    Line %d: %s" % (error['line'], message))
        if limit is not None and len(unique_errors) > limit:
            lines += ["", "  ... and %d more errors" % (len(unique_errors) - limit)]
        lines.append("")
    return lines


def _compilation_heading(title, functions):
    """(first lines of a compilation report, the functions that have a compilation status)."""
    lines = ["=" * 100, title, "=" * 100, ""]
    funcs_with_status = [f for f in functions if f.get('compilation_status')]
    if funcs_with_status:
        return lines + _compilation_totals(funcs_with_status), funcs_with_status
    return lines + ["No compilation status data available.",
                    "Run export with compilation verification enabled to generate this data."], []


def _compilation_against_suspects(funcs_with_status):
    """Whether functions that fail to compile are the ones with suspect patterns."""
    lines = []
    lines.append("=" * 100)
    lines.append("COMPILATION VS SUSPECT PATTERNS")
    lines.append("=" * 100)
    lines.append("")

    # Calculate average suspects for successful vs failed compilations
    successful_suspects = [f.get('complexity', {}).get('suspect_count', 0)
                          for f in funcs_with_status
                          if f['compilation_status'].get('success')]
    failed_suspects = [f.get('complexity', {}).get('suspect_count', 0)
                       for f in funcs_with_status
                       if not f['compilation_status'].get('success')]

    if successful_suspects:
        avg_successful = sum(successful_suspects) / len(successful_suspects)
        lines.append("Average suspects in successfully compiled functions: %.2f" % avg_successful)
    if failed_suspects:
        avg_failed = sum(failed_suspects) / len(failed_suspects)
        lines.append("Average suspects in failed compilations: %.2f" % avg_failed)

    # Count functions that compile but have suspects (may still have issues)
    compiles_with_suspects = sum(1 for f in funcs_with_status
                                  if f['compilation_status'].get('success')
                                  and f.get('complexity', {}).get('suspect_count', 0) > 0)
    lines.append("")
    lines.append("Functions that compile but have suspect patterns: %d" % compiles_with_suspects)
    lines.append("(These may have runtime issues even though syntax is valid)")
    return lines


def generate_compilation_summary_report(functions, output_path):
    """Generate report on function compilation status.

    Args:
        functions: List of function data dicts (with compilation_status)
        output_path: Directory to write report
    """
    lines, funcs_with_status = _compilation_heading("FUNCTION COMPILATION SUMMARY", functions)

    lines += _category_sections(funcs_with_status, 30)

    # Correlation with suspect patterns
    if funcs_with_status:
        lines += _compilation_against_suspects(funcs_with_status)

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "compilation_summary.txt"), report_text,
                  "compilation summary report")

    return report_text


def generate_compilation_detailed_report(functions, output_path):
    """Generate detailed report with all compilation errors, untruncated.

    Args:
        functions: List of function data dicts (with compilation_status)
        output_path: Directory to write report
    """
    lines, funcs_with_status = _compilation_heading("FUNCTION COMPILATION DETAILED ERRORS", functions)

    lines += _category_sections(funcs_with_status)

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "compilation_detailed.txt"), report_text,
                  "compilation detailed report")

    return report_text


def generate_compilation_by_function_report(functions, output_path):
    """Generate compilation report grouped by function, showing all errors per function.

    Args:
        functions: List of function data dicts (with compilation_status)
        output_path: Directory to write report
    """
    lines, funcs_with_status = _compilation_heading("FUNCTION COMPILATION ERRORS (GROUPED BY FUNCTION)", functions)

    # Collect failed functions with all their errors
    failed_funcs = []
    for func in funcs_with_status:
        status = func.get('compilation_status', {})
        if not status.get('success'):
            func_name = func.get('function', {}).get('name', 'unknown')
            errors = status.get('errors', [])
            if errors:
                failed_funcs.append({
                    'name': func_name,
                    'errors': errors,
                })

    # Sort by function name
    failed_funcs.sort(key=lambda f: f['name'])

    for func_entry in failed_funcs:
        lines.append("=" * 100)
        lines.append("%s (%d error%s)" % (
            func_entry['name'],
            len(func_entry['errors']),
            's' if len(func_entry['errors']) != 1 else '',
        ))
        lines.append("=" * 100)
        for error in sorted(func_entry['errors'], key=lambda e: e.get('line', 0)):
            category = error.get('category', 'other')
            line = error.get('line', 0)
            message = error.get('message', '')
            lines.append("  Line %d [%s]: %s" % (line, category, message))
        lines.append("")

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "compilation_by_function.txt"), report_text,
                  "compilation by-function report")

    return report_text


def generate_suspect_by_function_report(functions, output_path):
    """Generate suspect report grouped by function, showing all suspects per function.

    Modeled after generate_compilation_by_function_report so we can knock out
    whole functions from the suspect chain at once.

    Args:
        functions: List of function data dicts (with suspects)
        output_path: Directory to write report
    """
    # Exclude CRT and entry functions — out of scope for RE work.
    functions = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]

    lines = []
    lines.append("=" * 100)
    lines.append("FUNCTION SUSPECTS (GROUPED BY FUNCTION)")
    lines.append("=" * 100)
    lines.append("")

    total = len(functions)
    funcs_with_suspects = []
    for func in functions:
        suspects = func.get('suspects', [])
        if suspects:
            func_name = func.get('function', {}).get('name', 'unknown')
            vfile = func.get('_virtual_file', '')
            funcs_with_suspects.append({
                'name': func_name,
                'vfile': vfile,
                'suspects': suspects,
            })

    clean = total - len(funcs_with_suspects)
    clean_rate = (clean * 100.0 / total) if total > 0 else 0
    total_suspects = sum(len(f['suspects']) for f in funcs_with_suspects)

    lines.append("SUMMARY")
    lines.append("-" * 50)
    lines.append("Total functions analyzed: %d" % total)
    lines.append("Clean: %d (%.1f%%)" % (clean, clean_rate))
    lines.append("With suspects: %d" % len(funcs_with_suspects))
    lines.append("Total suspects: %d" % total_suspects)
    lines.append("")

    funcs_with_suspects.sort(key=lambda f: f['name'])

    for func_entry in funcs_with_suspects:
        suspects = func_entry['suspects']
        lines.append("=" * 100)
        lines.append("%s (%d suspect%s)" % (
            func_entry['name'],
            len(suspects),
            's' if len(suspects) != 1 else '',
        ))
        if func_entry['vfile']:
            lines.append("  File: %s" % func_entry['vfile'])
        lines.append("=" * 100)
        for suspect in sorted(suspects, key=lambda s: s.get('line', 0)):
            stype = suspect.get('type', 'unknown')
            line = suspect.get('line', 0)
            text = suspect.get('text', '').strip()
            lines.append("  Line %d [%s]: %s" % (line, stype, text))
        lines.append("")

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "suspect_by_function.txt"), report_text,
                  "suspect by-function report")

    return report_text


def generate_csv_data(functions, files, output_path):
    """Generate CSV files for further analysis or graphing."""

    # Virtual files CSV
    out = io.StringIO()
    writer = csv.writer(out)
    writer.writerow(['virtual_file', 'total_functions', 'clean_functions', 'remaining',
                     'clean_percent', 'total_lines', 'total_suspects'])
    for vfile, data in sorted(files.items()):
        writer.writerow([
            vfile, data['total_count'], data['clean_count'], data['remaining'],
            "%.1f" % data['clean_percent'], data['total_lines'], data['suspect_count']
        ])
    write_report(os.path.join(output_path, "virtual_files.csv"), out.getvalue(),
                  "virtual files CSV", newline='')

    # Functions CSV
    out = io.StringIO()
    writer = csv.writer(out)
    writer.writerow(['name', 'address', 'virtual_file', 'lines', 'suspect_count',
                     'suspect_types', 'complexity_score'])
    for func in functions:
        func_info = func.get('function', {})
        complexity = func.get('complexity', {})
        writer.writerow([
            func_info.get('name', ''),
            func_info.get('address', ''),
            func.get('_virtual_file', ''),
            complexity.get('pseudocode_lines', 0),
            complexity.get('suspect_count', 0),
            '|'.join(complexity.get('suspect_types', [])),
            complexity.get('complexity_score', 0)
        ])
    write_report(os.path.join(output_path, "functions.csv"), out.getvalue(),
                  "functions CSV", newline='')


def generate_summary_report(functions, files, output_path):
    """Generate the main analysis summary report."""
    # Filter out CRT and entry functions/files from report stats
    functions = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]
    files = {k: v for k, v in files.items() if not is_crt_or_entry(k)}

    # Calculate statistics
    total_functions = len(functions)
    if total_functions == 0:
        log_info("No function data found for report")
        return

    suspect_type_counts = defaultdict(int)
    total_suspects = 0

    for func in functions:
        for suspect in func.get('suspects', []):
            suspect_type_counts[suspect.get('type', 'unknown')] += 1
            total_suspects += 1

    clean_funcs = [f for f in functions if _is_effectively_clean(f)]
    clean_count = len(clean_funcs)
    line_counts = [f.get('complexity', {}).get('pseudocode_lines', 0) for f in functions]
    avg_lines = sum(line_counts) / len(line_counts) if line_counts else 0
    max_lines = max(line_counts) if line_counts else 0
    min_lines = min(line_counts) if line_counts else 0
    scores = [f.get('complexity', {}).get('complexity_score', 0) for f in functions]
    avg_score = sum(scores) / len(scores) if scores else 0

    # Virtual file stats
    files_100 = sum(1 for f in files.values() if f['clean_percent'] == 100)
    files_90_plus = sum(1 for f in files.values() if f['clean_percent'] >= 90)

    # Generate text report
    report_lines = []
    report_lines.append("=" * 80)
    report_lines.append("NOCTURNE DECOMPILATION ANALYSIS REPORT")
    report_lines.append("=" * 80)
    report_lines.append("")
    report_lines.append("(CRT and entry functions excluded)")
    report_lines.append("")
    report_lines.append("SUMMARY")
    report_lines.append("-" * 40)
    report_lines.append("Total functions: %d" % total_functions)
    report_lines.append("Clean functions: %d (%.1f%%)" % (
        clean_count, (clean_count * 100.0 / total_functions) if total_functions > 0 else 0))
    report_lines.append("Functions with suspects: %d (%.1f%%)" % (
        total_functions - clean_count,
        ((total_functions - clean_count) * 100.0 / total_functions) if total_functions > 0 else 0))
    report_lines.append("")
    report_lines.append("Total suspect patterns: %d" % total_suspects)
    report_lines.append("Average suspects per function: %.2f" % (total_suspects / total_functions if total_functions > 0 else 0))
    report_lines.append("")
    report_lines.append("Virtual files: %d total, %d at 100%%, %d at 90%%+" % (len(files), files_100, files_90_plus))
    report_lines.append("")
    report_lines.append("Pseudocode lines:")
    report_lines.append("  Min: %d, Max: %d, Average: %.1f" % (min_lines, max_lines, avg_lines))
    report_lines.append("")
    report_lines.append("Average complexity score: %.1f" % avg_score)
    report_lines.append("")

    # Compilation statistics (if available)
    funcs_with_compile = [f for f in functions if f.get('compilation_status')]
    if funcs_with_compile:
        compile_success = sum(1 for f in funcs_with_compile
                              if f['compilation_status'].get('success', False))
        compile_total = len(funcs_with_compile)
        compile_failed = compile_total - compile_success
        compile_rate = (compile_success * 100.0 / compile_total) if compile_total > 0 else 0

        report_lines.append("COMPILATION STATUS")
        report_lines.append("-" * 40)
        report_lines.append("Functions compiled: %d" % compile_total)
        report_lines.append("Successful: %d (%.1f%%)" % (compile_success, compile_rate))
        report_lines.append("Failed: %d" % compile_failed)
        report_lines.append("")

    report_lines.append("SUSPECT PATTERN BREAKDOWN")
    report_lines.append("-" * 40)
    for stype, count in sorted(suspect_type_counts.items(), key=lambda x: -x[1]):
        report_lines.append("  %-25s %d" % (stype, count))
    report_lines.append("")

    # Sort clean functions by line count
    report_lines.append("EASIEST FUNCTIONS (Clean, Sorted by Size)")
    report_lines.append("-" * 40)
    clean_funcs.sort(key=lambda x: x.get('complexity', {}).get('pseudocode_lines', 0))
    for func in clean_funcs[:50]:
        func_info = func.get('function', {})
        complexity = func.get('complexity', {})
        report_lines.append("  %s: %s (%d lines)" % (
            func_info.get('address', '?'),
            func_info.get('name', 'unknown'),
            complexity.get('pseudocode_lines', 0)))
    if len(clean_funcs) > 50:
        report_lines.append("  ... and %d more" % (len(clean_funcs) - 50))
    report_lines.append("")

    # Get top 30 by complexity score (reversed)
    report_lines.append("MOST COMPLEX FUNCTIONS (Highest Complexity Score)")
    report_lines.append("-" * 40)
    complex_funcs = sorted(functions, key=lambda x: x.get('complexity', {}).get('complexity_score', 0), reverse=True)
    for func in complex_funcs[:30]:
        func_info = func.get('function', {})
        complexity = func.get('complexity', {})
        report_lines.append("  %s: %s (score: %d, suspects: %d, lines: %d)" % (
            func_info.get('address', '?'),
            func_info.get('name', 'unknown'),
            complexity.get('complexity_score', 0),
            complexity.get('suspect_count', 0),
            complexity.get('pseudocode_lines', 0)))
    report_lines.append("")

    # Group functions by their primary suspect type
    report_lines.append("FUNCTIONS BY SUSPECT TYPE")
    report_lines.append("-" * 40)
    for stype in sorted(suspect_type_counts.keys(), key=lambda x: -suspect_type_counts[x]):
        funcs_with_type = [f for f in functions
                          if stype in f.get('complexity', {}).get('suspect_types', [])]
        report_lines.append("")
        report_lines.append("  %s (%d functions):" % (stype, len(funcs_with_type)))
        for func in funcs_with_type[:10]:
            func_info = func.get('function', {})
            report_lines.append("    %s: %s" % (func_info.get('address', '?'), func_info.get('name', 'unknown')))
        if len(funcs_with_type) > 10:
            report_lines.append("    ... and %d more" % (len(funcs_with_type) - 10))

    write_report(os.path.join(output_path, "analysis_report.txt"), "\n".join(report_lines),
                  "analysis report")

    # Generate file lists
    # Find the git repo root
    repo_root = output_path
    while repo_root and repo_root != '/':
        if os.path.exists(os.path.join(repo_root, '.git')):
            break
        repo_root = os.path.dirname(repo_root)
    if not repo_root or repo_root == '/':
        repo_root = output_path

    def make_relative(abs_path):
        if abs_path and abs_path.startswith(repo_root):
            return os.path.relpath(abs_path, repo_root)
        return abs_path

    # List of clean function .cpp paths (sorted by name for consistency)
    clean_funcs_sorted = sorted(clean_funcs, key=lambda x: x.get('function', {}).get('name', ''))
    write_report(os.path.join(output_path, "zero_suspect_functions.txt"),
                  ''.join(make_relative(func.get('_cpp_path', '')) + '\n' for func in clean_funcs_sorted),
                  "zero-suspect function list")

    # List of all functions sorted by complexity (easiest first)
    functions_sorted = sorted(functions, key=lambda x: x.get('complexity', {}).get('complexity_score', 0))
    write_report(os.path.join(output_path, "functions_by_complexity.txt"),
                  ''.join(make_relative(func.get('_cpp_path', '')) + '\n' for func in functions_sorted),
                  "functions-by-complexity list")


def generate_pass_by_value_report(functions, output_path):
    """Generate report on pass-by-value struct arguments detected from assembly.

    Detects the pattern where structs are bulk-copied onto the stack
    (via REP MOVSD with MOV EDI,ESP) before a CALL, indicating pass-by-value.
    Report is grouped by callee function.

    Args:
        functions: List of function data dicts (with _asm_path)
        output_path: Directory to write report
    """
    all_call_sites = []
    total_movsd = 0
    pbv_count = 0

    for func in functions:
        asm_path = func.get('_asm_path', '')
        if not asm_path or not os.path.exists(asm_path):
            continue
        sites, file_movsd, file_pbv = analyze_single_file(asm_path)
        all_call_sites.extend(sites)
        total_movsd += file_movsd
        pbv_count += file_pbv

    report_text = format_report(all_call_sites, total_movsd, pbv_count)

    write_report(os.path.join(output_path, "pass_by_value_report.txt"), report_text,
                  "pass-by-value report")

    return report_text


# =============================================================================
# Wrong global symbol resolution report
# =============================================================================


def _extract_json_globals(json_path):
    """Extract global symbol names from function JSON metadata.

    Uses the 'globals' list from Ghidra's reference analysis, which is the
    most complete source (not truncated like .asm headers, not limited to
    3 comments per line like .asm EOL annotations).

    Returns:
        Set of global base names found in the JSON
    """
    globals_found = set()
    if not os.path.isfile(json_path):
        return globals_found

    with open(json_path, encoding="utf-8") as f:
        data = json.load(f)
    for g in data.get('globals', []):
        name = g.get('name', '')
        if name:
            base = name.split('.')[0].split('[')[0]
            globals_found.add(base)

    return globals_found


def _extract_cpp_globals(cpp_path):
    """Extract global variable names referenced in .cpp pseudocode.

    Looks for identifiers matching common global naming patterns:
    g_*, DAT_*, INT_*, FLOAT_*, DOUBLE_*, UINT_*, BYTE_*, SHORT_*, LONG_*

    Returns:
        Dict mapping global_name -> list of line numbers where used
    """
    globals_found = {}
    if not os.path.isfile(cpp_path):
        return globals_found

    # Match global name patterns used in this codebase
    # Captures: g_Foo, DAT_addr, INT_addr, FLOAT_addr, DOUBLE_addr, etc.
    global_re = re.compile(
        r'\b(g_[A-Za-z_][A-Za-z0-9_.]*'
        r'|DAT_[0-9a-fA-F]+'
        r'|INT_[0-9a-fA-F]+'
        r'|UINT_[0-9a-fA-F]+'
        r'|FLOAT_[0-9a-fA-F]+'
        r'|DOUBLE_[0-9a-fA-F]+'
        r'|BYTE_[0-9a-fA-F]+'
        r'|SHORT_[0-9a-fA-F]+'
        r'|LONG_[0-9a-fA-F]+'
        r')\b'
    )

    with open(cpp_path, encoding="utf-8") as f:
        for line_no, line in enumerate(f, 1):
            # Skip header comments
            if line.startswith('//') or line.startswith('#'):
                continue
            for m in global_re.finditer(line):
                name = m.group(1)
                # Strip field access suffixes for base name (g_Foo.bar -> g_Foo)
                base_name = name.split('.')[0]
                if base_name not in globals_found:
                    globals_found[base_name] = []
                globals_found[base_name].append(line_no)

    return globals_found


def generate_wrong_global_report(pseudocode_src_dir, output_path):
    """Detect potential wrong global symbol resolution from Watcom 1-based indexing.

    For each function, compares global variable names in the .cpp against
    those annotated in the .asm. Globals that appear in .cpp but not in .asm
    may indicate the decompiler resolved a memory access to the wrong
    overlapping global due to Watcom's 1-based array indexing shifting the
    base address.

    The .asm annotations are reliable (Ghidra labels based on exact address),
    while the decompiler may pick a different overlapping global.

    Args:
        pseudocode_src_dir: Directory containing pseudocode src/ tree
        output_path: Directory to write the report
    """
    lines = []
    lines.append("=" * 100)
    lines.append("WRONG GLOBAL SYMBOL RESOLUTION REPORT")
    lines.append("=" * 100)
    lines.append("")
    lines.append("Detects potential Watcom 1-based indexing bugs where the decompiler resolves")
    lines.append("a memory access to the wrong overlapping global. Globals that appear in the")
    lines.append(".cpp pseudocode but NOT in the function's JSON reference list are flagged as")
    lines.append("suspicious, since the reference list uses exact address resolution.")
    lines.append("")

    # Find all function directories by looking for .json files
    json_files = sorted(glob.glob(
        os.path.join(pseudocode_src_dir, '**', '*.json'), recursive=True
    ))

    all_issues = []
    functions_checked = 0
    functions_with_issues = 0

    for json_path in json_files:
        base_path = json_path[:-5]  # Remove .json

        # Find the cpp file (prefer .keep.cpp)
        cpp_path = None
        for ext in ('.keep.cpp', '.keep.c', '.cpp', '.c'):
            candidate = base_path + ext
            if os.path.isfile(candidate):
                cpp_path = candidate
                break
        if not cpp_path:
            continue

        # Skip .mmx and .byval variants
        if '.mmx.' in cpp_path or '.byval.' in cpp_path:
            continue

        functions_checked += 1

        # Extract globals from both sources
        json_globals = _extract_json_globals(json_path)
        cpp_globals = _extract_cpp_globals(cpp_path)

        if not cpp_globals:
            continue

        # Find globals in .cpp that are NOT in the JSON reference list
        # These are potential wrong resolutions
        suspicious = {}
        for global_name, line_nos in cpp_globals.items():
            # Constants/doubles are resolved by value, not address. (String
            # literals, s_*, never match the global pattern at all.)
            if global_name not in json_globals and not global_name.startswith(('FLOAT_', 'DOUBLE_')):
                suspicious[global_name] = line_nos

        if suspicious:
            functions_with_issues += 1
            rel_path = os.path.relpath(cpp_path, pseudocode_src_dir)
            vfile = os.path.dirname(rel_path)

            # Load function name from JSON
            func_name = os.path.basename(base_path)
            with open(json_path, encoding="utf-8") as f:
                data = json.load(f)
            func_name = data.get('function', {}).get('name', func_name)

            all_issues.append({
                'func_name': func_name,
                'vfile': vfile,
                'cpp_path': cpp_path,
                'ref_globals': json_globals,
                'suspicious': suspicious,
                'is_keep': '.keep.' in cpp_path,
            })

    # Summary
    lines.append("-" * 100)
    lines.append("SUMMARY")
    lines.append("-" * 100)
    lines.append("")
    lines.append("  Functions checked: %d" % functions_checked)
    lines.append("  Functions with suspicious globals: %d" % functions_with_issues)
    total_suspicious = sum(len(i['suspicious']) for i in all_issues)
    lines.append("  Total suspicious global references: %d" % total_suspicious)
    lines.append("")

    if not all_issues:
        lines.append("  No suspicious global resolutions detected.")
        lines.append("")
    else:
        # Count by global name to find systematic issues
        global_counts = defaultdict(int)
        for issue in all_issues:
            for g in issue['suspicious']:
                global_counts[g] += 1

        lines.append("  Most commonly misresolved globals:")
        for g_name, count in sorted(global_counts.items(), key=lambda x: -x[1])[:20]:
            lines.append("    %-50s %d functions" % (g_name, count))
        lines.append("")

        # Separate .keep and raw findings
        keep_issues = [i for i in all_issues if i['is_keep']]
        raw_issues = [i for i in all_issues if not i['is_keep']]

        if keep_issues:
            lines.append("  .keep files with issues: %d (these need manual review)" % len(keep_issues))
        if raw_issues:
            lines.append("  Raw .cpp files with issues: %d" % len(raw_issues))
        lines.append("")

        # Detailed findings
        lines.append("=" * 100)
        lines.append("DETAILED FINDINGS")
        lines.append("=" * 100)
        lines.append("")

        # Sort: .keep files first (higher priority), then by number of suspicious globals
        all_issues.sort(key=lambda i: (not i['is_keep'], -len(i['suspicious']), i['func_name']))

        for issue in all_issues:
            variant_tag = "[.keep]" if issue['is_keep'] else "[.cpp]"
            lines.append("-" * 100)
            lines.append("%s  %s  (%d suspicious globals)" % (
                issue['func_name'], variant_tag, len(issue['suspicious'])))
            lines.append("  File: %s" % issue['vfile'])
            lines.append("")

            for g_name, line_nos in sorted(issue['suspicious'].items()):
                lines_str = ', '.join(str(ln) for ln in line_nos[:5])
                if len(line_nos) > 5:
                    lines_str += ', ...'
                lines.append("  %s" % g_name)
                lines.append("    Used at lines: %s" % lines_str)
                lines.append("    NOT found in function reference list")
                lines.append("")

    write_report(os.path.join(output_path, "wrong_global_resolution.txt"), '\n'.join(lines),
                  "wrong global resolution report")


def generate_double_usage_report(functions, output_path):
    """Generate report on functions that return double or take double parameters.

    These functions use the Watcom EAX:EDX convention for 64-bit values,
    which can cause decompiler artifacts (SUB84/CONCAT44/._0_4_/._4_4_ splits).
    This report helps identify functions that may need _SPLIT_DOUBLE typing
    or custom storage fixes.

    Args:
        functions: List of function data dicts from load_function_data()
        output_path: Base directory for output files
    """
    lines = []
    lines.append("=" * 100)
    lines.append("DOUBLE USAGE ANALYSIS")
    lines.append("=" * 100)
    lines.append("")
    lines.append("Functions that return double or take double parameters (excluding CRT/entry).")
    lines.append("These use the Watcom EAX:EDX convention for 64-bit values, which can cause")
    lines.append("decompiler artifacts (SUB84/CONCAT44/._0_4_/._4_4_ splits).")
    lines.append("")

    returns_double = []
    takes_double = []

    for func in functions:
        vfile = func.get('_virtual_file', '')
        if is_crt_or_entry(vfile):
            continue

        func_info = func.get('function', {})
        signature = func_info.get('signature', '')
        name = func_info.get('name', 'unknown')
        address = func_info.get('address', '?')

        # Check return type - signature starts with "double __cdecl ..." or similar
        returns_dbl = False
        sig_stripped = signature.strip()
        if sig_stripped.startswith('double '):
            returns_dbl = True

        # Check parameters for double types from stack_frame
        has_double_param = False
        double_params = []
        stack_frame = func.get('stack_frame', {})
        for var in stack_frame.get('variables', []):
            if var.get('is_param') and var.get('type') in ('double', 'long double'):
                has_double_param = True
                double_params.append(var.get('name', '?'))

        # Also check signature string for double params (catches cases
        # where stack_frame might not list them properly). A double * is a
        # pointer, passed in one stack slot like any other.
        paren_idx = signature.find('(')
        if paren_idx >= 0:
            param_str = signature[paren_idx:]
            if re.search(r'\bdouble\b(?!\s*\*)', param_str):
                has_double_param = True

        # Count suspects related to double splitting
        double_suspects = 0
        for suspect in func.get('suspects', []):
            stype = suspect.get('type', '')
            match = suspect.get('match', '')
            if stype in ('sub84_truncation', 'decompiler_intrinsic') and \
               any(x in match for x in ('SUB84', 'CONCAT44', 'CONCAT48', '._0_4_', '._4_4_')):
                double_suspects += 1

        if returns_dbl:
            returns_double.append({
                'name': name,
                'address': address,
                'vfile': vfile,
                'signature': signature,
                'double_suspects': double_suspects,
            })

        if has_double_param:
            takes_double.append({
                'name': name,
                'address': address,
                'vfile': vfile,
                'signature': signature,
                'double_params': double_params,
                'double_suspects': double_suspects,
            })

    # Summary
    lines.append("SUMMARY")
    lines.append("-" * 50)
    lines.append("Functions returning double:         %d" % len(returns_double))
    lines.append("Functions with double parameter(s): %d" % len(takes_double))
    lines.append("")

    # Functions returning double
    lines.append("=" * 100)
    lines.append("FUNCTIONS RETURNING DOUBLE (%d)" % len(returns_double))
    lines.append("=" * 100)
    lines.append("")

    if returns_double:
        # Sort by suspect count descending (most problematic first)
        returns_double.sort(key=lambda x: (-x['double_suspects'], x['name']))
        for entry in returns_double:
            suspects_tag = " [%d double-related suspects]" % entry['double_suspects'] \
                if entry['double_suspects'] > 0 else ""
            lines.append("  %s" % entry['name'])
            lines.append("    Address: %s  File: %s%s" % (
                entry['address'], entry['vfile'], suspects_tag))
    else:
        lines.append("  (none)")
    lines.append("")

    # Functions taking double parameters
    lines.append("=" * 100)
    lines.append("FUNCTIONS WITH DOUBLE PARAMETER(S) (%d)" % len(takes_double))
    lines.append("=" * 100)
    lines.append("")

    if takes_double:
        takes_double.sort(key=lambda x: (-x['double_suspects'], x['name']))
        for entry in takes_double:
            params_str = ", ".join(entry['double_params']) if entry['double_params'] else "(from signature)"
            suspects_tag = " [%d double-related suspects]" % entry['double_suspects'] \
                if entry['double_suspects'] > 0 else ""
            lines.append("  %s" % entry['name'])
            lines.append("    Address: %s  File: %s%s" % (
                entry['address'], entry['vfile'], suspects_tag))
            lines.append("    Double params: %s" % params_str)
    else:
        lines.append("  (none)")
    lines.append("")

    report_text = "\n".join(lines)

    write_report(os.path.join(output_path, "double_usage_analysis.txt"), report_text,
                  "double usage analysis",
                  " (%d return, %d param)" % (len(returns_double), len(takes_double)))

    return report_text


def _cave_lines(cave):
    """One cave: its state, what was removed to make it and what is allocated in it."""
    lines = []
    name = cave.get('name', '?')
    start = cave.get('start', '?')
    total = cave.get('total_size', 0)
    free_off = cave.get('free_offset', 0)
    free_bytes = total - free_off
    allocs = cave.get('allocations', [])
    removed = cave.get('removed_functions', [])

    status = "FREE" if free_off == 0 else (
        "FULL" if free_bytes == 0 else "%d/%d used" % (free_off, total))

    lines.append("")
    lines.append("  %-30s  %s  %5d bytes  [%s]" % (
        name, start, total, status))

    for func_name in removed:
        lines.append("    removed: %s" % func_name)

    if allocs:
        lines.append("    Allocations:")
        for alloc in allocs:
            alloc_name = alloc.get('name', '?')
            alloc_offset = alloc.get('offset', 0)
            alloc_size = alloc.get('size', 0)
            used_by = alloc.get('used_by', [])
            desc = alloc.get('description', '')
            lines.append("      +0x%04x  %3d bytes  %-25s  %s" % (
                alloc_offset, alloc_size, alloc_name,
                ', '.join(used_by) if used_by else ''))
            if desc:
                lines.append("               %s" % desc)

        lines.append("    Free space: %d bytes (offset 0x%04x - 0x%04x)" % (
            free_bytes, free_off, total))
    else:
        lines.append("    (entirely free — no allocations)")
    return lines


def generate_code_cave_report(annotations_dir, output_path):
    """Generate code cave analysis report from code_caves.json.

    Args:
        annotations_dir: Path to annotations/nocedit.exe directory
        output_path: Directory to write the report
    """
    if not annotations_dir:
        log_info("Skipping code cave report: annotations dir not found")
        return

    caves_path = os.path.join(annotations_dir, 'code_caves.json')
    if not os.path.isfile(caves_path):
        log_info("Skipping code cave report: %s not found" % caves_path)
        return

    with open(caves_path, encoding="utf-8") as f:
        data = json.load(f)

    caves = data.get('caves', [])
    if not caves:
        log_info("No code caves found in code_caves.json")
        return

    total_size = sum(c.get('total_size', 0) for c in caves)
    total_free = sum(
        c.get('total_size', 0) - c.get('free_offset', 0) for c in caves)
    total_allocs = sum(len(c.get('allocations', [])) for c in caves)

    lines = []
    lines.append("=" * 100)
    lines.append("CODE CAVE ANALYSIS")
    lines.append("=" * 100)
    lines.append("")
    lines.append("Caves are created by zeroing out dead functions using the")
    lines.append("CreateCodeCave Ghidra script (Shift+Z). Patching scripts")
    lines.append("allocate space within caves for injected code (thunks, helpers).")
    lines.append("")
    lines.append("Total caves:        %d" % len(caves))
    lines.append("Total bytes:        %s" % fmt_num(total_size))
    lines.append("Total free:         %s" % fmt_num(total_free))
    lines.append("Total allocations:  %d" % total_allocs)
    lines.append("")

    lines.append("-" * 100)
    lines.append("CAVES")
    lines.append("-" * 100)
    for cave in sorted(caves, key=lambda c: c.get('start', '')):
        lines += _cave_lines(cave)

    lines.append("")

    write_report(os.path.join(output_path, 'code_cave_analysis.txt'), '\n'.join(lines) + '\n',
                  "code cave report", " (%d caves)" % len(caves))


def generate_analysis_report(pseudocode_src_dir, output_path):
    """Generate all analysis reports from exported function JSON files.

    Args:
        pseudocode_src_dir: Directory containing the .json files
        output_path: Base directory for output files
    """
    log_info("Loading function data from %s" % pseudocode_src_dir)
    functions = load_function_data(pseudocode_src_dir)
    log_info("Loaded %d functions for analysis" % len(functions))

    if not functions:
        log_info("No function data found for report generation")
        return

    # Analyze by virtual file
    log_info("Analyzing by virtual file...")
    files = analyze_by_virtual_file(functions)
    log_info("Found %d virtual files" % len(files))

    # Generate all reports
    log_info("Generating analysis reports...")
    generate_summary_report(functions, files, output_path)
    generate_virtual_file_report(files, output_path)
    generate_function_breakdown(functions, output_path)
    generate_suspect_type_analysis(functions, output_path)
    generate_easy_wins_list(functions, files, output_path)
    generate_stack_pattern_report(functions, output_path)
    generate_param_mismatch_report(functions, output_path)
    generate_compilation_summary_report(functions, output_path)
    generate_compilation_detailed_report(functions, output_path)
    generate_compilation_by_function_report(functions, output_path)
    generate_suspect_by_function_report(functions, output_path)
    generate_pass_by_value_report(functions, output_path)
    generate_annotation_quality_report(functions, output_path)
    generate_wrong_global_report(pseudocode_src_dir, output_path)
    generate_vtable_union_mismatch_report(pseudocode_src_dir, output_path)
    generate_double_usage_report(functions, output_path)
    generate_static_analysis_summary_report(functions, output_path)
    generate_static_analysis_detailed_report(functions, output_path)
    generate_static_analysis_by_function_report(functions, output_path)
    generate_csv_data(functions, files, output_path)

    # Generate struct quality report
    log_info("Generating struct quality report...")
    # Derive data_types.json path from pseudocode src dir
    # pseudocode_src_dir is like .../pseudocode/src/core/... but we walk it,
    # so the base is the annotations/nocedit.exe dir
    annotations_base = pseudocode_base(pseudocode_src_dir)
    exe_dir = None
    if annotations_base:
        exe_dir = os.path.dirname(annotations_base)
        data_types_path = os.path.join(exe_dir, 'data_types', 'data_types.json')
        if os.path.isfile(data_types_path):
            generate_struct_report(data_types_path, pseudocode_src_dir, output_path)
        else:
            log_info("Skipping struct report: %s not found" % data_types_path)
    else:
        log_info("Skipping struct report: could not locate pseudocode base dir")

    # Generate code cave report
    log_info("Generating code cave report...")
    generate_code_cave_report(exe_dir, output_path)

    # Generate MOVSD analysis
    log_info("Generating MOVSD analysis...")
    generate_movsd_report(pseudocode_src_dir, output_path)

    # Generate SVG graphs for README
    log_info("Generating SVG graphs...")
    generate_graphs(functions, files, output_path)

    # Print quick summary (excluding CRT/entry)
    non_crt_functions = [f for f in functions if not is_crt_or_entry(f.get('_virtual_file', ''))]
    non_crt_files = {k: v for k, v in files.items() if not is_crt_or_entry(k)}
    total_funcs = len(non_crt_functions)
    clean_funcs = sum(1 for f in non_crt_functions if _is_effectively_clean(f))
    files_100 = sum(1 for f in non_crt_files.values() if f['clean_percent'] == 100)
    files_90 = sum(1 for f in non_crt_files.values() if f['clean_percent'] >= 90)
    log_info("")
    log_info("Analysis Summary (excluding CRT/entry):")
    log_info("  Total functions: %d" % total_funcs)
    log_info("  Clean functions: %d (%.1f%%)" % (clean_funcs, clean_funcs*100.0/total_funcs if total_funcs else 0))
    log_info("  Files at 100%%: %d" % files_100)
    log_info("  Files at 90%%+: %d" % files_90)


# =============================================================================
# Static Analysis Reports
# =============================================================================

_TOOL_DISPLAY_NAMES = {
    'clang_analyzer': 'Clang Static Analyzer',
    'cppcheck': 'Cppcheck',
    'clang_tidy': 'Clang-Tidy',
}

# All possible tool keys in static_analysis JSON (base_mode combinations)
_TOOL_BASES = ['clang_analyzer', 'cppcheck', 'clang_tidy']
_TOOL_MODES = ['quick', 'deep']


def _get_all_tool_keys(sa_dict):
    """Get all tool keys present in a static_analysis dict.

    Handles both old-style bare keys (clang_analyzer) and new mode-suffixed
    keys (clang_analyzer_quick, cppcheck_deep).
    """
    keys = []
    for key in sa_dict:
        if key in ('analyzed_file', 'file_variant'):
            continue
        keys.append(key)
    return keys


def _get_tool_base(tool_key):
    """Get the base tool name from a possibly mode-suffixed key.

    e.g. 'clang_analyzer_quick' -> 'clang_analyzer'
         'cppcheck' -> 'cppcheck'
    """
    for base in _TOOL_BASES:
        if tool_key == base or tool_key.startswith(base + '_'):
            return base
    return tool_key


def _get_tool_display_name(tool_key):
    """Get display name for a tool key, including mode suffix if present."""
    base = _get_tool_base(tool_key)
    display = _TOOL_DISPLAY_NAMES.get(base, base)
    for mode in _TOOL_MODES:
        if tool_key.endswith('_' + mode):
            display += ' (%s)' % mode
            break
    return display


def _get_tool_check_id(tool_name, diag):
    """Extract the check/category identifier from a diagnostic entry."""
    base = _get_tool_base(tool_name)
    if base == 'clang_analyzer':
        return diag.get('checker', 'unknown')
    if base == 'cppcheck':
        return diag.get('check_id', 'unknown')
    if base == 'clang_tidy':
        return diag.get('check_name', 'unknown')
    return 'unknown'


def _static_analysis_stats(functions):
    """({tool: its counts}, how many functions have analysis data, how many several tools flagged)."""
    tool_stats = {}
    funcs_with_analysis = 0
    multi_tool_flagged = 0
    for func in functions:
        sa = func.get('static_analysis')
        if not sa:
            continue
        funcs_with_analysis += 1
        tools = {name: sa[name] for name in _get_all_tool_keys(sa) if sa.get(name)}
        for tool_name, tool_data in tools.items():
            stats = tool_stats.setdefault(tool_name, Counter())
            stats['files_analyzed'] += 1
            stats['errors'] += bool(tool_data.get('error'))
            stats['files_with_findings'] += bool(tool_data.get('diagnostics'))
            stats['total_diags'] += len(tool_data.get('diagnostics', []))
        if sum(bool(tool_data.get('diagnostics')) for tool_data in tools.values()) > 1:
            multi_tool_flagged += 1
    return tool_stats, funcs_with_analysis, multi_tool_flagged


def _static_analysis_checks(functions):
    """{tool: {check: how often it was found}}."""
    counts = defaultdict(Counter)
    for func in functions:
        sa = func.get('static_analysis') or {}
        for tool_name in _get_all_tool_keys(sa):
            for diag in (sa.get(tool_name) or {}).get('diagnostics', []):
                counts[tool_name][_get_tool_check_id(tool_name, diag)] += 1
    return counts


def _top_findings_lines(tool_name, checks, files_analyzed):
    lines = [
        "=" * 100,
        "TOP FINDINGS - %s" % _get_tool_display_name(tool_name),
        "=" * 100,
        "",
    ]
    for check_id, count in checks.most_common(15):
        # Flag likely decompiler artifacts. A check is counted only from an
        # analyzed file, so files_analyzed is never 0 here.
        artifact_flag = '  [likely decompiler artifact]' if count * 100.0 / files_analyzed > 50 else ''
        lines.append("  %-55s %5d%s" % (check_id, count, artifact_flag))
    return [*lines, ""]


def generate_static_analysis_summary_report(functions, output_path):
    """Generate summary report of static analysis findings across all tools.

    Shows per-tool statistics, most common findings, and flags likely
    decompiler artifact patterns.
    """
    tool_stats, funcs_with_analysis, multi_tool_flagged = _static_analysis_stats(functions)
    lines = [
        "=" * 100,
        "STATIC ANALYSIS SUMMARY",
        "=" * 100,
        "",
        "Results from running static analysis tools on decompiled pseudocode.",
        "Only .cpp and .keep.cpp files are analyzed (not .mmx.cpp or .byval.cpp).",
        "",
        "-" * 100,
        "SUMMARY",
        "-" * 100,
        "",
        "  Functions with static analysis data: %d" % funcs_with_analysis,
        "  Functions flagged by multiple tools: %d" % multi_tool_flagged,
        "",
    ]
    if not tool_stats:
        lines += [
            "  No static analysis results found.",
            "  Run static analysis tools first (see static_analysis.py).",
            "",
        ]
    for tool_name, stats in sorted(tool_stats.items()):
        lines.append("  %s:" % _get_tool_display_name(tool_name))
        lines.append("    Files analyzed:      %d" % stats['files_analyzed'])
        lines.append("    Files with findings: %d" % stats['files_with_findings'])
        lines.append("    Total diagnostics:   %d" % stats['total_diags'])
        if stats['errors'] > 0:
            lines.append("    Tool errors:         %d" % stats['errors'])
        lines.append("")
    for tool_name, checks in sorted(_static_analysis_checks(functions).items()):
        lines += _top_findings_lines(tool_name, checks, tool_stats[tool_name]['files_analyzed'])

    write_report(os.path.join(output_path, "static_analysis_summary.txt"), '\n'.join(lines),
                  "static analysis summary report")


def generate_static_analysis_detailed_report(functions, output_path):
    """Generate detailed report of all static analysis diagnostics.

    Organized by tool -> check type -> function with full diagnostic messages.
    """
    lines = []
    lines.append("=" * 100)
    lines.append("STATIC ANALYSIS DETAILED REPORT")
    lines.append("=" * 100)
    lines.append("")
    lines.append("All static analysis diagnostics grouped by tool and check type.")
    lines.append("")

    has_data = False

    # Discover all tool keys across all functions
    all_tool_keys = set()
    for func in functions:
        sa = func.get('static_analysis')
        if sa:
            all_tool_keys.update(_get_all_tool_keys(sa))

    for tool_name in sorted(all_tool_keys):
        display_name = _get_tool_display_name(tool_name)

        # Collect all diagnostics for this tool grouped by check type
        by_check = defaultdict(list)  # check_id -> [(func_name, vfile, line, message)]

        for func in functions:
            sa = func.get('static_analysis')
            if not sa:
                continue
            tool_data = sa.get(tool_name)
            if not tool_data:
                continue

            func_name = func.get('function', {}).get('name', 'unknown')
            vfile = func.get('_virtual_file', 'unknown')

            for diag in tool_data.get('diagnostics', []):
                check_id = _get_tool_check_id(tool_name, diag)
                by_check[check_id].append({
                    'func_name': func_name,
                    'vfile': vfile,
                    'line': diag.get('line', 0),
                    'message': diag.get('message', ''),
                })

        if not by_check:
            continue

        has_data = True
        total_diags = sum(len(v) for v in by_check.values())

        lines.append("=" * 100)
        lines.append("%s (%d diagnostics)" % (display_name, total_diags))
        lines.append("=" * 100)
        lines.append("")

        for check_id, findings in sorted(by_check.items(), key=lambda item: -len(item[1])):
            lines.append("-" * 100)
            lines.append("%s (%d)" % (check_id, len(findings)))
            lines.append("-" * 100)
            lines.append("")

            # Sort by virtual file then function name
            findings.sort(key=lambda f: (f['vfile'], f['func_name']))

            for f in findings:
                lines.append("  %-50s line %d" % (f['func_name'][:50], f['line']))
                lines.append("    File: %s" % f['vfile'])
                lines.append("    %s" % f['message'])
                lines.append("")

    if not has_data:
        lines.append("  No static analysis results found.")
        lines.append("")

    write_report(os.path.join(output_path, "static_analysis_detailed.txt"), '\n'.join(lines),
                  "static analysis detailed report")


def generate_static_analysis_by_function_report(functions, output_path):
    """Generate static analysis report organized by function.

    Shows all diagnostics from all tools for each function, sorted by
    total diagnostic count. Useful for prioritizing which functions to review.
    """
    lines = []
    lines.append("=" * 100)
    lines.append("STATIC ANALYSIS BY FUNCTION")
    lines.append("=" * 100)
    lines.append("")
    lines.append("All static analysis findings organized by function, sorted by diagnostic count.")
    lines.append("Functions with findings from multiple tools are likely to have real issues.")
    lines.append("")

    # Collect per-function data
    func_data = []

    for func in functions:
        sa = func.get('static_analysis')
        if not sa:
            continue

        func_name = func.get('function', {}).get('name', 'unknown')
        vfile = func.get('_virtual_file', 'unknown')
        file_variant = sa.get('file_variant', 'raw')

        all_diags = []
        tools_with_findings = []

        for tool_name in _get_all_tool_keys(sa):
            tool_data = sa.get(tool_name)
            if not tool_data:
                continue

            diags = tool_data.get('diagnostics', [])
            if diags:
                tools_with_findings.append(tool_name)
                for diag in diags:
                    all_diags.append({
                        'tool': tool_name,
                        'line': diag.get('line', 0),
                        'message': diag.get('message', ''),
                        'check_id': _get_tool_check_id(tool_name, diag),
                    })

        if all_diags:
            func_data.append({
                'func_name': func_name,
                'vfile': vfile,
                'variant': file_variant,
                'total_diags': len(all_diags),
                'tools_with_findings': tools_with_findings,
                'diagnostics': all_diags,
            })

    if not func_data:
        lines.append("  No static analysis findings.")
        lines.append("")
        write_report(os.path.join(output_path, "static_analysis_by_function.txt"), '\n'.join(lines),
                      "static analysis by-function report")
        return

    # Sort by total diagnostics descending
    func_data.sort(key=lambda f: (-f['total_diags'], f['func_name']))

    # Summary
    lines.append("-" * 100)
    lines.append("SUMMARY")
    lines.append("-" * 100)
    lines.append("")
    lines.append("  Functions with findings: %d" % len(func_data))
    lines.append("  Total diagnostics: %d" % sum(f['total_diags'] for f in func_data))

    multi_tool = sum(1 for f in func_data if len(f['tools_with_findings']) > 1)
    lines.append("  Functions flagged by multiple tools: %d" % multi_tool)

    keep_count = sum(1 for f in func_data if f['variant'] == 'keep')
    raw_count = sum(1 for f in func_data if f['variant'] == 'raw')
    lines.append("  .keep.cpp files: %d, raw .cpp files: %d" % (keep_count, raw_count))
    lines.append("")

    # Detailed per-function
    lines.append("=" * 100)
    lines.append("DETAILED FINDINGS")
    lines.append("=" * 100)
    lines.append("")

    for fd in func_data:
        tools_str = ', '.join(_get_tool_display_name(t) for t in fd['tools_with_findings'])
        variant_str = '.keep' if fd['variant'] == 'keep' else '.cpp'

        lines.append("-" * 100)
        lines.append("%s  [%s] [%s]" % (fd['func_name'], variant_str, tools_str))
        lines.append("  File: %s  (%d diagnostics)" % (fd['vfile'], fd['total_diags']))
        lines.append("")

        # Sort diagnostics by line number
        fd['diagnostics'].sort(key=lambda d: d['line'])

        for diag in fd['diagnostics']:
            lines.append("  Line %4d: [%s] %s" % (diag['line'], diag['check_id'], diag['message']))

        lines.append("")

    write_report(os.path.join(output_path, "static_analysis_by_function.txt"), '\n'.join(lines),
                  "static analysis by-function report")
