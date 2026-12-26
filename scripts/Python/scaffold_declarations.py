"""How a generated header of the recreation spells the original's types and signatures."""

BUILTIN_TYPES = {
    "void": ("void", None), "bool": ("bool", None), "char": ("char", None),
    "float": ("float", None), "double": ("double", None), "int": ("int", None),
    "short": ("std::int16_t", "<cstdint>"), "long": ("std::int32_t", "<cstdint>"),
    "longlong": ("std::int64_t", "<cstdint>"), "sbyte": ("std::int8_t", "<cstdint>"),
    "schar": ("std::int8_t", "<cstdint>"),
    "uint": ("std::uint32_t", "<cstdint>"), "ulong": ("std::uint32_t", "<cstdint>"),
    "dword": ("std::uint32_t", "<cstdint>"), "ushort": ("std::uint16_t", "<cstdint>"),
    "word": ("std::uint16_t", "<cstdint>"), "uchar": ("std::uint8_t", "<cstdint>"),
    "byte": ("std::uint8_t", "<cstdint>"), "ulonglong": ("std::uint64_t", "<cstdint>"),
    "qword": ("std::uint64_t", "<cstdint>"),
    "int8_t": ("std::int8_t", "<cstdint>"), "int16_t": ("std::int16_t", "<cstdint>"),
    "int32_t": ("std::int32_t", "<cstdint>"), "int64_t": ("std::int64_t", "<cstdint>"),
    "uint8_t": ("std::uint8_t", "<cstdint>"), "uint16_t": ("std::uint16_t", "<cstdint>"),
    "uint32_t": ("std::uint32_t", "<cstdint>"), "uint64_t": ("std::uint64_t", "<cstdint>"),
}

# Platform-header types with a portable standard equivalent. Anything else
# from a System header is an OS handle or a Watcom internal and keeps its
# function out of pass 1.
SYSTEM_TYPES = {
    "_FILE": ("std::FILE", "<cstdio>"), "FILE": ("std::FILE", "<cstdio>"),
    "SIZE_T": ("std::size_t", "<cstddef>"), "size_t": ("std::size_t", "<cstddef>"),
    "_ostream": ("std::ostream", "<ostream>"), "_istream": ("std::istream", "<istream>"),
    "ifstream": ("std::ifstream", "<fstream>"), "streambuf": ("std::streambuf", "<streambuf>"),
    "ios": ("std::ios", "<ios>"), "filebuf": ("std::filebuf", "<fstream>"),
    "time_t": ("std::time_t", "<ctime>"), "_tm": ("std::tm", "<ctime>"),
    "va_list_t": ("std::va_list", "<cstdarg>"),
    "DWORD": ("std::uint32_t", "<cstdint>"), "UINT": ("std::uint32_t", "<cstdint>"),
    "BOOL": ("int", None), "LPVOID": ("void *", None),
    "LPSTR": ("char *", None), "LPCSTR": ("const char *", None),
}

CPP_KEYWORDS = set("""
alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t
char16_t char32_t class compl concept const consteval constexpr constinit const_cast
continue co_await co_return co_yield decltype default delete do double dynamic_cast else
enum explicit export extern false float for friend goto if inline int long mutable
namespace new noexcept not not_eq nullptr operator or or_eq private protected public
register reinterpret_cast requires return short signed sizeof static static_assert
static_cast struct switch template this thread_local throw true try typedef typeid
typename union unsigned using virtual void volatile wchar_t while xor xor_eq
""".split())


class Unmappable(Exception):
    """A type with no portable spelling; its function stays out of pass 1."""


def module_of(tu):
    return tu.split("/")[0]


class Declarations:
    """Collects what one header needs while rendering its signatures."""

    def __init__(self, scaffold, module):
        self.scaffold = scaffold
        self.module = module
        self.system_includes = set()
        self.fwd_modules = set()
        self.headers = set()

    def qualify(self, name):
        home = self.scaffold.type_home.get(name)
        if home is None:
            raise Unmappable("%s has no home" % name)
        module = module_of(home)
        self.fwd_modules.add(module)
        return name if module == self.module else "%s::%s" % (module, name)

    def type_ref(self, ref, extra_ptr=0):
        ptr = ref.get("ptr", 0) + len(ref.get("array", [])) + extra_ptr
        if ref.get("kind") == "typedef":
            target = self.scaffold.model.types.get(ref["name"], {}).get("target")
            if not target:
                raise Unmappable("typedef %s" % ref["name"])
            return self.type_ref(target, ptr)
        spelled = self.spell(ref.get("kind"), ref["name"], ref.get("header", "?"))
        if ptr and spelled.endswith("*"):
            return spelled + "*" * ptr
        return spelled + (" " + "*" * ptr if ptr else "")

    def spell(self, kind, name, header):
        """The name a type has here, adding the header that declares it to those included."""
        if kind in ("class", "struct", "union", "enum"):
            # A declaration needs only the forward declaration, even by value.
            return self.qualify(name)
        if kind == "funcdef":
            alias = self.scaffold.funcdef_alias.get(name)
            if alias is None:
                raise Unmappable("funcdef %s" % name)
            self.headers.add(alias[1])
            return alias[0]
        if kind not in ("builtin", "system"):
            raise Unmappable("%s type %s" % (kind, name))
        known = BUILTIN_TYPES if kind == "builtin" else {**SYSTEM_TYPES, **BUILTIN_TYPES}
        if name not in known:
            raise Unmappable("builtin %s" % name if kind == "builtin" else "platform type %s (%s.h)" % (name, header))
        spelled, include = known[name]
        if include:
            self.system_includes.add(include)
        return spelled

    def parameters(self, params, variadic):
        used, out = set(), []
        for p in params:
            name = p["name"]
            if name in CPP_KEYWORDS:
                name += "_"
            while name in used:
                name += "_"
            used.add(name)
            spelled = self.type_ref(p["type"])
            out.append(spelled + name if spelled.endswith("*") else "%s %s" % (spelled, name))
        if variadic:
            out.append("...")
        return out

    def types_only(self, params):
        return [self.type_ref(p["type"]) for p in params]

    def signature(self, f):
        """(ret, params, types) for `f`, all or nothing: a function left out as
        unmappable leaves no include or forward declaration behind."""
        saved = set(self.system_includes), set(self.fwd_modules), set(self.headers)
        try:
            ret = self.type_ref(f["ret"])
            params = self.parameters(f.get("params", []), f.get("variadic"))
            types = self.types_only(f.get("params", [])) + (["..."] if f.get("variadic") else [])
        except Unmappable:
            self.system_includes, self.fwd_modules, self.headers = saved
            raise
        return ret, params, types
