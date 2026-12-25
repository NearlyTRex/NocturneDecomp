from ghidra.program.model.symbol import SymbolType

from ghidra_annotations.annotations.tracked import delete_tracked, export_tracked, import_tracked, namespace_kind
from ghidra_annotations.util.namespace import get_or_create_namespace

KIND = namespace_kind("symbols_namespace", "namespace symbols", SymbolType.NAMESPACE,
                      get_or_create_namespace)


def delete_symbols_namespace(current_program, path):
    delete_tracked(KIND, current_program, path)


def import_symbols_namespace(current_program, path):
    import_tracked(KIND, current_program, path)


def export_symbols_namespace(current_program, path):
    export_tracked(KIND, current_program, path)
