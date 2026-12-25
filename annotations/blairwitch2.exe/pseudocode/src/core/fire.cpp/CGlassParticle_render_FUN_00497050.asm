; *****************************************************************************
;                               FUNCTION
; *****************************************************************************
; void __cdecl core_fire_cpp_CGlassParticle_render_FUN_00497050(CGlassParticle *this_ptr)
;
; Parameters:
; CGlassParticle * Stack[0x4]:4   this_ptr
;
; Referenced Globals:
;   float g_FLOAT_005f64e4 = 256
;   CDemonRenderer* g_CDemonRenderer_PTR_0060b280 = 01ba5c50
;   CDemonSet* g_CDemonSetPtr = 01e661b8
;   undefined4 g_SRenderVertex_ARRAY_00622014[0].u
;   undefined4 g_SRenderVertex_ARRAY_00622014[0].v
;   undefined4 g_SRenderVertex_ARRAY_00622014[1].u
;   undefined4 g_SRenderVertex_ARRAY_00622014[1].v
;   undefined4 g_SRenderVertex_ARRAY_00622014[2].u
;   undefined4 g_SRenderVertex_ARRAY_00622014[2].v
;   CDemonRenderer g_CDemonRenderer_01ba5c50
;   CDemonSet g_CDemonSetInstance
;
; Called Functions:
;   core_set.cpp_CDemonSet_computeLighting_FUN_005317c0
;   engine_drender.cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350
;   engine_drender.cpp_CDemonRenderer_captureTexture_FUN_0046ca00
;   engine_drender.cpp_CDemonRenderer_matrixPop_FUN_0046b4a0
;   engine_drender.cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0
;   engine_drender.cpp_CDemonRenderer_renderBlendedDirect_FUN_0046ab50
;   engine_drender.cpp_CDemonRenderer_setBlendMode_FUN_0046b8d0
;   engine_drender.cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
;   engine_special.cpp_transformAndProjectPoint_FUN_0055d723
;
; *****************************************************************************

section .text

    PUSH EBX                            ; 00497050
        ;   Label: core_fire.cpp_CGlassParticle_render_FUN_00497050
    PUSH ESI                            ; 00497051
    PUSH EDI                            ; 00497052
    PUSH EBP                            ; 00497053
    SUB ESP,0x58                        ; 00497054
    MOV ESI,dword ptr [ESP + 0x6c]      ; 00497057
    PUSH ESI                            ; 0049705b
    MOV EDX,dword ptr [0x0060b280]      ; 0049705c | g_CDemonRenderer_PTR_0060b280
    PUSH EDX                            ; 00497062 | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0 ; 00497063
        ;   XREF to: 0046b2b0 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0(CDemonRenderer * this_ptr, CVector3f * world_position)
    ADD ESP,0x8                         ; 00497068
    PUSH 0x0                            ; 0049706b
    LEA EAX,[ESI + 0x5c]                ; 0049706d
    PUSH EAX                            ; 00497070
    MOV ECX,dword ptr [0x0060b280]      ; 00497071 | g_CDemonRenderer_PTR_0060b280
    PUSH ECX                            ; 00497077 | g_CDemonRenderer_01ba5c50
    LEA EBX,[ESP + 0x4c]                ; 00497078
    CALL engine_drender.cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350 ; 0049707c
        ;   XREF to: 0046b350 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350(CDemonRenderer * this_ptr, CVector3f * euler_angles, CVector3f * translation)
    ADD ESP,0xc                         ; 00497081
    LEA EAX,[ESI + 0x80]                ; 00497084
    MOV EDX,dword ptr [0x0060b280]      ; 0049708a | g_CDemonRenderer_PTR_0060b280
    FLD float ptr [EAX]                 ; 00497090
    FMUL float ptr [0x005f64e4]         ; 00497092 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX]               ; 00497098
    FLD float ptr [EAX + 0x4]           ; 0049709a
    FMUL float ptr [0x005f64e4]         ; 0049709d | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x4]         ; 004970a3
    FLD float ptr [EAX + 0x8]           ; 004970a6
    FMUL float ptr [0x005f64e4]         ; 004970a9 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x8]         ; 004970af
    LEA EAX,[ESP + 0x40]                ; 004970b2
    PUSH EAX                            ; 004970b6
    MOV EAX,dword ptr [EDX]             ; 004970b7 | g_CDemonRenderer_01ba5c50
    PUSH EAX                            ; 004970b9
    CALL engine_special.cpp_transformAndProjectPoint_FUN_0055d723 ; 004970ba
        ;   XREF to: 0055d723 (UNCONDITIONAL_CALL)  ; void engine_special.cpp_transformAndProjectPoint_FUN_0055d723(SProjectedVertex * output, CVector3i * input)
    LEA EBX,[ESP + 0x54]                ; 004970bf
    ADD ESP,0x8                         ; 004970c3
    LEA EAX,[ESI + 0x8c]                ; 004970c6
    MOV EDX,dword ptr [0x0060b280]      ; 004970cc | g_CDemonRenderer_PTR_0060b280
    FLD float ptr [EAX]                 ; 004970d2
    FMUL float ptr [0x005f64e4]         ; 004970d4 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX]               ; 004970da
    FLD float ptr [EAX + 0x4]           ; 004970dc
    FMUL float ptr [0x005f64e4]         ; 004970df | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x4]         ; 004970e5
    FLD float ptr [EAX + 0x8]           ; 004970e8
    FMUL float ptr [0x005f64e4]         ; 004970eb | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x8]         ; 004970f1
    LEA EAX,[ESP + 0x4c]                ; 004970f4
    PUSH EAX                            ; 004970f8
    MOV EAX,dword ptr [EDX]             ; 004970f9 | g_CDemonRenderer_01ba5c50
    ADD EAX,0x30                        ; 004970fb
    PUSH EAX                            ; 004970fe
    CALL engine_special.cpp_transformAndProjectPoint_FUN_0055d723 ; 004970ff
        ;   XREF to: 0055d723 (UNCONDITIONAL_CALL)  ; void engine_special.cpp_transformAndProjectPoint_FUN_0055d723(SProjectedVertex * output, CVector3i * input)
    LEA EBX,[ESP + 0x3c]                ; 00497104
    ADD ESP,0x8                         ; 00497108
    LEA EAX,[ESI + 0x98]                ; 0049710b
    MOV EDX,dword ptr [0x0060b280]      ; 00497111 | g_CDemonRenderer_PTR_0060b280
    FLD float ptr [EAX]                 ; 00497117
    FMUL float ptr [0x005f64e4]         ; 00497119 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX]               ; 0049711f
    FLD float ptr [EAX + 0x4]           ; 00497121
    FMUL float ptr [0x005f64e4]         ; 00497124 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x4]         ; 0049712a
    FLD float ptr [EAX + 0x8]           ; 0049712d
    FMUL float ptr [0x005f64e4]         ; 00497130 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x8]         ; 00497136
    LEA EAX,[ESP + 0x34]                ; 00497139
    PUSH EAX                            ; 0049713d
    MOV EAX,dword ptr [EDX]             ; 0049713e | g_CDemonRenderer_01ba5c50
    ADD EAX,0x60                        ; 00497140
    PUSH EAX                            ; 00497143
    CALL engine_special.cpp_transformAndProjectPoint_FUN_0055d723 ; 00497144
        ;   XREF to: 0055d723 (UNCONDITIONAL_CALL)  ; void engine_special.cpp_transformAndProjectPoint_FUN_0055d723(SProjectedVertex * output, CVector3i * input)
    ADD ESP,0x8                         ; 00497149
    LEA EAX,[ESI + 0x44]                ; 0049714c
    PUSH EAX                            ; 0049714f
    MOV EBX,dword ptr [0x0060b280]      ; 00497150 | g_CDemonRenderer_PTR_0060b280
    PUSH EBX                            ; 00497156 | g_CDemonRenderer_01ba5c50
    MOV EDI,0x3                         ; 00497157
    CALL engine_drender.cpp_CDemonRenderer_captureTexture_FUN_0046ca00 ; 0049715c
        ;   XREF to: 0046ca00 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_captureTexture_FUN_0046ca00(CDemonRenderer * this_ptr, SMRGLTextureBasic * texture)
    ADD ESP,0x8                         ; 00497161
    XOR EBP,EBP                         ; 00497164
    MOV dword ptr [ESP + 0x4],EDI       ; 00497166
    MOV dword ptr [ESP + 0x14],EBP      ; 0049716a
    MOV dword ptr [ESP + 0x10],EBP      ; 0049716e
    MOV dword ptr [ESP + 0xc],EBP       ; 00497172
    MOV dword ptr [ESP + 0x8],EBP       ; 00497176
    MOV dword ptr [ESP + 0x18],EBP      ; 0049717a
    MOV EDI,0x1                         ; 0049717e
    MOV EBP,0x2                         ; 00497183
    MOV dword ptr [ESP + 0x1c],EDI      ; 00497188
    MOV dword ptr [ESP + 0x20],EBP      ; 0049718c
    MOV EAX,dword ptr [ESI + 0x40]      ; 00497190
    PUSH EAX                            ; 00497193
    MOV EDX,dword ptr [0x0060b280]      ; 00497194 | g_CDemonRenderer_PTR_0060b280
    PUSH EDX                            ; 0049719a | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0 ; 0049719b
        ;   XREF to: 0046b8e0 (UNCONDITIONAL_CALL)  ; int engine_drender.cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0(CDemonRenderer * this_ptr, int render_alpha)
    ADD ESP,0x8                         ; 004971a0
    LEA EBX,[ESP + 0x28]                ; 004971a3
    MOV EAX,ESI                         ; 004971a7
    FLD float ptr [EAX]                 ; 004971a9
    FMUL float ptr [0x005f64e4]         ; 004971ab | g_FLOAT_005f64e4
    FISTP dword ptr [EBX]               ; 004971b1
    FLD float ptr [EAX + 0x4]           ; 004971b3
    FMUL float ptr [0x005f64e4]         ; 004971b6 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x4]         ; 004971bc
    FLD float ptr [EAX + 0x8]           ; 004971bf
    FMUL float ptr [0x005f64e4]         ; 004971c2 | g_FLOAT_005f64e4
    FISTP dword ptr [EBX + 0x8]         ; 004971c8
    PUSH 0x3                            ; 004971cb
    PUSH 0x0                            ; 004971cd
    PUSH 0x0                            ; 004971cf
    LEA EAX,[ESP + 0x34]                ; 004971d1
    PUSH EAX                            ; 004971d5
    MOV ECX,dword ptr [0x0061b5a8]      ; 004971d6 | g_CDemonSetPtr
    PUSH ECX                            ; 004971dc | g_CDemonSetInstance
    CALL core_set.cpp_CDemonSet_computeLighting_FUN_005317c0 ; 004971dd
        ;   XREF to: 005317c0 (UNCONDITIONAL_CALL)  ; void core_set.cpp_CDemonSet_computeLighting_FUN_005317c0(CDemonSet * this_ptr, CVector3i * world_position, CVector3i * surface_normal, int start_vertex_index, ...)
    MOV EAX,dword ptr [ESI + 0x68]      ; 004971e2
    MOV [0x0062202c],EAX                ; 004971e5 | g_SRenderVertex_ARRAY_00622014[0].u
    MOV EAX,dword ptr [ESI + 0x74]      ; 004971ea
    MOV [0x00622030],EAX                ; 004971ed | g_SRenderVertex_ARRAY_00622014[0].v
    MOV EAX,dword ptr [ESI + 0x6c]      ; 004971f2
    MOV EBX,dword ptr [0x0060b280]      ; 004971f5 | g_CDemonRenderer_PTR_0060b280
    MOV [0x0062205c],EAX                ; 004971fb | g_SRenderVertex_ARRAY_00622014[1].u
    MOV EAX,dword ptr [ESI + 0x78]      ; 00497200
    ADD ESP,0x14                        ; 00497203
    MOV [0x00622060],EAX                ; 00497206 | g_SRenderVertex_ARRAY_00622014[1].v
    MOV EAX,dword ptr [ESI + 0x70]      ; 0049720b
    PUSH 0x0                            ; 0049720e
    MOV [0x0062208c],EAX                ; 00497210 | g_SRenderVertex_ARRAY_00622014[2].u
    MOV EAX,dword ptr [ESI + 0x7c]      ; 00497215
    PUSH EBX                            ; 00497218 | g_CDemonRenderer_01ba5c50
    MOV [0x00622090],EAX                ; 00497219 | g_SRenderVertex_ARRAY_00622014[2].v
    CALL engine_drender.cpp_CDemonRenderer_setBlendMode_FUN_0046b8d0 ; 0049721e
        ;   XREF to: 0046b8d0 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_setBlendMode_FUN_0046b8d0(CDemonRenderer * this_ptr, int blend_mode)
    ADD ESP,0x8                         ; 00497223
    MOV EAX,ESP                         ; 00497226
    PUSH EAX                            ; 00497228
    MOV ESI,dword ptr [0x0060b280]      ; 00497229 | g_CDemonRenderer_PTR_0060b280
    PUSH ESI                            ; 0049722f | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_renderBlendedDirect_FUN_0046ab50 ; 00497230
        ;   XREF to: 0046ab50 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_renderBlendedDirect_FUN_0046ab50(CDemonRenderer * this_ptr, SMRGLHeaderPrimitive * prim)
    ADD ESP,0x8                         ; 00497235
    MOV EDI,dword ptr [0x0060b280]      ; 00497238 | g_CDemonRenderer_PTR_0060b280
    PUSH EDI                            ; 0049723e | g_CDemonRenderer_01ba5c50
    CALL engine_drender.cpp_CDemonRenderer_matrixPop_FUN_0046b4a0 ; 0049723f
        ;   XREF to: 0046b4a0 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(CDemonRenderer * this_ptr)
    ADD ESP,0x4                         ; 00497244
    ADD ESP,0x58                        ; 00497247
    POP EBP                             ; 0049724a
    POP EDI                             ; 0049724b
    POP ESI                             ; 0049724c
    POP EBX                             ; 0049724d
    RET                                 ; 0049724e

