import heapq
import re
from ghidra_annotations.util.log import log_error
from ghidra_annotations.util.log import log_info
from ghidra_annotations.util.log import log_warning
from ghidra_annotations.util.string import get_string_data_type_obj
from ghidra.program.model.data import Array
from ghidra.program.model.data import ArrayDataType
from ghidra.program.model.data import BuiltInDataType
from ghidra.program.model.data import BuiltInDataTypeManager
from ghidra.program.model.data import DefaultDataType
from ghidra.program.model.data import FunctionDefinitionDataType
from ghidra.program.model.data import Pointer
from ghidra.program.model.data import PointerDataType
from ghidra.program.model.data import Structure
from ghidra.program.model.data import TypeDef
from ghidra.program.model.data import Undefined
from ghidra.program.model.data import Union

#####################################################################
## Primitive types
#####################################################################

def get_primitive_data_types():
    builtins = BuiltInDataTypeManager.getDataTypeManager()
    primitives = {

        # Core signed types
        "void": builtins.getDataType("/void"),
        "bool": builtins.getDataType("/bool"),
        "char": builtins.getDataType("/char"),
        "short": builtins.getDataType("/short"),
        "int": builtins.getDataType("/int"),
        "long": builtins.getDataType("/long"),
        "longlong": builtins.getDataType("/longlong"),
        "float": builtins.getDataType("/float"),
        "double": builtins.getDataType("/double"),

        # Unsigned types
        "uchar": builtins.getDataType("/uchar"),
        "ushort": builtins.getDataType("/ushort"),
        "uint": builtins.getDataType("/uint"),
        "ulong": builtins.getDataType("/ulong"),
        "ulonglong": builtins.getDataType("/ulonglong"),

        # Alternate names and aliases
        "byte": builtins.getDataType("/byte"),
        "ubyte": builtins.getDataType("/ubyte"),

        # Wide character support
        "wchar_t": builtins.getDataType("/wchar_t"),

        # Common Ghidra built-in types
        "word": builtins.getDataType("/word"),
        "dword": builtins.getDataType("/dword"),
        "qword": builtins.getDataType("/qword"),
        "unicode": builtins.getDataType("/unicode"),
        "string": builtins.getDataType("/string"),
    }

    # Add undefined types
    for size in [1, 2, 4, 8, 16, 32]:
        undefined_name = "undefined%d" % size
        undefined_type = Undefined.getUndefinedDataType(size)
        if undefined_type:
            primitives[undefined_name] = undefined_type

    # Also add "undefined" as alias for undefined1
    primitives["undefined"] = primitives.get("undefined1")

    # Filter out None values
    return {k: v for k, v in primitives.items() if v is not None}

#####################################################################
## Data type resolving
#####################################################################

def normalize_data_type_name(type_name):
    return re.sub(r'[\*\[].*$', '', type_name).strip()

def find_by_name(dtm, name):
    """The type of that name in any category, the program's own before a built-in.

    A program can define a type a built-in is also named for -- winnt.h's GUID
    typedef beside Ghidra's built-in GUID -- and a name alone must mean the
    program's.
    """
    matches = [dt for dt in dtm.getAllDataTypes() if dt.getName() == name]
    return next((dt for dt in matches if not isinstance(dt, BuiltInDataType)), matches[0] if matches else None)


def _undefined_by_name(type_name):
    """The undefined type a name such as undefined4 says, one byte when it gives no size, else None."""
    if not type_name.startswith("undefined"):
        return None
    match = re.fullmatch(r"undefined(\d+)", type_name)
    return Undefined.getUndefinedDataType(int(match.group(1)) if match else 1)


def _exact_data_type(dtm, type_name, type_category):
    """The program's type of exactly that name: in the category, by path, then in any category."""
    data_type = dtm.getDataType(type_category, type_name) if type_category else None
    return data_type or dtm.getDataType(type_name) or find_by_name(dtm, type_name)


def _base_data_type(dtm, type_name):
    """The type a name stands for with its pointers left off, or None."""
    base_name = normalize_data_type_name(type_name)
    return (find_by_name(dtm, base_name) or get_string_data_type_obj(type_name)
            or _undefined_by_name(base_name) or get_primitive_data_types().get(base_name))


def resolve_data_type_obj(current_program, type_name, type_category = None):
    """The data type a name stands for: None for no name, the default type for an unknown one."""
    return _resolve_named(current_program, type_name, type_category) if type_name else None


def _resolve_named(current_program, type_name, type_category):
    # An array of whatever its element resolves to
    array_match = re.match(r'(.+)\[(\d+)\]$', type_name.strip())
    if array_match:
        element = _resolve_named(current_program, array_match.group(1).strip(), type_category)
        return ArrayDataType(element, int(array_match.group(2)), element.getLength())

    # A function pointer is a generic pointer to a function
    if re.match(r'.+\(\s*\*\s*\)\s*\(.+\)', type_name):
        return PointerDataType(FunctionDefinitionDataType("FunctionPointer"))

    # The program can hold the pointer itself ("CHero *"), which needs no wrapping
    dtm = current_program.getDataTypeManager()
    data_type = _exact_data_type(dtm, type_name, type_category)
    if data_type:
        return data_type

    data_type = _base_data_type(dtm, type_name)
    if not data_type:
        return DefaultDataType.dataType
    for _ in range(type_name.count("*")):
        data_type = PointerDataType(data_type)
    return data_type

# A type's name, added to seen, and whether the name alone says the type: one
# seen already, a typedef kept by name, or a primitive
def enter_data_type(type_obj, seen, preserve_typedefs):
    type_name = type_obj.getName()
    if type_name == "undefined":
        type_name = "undefined1"
    if type_name in seen:
        return type_name, True
    seen.add(type_name)
    if preserve_typedefs and isinstance(type_obj, TypeDef):
        return type_name, True
    return type_name, type_name in get_primitive_data_types()

def resolve_data_type_name(current_program, type_obj, seen = None, preserve_typedefs = True):

    # Check type object
    if type_obj is None:
        return "void"

    # Check undefined types FIRST to get proper size
    if isinstance(type_obj, Undefined):
        size = type_obj.getLength()
        return "undefined%d" % size

    # Start recording seen types
    if seen is None:
        seen = set()

    # Get type name
    type_name, is_settled = enter_data_type(type_obj, seen, preserve_typedefs)
    if is_settled:
        return type_name

    # Check pointers
    if isinstance(type_obj, Pointer):
        base_name = resolve_data_type_name(current_program, type_obj.getDataType(), seen, preserve_typedefs)
        return base_name + "*"

    # Check arrays
    if isinstance(type_obj, Array):

        # Collect all dimensions for multi-dimensional arrays
        dimensions = []
        current_type = type_obj
        while isinstance(current_type, Array):
            dimensions.append(current_type.getNumElements())
            current_type = current_type.getDataType()

        # Get the base type name
        base_name = resolve_data_type_name(current_program, current_type, seen, preserve_typedefs)

        # Build the array declaration with all dimensions
        dimension_str = "".join("[{}]".format(dim) for dim in dimensions)
        return "{}{}".format(base_name, dimension_str)

    # Fallback
    return type_name

#####################################################################
## Data type dependencies
#####################################################################

# Identifies a type for the dependency walks. Ghidra gives no universal ID to
# pointers, arrays or built-ins, so those go by their path ("/CHero *"), which
# also tells a pointer or array apart from the type it holds.
def get_dependency_walk_key(type_obj):
    universal_id = type_obj.getUniversalID()
    if universal_id is not None:
        return ("id", str(universal_id))
    return ("path", type_obj.getPathName())

# The typedef base types reachable from a type. Each type is walked once, which
# also ends any cycle, a structure reaching itself through a pointer among them.
def _collect_component_deps(current_program, composite, seen, visited_ids):
    """collect_typedef_deps for each component of a structure or union."""
    type_name = normalize_data_type_name(composite.getName())
    # Filler bytes are undefined and add no dependency
    for comp in composite.getDefinedComponents():
        comp_dt = comp.getDataType()
        if isinstance(comp_dt, Pointer):
            collect_typedef_deps(current_program, comp_dt.getDataType(), seen, visited_ids)
            continue
        comp_name = normalize_data_type_name(resolve_data_type_name(current_program, comp_dt)) if comp_dt else type_name
        if comp_name != type_name and should_track_as_dependency(comp_name):
            collect_typedef_deps(current_program, comp_dt, seen, visited_ids)


def collect_typedef_deps(current_program, type_obj, seen = None, visited_ids = None):

    # Sentinel check
    if seen is None:
        seen = set()
    if visited_ids is None:
        visited_ids = set()
    if type_obj is None:
        return seen

    # Already visited
    dt_id = get_dependency_walk_key(type_obj)
    if dt_id in visited_ids:
        return seen
    visited_ids.add(dt_id)
    type_name = normalize_data_type_name(type_obj.getName())

    # Typedefs
    if isinstance(type_obj, TypeDef):
        base_dt = type_obj.getDataType()
        base_name = normalize_data_type_name(resolve_data_type_name(current_program, base_dt))
        if should_track_as_dependency(base_name) and base_name != type_name:
            seen.add(base_name)
            collect_typedef_deps(current_program, base_dt, seen, visited_ids)

    # Pointers and arrays lead to what they hold
    elif isinstance(type_obj, (Pointer, Array)):
        collect_typedef_deps(current_program, type_obj.getDataType(), seen, visited_ids)

    # Structures / Unions
    elif isinstance(type_obj, (Structure, Union)):
        _collect_component_deps(current_program, type_obj, seen, visited_ids)
    return seen

def get_ghidra_primitive_types():
    return {
        # Sized unsigned types
        'byte', 'uchar', 'ushort', 'uint', 'ulong',
        'longlong', 'ulonglong',
        # Undefined placeholder types
        'undefined', 'undefined1', 'undefined2', 'undefined4', 'undefined8',
        # Pointer type
        'pointer',
    }

def should_track_as_dependency(type_name):

    # Check type name
    if not type_name:
        return False

    # Normalize the name
    normalized_name = normalize_data_type_name(type_name).lower()

    # Resolve bitfields to their base type. Ghidra names a bitfield "<base>:<bits>"
    # (e.g. "dword:31" for a 31-bit field over dword), so strip a trailing ":<digits>"
    # suffix and let the primitive/builtin checks below apply to the base type. Only
    # a numeric suffix is stripped, so C++ qualified names like "foo::bar" are left
    # untouched.
    if ':' in normalized_name:
        base_name, _, bit_width = normalized_name.rpartition(':')
        if base_name and bit_width.isdigit():
            normalized_name = base_name

    # Check against primitive types
    primitive_names = set(k.lower() for k in get_primitive_data_types().keys())
    if normalized_name in primitive_names:
        return False

    # Check for undefined types
    if normalized_name.startswith('undefined'):
        return False

    # Check for other common built-in patterns
    builtin_patterns = [
        'string', 'unicode', 'wchar', 'char*', 'void*',
        'byte', 'word', 'dword', 'qword',
        'int8', 'int16', 'int32', 'int64',
        'uint8', 'uint16', 'uint32', 'uint64'
    ]
    for pattern in builtin_patterns:
        if normalized_name == pattern or normalized_name.startswith(pattern + '_'):
            return False
    return True

def _check_dependencies_are_defined(type_deps, type_defs):
    available_types = set(type_defs) | set(get_primitive_data_types())
    missing_deps = {dep for deps in type_deps.values() for dep in deps
                    if should_track_as_dependency(dep) and dep not in available_types}
    if missing_deps:
        log_error("Missing definitions for dependencies: %s" % sorted(missing_deps))

def _order_by_dependency(type_deps, all_types):
    """The types whose dependencies can all come first, in that order: Kahn's
    algorithm, taking the first name of those ready. A type in a cycle, or
    waiting on one, is left out."""
    dependents = {type_name: set() for type_name in all_types}
    waiting_on = dict.fromkeys(all_types, 0)
    for type_name, deps in type_deps.items():
        for dep in deps:
            if dep != type_name:
                dependents[dep].add(type_name)
                waiting_on[type_name] += 1

    ready = [type_name for type_name in all_types if waiting_on[type_name] == 0]
    heapq.heapify(ready)
    ordered = []
    while ready:
        current = heapq.heappop(ready)
        ordered.append(current)
        for dependent in dependents[current]:
            waiting_on[dependent] -= 1
            if waiting_on[dependent] == 0:
                heapq.heappush(ready, dependent)
    return ordered

def _break_cycle(type_deps, remaining):
    """Remove a self-dependency if a type in the cycle has one. Otherwise drop one
    dependency inside the cycle: a type left unsorted still waits on another
    unsorted type, so the first one always has such a dependency."""
    self_dependent = [type_name for type_name in remaining if type_name in type_deps.get(type_name, set())]
    if self_dependent:
        type_name = self_dependent[0]
        type_deps[type_name].discard(type_name)
        log_info("Removed self-dependency: %s -> %s" % (type_name, type_name))
        return
    type_name = remaining[0]
    dep_to_remove = sorted(type_deps[type_name] & set(remaining))[0]
    type_deps[type_name].discard(dep_to_remove)
    log_info("Broke potential cycle: %s -> %s" % (type_name, dep_to_remove))

def resolve_circular_dependencies(type_deps, type_defs, max_breaks=100):
    """The defined types, each after the types it depends on. A dependency that
    closes a cycle is removed from type_deps, at most max_breaks of them."""
    _check_dependencies_are_defined(type_deps, type_defs)
    all_types = set(type_defs) | set(type_deps)
    all_types.update(dep for deps in type_deps.values() for dep in deps)

    breaks = 0
    ordered = _order_by_dependency(type_deps, all_types)
    while len(ordered) != len(all_types):
        remaining = sorted(all_types - set(ordered))
        log_info("Detected circular dependencies, attempting to resolve... (depth: %d)" % breaks)
        log_info("Types in cycle: %s" % remaining)
        if breaks >= max_breaks:
            log_warning("Maximum number of broken dependencies (%d) exceeded while resolving circular dependencies"
                        % max_breaks)
            log_warning("This indicates a complex circular dependency that cannot be automatically resolved")
            log_warning("Remaining types in cycle: %s" % remaining)
            log_error("Consider manually breaking the cycle by using forward declarations or pointers")
        _break_cycle(type_deps, remaining)
        breaks += 1
        ordered = _order_by_dependency(type_deps, all_types)

    result = [type_name for type_name in ordered if type_name in type_defs]
    log_info("Final apply order determined: %d types" % len(result))
    return result

#####################################################################
## Data type categories
#####################################################################

FUNCTION_DEFINITION_CLASSES = frozenset((
    'FunctionDefinitionDataType', 'FunctionDefinitionDB', 'FunctionDefinition', 'FunctionDefDataType'))

def pointer_target(type_obj):
    """What a chain of pointers (X*, X**, ...) ends in, None for nothing; any other type is its own target."""
    while isinstance(type_obj, Pointer):
        type_obj = type_obj.getDataType()
    return type_obj

class _ContextWalk:
    """What a type needs before it: the types it must see whole (direct) and the
    structures and unions it only points to, which a forward declaration covers.
    Each type is walked once, which also ends any cycle."""

    def __init__(self, current_program, root):
        self.program = current_program
        # The type the walk started from; a pointer back to it is not a dependency
        self.root_name = normalize_data_type_name(root.getName())
        self.direct = set()
        self.pointer = set()
        self.visited = set()

    def walk(self, type_obj):
        key = get_dependency_walk_key(type_obj)
        if key not in self.visited:
            self.visited.add(key)
            self._walk_new(type_obj, normalize_data_type_name(type_obj.getName()))

    def _walk_new(self, type_obj, type_name):
        if isinstance(type_obj, TypeDef):
            self._need(type_obj.getDataType(), type_name)
        if isinstance(type_obj, Pointer):
            self._need_target(type_obj, self.root_name)
        if isinstance(type_obj, Array):
            # An array is named after its element ("CHero[4]"), so whoever reached
            # the array already recorded the element under that name.
            self.walk(type_obj.getDataType())
        if isinstance(type_obj, (Structure, Union)):
            # Filler bytes are undefined and add no dependency
            for component in type_obj.getDefinedComponents():
                self._need_component(component.getDataType(), type_name)
        # There are several function definition classes, so they go by name
        if type_obj.__class__.__name__.rsplit('.', 1)[-1] in FUNCTION_DEFINITION_CLASSES:
            # Ghidra gives the return and every parameter a type, DataType.DEFAULT at least
            for used in [type_obj.getReturnType()] + [p.getDataType() for p in type_obj.getArguments()]:
                self._need_in_signature(used, type_name)

    def _tracked_name(self, type_obj, own_name):
        """The name a type is a dependency under, None when it is not one of the type named own_name."""
        name = normalize_data_type_name(resolve_data_type_name(self.program, type_obj))
        return name if name != own_name and should_track_as_dependency(name) else None

    def _need(self, type_obj, own_name):
        """A type used whole, and what it needs in turn."""
        name = self._tracked_name(type_obj, own_name)
        if name:
            self.direct.add(name)
            self.walk(type_obj)

    def _need_target(self, pointer, own_name):
        """What a pointer leads to. C can only declare a struct or union ahead; a
        typedef or function type behind a pointer must be defined first."""
        target = pointer_target(pointer)
        if not isinstance(target, (Structure, Union)):
            self._need(target, own_name)
            return
        name = self._tracked_name(target, own_name)
        if name:
            self.pointer.add(name)

    def _need_in_signature(self, type_obj, own_name):
        if isinstance(type_obj, Pointer):
            self._need_target(type_obj, own_name)
        else:
            self._need(type_obj, own_name)

    def _need_component(self, type_obj, own_name):
        if isinstance(type_obj, Pointer):
            self._need_target(type_obj, own_name)
        elif isinstance(type_obj, (Structure, Union)):
            # The header of a struct or union field includes what that type needs
            name = self._tracked_name(type_obj, own_name)
            if name:
                self.direct.add(name)
        elif type_obj:
            self._need(type_obj, own_name)

def collect_type_dependencies_with_context(current_program, type_obj):
    """(names a type needs defined first, names a forward declaration is enough for)."""
    if type_obj is None:
        return set(), set()
    walk = _ContextWalk(current_program, type_obj)
    walk.walk(type_obj)
    return walk.direct, walk.pointer

def is_standard_ghidra_category(path):
    # Only the root "/" and single-level /foo.h paths are filtered — those
    # hold Ghidra primitives. /PE, /DOS, /VxD and /WinNT are not: the
    # types in them (IMAGE_DOS_HEADER, VS_VERSION_INFO, the IMAGE_*
    # family) are used by the binary and need to be exported.
    # Letting them flow through the normal individual-header pipeline keeps
    # those headers in sync with Ghidra (source of truth) instead of drifting
    # from a hand-written fallback block.
    return (
        path == "/" or
        re.match(r"^/[^/]+\.h$", path)
    )
