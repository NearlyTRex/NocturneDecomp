# SVG charts of how far the decompilation and its compilation have come (no external dependencies)

import math
import os
from collections import Counter
from ghidra_annotations.annotations.pseudocode.report_common import (
    files_in_scope, fmt_num, in_scope, is_crt_or_entry, is_effectively_clean, percent, write_report
)


GREEN = '#4CAF50'
RED = '#F44336'
BLUE = '#2196F3'
DARK_GREEN = '#2E7D32'

PIE_COLORS = [
    GREEN, RED, BLUE,
    '#FF9800',  # Orange
    '#9C27B0',  # Purple
    '#00BCD4',  # Cyan
    '#FFEB3B',  # Yellow
    '#795548',  # Brown
    '#607D8B',  # Blue Grey
    '#E91E63',  # Pink
]

BAR_COLORS = ['#E53935', '#FB8C00', '#FDD835', '#43A047', '#1E88E5', '#5E35B1', '#D81B60', '#00ACC1']


def _svg_open(width, height, styles):
    """The lines that start a chart: its size, its text styles and a white background."""
    return ['<?xml version="1.0" encoding="UTF-8"?>',
            '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d">' % (
                width, height, width, height),
            '  <style>',
            *('    .%s { font: %s; }' % style for style in styles.items()),
            '  </style>',
            '  <rect width="100%" height="100%" fill="white"/>']


def _rect(x, y, width, height, fill, radius=0):
    corners = ' rx="%d"' % radius if radius else ''
    return '  <rect x="%d" y="%d" width="%d" height="%d" fill="%s"%s/>' % (x, y, width, height, fill, corners)


def _text(x, y, style, text, anchor=None):
    align = ' text-anchor="%s"' % anchor if anchor else ''
    return '  <text x="%d" y="%d" class="%s"%s>%s</text>' % (x, y, style, align, text)


def _footer(x, y, style, text):
    """The centred line below a chart, and the end of the file."""
    return ['  <text x="%d" y="%d" class="%s" text-anchor="middle">' % (x, y, style), '    ' + text, '  </text>', '</svg>']


def _pie_slices(cx, cy, radius, slices):
    """The slices of a pie, clockwise from the top: (value, color) pairs, a value of 0 drawing none."""
    total = sum(value for value, _ in slices)
    parts = []
    start_angle = -90
    for value, color in slices:
        if value == 0:
            continue
        angle = value / total * 360
        end_angle = start_angle + angle
        if angle >= 359.9:
            # An arc from a point to itself draws nothing
            parts.append('  <circle cx="%d" cy="%d" r="%d" fill="%s" stroke="white" stroke-width="2"/>' % (
                cx, cy, radius, color))
        else:
            start, end = math.radians(start_angle), math.radians(end_angle)
            path = 'M %d,%d L %.2f,%.2f A %d,%d 0 %d,1 %.2f,%.2f Z' % (
                cx, cy, cx + radius * math.cos(start), cy + radius * math.sin(start), radius, radius,
                angle > 180, cx + radius * math.cos(end), cy + radius * math.sin(end))
            parts.append('  <path d="%s" fill="%s" stroke="white" stroke-width="2"/>' % (path, color))
        start_angle = end_angle
    return parts


def create_pie_chart_svg(data, title, filename, output_path, colors=None):
    """Generate an SVG pie chart.

    Args:
        data: List of (label, value) tuples
        title: Chart title
        filename: Output filename (without path)
        output_path: Directory to write to
        colors: Optional list of colors for each slice
    """
    total = sum(v for _, v in data)
    if total == 0:
        return
    colors = colors or PIE_COLORS
    entries = [(label, value, colors[i % len(colors)]) for i, (label, value) in enumerate(data)]

    parts = _svg_open(500, 400, {'title': 'bold 16px sans-serif', 'label': '12px sans-serif',
                                 'value': 'bold 12px sans-serif'})
    parts.append(_text(250, 25, 'title', title, 'middle'))
    parts += _pie_slices(180, 180, 140, [(value, color) for _, value, color in entries])

    # The legend has room for nine
    for i, (label, value, color) in enumerate(entries[:9]):
        if value == 0:
            continue
        y = 60 + i * 25
        parts.append(_rect(350, y, 15, 15, color))
        parts.append(_text(370, y + 12, 'label', label[:15] + '...' if len(label) > 15 else label))
        parts.append(_text(370, y + 24, 'value', '%.1f%%' % (value / total * 100)))
    parts.append('</svg>')

    write_report(os.path.join(output_path, filename), '\n'.join(parts), "SVG pie chart")


# The left edge and the width of the bars in the overall progress SVG
OVERALL_BAR_LEFT = 120
OVERALL_BAR_WIDTH = 450


def _svg_progress_bar(y, height, done_percent, color, radius):
    """A grey bar OVERALL_BAR_WIDTH wide, filled up to a percentage."""
    parts = [_rect(OVERALL_BAR_LEFT, y, OVERALL_BAR_WIDTH, height, '#E0E0E0', radius)]
    filled = int(done_percent / 100.0 * OVERALL_BAR_WIDTH)
    if filled > 0:
        parts.append(_rect(OVERALL_BAR_LEFT, y, filled, height, color, radius))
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

    # The compile results also hold the CRT and entry functions
    clean = {f.get('function', {}).get('name', ''): is_effectively_clean(f) for f in in_scope(functions)}
    clean_funcs = {name for name, is_clean in clean.items() if is_clean}
    compiled_funcs = {name for name, result in (compilation_results or {}).items()
                      if result.get('success', False) and name in clean}
    total, complete = len(in_scope(functions)), len(clean_funcs & compiled_funcs)

    left, right = OVERALL_BAR_LEFT - 10, OVERALL_BAR_LEFT + OVERALL_BAR_WIDTH + 10
    parts = _svg_open(750, 200, {
        'title': 'bold 16px sans-serif', 'label': '12px sans-serif; fill: #333', 'small-label': '10px sans-serif; fill: #666',
        'percent': 'bold 14px sans-serif; fill: #333', 'small-percent': 'bold 11px sans-serif; fill: #333',
        'summary': '11px sans-serif; fill: #666'})
    parts.append(_text(375, 25, 'title', 'Decompilation Progress', 'middle'))
    parts.append(_text(left, 70, 'label', 'Complete', 'end'))
    parts += _svg_progress_bar(50, 30, percent(complete, total), DARK_GREEN, 4)
    parts.append(_text(right, 70, 'percent', '%.1f%% (%s/%s)' % (
        percent(complete, total), fmt_num(complete), fmt_num(total))))
    for y, label, count, color in ((105, 'Decompiled', len(clean_funcs), GREEN), (129, 'Compiles', len(compiled_funcs), BLUE)):
        parts.append(_text(left, y + 12, 'small-label', label, 'end'))
        parts += _svg_progress_bar(y, 16, percent(count, total), color, 3)
        parts.append(_text(right, y + 12, 'small-percent', '%.1f%%' % percent(count, total)))
    parts += _footer(375, 185, 'summary', '%s functions total | %s clean | %s compile | %s fully complete' % (
        fmt_num(total), fmt_num(len(clean_funcs)), fmt_num(len(compiled_funcs)), fmt_num(complete)))

    write_report(output_path, '\n'.join(parts), "overall progress SVG")


# Where the bars of a chart of every file start, and how wide they are
FILE_BAR_LEFT = 320
FILE_BAR_WIDTH = 300


def _file_bar(y, vfile, done, total):
    """One file's bar: its functions that are done in green, then the others in red."""
    done_width = int(done / total * FILE_BAR_WIDTH)
    rest_width = int((total - done) / total * FILE_BAR_WIDTH)
    parts = [_text(FILE_BAR_LEFT - 5, y + 14, 'label', '...' + vfile[-39:] if len(vfile) > 42 else vfile, 'end'),
             _rect(FILE_BAR_LEFT, y, FILE_BAR_WIDTH, 18, '#E0E0E0', 2)]
    if done_width > 0:
        parts.append(_rect(FILE_BAR_LEFT, y, done_width, 18, GREEN, 2))
    if rest_width > 0:
        parts.append(_rect(FILE_BAR_LEFT + done_width, y, rest_width, 18, RED))
    parts.append(_text(FILE_BAR_LEFT + FILE_BAR_WIDTH + 5, y + 14, 'count', '%s/%s (%.0f%%)' % (
        fmt_num(done), fmt_num(total), done / total * 100)))
    return parts


def _all_files_svg(what, legend, verb, rows):
    """A chart with a bar for each (virtual file, functions done, functions in all) row."""
    width, center = 740, 370
    height = 60 + len(rows) * 21 + 40
    parts = _svg_open(width, height, {'title': 'bold 14px sans-serif', 'label': '10px monospace',
                                      'count': '9px sans-serif; fill: #666'})
    parts.append(_text(center, 20, 'title', 'Virtual File %s Status (All %d Files)' % (what, len(rows)), 'middle'))
    for x, color, label in ((center - 100, GREEN, legend[0]), (center + 20, RED, legend[1])):
        parts.append(_rect(x, 30, 12, 12, color))
        parts.append(_text(x + 15, 40, 'count', label))
    for i, (vfile, done, total) in enumerate(rows):
        if total:
            parts += _file_bar(60 + i * 21, vfile, done, total)
    all_done, all_total = sum(row[1] for row in rows), sum(row[2] for row in rows)
    return parts + _footer(center, height - 15, 'count', '%s files | %s/%s functions %s (%.1f%%)' % (
        fmt_num(len(rows)), fmt_num(all_done), fmt_num(all_total), verb, percent(all_done, all_total)))


def create_all_files_decompilation_svg(files, output_path):
    """Generate SVG showing decompilation status for ALL virtual files.

    Args:
        files: Dict of virtual file name -> {clean_count, suspect_count, total_count, clean_percent}
        output_path: Path to write the SVG file
    """
    if not files:
        return

    # Highest clean percentage first, then by name
    ordered = sorted(files_in_scope(files).items(), key=lambda x: (-x[1].get('clean_percent', 0), x[0]))
    rows = [(vfile, stats.get('clean_count', 0), stats.get('total_count', 0)) for vfile, stats in ordered]
    write_report(output_path, '\n'.join(_all_files_svg('Decompilation', ('Clean', 'Has Suspects'), 'clean', rows)),
                  "all files decompilation SVG")


def _compiled_by_file(results, src_dir):
    """(virtual file, functions that compile, functions in all) of each, CRT and entry files left out.

    A virtual file is the parent directory of its functions' .cpp files."""
    compiled, totals = Counter(), Counter()
    for result in results.values():
        cpp_path = result.get('cpp_path', '')
        if not cpp_path:
            continue

        # Get relative path from src_dir
        try:
            vfile = os.path.relpath(os.path.dirname(cpp_path), src_dir)
        except ValueError:
            vfile = os.path.dirname(cpp_path)

        totals[vfile] += 1
        compiled[vfile] += bool(result.get('success', False))

    return [(vfile, compiled[vfile], total) for vfile, total in totals.items() if not is_crt_or_entry(vfile)]


def create_all_files_compilation_svg(results, src_dir, output_path):
    """Generate SVG showing compilation status for ALL virtual files.

    Args:
        results: Dict from compile_all_functions() mapping func_name -> result dict
        src_dir: Source directory to calculate relative paths
        output_path: Path to write the SVG file
    """
    # Highest success rate first, then by name
    rows = sorted(_compiled_by_file(results, src_dir), key=lambda row: (-row[1] / row[2], row[0]))
    if rows:
        write_report(output_path, '\n'.join(_all_files_svg('Compilation', ('Success', 'Failed'), 'compile', rows)),
                      "all files compilation SVG")


def _is_crt_or_entry_path(cpp_path):
    parts = cpp_path.replace('\\', '/').split('/')
    return 'crt' in parts or 'entry' in parts


def _error_bars(error_counts):
    """The bar chart of the most common error categories, each label inside its bar if it fits."""
    parts = []
    if error_counts:
        parts.append(_text(320, 60, 'subtitle', 'Error Categories'))
    for i, (category, count) in enumerate(error_counts):
        y = 70 + i * 44
        width = max(int(count / error_counts[0][1] * 280), 2)
        parts.append(_rect(320, y, 280, 32, '#EEEEEE', 4))
        parts.append(_rect(320, y, width, 32, BAR_COLORS[i], 4))
        label = category.replace('_', ' ').title()
        if width > 120:
            parts.append(_text(328, y + 20, 'bar-label', label))
        else:
            parts.append(_text(328 + width, y + 20, 'bar-label-dark', label))
        parts.append(_text(650, y + 20, 'count', fmt_num(count), 'end'))
    return parts


def create_compilation_overview_svg(results, output_path):
    """Generate SVG visualization of compilation status.

    Creates:
    - Pie chart showing success/fail ratios
    - Horizontal bar chart by error category with labels inside bars

    Args:
        results: Dict from compile_all_functions() mapping func_name -> result dict
        output_path: Path to write compilation_progress.svg
    """
    in_scope_results = [r for r in results.values() if not _is_crt_or_entry_path(r.get('cpp_path', ''))]
    total = len(in_scope_results)
    if total == 0:
        return

    successful = sum(1 for r in in_scope_results if r.get('success', False))
    error_counts = Counter(error.get('category', 'other') for r in in_scope_results for error in r.get('errors', []))

    parts = _svg_open(700, 480, {
        'title': 'bold 18px sans-serif', 'subtitle': 'bold 13px sans-serif; fill: #444', 'label': '12px sans-serif',
        'bar-label': 'bold 11px sans-serif; fill: white', 'bar-label-dark': 'bold 11px sans-serif; fill: #333',
        'count': 'bold 12px sans-serif; fill: #333', 'summary': '12px sans-serif; fill: #666'})
    parts.append(_text(350, 30, 'title', 'Function Compilation Status', 'middle'))
    parts.append(_text(150, 60, 'subtitle', 'Results', 'middle'))
    pie = [('Successful', successful, GREEN), ('Failed', total - successful, RED)]
    parts += _pie_slices(150, 180, 100, [(value, color) for _, value, color in pie])
    for i, (label, value, color) in enumerate(pie):
        if value:
            parts.append(_rect(80, 300 + i * 24, 14, 14, color, 2))
            parts.append(_text(100, 311 + i * 24, 'label', '%s: %d (%.1f%%)' % (label, value, value / total * 100)))
    parts += _error_bars(error_counts.most_common(len(BAR_COLORS)))
    parts += _footer(350, 455, 'summary', '%s functions total | %s successful | %.1f%% success rate' % (
        fmt_num(total), fmt_num(successful), percent(successful, total)))

    write_report(output_path, '\n'.join(parts), "compilation progress SVG")


def generate_graphs(functions, files, output_path):
    """Generate all SVG graphs for README embedding.

    Args:
        functions: List of function data dicts
        files: Dict of virtual file analysis data
        output_path: Directory to write graphs to
    """
    # A compilation status without a success field means it was not compiled
    compilation_results = {func.get('function', {}).get('name', ''): func['compilation_status'] for func in functions
                           if 'success' in func.get('compilation_status', {})}
    create_overall_progress_svg(functions, compilation_results, os.path.join(output_path, 'overall_progress.svg'))

    functions = in_scope(functions)
    clean_funcs = sum(1 for f in functions if is_effectively_clean(f))
    create_pie_chart_svg([('Clean', clean_funcs), ('Has Suspects', len(functions) - clean_funcs)],
                         'Function Completion Status (%s total)' % fmt_num(len(functions)),
                         'completion_pie.svg', output_path, colors=[GREEN, RED])

    suspect_counts = Counter(suspect.get('type', 'unknown') for func in functions for suspect in func.get('suspects', []))
    create_pie_chart_svg(suspect_counts.most_common(8), 'Suspect Types Distribution', 'suspect_breakdown.svg', output_path)

    create_all_files_decompilation_svg(files, os.path.join(output_path, 'all_files_decompilation.svg'))
