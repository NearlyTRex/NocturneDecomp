# The program's data type database: structs, unions, enums, typedefs and
# function definitions, with the order they can be applied in. A record's
# `importable` flag is the user's, kept from the previous export.
#
# The import updates each type in place, so whatever uses it keeps using it:
# deleting a type in Ghidra turns every use into undefined bytes, so nothing is
# ever deleted.

import os
from collections import defaultdict

from ghidra.program.database.data import DataTypeUtilities
from ghidra.program.model.data import (
    BuiltInDataType, CategoryPath, ComponentOffsetSettingsDefinition, DataTypeConflictHandler, Enum, EnumDataType, FunctionDefinition,
    FunctionDefinitionDataType, ParameterDefinitionImpl, Pointer, PointerTypedef, Structure, StructureDataType,
    TypeDef, TypedefDataType, Union, UnionDataType)
from ghidra.util.exception import InvalidInputException

from ghidra_annotations.annotations.tracked import known_type
from ghidra_annotations.util.annotations import load_json_file, save_json_file
from ghidra_annotations.util.data_type import (
    collect_typedef_deps, get_primitive_data_types, normalize_data_type_name, resolve_circular_dependencies,
    resolve_data_type_name, should_track_as_dependency,
)
from ghidra_annotations.util.log import log_info
from ghidra_session import transaction


class DuplicateDataTypeError(Exception):
    """Two data types in one program share a name."""

# The categories data_types.json buckets types into. Kept in one place so the
# duplicate check can never drift out of sync with what export writes.
DATA_TYPE_KINDS = ("structs", "unions", "enums", "typedefs", "function_definitions")

def _defined_twice(data_types):
    """A report line for each name defined more than once within one kind."""
    reports = []
    for kind in DATA_TYPE_KINDS:
        by_name = defaultdict(list)
        for entry in data_types.get(kind, []):
            by_name[entry.get("name")].append(entry.get("cat", "<no category>"))
        for name in sorted(by_name):
            cats = by_name[name]
            if len(cats) > 1:
                reports.append("%s: '%s' defined %d times in %s"
                               % (kind, name, len(cats), ", ".join(sorted(cats))))
    return reports


def _defined_as_several_kinds(data_types):
    """A report line for each name more than one kind defines."""
    kinds_by_name = defaultdict(set)
    cats_by_name = defaultdict(list)
    for kind in DATA_TYPE_KINDS:
        for entry in data_types.get(kind, []):
            kinds_by_name[entry.get("name")].add(kind)
            cats_by_name[entry.get("name")].append("%s@%s" % (kind, entry.get("cat", "?")))
    return ["cross-kind: '%s' is both %s -- %s"
            % (name, " and ".join(sorted(kinds)), ", ".join(sorted(cats_by_name[name])))
            for name, kinds in sorted(kinds_by_name.items()) if len(kinds) > 1]


def find_duplicate_data_types(data_types):
    """Return report lines for every name defined more than once in this program.

    A data type's name is its identity everywhere downstream: the exporter keys
    the dependency graph, the apply order and the importable markings by name,
    and headers.py emits one C declaration per name. So two types sharing a name
    is never a difference of opinion between two headers -- it is one definition
    silently winning and the other being dropped, with which one wins decided by
    dict insertion order rather than by anything a human chose.

    They accumulate: a duplicate that survives an export is re-imported by
    import_datatypes.py, which re-creates both copies, so the pair breeds rather
    than settling. Three shapes are reported, all of them defects:

      * same name twice inside one kind -- the windows.h family does this to
        itself (LONG in both windef.h and winnt.h), and deduping in Ghidra
        re-points the dependents at the *base* type rather than at the surviving
        typedef, which is how `LONG lPitch` becomes `long lPitch` and grows to
        8 bytes on the 64-bit lane.
      * the same name in two kinds -- a standalone function definition named
        exactly like the typedef that points at it (nocturne's FARPROC typedef
        has base FARPROC*, referring to itself). Typedef-referenced function
        definitions get renamed to <name>_FUNC by get_function_definition_name;
        standalone ones keep the raw Ghidra name and collide.
      * a Ghidra ".conflict" suffix -- the type manager's own marker for a name
        it could not resolve, which must never reach an export.
    """
    reports = _defined_twice(data_types) + _defined_as_several_kinds(data_types)

    # Ghidra's own unresolved-name marker
    for kind in DATA_TYPE_KINDS:
        for entry in data_types.get(kind, []):
            name = entry.get("name") or ""
            if ".conflict" in name:
                reports.append("%s: '%s' carries a Ghidra .conflict suffix (%s)"
                               % (kind, name, entry.get("cat", "?")))

    return reports


# --- function definitions --------------------------------------------------------------------------

def is_function_definition_type(data_type):
    return isinstance(data_type, FunctionDefinition)


def is_function_pointer_typedef(typedef_obj):
    """A typedef of a function definition, or of a pointer to one."""
    base_type = typedef_obj.getDataType()
    if isinstance(base_type, Pointer):
        base_type = base_type.getDataType()
    return is_function_definition_type(base_type)


def get_function_definition_id(func_def):
    """What tells function definitions apart: the universal ID, else the path name."""
    universal_id = func_def.getUniversalID()
    return str(universal_id) if universal_id is not None else func_def.getPathName()


def determine_function_definition_importable(func_def_name, func_def_references, existing_importable):
    """A function definition is importable when a typedef pointing at it is, or the user marked it."""
    referencing_typedefs = func_def_references.get(func_def_name, [])
    if any(typedef_info.get("importable", False) for typedef_info in referencing_typedefs):
        return True
    if referencing_typedefs:
        return existing_importable.get(func_def_name, False)
    return existing_importable.get(func_def_name, True)


def get_function_definition_name(func_def, fallback_base_name):
    """The name a typedef's function definition is recorded under.

    Its own name, unless that is the typedef's (then <name>_FUNC) or a
    placeholder; a placeholder gets one made from the typedef's name.
    """
    existing_name = (func_def.getName() or "").strip()
    if existing_name and not existing_name.startswith("FunctionDef_") and existing_name != "FunctionPointer":
        return existing_name + "_FUNC" if existing_name == fallback_base_name else existing_name
    for suffix, replacement in (("Ptr", "Func"), ("Callback", "CallbackFunc"), ("Handler", "HandlerFunc")):
        if fallback_base_name.endswith(suffix):
            return fallback_base_name[:-len(suffix)] + replacement
    return fallback_base_name + "FuncDef"


def collect_function_definition_dependencies(current_program, func_def):
    """The types a function definition needs defined first: its non-pointer return and parameter types."""
    # Ghidra gives every return and parameter a type, DataType.DEFAULT at least
    dependencies = set()
    return_type = func_def.getReturnType()
    if not isinstance(return_type, Pointer):
        return_type_name = normalize_data_type_name(resolve_data_type_name(current_program, return_type))
        if should_track_as_dependency(return_type_name):
            dependencies.add(return_type_name)
    for param in func_def.getArguments():
        param_type = param.getDataType()
        param_type_name = normalize_data_type_name(resolve_data_type_name(current_program, param_type))
        # A pointer parameter needs only a forward declaration
        if not isinstance(param_type, Pointer) and should_track_as_dependency(param_type_name):
            dependencies.add(param_type_name)
        dependencies.update(dep for dep in collect_typedef_deps(current_program, param_type)
                            if should_track_as_dependency(dep))
    return dependencies


def export_function_signature(current_program, func_def):
    """A function definition's return type, calling convention, varargs and parameters."""
    # Ghidra names a convention for every function definition, "unknown" at least
    signature_info = {
        "return_type": resolve_data_type_name(current_program, func_def.getReturnType()),
        "calling_convention": str(func_def.getCallingConventionName()),
        "parameters": []
    }
    if func_def.hasVarArgs():
        signature_info["has_var_args"] = True
    for i, param in enumerate(func_def.getArguments()):
        param_info = {
            "name": (param.getName() or "").strip() or "param%d" % i,
            "type": resolve_data_type_name(current_program, param.getDataType())
        }
        if param.getComment() and param.getComment().strip():
            param_info["comment"] = param.getComment().strip()
        signature_info["parameters"].append(param_info)
    return signature_info


def fix_typedef_dependencies(type_deps, data_types):
    """Add the dependency of each typedef whose base is another typedef by name.

    The base was recorded by its resolved name, which a primitive can hide;
    the match falls back to ignoring case.
    """
    typedef_bases = {t.get("name"): t.get("base") for t in data_types.get("typedefs", [])
                     if t.get("name") and t.get("base")}
    for typedef_name, base_name in typedef_bases.items():
        base_normalized = normalize_data_type_name(base_name)
        matching_typedef = base_normalized if base_normalized in typedef_bases else next(
            (other for other in typedef_bases if other.lower() == base_normalized.lower()), None)
        if matching_typedef and matching_typedef != typedef_name:
            type_deps.setdefault(typedef_name, set()).add(matching_typedef)
    return type_deps


# --- export ---------------------------------------------------------------------------------------

def skipped_name(dt_name):
    """A type the export leaves out: unnamed, undefined, reserved, or a primitive."""
    return (not dt_name or dt_name.startswith("undefined") or dt_name.startswith("__")
            or dt_name in get_primitive_data_types())


def layout_settings(composite):
    """The settings a struct or union's alignment comes from, those that are set.

    `alig` records only the result; an import needs the explicit packing
    value (#pragma pack), the explicit minimum alignment, and machine alignment.
    """
    settings = {}
    if composite.hasExplicitPackingValue():
        settings["pack_value"] = composite.getExplicitPackingValue()
    if composite.hasExplicitMinimumAlignment():
        settings["min_alig"] = composite.getExplicitMinimumAlignment()
    if composite.isMachineAligned():
        settings["machine_aligned"] = True
    return settings


def function_definition_entry(current_program, func_def, name, category, importable):
    signature = export_function_signature(current_program, func_def)
    entry = {
        "type": "function_definition",
        "name": name,
        "cat": category,
        "return_type": signature["return_type"],
        "calling_convention": signature["calling_convention"],
        "parameters": signature["parameters"],
        "importable": importable
    }
    if signature.get("has_var_args"):
        entry["has_var_args"] = True
    return entry


def _pointed_function_definition(typedef_obj):
    """The function definition a function pointer typedef stands for."""
    base_type = typedef_obj.getDataType()
    return base_type.getDataType() if isinstance(base_type, Pointer) else base_type


def _standalone_function_definitions(all_types, existing_importable):
    """{id: name, category and importable flag} of each function definition in the program."""
    found = {}
    for dt in all_types:
        if not skipped_name(dt.getName()) and is_function_definition_type(dt):
            found[get_function_definition_id(dt)] = {
                "name": dt.getName(),
                "category": dt.getCategoryPath().getPath(),
                "importable": existing_importable.get(dt.getName(), True),
            }

    # A fresh import names the function definition behind FARPROC, WNDPROC and the like
    # exactly as the typedef that points at it, so the two would collide on one name.
    # Renamed here, before either is visited, because which comes first is up to Ghidra.
    for dt in all_types:
        if not isinstance(dt, TypeDef) or not is_function_pointer_typedef(dt):
            continue
        pointed_type = _pointed_function_definition(dt)
        metadata = found.get(get_function_definition_id(pointed_type))
        if metadata and metadata["name"] == dt.getName():
            metadata["name"] = get_function_definition_name(pointed_type, dt.getName())
            metadata["importable"] = existing_importable.get(metadata["name"], True)
    return found


def _field_entry(comp, type_name):
    entry = {
        "name": comp.getFieldName() or "field_" + str(comp.getOffset()),
        "type": type_name,
        "offset": comp.getOffset(),
        "len": comp.getLength()
    }
    if comp.getComment():
        entry["comment"] = comp.getComment()
    return entry


def _field_dependencies(current_program, field_type, type_name):
    """The types a field needs defined first.

    Its own type is one unless it is a pointer: a pointer field only needs a
    forward declaration. Without this exception, tridx7.dll's Watcom locale
    struct (a __lc_time_data* field to an undefined __lc_time_data) aborts the
    export in resolve_circular_dependencies.
    """
    names = set(collect_typedef_deps(current_program, field_type))
    if not isinstance(field_type, Pointer):
        names.add(normalize_data_type_name(type_name))
    return {name for name in names if should_track_as_dependency(name)}


class _DataTypeRecords:
    """The records of a program's data types, by kind, and what each depends on."""

    def __init__(self, current_program, existing_importable):
        self.program = current_program
        self.existing_importable = existing_importable
        self.all_types = list(current_program.getDataTypeManager().getAllDataTypes())
        self.standalone = _standalone_function_definitions(self.all_types, existing_importable)
        self.records = {kind: [] for kind in DATA_TYPE_KINDS}
        self.kinds = {}
        self.deps = defaultdict(set)
        # Function definitions recorded so far, by id, and the typedefs naming each
        self.func_def_names = {}
        self.func_def_references = defaultdict(list)

    def collect(self):
        """Record every type; the data_types.json contents, its apply order included."""
        for dt in self.all_types:
            if not skipped_name(dt.getName()):
                self._record(dt)
        for record in self.records["function_definitions"]:
            record["importable"] = determine_function_definition_importable(
                record["name"], self.func_def_references, self.existing_importable)
        order = resolve_circular_dependencies(fix_typedef_dependencies(self.deps, self.records), self.kinds)
        return {**self.records,
                "apply_order": [{"name": n, "type": self.kinds[n]} for n in order if n in self.kinds]}

    def _record(self, dt):
        """Record a type if it is of an exported kind, which a bare pointer or array is not."""
        if isinstance(dt, Enum):
            self._add_enum(dt)
        if isinstance(dt, TypeDef):
            self._add_typedef(dt)
        if isinstance(dt, (Structure, Union)):
            self._add_composite(dt)
        if is_function_definition_type(dt):
            self._function_definition(dt, self.standalone[get_function_definition_id(dt)])

    def _add(self, kind, record, dependencies):
        name = record["name"]
        self.records[kind].append(record)
        self.kinds[name] = record["type"]
        self.deps[name] |= {dep for dep in dependencies if dep != name}

    def _header(self, dt, kind):
        """What every record but a function definition's starts with."""
        return {"type": kind, "name": dt.getName(), "cat": dt.getCategoryPath().getPath()}

    def _importable(self, dt):
        return self.existing_importable.get(dt.getName(), True)

    def _add_enum(self, dt):
        self._add("enums", {
            **self._header(dt, "enum"),
            "size": dt.getLength(),
            "values": [{"name": n, "val": dt.getValue(n)} for n in dt.getNames()],
            "importable": self._importable(dt)
        }, ())

    def _add_typedef(self, dt):
        record = {
            **self._header(dt, "typedef"),
            "base": resolve_data_type_name(self.program, dt.getDataType()),
            "importable": self._importable(dt)
        }
        # An offset pointer: a pointer typedef with a component offset
        settings = dt.getDefaultSettings()
        if ComponentOffsetSettingsDefinition.DEF.hasValue(settings):
            record["component_offset"] = int(ComponentOffsetSettingsDefinition.DEF.getValue(settings))

        if is_function_pointer_typedef(dt):
            func_def = _pointed_function_definition(dt)
            func_def_name = self._function_definition(
                func_def, self.standalone.get(get_function_definition_id(func_def)) or {
                    "name": get_function_definition_name(func_def, dt.getName()),
                    "category": record["cat"], "importable": record["importable"]})
            self.func_def_references[func_def_name].append(
                {"name": dt.getName(), "importable": record["importable"]})
            record["function_definition"] = func_def_name
            record["base"] = func_def_name + "*"
            dependencies = {func_def_name}
        else:
            dependencies = {dep for dep in collect_typedef_deps(self.program, dt) if should_track_as_dependency(dep)}
        self._add("typedefs", record, dependencies)

    def _function_definition(self, func_def, metadata):
        """Record a function definition, once however many typedefs name it. Returns its name."""
        func_def_id = get_function_definition_id(func_def)
        if func_def_id not in self.func_def_names:
            name = self.func_def_names[func_def_id] = metadata["name"]
            self._add("function_definitions", function_definition_entry(
                self.program, func_def, name, metadata["category"], metadata["importable"]),
                collect_function_definition_dependencies(self.program, func_def))
        return self.func_def_names[func_def_id]

    def _add_composite(self, dt):
        kind = "union" if isinstance(dt, Union) else "struct"
        fields, dependencies = [], set()
        # Filler bytes are left out; walking them is a call per byte
        for comp in dt.getDefinedComponents():
            type_name = resolve_data_type_name(self.program, comp.getDataType())
            if type_name.startswith("undefined") and comp.getLength() == 1:
                continue
            fields.append(_field_entry(comp, type_name))
            dependencies |= _field_dependencies(self.program, comp.getDataType(), type_name)
        self._add(kind + "s", {
            **self._header(dt, kind),
            "len": dt.getLength(),
            "desc": dt.getDescription(),
            "fields": fields,
            "alig": dt.getAlignment(),
            "pack": dt.isPackingEnabled(),
            "importable": self._importable(dt),
            **layout_settings(dt)
        }, dependencies)


def _report_duplicates(data_types):
    """Log every name defined more than once, and return their report lines.

    Reported unconditionally so a clean run states the count rather than
    staying silent, which is what lets a count creep up unnoticed between
    exports. log_info, not log_error: log_error exits.
    """
    duplicates = find_duplicate_data_types(data_types)
    log_info("=" * 60)
    log_info("DUPLICATE DATA TYPE CHECK")
    log_info("  %d name(s) defined more than once" % len(duplicates))
    for msg in duplicates:
        log_info("  DUPLICATE: " + msg)
    log_info("=" * 60)
    return duplicates


def export_data_types(current_program, path, allow_duplicates = False):
    """Export the program's data type database to data_types/data_types.json.

    Fails the export when two data types share a name -- see
    find_duplicate_data_types for why that is a defect rather than a nuisance.
    Pass allow_duplicates to downgrade it to the report.
    """
    existing_importable = {dt_data["name"]: dt_data.get("importable", False)
                           for kind in DATA_TYPE_KINDS for dt_data in load_records(path).get(kind, [])
                           if dt_data.get("name")}
    data_types = _DataTypeRecords(current_program, existing_importable).collect()
    log_info("Exporting %d data types (%d function definitions)" % (
        sum(len(data_types[kind]) for kind in DATA_TYPE_KINDS), len(data_types["function_definitions"])))
    save_json_file(path, "data_types", data_types)
    log_info("Export complete")

    # Function conventions lookup for ESP tracking
    export_func_conventions(current_program, path)

    # The JSON above is written even when this fails: it is the evidence you
    # grep to find which category each copy came from. But the export exits
    # non-zero, because every downstream consumer -- the dependency graph, the
    # apply order, the emitted headers -- assumes one definition per name, and
    # re-importing a duplicated file re-creates both copies.
    duplicates = _report_duplicates(data_types)
    if duplicates and not allow_duplicates:
        raise DuplicateDataTypeError(
            "Duplicate data types: %d name(s) are defined more than once in %s. "
            "Delete the redundant copy in Ghidra (and re-point its dependents at "
            "the survivor -- deleting a typedef re-points them at its base type "
            "instead), or pass --allow-duplicate-data-types to export anyway.\n"
            % (len(duplicates), current_program.getDomainFile().getName())
            + "\n".join(duplicates))


def export_func_conventions(current_program, path):
    """Each function definition's calling convention and stack bytes, for CALLIND handling in pcode.py."""
    conventions = {}
    for dt in current_program.getDataTypeManager().getAllDataTypes():
        if not is_function_definition_type(dt) or not dt.getName() or dt.getName().startswith("undefined"):
            continue
        # Each argument takes at least a stack slot, rounded up to 4 bytes
        param_bytes = sum(max(4, ((arg.getDataType().getLength() + 3) // 4) * 4)
                          for arg in dt.getArguments())
        conventions[dt.getName()] = {'convention': str(dt.getCallingConventionName()), 'param_bytes': param_bytes}
    log_info("Exported %d function conventions" % len(conventions))
    save_json_file(path, "func_conventions", conventions)


# --- import ---------------------------------------------------------------------------------------

def load_records(path):
    """The previous export's data_types.json, or nothing before the first."""
    exists = os.path.isfile(os.path.join(path, "data_types", "data_types.json"))
    return load_json_file(path, "data_types") if exists else {}


def delete_data_types(_current_program, _path):
    """Removes nothing: the import updates each type in place.

    Deleting a type in Ghidra turns every use of it into undefined bytes, which
    an import cannot restore.
    """
    log_info("Data types are updated in place by the import, never deleted")


def category_of(record):
    return CategoryPath(record.get("cat") or "/")


def add_or_update_data_type(current_program, new_data_type):
    """Add the type, or replace the existing one of its name and category in place so its uses follow.

    A built-in type of that name is Ghidra's own and is left alone: the export
    records ImageBaseOffset32 as a typedef of void*, which would lose that its
    pointers are image-base relative.
    """
    dtm = current_program.getDataTypeManager()
    existing = dtm.getDataType(new_data_type.getCategoryPath(), new_data_type.getName())
    if existing is None:
        return dtm.addDataType(new_data_type, DataTypeConflictHandler.REPLACE_HANDLER)
    if not isinstance(existing, BuiltInDataType) and \
            not DataTypeUtilities.isSameOrEquivalentDataType(existing, new_data_type):
        dtm.replaceDataType(existing, new_data_type, False)
    return existing


def with_layout(composite, record):
    """Set a struct or union's description, packing and the alignment settings it records (layout_settings)."""
    if record.get("desc"):
        composite.setDescription(record["desc"])
    composite.setPackingEnabled(bool(record.get("pack")))
    if record.get("pack_value"):
        composite.setExplicitPackingValue(record["pack_value"])
    if record.get("min_alig"):
        composite.setExplicitMinimumAlignment(record["min_alig"])
    elif record.get("machine_aligned"):
        composite.setToMachineAligned()
    return composite


def build_struct(current_program, record):
    """The struct, its fields at their offsets in its recorded length, or None if a field's type is missing."""
    packed = bool(record.get("pack"))
    struct = StructureDataType(category_of(record), record["name"], 0 if packed else record.get("len", 0))
    struct.setPackingEnabled(packed)
    for field in record.get("fields", []):
        field_type = known_type(current_program, field.get("type"))
        if field_type is None:
            return None
        length = field.get("len") or field_type.getLength()
        if packed:
            struct.add(field_type, length, field.get("name"), field.get("comment"))
        else:
            struct.replaceAtOffset(field["offset"], field_type, length, field.get("name"), field.get("comment"))
    return with_layout(struct, record)


def build_union(current_program, record):
    union = UnionDataType(category_of(record), record["name"])
    for field in record.get("fields", []):
        field_type = known_type(current_program, field.get("type"))
        if field_type is None:
            return None
        union.add(field_type, field.get("len") or field_type.getLength(), field.get("name"), field.get("comment"))
    return with_layout(union, record)


def build_enum(_current_program, record):
    enum = EnumDataType(category_of(record), record["name"], record.get("size", 4))
    for value in record.get("values", []):
        enum.add(value["name"], value["val"])
    return enum


def build_typedef(current_program, record):
    """The typedef; an offset pointer is a PointerTypedef to what the recorded pointer points at."""
    base_type = known_type(current_program, record.get("base"))
    if base_type is None:
        return None
    if record.get("component_offset") is None:
        return TypedefDataType(category_of(record), record["name"], base_type)
    pointee = base_type.getDataType() if isinstance(base_type, Pointer) else base_type
    typedef = PointerTypedef(record["name"], pointee, -1, current_program.getDataTypeManager(),
                             record["component_offset"])
    typedef.setCategoryPath(category_of(record))
    return typedef


def build_function_definition(current_program, record):
    return_type = known_type(current_program, record.get("return_type", "void"))
    params = [(p.get("name", "param%d" % i), known_type(current_program, p.get("type")), p.get("comment"))
              for i, p in enumerate(record.get("parameters", []))]
    if return_type is None or any(param_type is None for _, param_type, _ in params):
        return None
    func_def = FunctionDefinitionDataType(category_of(record), record["name"])
    func_def.setReturnType(return_type)
    func_def.setArguments(*[ParameterDefinitionImpl(name, t, comment) for name, t, comment in params])
    func_def.setVarArgs(bool(record.get("has_var_args")))
    try:
        func_def.setCallingConvention(record["calling_convention"])
    except InvalidInputException:
        log_info("%s names a calling convention the program lacks: %s" % (
            record["name"], record["calling_convention"]))
    return func_def


BUILDERS = {"struct": build_struct, "union": build_union, "enum": build_enum, "typedef": build_typedef,
            "function_definition": build_function_definition}


def import_order(data_types):
    """The importable records in apply order, then any the order leaves out."""
    by_name = {(r.get("type"), r.get("name")): r for kind in DATA_TYPE_KINDS for r in data_types.get(kind, [])}
    ordered = [by_name.pop((step.get("type"), step.get("name"))) for step in data_types.get("apply_order", [])
               if (step.get("type"), step.get("name")) in by_name]
    return [r for r in ordered + list(by_name.values()) if r.get("importable", False) and r.get("name")]


def import_data_types(current_program, path):
    """Apply each importable record, updating the type of its name in place.

    A struct or union the program lacks is made first as an empty shell of its
    recorded size, so a type that refers to it -- a pointer to it, or a cycle --
    can be made before it is filled in. A record naming a type the program does
    not have yet is retried once the rest are in; one still missing is reported.
    """
    records = import_order(load_records(path))
    dtm = current_program.getDataTypeManager()
    with transaction(current_program, "Import Data Types"):
        for record in records:
            if record["type"] in ("struct", "union") and dtm.getDataType(category_of(record), record["name"]) is None:
                shell = (StructureDataType(category_of(record), record["name"], record.get("len", 0))
                         if record["type"] == "struct" else UnionDataType(category_of(record), record["name"]))
                dtm.addDataType(shell, DataTypeConflictHandler.REPLACE_HANDLER)
        pending = records
        while pending:
            missing = []
            for record in pending:
                built = BUILDERS[record["type"]](current_program, record)
                if built is None:
                    missing.append(record)
                else:
                    add_or_update_data_type(current_program, built)
            if len(missing) == len(pending):
                log_info("%d data types name a type the program lacks: %s" % (
                    len(missing), ", ".join(sorted(r["name"] for r in missing))))
                break
            pending = missing
    log_info("Import complete")
