# Third-party imports
import pytest

# Local imports
from call_program import Addr, Func, Param, Program, Ref
from ghidra_annotations.annotations.pseudocode import call_sites as cs


@pytest.fixture(name = "prog")
def fixture_prog():
    return Program()


# --- call-site parameter estimates ---------------------------------------------------

def caller(prog, *lines, start = 0x100, conv = "__cdecl"):
    """A caller holding `lines`; returns it and the address of its CALL 0x500."""
    end = prog.asm(start, *lines)
    f = prog.func("caller", start, end, conv = conv)
    call = lines.index("CALL 0x500") + start
    return f, Addr(call)


@pytest.mark.parametrize("lines, cleaned", [
    (["PUSH 1", "PUSH 2", "CALL 0x500", "ADD ESP,0x8", "MOV EAX,1"], 8),
    (["PUSH 1", "CALL 0x500", "MOV EBX,EAX", "ADD ESP,4", "NOP"], 4),
    (["PUSH 1", "CALL 0x500", "ADD ESP,0x8"], 8),                 # nothing after it
    # before a RET or POP it may undo the caller's own frame, when that is no larger
    (["SUB ESP,0x8", "CALL 0x500", "ADD ESP,0x8", "RET"], None),
    (["SUB ESP,0x8", "PUSH 1", "CALL 0x500", "ADD ESP,0xc", "POP EBX"], None),
    (["SUB ESP,EAX", "PUSH 1", "CALL 0x500", "ADD ESP,4", "RET"], None),
    (["SUB ESP,0x14", "PUSH 1", "CALL 0x500", "ADD ESP,4", "POP EBX"], 4),
    (["SUB ESP,0x14", "SUB ESP,0x8", "PUSH 1", "CALL 0x500", "ADD ESP,0xc", "POP EBX"], 12),
    (["SUB EAX,4", "PUSH 1", "CALL 0x500", "ADD ESP,4", "POP EBX"], 4),
    (["PUSH 1", "CALL 0x500", "ADD ESP,4", "RET"], 4),
    (["PUSH 1", "CALL 0x500", "ADD ESP,0x200", "NOP"], None),      # past any argument list
    (["PUSH 1", "CALL 0x500", "ADD ESP,EAX", "NOP"], None),
    (["PUSH 1", "CALL 0x500", "ADD EAX,8", "ADD ESP,8", "NOP"], 8),
    (["CALL 0x500", "PUSH 1", "ADD ESP,4"], None),
    (["CALL 0x500", "JZ 0x900", "ADD ESP,4"], None),
    (["CALL 0x500"] + ["NOP"] * 15 + ["ADD ESP,4"], None),
])
def test_the_forward_scan_reads_the_callers_stack_cleanup(prog, lines, cleaned):
    f, call = caller(prog, *lines)
    assert cs._scan_forward_for_add_esp(prog, call, f) == cleaned


def test_the_forward_scan_stays_in_the_caller(prog):
    f, call = caller(prog, "PUSH 1", "CALL 0x500")
    prog.asm(0x102, "ADD ESP,4")
    assert cs._scan_forward_for_add_esp(prog, call, f) is None
    assert cs._scan_forward_for_add_esp(prog, Addr(0x50), f) is None


def test_the_callers_saved_registers_come_from_entry_pushes_and_any_pop(prog):
    f, _ = caller(prog, "PUSH EBX", "PUSH ESI", "PUSH EAX", "CALL 0x500", "POP EDI", "POP ECX", "POP", "RET")
    prog.instrs.pop(0x107)                               # an address with no instruction
    assert cs._get_caller_prologue_save_regs(f, prog) == {"EBX", "ESI", "EDI"}


@pytest.mark.parametrize("lines", [["PUSH", "CALL 0x500"], ["MOV EAX,1", "CALL 0x500"]])
def test_an_entry_without_a_register_push_saves_nothing(prog, lines):
    f, _ = caller(prog, *lines)
    assert cs._get_caller_prologue_save_regs(f, prog) == set()


def test_declared_stack_bytes_are_dword_aligned_and_skip_registers():
    assert cs._compute_declared_stack_bytes([Param(1), Param(4), Param(8), Param(6), Param(4, register = True)]) == 24


@pytest.mark.parametrize("conv, method", [("__fpureg", "fpu_register"), ("__stk_probe", "no_params")])
def test_register_only_conventions_have_no_stack_arguments(prog, conv, method):
    result = cs.analyze_call_site(prog, Addr(0), None, calling_convention = conv)
    assert result["estimated_params"] == 0 and result["method"] == method


def test_a_cdecl_call_counts_its_cleanup_and_its_register_loads(prog):
    f, call = caller(prog, "MOV EDI,1", "MOV EAX,2", "PUSH 3", "CALL 0x500", "ADD ESP,4", "NOP")
    result = cs.analyze_call_site(prog, call, f, True, "__cdecl")
    # EDI is not EDX
    assert (result["method"], result["reg_params"], result["estimated_params"]) == ("add_esp", ["EAX"], 2)
    assert cs.analyze_call_site(prog, call, f, False, "__cdecl")["estimated_params"] == 1


@pytest.mark.parametrize("lines, conv, regs, stack", [
    # callee-cleaned: PUSHes before the CALL are its arguments
    (["SUB ESP,8", "PUSH 1", "LEA EDX,[ESP]", "PUSH EDX", "CALL 0x500"], "__stdcall", [], 2),
    # the run of saved-register pushes the scan ends on is the caller's prologue; the
    # entry push ends the scan, the one after it is subtracted, those by the CALL count
    (["PUSH EBX", "PUSH ESI", "MOV EBX,1", "PUSH EBX", "PUSH ESI", "CALL 0x500", "POP ESI", "POP EBX", "RET"],
     "__stdcall", [], 2),
    (["PUSH EBX", "PUSH ESI", "PUSH 7", "CALL 0x500", "POP ESI", "POP EBX", "RET"], "__stdcall", [], 1),
    (["PUSH EBX", "MOV EAX,1", "PUSH 2", "PUSH EBX", "PUSH EBX", "CALL 0x500", "POP EBX", "RET"], "__stdcall", [], 3),
    (["AND ESP,0xfffffff8", "PUSH 1", "CALL 0x500"], "__stdcall", [], 1),
    (["MOV EBP,ESP", "PUSH 1", "CALL 0x500"], "__stdcall", [], 1),
    (["MOV EBP,EAX", "PUSH 1", "CALL 0x500"], "__stdcall", [], 1),
    (["SUB EAX,4", "AND EAX,1", "PUSH 1", "CALL 0x500"], "__stdcall", [], 1),
    (["CALL 0x400", "PUSH 1", "CALL 0x500"], "__stdcall", [], 1),
    (["PUSH 9"] + ["NOP"] * 30 + ["PUSH 1", "CALL 0x500"], "__stdcall", [], 1),   # 30 back at most
    (["NOP", "PUSH 2", "JZ 0x900", "PUSH 1", "CALL 0x500"], "__stdcall", [], 2),
    # a PUSH whose POP comes before the CALL saved a register; the one around it is an argument
    (["NOP", "PUSH 2", "PUSH EBX", "XOR EBX,EBX", "POP EBX", "PUSH 1", "CALL 0x500"], "__stdcall", [], 2),
    (["NOP", "PUSH EDI", "PUSH ESI", "POP ESI", "POP EDI", "CALL 0x500"], "__cdecl", [], 0),
    # Watcom: the registers loaded before the CALL, exactly (EBP is not EBX, ESP not ESI)
    (["MOV EBP,1", "MOV EBX,2", "XOR EAX,EAX", "MOVZX EDX,AL", "MOV ECX,[EAX]", "CALL 0x500"],
     "__watcallRegister", ["EAX", "EBX", "ECX", "EDX"], 0),
    (["SUB ESP,4", "MOV ESP,EBP", "MOV EDX,1", "MOV ESI,2", "PUSH 3", "CALL 0x500", "ADD ESP,4", "RET"],
     "__esi", ["ESI"], 1),
])
def test_without_a_cleanup_the_pushes_before_the_call_are_counted(prog, lines, conv, regs, stack):
    f, call = caller(prog, *lines, conv = conv)
    uses_regs = conv not in ("__stdcall", "__cdecl")
    result = cs.analyze_call_site(prog, call, f, uses_regs, conv)
    assert (result["method"], result["reg_params"], result["stack_params"]) == ("push_count", regs, stack)
    assert result["estimated_params"] == len(regs) + stack and result["stack_bytes"] == stack * 4


def test_a_conditional_jump_that_is_itself_a_branch_target_ends_the_scan(prog):
    f, call = caller(prog, "NOP", "PUSH 2", "JZ 0x900", "PUSH 1", "CALL 0x500")
    prog.refs.append(Ref(0x181, 0x102, "DATA"))
    prog.refs.append(Ref(0x180, 0x102, "JUMP"))
    assert cs.analyze_call_site(prog, call, f, False, "__stdcall")["stack_params"] == 1


def test_the_backward_scan_stays_in_the_caller(prog):
    prog.asm(0x0ff, "PUSH 9")
    f, call = caller(prog, "PUSH 1", "CALL 0x500", start = 0x100, conv = "__stdcall")
    prog.funcs[-1].start = 0x200                       # entry elsewhere, so only the body stops it
    assert cs.analyze_call_site(prog, call, f, False, "__stdcall")["stack_params"] == 1
    assert cs.analyze_call_site(prog, Addr(0x50), f, False, "__stdcall") is None


def test_the_register_scan_stops_at_a_call_and_outside_the_caller(prog):
    prog.asm(0x0ff, "MOV ECX,1")
    f, call = caller(prog, "MOV EDX,1", "CALL 0x400", "MOV EBX,2", "MOV EAX,3", "CALL 0x500", start = 0x100)
    assert cs._scan_backward_for_reg_params(prog, call, f, {"EAX", "EBX", "EDX"}) == {"EAX", "EBX"}
    # the ECX load just before the caller is not its
    assert cs._scan_backward_for_reg_params(prog, Addr(0x101), f, {"ECX", "EDX"}) == {"EDX"}
    assert cs._scan_backward_for_reg_params(prog, Addr(0x50), f, {"EAX"}) == set()


@pytest.mark.parametrize("text, regs, loaded", [
    ("MOV EAX,1", {"eax"}, "EAX"), ("LEA ESI,[EBX]", {"ESI"}, "ESI"), ("MOV ESP,EBP", {"ESI"}, None),
    ("MOV EDI,1", {"EDX"}, None), ("PUSH EAX", {"EAX"}, None), ("XOR", {"EAX"}, None)])
def test_a_load_names_its_register_only_when_it_is_that_register(prog, text, regs, loaded):
    prog.asm(0, text)
    instr = prog.instrs[0]
    assert cs._loaded_param_register(instr, instr.mnemonic, regs) == loaded


VTABLES = {"func_to_vtables": {"00000500": [{"class_name": "CA", "vtable_addr": "v1", "offset": 8}]}}


def callee_with_sites(prog, conv, params, sites, extra = None):
    """A callee at 0x500 and one caller per entry of `sites` (its instruction lines)."""
    callee = prog.func("callee", 0x500, 0x510, params = params, conv = conv)
    for i, lines in enumerate(sites):
        start = 0x1000 * (i + 1)
        end = prog.asm(start, *lines)
        prog.func(f"caller{i}", start, end, conv = "__cdecl")
        call = next(v for v in range(start, end) if prog.instrs[v].mnemonic == "CALL")
        prog.refs.append(Ref(call, 0x500))
    prog.refs += extra or []
    return callee


@pytest.mark.parametrize("conv", ["__fpureg", "__mathinternal"])
@pytest.mark.parametrize("vtables, info", [(None, None), ({"func_to_vtables": {}}, None), (VTABLES, True)])
def test_a_register_only_callee_is_skipped(prog, conv, vtables, info):
    callee = callee_with_sites(prog, conv, [Param(4)], [])
    result = cs.estimate_call_site_params(prog, callee, vtables)
    assert (result["confidence"], result["estimated_params"]) == ("skipped", 1)
    assert result.get("vtable_info", {}).get("in_vtable") == info


TWO_PUSH = ["PUSH 1", "PUSH 2", "CALL 0x500", "ADD ESP,8", "NOP"]
ONE_PUSH = ["PUSH 1", "CALL 0x500", "ADD ESP,4", "NOP"]


@pytest.mark.parametrize("conv, params, sites, estimated, confidence, matches", [
    ("__cdecl", [Param(4), Param(4)], [TWO_PUSH] * 3, 2, "high", True),
    ("__cdecl", [Param(4), Param(4)], [TWO_PUSH, TWO_PUSH, ONE_PUSH], 2, "medium", True),
    ("__cdecl", [Param(4), Param(4)], [TWO_PUSH, TWO_PUSH], 2, "high", True),
    ("__cdecl", [Param(8)], [TWO_PUSH], 2, "medium", True),       # a double is two slots
    ("__cdecl", [], [TWO_PUSH] * 3, 2, "high", False),
    ("__cdecl", [], [TWO_PUSH] * 2, 2, "medium", False),
    ("__cdecl", [], [TWO_PUSH, ONE_PUSH], 2, "low", False),
    ("__cdecl", [Param(4)], [], 1, "unknown", True),
    ("__watcallRegister", [Param(4, True), Param(4)], [["NOP", "MOV EAX,1"] + ONE_PUSH], 2, "medium", True),
    ("__weird", [Param(4, True), Param(4)], [["NOP", "MOV EAX,1"] + ONE_PUSH], 2, "medium", True),
])
def test_call_sites_estimate_the_callees_parameter_count(prog, conv, params, sites, estimated, confidence, matches):
    callee = callee_with_sites(prog, conv, params, sites)
    result = cs.estimate_call_site_params(prog, callee)
    assert (result["estimated_params"], result["confidence"], result["matches_declared"]) == (estimated, confidence, matches)
    assert result["call_site_count"] == len(sites) and "vtable_info" not in result


def test_the_stack_bytes_compared_are_those_of_the_agreeing_call_sites(prog):
    # The two agreeing sites pass one register and no stack argument. That most of the
    # other sites load no register says nothing about them.
    loads = ["NOP", "MOV EAX,1", "CALL 0x500"]
    callee = callee_with_sites(prog, "__weird", [], [
        ["NOP", "CALL 0x500"], loads, loads, ["NOP", "PUSH 1", "PUSH 2", "CALL 0x500"],
        ["NOP", "PUSH 1", "PUSH 2", "PUSH 3", "CALL 0x500"]])
    result = cs.estimate_call_site_params(prog, callee)
    assert (result["estimated_params"], result["matches_declared"]) == (1, True)


def test_only_direct_calls_from_other_functions_count_and_vtables_are_noted(prog):
    callee = callee_with_sites(prog, "__cdecl", [Param(4)], [ONE_PUSH],
                               extra = [Ref(0x501, 0x500), Ref(0x9000, 0x500), Ref(0x1000, 0x500, "DATA")])
    # a call site with no instruction is dropped
    prog.funcs.append(Func("ghost", 0x7000, 0x7010))
    prog.refs.append(Ref(0x7000, 0x500))
    result = cs.estimate_call_site_params(prog, callee, VTABLES)
    assert result["call_site_count"] == 1 and result["call_sites"][0]["caller"] == "caller0"
    assert result["vtable_info"]["entries"] == [{"class_name": "CA", "vtable_addr": "v1", "offset": 8}]
    assert "vtable_info" not in cs.estimate_call_site_params(prog, callee, {"func_to_vtables": {}})


def test_at_most_fifty_call_sites_are_read(prog):
    callee = callee_with_sites(prog, "__cdecl", [Param(4)], [ONE_PUSH] * 52)
    result = cs.estimate_call_site_params(prog, callee)
    assert result["call_site_count"] == 50 and len(result["call_sites"]) == 10
