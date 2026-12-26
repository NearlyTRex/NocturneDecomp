"""What the generated header of one of the recreation's classes declares."""

import collections
import re

from declared_functions import (
    DeclaredClass, is_copy_assignment, is_trivial, parameter_key, pointer_join, signature_key
)
from scaffold_declarations import CPP_KEYWORDS, Declarations, Unmappable, module_of


def is_destructor(method):
    return re.match(r"^dtor\d*$", method) is not None


def is_constructor(method):
    return re.match(r"^ctor\d*$", method) is not None


class ClassHeader:
    """What the header of one class declares."""

    def __init__(self, scaffold, cls, polymorphic):
        self.scaffold, self.model, self.report = scaffold, scaffold.model, scaffold.report
        self.cls = cls
        self.path = scaffold.header_files[cls]
        self.module = module_of(self.path)
        self.decls = Declarations(scaffold, self.module)
        self.parent = self.model.parent(cls)
        if self.parent and self.parent not in scaffold.header_files:
            self.report["parent outside the scaffold"].append("%s : %s" % (cls, self.parent))
            self.parent = None
        self.base_spelled = None
        if self.parent:
            self.decls.headers.add(scaffold.header_files[self.parent])
            self.base_spelled = self.decls.qualify(self.parent)
        self.is_poly = cls in polymorphic
        self.overrides_dtor = self.is_poly and self.parent in polymorphic

        self.ctors, self.virtuals, self.plain = [], [], []
        self.has_dtor = self.has_copy_ctor = False
        # The declarations made, by name and parameter types
        self.seen = set()
        handled = self.add_virtuals()
        above = scaffold.virtuals_above(cls)
        for f in sorted(scaffold.methods.get(cls, []), key=lambda f: f["addr"]):
            if f["addr"] not in handled:
                self.add_method(f, above)
        # The base virtuals' names that the class's own methods would hide
        self.unhidden = sorted({e["name"] for e in self.plain} & set(above) - {e["name"] for e in self.virtuals})
        self.report_shared_names()

    def entry(self, f, name=None, virtual=None):
        """How a function is declared, None (and reported) when it can't be."""
        name = name or f["method"]
        if name in CPP_KEYWORDS:
            self.report["name is a C++ keyword (rename in Ghidra)"].append(f["name"])
            return None
        try:
            ret, params, types = self.decls.signature(f)
        except Unmappable as exc:
            self.report["left out: unmappable type"].append("%s (%s)" % (f["name"], exc))
            return None
        return {"name": name, "ret": ret, "params": params, "types": types,
                "static": not f.get("receiver"), "virtual": virtual, "addr": f["addr"]}

    def declared_slots(self):
        """(key in Scaffold.virtual_decl, the slot, its implementation, how it is declared) of
        each slot this class introduces or overrides."""
        for slot in self.scaffold.vtable_of.get(self.cls, {}).get("slots", []):
            key = (self.scaffold.introducer(self.cls, slot["offset"]), slot["offset"])
            f = self.scaffold.slot_method(slot)
            # A foreign slot is a body shared with a sibling class; it is still
            # this class's override.
            own = f if f is not None and (f.get("cls") == self.cls or slot.get("foreign")) else None
            kind = self.slot_kind(slot, key[0], own)
            if kind and key not in self.scaffold.editor_slots:
                yield key, slot, f, kind

    def slot_kind(self, slot, introducer, own):
        """How the class declares a slot: 'pure', 'virtual', 'override', or None when it doesn't.
        `own` is the class's implementation of it."""
        if slot.get("pure"):
            return "pure" if introducer == self.cls else None
        if own is None or is_destructor(own["method"]):
            return None
        if introducer == self.cls:
            return "virtual"
        return "override" if own["addr"] in self.model.in_scope else None

    def add_virtuals(self):
        """Declare every slot this class introduces or overrides, named and typed
        once per hierarchy by plan_virtuals. Returns the implementations' addresses."""
        handled = set()
        for key, slot, f, kind in self.declared_slots():
            if key not in self.scaffold.virtual_decl:
                self.report["virtual slot with no usable signature"].append("%s+%d" % (self.cls, slot["offset"]))
                continue
            name, source = self.scaffold.virtual_decl[key]
            if f is not None:
                handled.add(f["addr"])
                if kind == "override" and f["method"] == name and signature_key(f) != signature_key(source):
                    self.report["override typed differently from its base (Ghidra signature)"].append(
                        "%s vs %s" % (f["name"], source["name"]))
            entry = self.entry(source, name=name, virtual=kind)
            if entry:
                self.seen.add((entry["name"], tuple(entry["types"])))
                self.virtuals.append(entry)
        return handled

    def is_compiler_generated(self, f):
        """True for the specials left to the compiler: a default constructor or destructor
        that only returns `this`, and a copy constructor or assignment that copies member by
        member without calling anything."""
        if f["addr"] in self.model.copy_ctors and not f.get("calls"):
            return True
        is_default = is_destructor(f["method"]) or (is_constructor(f["method"]) and not f.get("params"))
        return is_copy_assignment(f) or (is_default and is_trivial(f))

    def add_method(self, f, above):
        """Declare a method that fills no slot. `above` is virtuals_above() of the class."""
        method = f["method"]
        if parameter_key(f) in above.get(method, ()):
            # Outside the vtable in the binary, but C++ would make it an override.
            self.report["non-virtual with a base virtual's signature, left out (rename in Ghidra)"].append(f["name"])
            return
        if self.is_compiler_generated(f):
            return
        if is_constructor(method):
            self.add_overload(self.ctors, f)
            return
        is_copy = f["addr"] in self.model.copy_ctors and not is_destructor(method)
        self.has_dtor |= is_destructor(method)
        self.has_copy_ctor |= is_copy
        if not is_copy and not is_destructor(method) and self.model.is_public(f):
            self.add_overload(self.plain, f)

    def add_overload(self, entries, f):
        """Add a function's declaration to the entries, unless the same one is already made."""
        entry = self.entry(f)
        if entry is None:
            return
        # Constructors are numbered in Ghidra, and all share the class's name
        key = ("ctor" if entries is self.ctors else entry["name"], tuple(entry["types"]))
        if key not in self.seen:
            self.seen.add(key)
            entries.append(entry)

    def report_shared_names(self):
        """Report the methods that share a base virtual's name. One that calls the base
        implementation is a wider overload, not a misnamed override."""
        ancestors = self.model.ancestors(self.cls)
        for name in self.unhidden:
            base_impls = {f["addr"] for key, (n, _) in self.scaffold.virtual_decl.items()
                          if n == name and key[0] in ancestors for f in self.scaffold.virtual_impls[key]}
            calls = {c for f in self.scaffold.methods.get(self.cls, []) if f["method"] == name for c in f.get("calls", [])}
            if not calls & base_impls:
                self.report["method shares a base virtual's name (check in Ghidra)"].append("%s::%s" % (self.cls, name))

    def using_lines(self):
        """The base's names brought in, and the class's function type aliases, each followed by a blank line."""
        lines = []
        if self.parent and self.unhidden:
            lines = ["    using %s::%s;" % (self.base_spelled, name) for name in self.unhidden] + [""]
        for alias_name, (alias, header) in sorted(self.scaffold.funcdef_alias.items()):
            if header == self.path and alias.startswith(self.cls + "::"):
                lines.append("    " + self.scaffold.funcdef_using(self.decls, alias_name, alias.split("::", 1)[1]))
        return lines + [""] if lines else []

    def special_lines(self):
        """The constructors, copy operations and destructor."""
        lines = []
        for e in self.ctors:
            explicit = "explicit " if len(e["params"]) == 1 and e["params"][0] != "..." else ""
            lines.append("    %s%s(%s);" % (explicit, self.cls, ", ".join(e["params"])))
        if self.has_copy_ctor:
            # A copy that does real work needs a matching assignment; the
            # original's implicit one copied member by member.
            lines.append("    %s(const %s &other);" % (self.cls, self.cls))
            lines.append("    %s &operator=(const %s &other);" % (self.cls, self.cls))
        if self.overrides_dtor:
            lines.append("    ~%s() override;" % self.cls)
        elif self.is_poly:
            lines.append("    virtual ~%s();" % self.cls)
        elif self.has_dtor:
            lines.append("    ~%s();" % self.cls)
        return lines

    def member_lines(self):
        """The lines between the class's braces."""
        lines = self.using_lines() + self.special_lines()
        if lines and (self.virtuals or self.plain):
            lines.append("")
        for e in self.virtuals:
            head = "" if e["virtual"] == "override" else "virtual "
            tail = {"override": " override", "pure": " = 0"}.get(e["virtual"], "")
            lines.append("    %s%s%s(%s)%s;" % (head, pointer_join(e["ret"]), e["name"], ", ".join(e["params"]), tail))
        if self.virtuals and self.plain:
            lines.append("")
        for e in self.plain:
            head = "static " if e["static"] else ""
            lines.append("    %s%s%s(%s);" % (head, pointer_join(e["ret"]), e["name"], ", ".join(e["params"])))
        return lines

    def definition(self, lines):
        """The class around its member lines."""
        keyword = "struct" if self.model.types[self.cls]["kind"] == "struct" else "class"
        inheritance = " : public %s" % self.base_spelled if self.parent else ""
        access = ["public:"] if lines and keyword == "class" else []
        return ["%s %s%s {" % (keyword, self.cls, inheritance), *access, *lines, "};"]

    def declared(self):
        """What the class's test checks."""
        # Names brought in by `using` are overloaded too, so tests must pick one.
        members = self.virtuals + self.plain
        names = collections.Counter(e["name"] for e in members) + collections.Counter(self.unhidden)
        return DeclaredClass(self.cls, self.parent, self.base_spelled, self.is_poly,
                             any(e["virtual"] == "pure" for e in self.virtuals), self.ctors, members, names)
