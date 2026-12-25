# Function prototypes: their calling conventions, the types they name, and the headers that declare them

import re
from ghidra_annotations.util.log import log_info
from ghidra_annotations.annotations.pseudocode.basetypes import type_includes
from ghidra_annotations.annotations.pseudocode.functions import _detect_format_attribute


_WORD_RE = re.compile(r'\b[A-Za-z_][A-Za-z0-9_]*\b')
CALLING_CONVENTIONS = {'__cdecl', '__stdcall', '__watcallStack', '__fastcall', '__thiscall'}


def insert_calling_convention(signature, convention):
    """Insert calling convention into a function signature.

    Takes a signature like "void funcname(int x)" and returns
    "void __convention funcname(int x)".

    Args:
        signature: The function signature string
        convention: The calling convention name (e.g., "__watcallRegister")

    Returns:
        Signature with calling convention inserted after return type
    """
    if not convention or not signature:
        return signature

    # The signature format is: "return_type [modifiers] func_name(params)"
    # We need to find where the function name starts (last word before '(')
    # and insert the convention before it

    # Find the opening parenthesis
    paren_idx = signature.find('(')
    if paren_idx == -1:
        return signature

    # Get the part before the parenthesis
    prefix = signature[:paren_idx].rstrip()
    params = signature[paren_idx:]

    # Find the last space - the function name is after it
    last_space_idx = prefix.rfind(' ')
    if last_space_idx == -1:
        # No space found, signature might just be "funcname()"
        return convention + " " + signature

    # Split into return type part and function name
    return_type_part = prefix[:last_space_idx + 1]  # Include trailing space
    func_name = prefix[last_space_idx + 1:]

    # Check if calling convention is already in the signature
    # (some signatures may already include it)
    if convention in return_type_part:
        return signature

    # Insert calling convention between return type and function name
    return return_type_part + convention + " " + func_name + params


def extract_types_from_signature(signature):
    """Extract type names from a function signature.

    Args:
        signature: Function signature string

    Returns:
        Set of type names found in the signature
    """
    types_found = set()

    # Remove the function name and get just the types
    # Signature format: "return_type func_name(param_type1 param1, param_type2 param2, ...)"

    # Common primitive types and modifiers to skip
    primitives = {
        'void', 'int', 'char', 'short', 'long', 'float', 'double',
        'signed', 'unsigned', 'const', 'volatile', 'static', 'extern',
        'bool', 'size_t', 'ssize_t', 'ptrdiff_t', 'wchar_t',
    }

    # Extract all potential type identifiers (words that aren't primitives)
    # Match word boundaries but handle pointer/reference markers
    words = re.findall(r'\b([A-Za-z_][A-Za-z0-9_]*)\b', signature)

    for word in words:
        # Skip primitives and common modifiers
        if word.lower() in primitives or word in primitives:
            continue
        # Skip calling conventions (anything starting with double underscore)
        if word.startswith('__'):
            continue
        # Skip parameter names (heuristic: lowercase single words after type)
        # Skip function names (contain FUN_ or are the declared name)
        if 'FUN_' in word or word.startswith('param') or word.startswith('local'):
            continue
        # Skip common C types
        if word in {'NULL', 'TRUE', 'FALSE', 'nullptr'}:
            continue
        # This might be a custom type
        types_found.add(word)

    return types_found


def _find_funcdef_params(signature, funcdef_types):
    """The indices of the parameters whose type is a funcdef (function typedef).

    They can be replaced with template type parameters, which lets callers pass
    function pointers with compatible-but-not-identical signatures (e.g., a
    factory returning CAmmo* where CDemonActor_FactoryFunc* = void*(*)(void) is
    expected).
    """
    # The last word is the parameter's name, the ones before its type
    return [i for i, param in enumerate(_split_signature(signature)[1].split(','))
            if any(word in funcdef_types for word in _WORD_RE.findall(param)[:-1])]


def _split_signature(signature):
    """(what comes before the parameters, the parameters), both empty without parentheses."""
    start, end = signature.find('('), signature.rfind(')')
    if start == -1 or end == -1:
        return "", ""
    return signature[:start].strip(), signature[start + 1:end].strip()


def _generate_template_prototype(signature, funcdef_param_indices):
    """Generate a template inline function from a signature with funcdef params.

    Replaces funcdef-typed parameters with template type parameters so the
    function accepts any function pointer type. The body is a no-op stub
    (returns a zero/null value) since these are only used for -fsyntax-only
    compilation checking.

    Args:
        signature: Function signature string (without trailing semicolon)
        funcdef_param_indices: List of parameter indices to template-ize

    Returns:
        Multi-line string with the template function definition
    """
    before_params, params_str = _split_signature(signature)

    # "ReturnType [*] [__convention] func_name"; an inline template function takes no convention
    *return_parts, func_name = before_params.split()
    return_type = " ".join(p for p in return_parts if p not in CALLING_CONVENTIONS) or "void"

    template_params = []
    new_params = []
    # The forwarding call casts each template-typed arg back to the original
    # funcdef type. The extern declaration (emitted just above this template)
    # has the canonical types; the template just adapts the caller's specific
    # function-pointer type via a C-style cast.
    args = []
    for i, param in enumerate(params_str.split(',')):
        param = param.strip()
        words = _WORD_RE.findall(param)
        name = words[-1] if words else "p%d" % i
        if i in funcdef_param_indices:
            template_params.append("T_func%d" % len(template_params))
            new_params.append("%s %s" % (template_params[-1], name))
            # "CDemonActor_FactoryFunc *factor_func" without its name
            args.append("(%s)%s" % (re.sub(r'\b' + re.escape(name) + r'\s*$', '', param).strip(), name))
        else:
            new_params.append(param)
            args.append(name)

    return "\n".join([
        "template<%s>" % ", ".join("typename %s" % name for name in template_params),
        "inline %s %s(%s) {" % (return_type, func_name, ",".join(new_params)),
        "    %s%s(%s);" % ("" if return_type == "void" else "return ", func_name, ", ".join(args)),
        "}",
    ])


def _format_attribute(signature):
    """The printf/scanf format attribute of a variadic function, empty for any other."""
    before_params, params_str = _split_signature(signature)
    return _detect_format_attribute(params_str, before_params.split()[-1]) if before_params else ""


def _prototype_lines(signature, funcdef_types):
    """The declaration of a function, and a template that forwards to it when it takes a funcdef.

    The extern declaration lets the linker resolve to the real implementation;
    the template casts the caller's function-pointer args to the declared types.
    """
    funcdef_param_indices = _find_funcdef_params(signature, funcdef_types)
    if funcdef_param_indices:
        return [signature + ";", _generate_template_prototype(signature, funcdef_param_indices)]
    return [signature + _format_attribute(signature) + ";"]


def generate_prototypes_header_file(functions_list, range_key="", type_to_path_map=None):
    """Generate a header file with function prototype declarations.

    For functions whose parameters use funcdef types (function definition
    typedefs), generates template inline stubs instead of extern declarations.
    This allows callers to pass function pointers with compatible but
    not-identical signatures, which C++ would otherwise reject (e.g.,
    CAmmo*(*)(void) passed where void*(*)(void) is expected).

    Args:
        functions_list: List of function entries for this range
        range_key: Optional range key for organization
        type_to_path_map: Optional map of type names to header paths for includes

    Returns:
        Header file content as a string
    """
    type_to_path_map = type_to_path_map or {}
    type_names = set().union(*(extract_types_from_signature(func['signature']) for func in functions_list))
    includes = type_includes(type_names, type_to_path_map) if type_to_path_map else []

    content = ["#pragma once"]
    if includes:
        content += ["", "// Dependencies"] + includes
    content += [
        "",
        "// =============================================================================",
        "// FUNCTION PROTOTYPES" + (" - Range %s" % range_key if range_key else ""),
        "// =============================================================================",
        "",
    ]
    if not functions_list:
        return "\n".join(content + ["// No functions in this range", ""])

    # The function types, and a pointer to one that is defined outside
    # types/funcdefs/ (in a system/ header)
    funcdef_types = {name for name, path in type_to_path_map.items() if 'funcdefs/' in path} | {'QSORT_COMPARATOR'}

    # Sort by address for consistent output
    for func in sorted(functions_list, key=lambda f: f['address']):
        content += _prototype_lines(func['signature'].strip().removesuffix(';').strip(), funcdef_types)
    return "\n".join(content + [""])


# Mapping of CRT categories to standard C/C++ headers
CRT_CATEGORY_HEADERS = {
    'stdio': '<cstdio>',
    'stdlib': '<cstdlib>',
    'string': '<cstring>',
    'memory': '<cstring>',  # memory.h functions are typically in string.h
    'math': '<cmath>',
    'ctype': '<cctype>',
    'time': '<ctime>',
    'io': '<cstdio>',  # Most io.h functions have stdio equivalents
}

# The C library headers most programs need
COMMON_CRT_HEADERS = {
    '<cstdarg>', '<cstdio>', '<cstdlib>', '<cstring>', '<cmath>', '<cctype>', '<ctime>', '<cerrno>',
}

CRT_HEADING = """#pragma once

// =============================================================================
// C RUNTIME LIBRARY HEADERS
// =============================================================================
//
// Auto-generated header that includes standard C library headers based on
// which CRT functions are used in the decompiled code.
//
// The CRT function transform in transforms.py converts CRT wrapper calls
// like crt_stdio_c_fread_FUN_005fd990() to standard calls like fread().
// This header provides the declarations for those standard functions.
//
// Implementations are in shims/watcom/crt.cpp.
//
// =============================================================================

// Standard C library headers (C++ style)"""

# The CRT functions the binary calls, as the shims declare them. No host
# <sys/stat.h> or <utime.h> for the file status ones: both prototypes are
# satisfied by our own types -- WatcomStat comes from system/watcom.h and _utime
# takes a void* -- so the host headers would only supply names nothing uses.
# They also actively collide on Windows, where <sys/stat.h> carries `#define
# _stat _stat64i32` and <utime.h> its own _utimbuf.
CRT_SECTIONS = {
    "String Comparison": """
extern int _strcmp(char* s1, char* s2);
extern int _stricmp(char* s1, char* s2);
extern int _strnicmp(char* s1, char* s2, size_t n);

#ifndef _MSC_VER
#define stricmp _stricmp
#define strnicmp _strnicmp
#endif // _MSC_VER
""",
    "Compiler Builtins": """
#define builtin_strncpy(dst, src, n) strncpy(dst, src, n)
""",
    "String Conversion": """
extern char* strupr(char* s);
extern char* strlwr(char* s);
extern double _strtod(const char* str);

#ifndef _MSC_VER
#define _strupr strupr
#define _strlwr strlwr
#endif // _MSC_VER
""",
    "Path Manipulation": """
extern void splitpath(const char* path, char* drive, char* dir, char* fname, char* ext);
extern void makepath(char* path, const char* drive, const char* dir, const char* fname, const char* ext);

#ifndef _MSC_VER
#define _splitpath splitpath
#define _makepath makepath
#endif // _MSC_VER
""",
    "File Manipulation": """
struct _FILE;  // Forward declaration (defined in system/stdio.h)

extern FILE* _FILE_to_FILE(_FILE* f);

extern _FILE* _fopen(const char* filename, const char* mode);
extern int _fclose(_FILE* f);
extern int _fflush(_FILE* f);
extern int _feof(_FILE* f);
extern int _ferror(_FILE* f);
extern long _ftell(_FILE* f);
extern void _rewind(_FILE* f);
extern int _fgetc(_FILE* f);
extern int _fputc(int c, _FILE* f);
extern int _ungetc(int c, _FILE* f);
extern char* _fgets(char* s, int n, _FILE* f);
extern int _fputs(const char* s, _FILE* f);
extern size_t _fread(void* ptr, size_t size, size_t count, _FILE* f);
extern size_t _fwrite(const void* ptr, size_t size, size_t count, _FILE* f);
extern int _fseek(_FILE* f, long offset, int whence);
extern int _fsetpos(_FILE* f, const fpos_t* pos);
extern int _fgetpos(_FILE* f, fpos_t* pos);
extern int _setvbuf(_FILE* f, char* buf, int mode, size_t size);
extern void _setbuf(_FILE* f, char* buf);
__attribute__((format(printf, 2, 3)))
extern int _fprintf(_FILE* f, const char* format, ...);
__attribute__((format(scanf, 2, 3)))
extern int _fscanf(_FILE* f, const char* format, ...);
extern _FILE* _freopen(const char* filename, const char* mode, _FILE* stream);
extern int _remove(const char* filename);
extern int _rename(const char* old_filename, const char* new_filename);
""",
    "Printf/Scanf Type Bridges": """//
// Ghidra uses va_list_t (struct { char* args; }) instead of va_list,
// and some callers pass undefined1* (unsigned char*) buffers.
// These wrappers bridge the Ghidra types to standard C types.
//

#include "system/stdarg.h"  // For va_list_t

extern int _vsprintf(char* buffer, const char* format, va_list_t args);
__attribute__((format(printf, 2, 3)))
extern int _sprintf(void* buffer, const char* format, ...);
""",
    "String Type Bridges": """
extern char* _strncpy(void* dest, const void* src, size_t count);
""",
    "Time Manipulation": """
struct _tm;  // Forward declaration

extern time_t _mktime(_tm* t);
extern _tm* _localtime(const void* timer);
extern time_t _time(time_t* timer);
extern char* _asctime(_tm* timeptr);
extern size_t _strftime(char* dest_buffer, size_t buffer_size, const char* format_string, _tm* time_ptr);
""",
    "Sorting": """//
// Templated to accept any comparator function pointer type, since Ghidra
// types comparators with specific param types (e.g., int(SFace**, SFace**))
// instead of the generic int(void*, void*) that qsort expects. Every such
// comparator takes two pointers and returns int, so the cast is ABI-safe.
//

template<typename CompFunc>
inline void _qsort(void* base, size_t num, size_t size, CompFunc compar) {
    qsort(base, num, size, reinterpret_cast<int (*)(const void*, const void*)>(compar));
}
""",
    "File Status / Timestamps": """
extern int getFileStat(const char* path, struct WatcomStat* buf);
extern int _utime(const char* path, void* times);
""",
}


def _crt_declarations():
    rule = "// " + "-" * 75
    return "\n".join("%s\n// %s\n%s\n%s" % (rule, title, rule, body) for title, body in CRT_SECTIONS.items())


def generate_crt_header(functions_to_process):
    """Generate system/crt.h: the C library headers the program's CRT functions need, and their wrappers.

    Args:
        functions_to_process: List of Ghidra Function objects to analyze

    Returns:
        String content of the system/crt.h header
    """
    # Pattern: crt_{category}_c_{funcname}_FUN_{addr}, e.g. 'stdio', 'string'
    names = [func.getName().split('_') for func in functions_to_process]
    categories = {parts[1] for parts in names if parts[0] == 'crt' and len(parts) >= 4}
    headers = COMMON_CRT_HEADERS | {CRT_CATEGORY_HEADERS[c] for c in categories if c in CRT_CATEGORY_HEADERS}
    log_info("Generated CRT header with %d includes for %d categories" % (len(headers), len(categories)))
    return "\n".join([CRT_HEADING] + ["#include %s" % header for header in sorted(headers)] + [_crt_declarations()])
