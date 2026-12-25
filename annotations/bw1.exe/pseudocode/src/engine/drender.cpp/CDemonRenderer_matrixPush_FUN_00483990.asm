; *****************************************************************************
;                               FUNCTION
; *****************************************************************************
; void __cdecl engine_drender_cpp_CDemonRenderer_matrixPush_FUN_00483990(CDemonRenderer *this_ptr)
;
; Parameters:
; CDemonRenderer * Stack[0x4]:4   this_ptr
;
; XREF[1]:
;   core_dcamera.cpp_CDemonCamera_isBoundingBoxVisible_FUN_00452de0 at 00452e0d
;
; Called Functions:
;   engine_matrix.c_matrixPush_FUN_005083b0
;
; *****************************************************************************

section .text

    CALL engine_matrix.c_matrixPush_FUN_005083b0 ; 00483990
        ;   XREF to: 005083b0 (UNCONDITIONAL_CALL)  ; void engine_matrix.c_matrixPush_FUN_005083b0()
        ;   Label: engine_drender.cpp_CDemonRenderer_matrixPush_FUN_00483990
    RET                                 ; 00483995

