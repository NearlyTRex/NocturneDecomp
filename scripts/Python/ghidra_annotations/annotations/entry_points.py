from ghidra_annotations.util.annotations import clean_data, save_json_files
from ghidra_annotations.util.log import log_info


def export_entry_points(current_program, path):
    """The program's entry points as Ghidra records them: the PE entry, and each export.

    The image base is not one: in a PE it is the DOS header.
    """
    log_info("Gathering entry points")
    symbol_table = current_program.getSymbolTable()
    entry_points = []
    for address in symbol_table.getExternalEntryPointIterator():
        symbol = symbol_table.getPrimarySymbol(address)
        entry_points.append({
            "addr": str(address),
            "name": symbol.getName() if symbol is not None else "entry_%s" % address,
        })

    log_info("Exporting %s entry points" % len(entry_points))
    save_json_files(
        path = path,
        filename_base = "entry_points",
        items = clean_data(entry_points),
        addr_func = lambda x: x["addr"],
        bucket_bits = 4)
    log_info("Export complete")
