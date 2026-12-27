# A tiny program: addresses, instructions, references, functions and data,
# for the code that reads a function's calls and globals

class Addr:
    def __init__(self, value):
        self.value = value

    def __str__(self):
        return f"{self.value:08x}"

    def __eq__(self, other):
        return isinstance(other, Addr) and other.value == self.value

    def __hash__(self):
        return hash(self.value)


class Body:
    def __init__(self, start, end):
        self.start, self.end = start, end

    def contains(self, addr):
        return self.start <= addr.value < self.end

    def getAddresses(self, forward):
        return [Addr(v) for v in range(self.start, self.end)]


class Instr:
    def __init__(self, listing, value, text):
        self.listing, self.value = listing, value
        mnemonic, _, operands = text.partition(" ")
        self.mnemonic = mnemonic
        self.operands = [o.strip() for o in operands.split(",")] if operands else []

    def getAddress(self):
        return Addr(self.value)

    def getMnemonicString(self):
        return self.mnemonic

    def getDefaultOperandRepresentation(self, i):
        return self.operands[i] if i < len(self.operands) else None

    def getNext(self):
        return self.listing.instrs.get(self.value + 1)

    def getPrevious(self):
        return self.listing.instrs.get(self.value - 1)

    def getReferenceIteratorTo(self):
        return iter(self.listing.getReferencesTo(self.getAddress()))


class RefType:
    def __init__(self, kind):
        self.kind = kind

    def isCall(self):
        return self.kind == "CALL"

    def isJump(self):
        return self.kind == "JUMP"

    def __str__(self):
        return self.kind


class Ref:
    def __init__(self, src, dst, kind = "CALL"):
        self.src, self.dst, self.kind = Addr(src), Addr(dst), RefType(kind)

    def getFromAddress(self):
        return self.src

    def getToAddress(self):
        return self.dst

    def getReferenceType(self):
        return self.kind


class Func:
    def __init__(self, name, start, end, params = (), conv = "__cdecl", varargs = False):
        self.name, self.body, self.params = name, Body(start, end), list(params)
        self.conv, self.varargs, self.start = conv, varargs, start

    def getName(self):
        return self.name

    def getEntryPoint(self):
        return Addr(self.start)

    def getBody(self):
        return self.body

    def getParameters(self):
        return self.params

    def getCallingConventionName(self):
        return self.conv

    def hasVarArgs(self):
        return self.varargs


class Param:
    def __init__(self, size, register = False):
        self.size, self.register = size, register

    def isRegisterVariable(self):
        return self.register

    def getDataType(self):
        return self

    def getLength(self):
        return self.size


class Symbol:
    def __init__(self, name, external = False):
        self.name, self.external = name, external

    def getName(self):
        return self.name

    def isExternal(self):
        return self.external


class Program:
    """Listing, references, functions and symbols, all in one."""

    def __init__(self):
        self.instrs, self.funcs, self.refs, self.data, self.symbols = {}, [], [], {}, {}
        self.program = self

    def asm(self, start, *lines):
        for i, text in enumerate(lines):
            self.instrs[start + i] = Instr(self, start + i, text)
        return start + len(lines)

    def func(self, name, start, end, **kw):
        f = Func(name, start, end, **kw)
        self.funcs.append(f)
        return f

    # program
    def getListing(self):
        return self

    def getReferenceManager(self):
        return self

    def getFunctionManager(self):
        return self

    def getSymbolTable(self):
        return self

    # listing
    def getInstructionAt(self, addr):
        return self.instrs.get(addr.value)

    def getInstructions(self, body, forward):
        return [self.instrs[v] for v in sorted(self.instrs) if body.contains(Addr(v))]

    def getDefinedDataAt(self, addr):
        return self.data.get(addr.value)

    # references
    def getReferencesTo(self, addr):
        return [r for r in self.refs if r.dst == addr]

    def getReferencesFrom(self, addr):
        return [r for r in self.refs if r.src == addr]

    # functions
    def getFunctionContaining(self, addr):
        return next((f for f in self.funcs if f.body.contains(addr)), None)

    def getFunctionAt(self, addr):
        return next((f for f in self.funcs if f.start == addr.value), None)

    # symbols
    def getPrimarySymbol(self, addr):
        return self.symbols.get(addr.value)


class Data:
    def __init__(self, type_name, value = None, string = False, typed = True):
        self.type_name, self.value, self.string, self.typed = type_name, value, string, typed

    def getDataType(self):
        return self if self.typed else None

    def getName(self):
        return self.type_name

    def hasStringValue(self):
        return self.string

    def getValue(self):
        return self.value
