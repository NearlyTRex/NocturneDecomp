"""Assembly listings in the two forms the suspect detectors read."""

# Third-party imports
import pytest


# The two listing forms the detectors read: the export's rich text and the .asm on disk


def export_form(*lines):
    """Rich listing: 'ADDR: INSTR' becomes '// ADDR: INSTR', a note '//   NOTE'."""
    return "\n".join(f"// {ln}" if ln[:8].isalnum() and ln[8:9] == ":" else f"//   {ln}" for ln in lines)


def disk_form(*lines):
    """On-disk listing: 'ADDR: INSTR' becomes 'INSTR ; ADDR', a note ';   NOTE'."""
    out = []
    for ln in lines:
        if ln[:8].isalnum() and ln[8:9] == ":":
            out.append(f"    {ln[10:]:<35} ; {ln[:8]}")
        else:
            out.append(f"        ;   {ln}")
    return "\n".join(out)


FORMS = pytest.mark.parametrize("form", [export_form, disk_form])


def cave(pairs, start = 0x401000):
    """`pairs` dword copies out of [ESI] into [EDI], each copy's first line labelled."""
    lines = []
    for k in range(pairs):
        addr = start + 6 * k
        src = f" + {4 * k:#x}" if k else ""
        lines += [f"{addr:08x}: MOV ECX,dword ptr [ESI{src}]", f"Label: LAB_{addr:08x}",
                  f"{addr + 3:08x}: MOV dword ptr [EDI{src}],ECX"]
    return lines


def function(*body):
    """The decompile of a function with the body's lines."""
    return "void f(void)\n{\n" + "\n".join(f"  {ln}" for ln in body) + "\n}"
