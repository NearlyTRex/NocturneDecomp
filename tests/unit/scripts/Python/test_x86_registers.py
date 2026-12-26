# Third-party imports
import pytest

# Local imports
import x86_registers as xr


@pytest.mark.parametrize("operands, register", [
    ("EAX,0x1", "EAX"), ("eax", "EAX"), ("BL,0x1", "EBX"), ("SI,AX", "ESI"),
    ("dword ptr [EAX],EBX", None), ("ESP,0x4", None), ("ST0", None), ("", None)])
def test_a_write_changes_the_whole_register(operands, register):
    assert xr.written_register(operands) == register
