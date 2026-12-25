from ghidra.program.model.data import Structure

from ghidra_annotations.annotations.tracked import applied_kind, delete_tracked, export_tracked, import_tracked
from ghidra_annotations.util.data_type import resolve_data_type_name

KIND = applied_kind("structs", lambda dt: isinstance(dt, Structure),
                    lambda program, data, dt: {"name": resolve_data_type_name(program, dt)})


def delete_applied_structs(current_program, path):
    delete_tracked(KIND, current_program, path)


def import_applied_structs(current_program, path):
    import_tracked(KIND, current_program, path)


def export_applied_structs(current_program, path):
    export_tracked(KIND, current_program, path)
