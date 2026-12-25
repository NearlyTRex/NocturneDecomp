; *****************************************************************************
;                               FUNCTION
; *****************************************************************************
; void __cdecl core_fire_cpp_CShell_render_FUN_0049b6f0(CShell *this_ptr)
;
; Parameters:
; CShell *         Stack[0x4]:4   this_ptr
;
; Referenced Globals:
;   float g_FLOAT_005f64e4 = 256
;   CDemonRenderer* g_CDemonRenderer_PTR_0060b280 = 01ba5c50
;   CDemonSet* g_CDemonSetPtr = 01e661b8
;   CDemonCamera* g_CurrentSceneCamera
;   CDemonRenderer g_CDemonRenderer_01ba5c50
;   CDemonSet g_CDemonSetInstance
;   CVector3f g_ZeroVector
;
; Called Functions:
;   core_dmodel.cpp_CKeyFramedModel_prepareForRender_FUN_0044e6a0
;   core_set.cpp_CDemonSet_setLightingParameters_FUN_00530980
;   engine_drender.cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350
;   engine_drender.cpp_CDemonRenderer_depthTest_FUN_0046cad0
;   engine_drender.cpp_CDemonRenderer_isShadowPass_FUN_0046b960
;   engine_drender.cpp_CDemonRenderer_matrixPop_FUN_0046b4a0
;   engine_drender.cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0
;   engine_special.cpp_transformPoint_FUN_0055d9ec
;
; *****************************************************************************

section .text

    PUSH EBX                            ; 0049b6f0
        ;   Label: core_fire.cpp_CShell_render_FUN_0049b6f0
    PUSH ESI                            ; 0049b6f1
    PUSH EDI                            ; 0049b6f2
    PUSH EBP                            ; 0049b6f3
    SUB ESP,0xc                         ; 0049b6f4
    MOV ESI,dword ptr [ESP + 0x20]      ; 0049b6f7
    FLD float ptr [ESI + 0x24]          ; 0049b6fb
    FLDZ                                ; 0049b6fe
    FCOMPP                              ; 0049b700
    FNSTSW AX                           ; 0049b702
    SAHF                                ; 0049b704
    JC 0x0049b70f                       ; 0049b705
        ;   XREF to: 0049b70f (CONDITIONAL_JUMP)  ; LAB_0049b70f
    ADD ESP,0xc                         ; 0049b707
        ;   Label: LAB_0049b707
    POP EBP                             ; 0049b70a
    POP EDI                             ; 0049b70b
    POP ESI                             ; 0049b70c
    POP EBX                             ; 0049b70d
    RET                                 ; 0049b70e
    MOV EDI,dword ptr [0x0060b280]      ; 0049b70f | g_CDemonRenderer_PTR_0060b280
        ;   Label: LAB_0049b70f
    MOV EBX,ESP                         ; 0049b715
    MOV EAX,ESI                         ; 0049b717
    MOV EDI,dword ptr [EDI]             ; 0049b719 | g_CDemonRenderer_01ba5c50
    FLD float ptr [EAX]                 ; 0049b71b
    FMUL float ptr [0x005f64e4]         ; 0049b71d | g_FLOAT_005f64e4
    FISTP dword ptr [EBX]               ; 0049b723
    FLD float ptr [EAX + 0x4]           ; 0049b725
    FMUL float ptr [0x005f64e4]         ; 0049b728 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x4]         ; 0049b72e
    FLD float ptr [EAX + 0x8]           ; 0049b731
    FMUL float ptr [0x005f64e4]         ; 0049b734 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x8]         ; 0049b73a
    MOV EAX,ESP                         ; 0049b73d
    PUSH EAX                            ; 0049b73f
    PUSH EDI                            ; 0049b740
    CALL engine_special.cpp_transformPoint_FUN_0055d9ec ; 0049b741
        ;   XREF to: 0055d9ec (UNCONDITIONAL_CALL)  ; void engine_special.cpp_transformPoint_FUN_0055d9ec(SProjectedVertex * output, CVector3i * input)
    ADD ESP,0x8                         ; 0049b746
    PUSH EDI                            ; 0049b749
    MOV EDX,dword ptr [0x0060b280]      ; 0049b74a | g_CDemonRenderer_PTR_0060b280
    PUSH EDX                            ; 0049b750 | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_depthTest_FUN_0046cad0 ; 0049b751
        ;   XREF to: 0046cad0 (UNCONDITIONAL_CALL)  ; int engine_drender.cpp_CDemonRenderer_depthTest_FUN_0046cad0(CDemonRenderer * this_ptr, SRenderVertex * vertex_ptr)
    ADD ESP,0x8                         ; 0049b756
    TEST EAX,EAX                        ; 0049b759
    JZ 0x0049b707                       ; 0049b75b
        ;   XREF to: 0049b707 (CONDITIONAL_JUMP)  ; LAB_0049b707
    MOV ECX,dword ptr [0x0060b280]      ; 0049b75d | g_CDemonRenderer_PTR_0060b280
    PUSH ECX                            ; 0049b763 | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_isShadowPass_FUN_0046b960 ; 0049b764
        ;   XREF to: 0046b960 (UNCONDITIONAL_CALL)  ; int engine_drender.cpp_CDemonRenderer_isShadowPass_FUN_0046b960(CDemonRenderer * this_ptr)
    ADD ESP,0x4                         ; 0049b769
    TEST EAX,EAX                        ; 0049b76c
    JNZ 0x0049b782                      ; 0049b76e
        ;   XREF to: 0049b782 (CONDITIONAL_JUMP)  ; LAB_0049b782
    PUSH 0x0                            ; 0049b770
    MOV EAX,[0x007bda74]                ; 0049b772 | g_CurrentSceneCamera
    PUSH ESI                            ; 0049b777
    MOV EBX,dword ptr [EAX + 0x3c]      ; 0049b778
    PUSH EAX                            ; 0049b77b
    CALL dword ptr [EBX + 0x4]          ; 0049b77c
    ADD ESP,0xc                         ; 0049b77f
    PUSH 0x0                            ; 0049b782
        ;   Label: LAB_0049b782
    PUSH 0x265370c                      ; 0049b784 | g_ZeroVector
    PUSH 0x265370c                      ; 0049b789 | g_ZeroVector
    LEA EBX,[ESI + 0x40]                ; 0049b78e
    PUSH EBX                            ; 0049b791
    PUSH ESI                            ; 0049b792
    MOV EDI,dword ptr [0x0061b5a8]      ; 0049b793 | g_CDemonSetPtr
    PUSH EDI                            ; 0049b799 | g_CDemonSetInstance
    CALL core_set.cpp_CDemonSet_setLightingParameters_FUN_00530980 ; 0049b79a
        ;   XREF to: 00530980 (UNCONDITIONAL_CALL)  ; void core_set.cpp_CDemonSet_setLightingParameters_FUN_00530980(CDemonSet * this_ptr, CVector3f * position, UOrientationVector * orientation, CVector3f * aabb_min, ...)
    ADD ESP,0x18                        ; 0049b79f
    PUSH ESI                            ; 0049b7a2
    MOV EBP,dword ptr [0x0060b280]      ; 0049b7a3 | g_CDemonRenderer_PTR_0060b280
    PUSH EBP                            ; 0049b7a9 | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0 ; 0049b7aa
        ;   XREF to: 0046b2b0 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0(CDemonRenderer * this_ptr, CVector3f * world_position)
    ADD ESP,0x8                         ; 0049b7af
    PUSH 0x0                            ; 0049b7b2
    PUSH EBX                            ; 0049b7b4
    MOV EAX,[0x0060b280]                ; 0049b7b5 | g_CDemonRenderer_PTR_0060b280
    PUSH EAX                            ; 0049b7ba | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350 ; 0049b7bb
        ;   XREF to: 0046b350 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350(CDemonRenderer * this_ptr, CVector3f * euler_angles, CVector3f * translation)
    ADD ESP,0xc                         ; 0049b7c0
    PUSH -0x1                           ; 0049b7c3
    PUSH 0x0                            ; 0049b7c5
    PUSH 0x0                            ; 0049b7c7
    MOV EDX,dword ptr [ESI + 0x5c]      ; 0049b7c9
    PUSH EDX                            ; 0049b7cc
    CALL core_dmodel.cpp_CKeyFramedModel_prepareForRender_FUN_0044e6a0 ; 0049b7cd
        ;   XREF to: 0044e6a0 (UNCONDITIONAL_CALL)  ; void core_dmodel.cpp_CKeyFramedModel_prepareForRender_FUN_0044e6a0(CKeyFramedModel * this_ptr, int frame_index, CKeyFramedModelInstance * instance, int render_flags)
    ADD ESP,0x10                        ; 0049b7d2
    MOV ECX,dword ptr [0x0060b280]      ; 0049b7d5 | g_CDemonRenderer_PTR_0060b280
    PUSH ECX                            ; 0049b7db | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_matrixPop_FUN_0046b4a0 ; 0049b7dc
        ;   XREF to: 0046b4a0 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(CDemonRenderer * this_ptr)
    ADD ESP,0x4                         ; 0049b7e1
    ADD ESP,0xc                         ; 0049b7e4
    POP EBP                             ; 0049b7e7
    POP EDI                             ; 0049b7e8
    POP ESI                             ; 0049b7e9
    POP EBX                             ; 0049b7ea
    RET                                 ; 0049b7eb

