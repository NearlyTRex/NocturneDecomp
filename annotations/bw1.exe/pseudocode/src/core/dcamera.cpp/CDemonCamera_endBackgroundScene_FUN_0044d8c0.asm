; *****************************************************************************
;                               FUNCTION
; *****************************************************************************
; void __cdecl core_dcamera_cpp_CDemonCamera_endBackgroundScene_FUN_0044d8c0(CDemonCamera *this_ptr,int restore_zbuffer)
;
; Parameters:
; CDemonCamera *   Stack[0x4]:4   this_ptr
; int              Stack[0x8]:4   restore_zbuffer
;
; XREF[2]:
;   core_set.cpp_CDemonSet_renderScene_FUN_00550580 at 00550a67
;   core_set.cpp_CDemonSet_setCameraView_FUN_0054f0d0 at 0054f7f7
;
; Referenced Globals:
;   CDemonRenderer* g_CDemonRenderer_PTR_00612560 = 01bc120c
;   int g_INT_0061b49c = 0xc8
;   int g_INT_0061b4a0 = 0x8
;   int g_BackgroundSceneDepth
;   int g_BackgroundSavedBitsPerPixel
;   int g_BackgroundSavedUseExternalRenderer
;   void*[1200] g_BackgroundSavedScreenBufferArray
;   undefined4 g_BackgroundSavedScreenBufferArray[1]
;   int g_BackgroundSavedRedBitPosition
;   int g_BackgroundSavedGreenBitPosition
;   int g_BackgroundSavedBlueBitPosition
;   CDemonRenderer g_CDemonRenderer_01bc120c
;   void*[1200] g_ScreenBufferArray
;   undefined4 g_ScreenBufferArray[1]
;   uint*[1200] g_ZBufferScanlineArray
;   ... and 8 more
;
; Called Functions:
;   core_dstrendr.cpp_memcpyMMX_FUN_004886f1
;   engine_drender.cpp_CDemonRenderer_popViewport_FUN_00483c40
;   engine_special.cpp_masterZBuffer_FUN_00582a80
;
; *****************************************************************************

section .text

    PUSH EBX                            ; 0044d8c0
        ;   Label: core_dcamera.cpp_CDemonCamera_endBackgroundScene_FUN_0044d8c0
    PUSH ESI                            ; 0044d8c1
    PUSH EDI                            ; 0044d8c2
    PUSH EBP                            ; 0044d8c3
    MOV EBP,dword ptr [ESP + 0x14]      ; 0044d8c4
    MOV EDX,dword ptr [0x01482658]      ; 0044d8c8 | g_BackgroundSceneDepth
    DEC EDX                             ; 0044d8ce
    MOV dword ptr [0x01482658],EDX      ; 0044d8cf | g_BackgroundSceneDepth
    JZ 0x0044d8dc                       ; 0044d8d5
        ;   XREF to: 0044d8dc (CONDITIONAL_JUMP)  ; LAB_0044d8dc
    POP EBP                             ; 0044d8d7
        ;   Label: LAB_0044d8d7
    POP EDI                             ; 0044d8d8
    POP ESI                             ; 0044d8d9
    POP EBX                             ; 0044d8da
    RET                                 ; 0044d8db
    MOV EBX,dword ptr [0x00612560]      ; 0044d8dc | g_CDemonRenderer_PTR_00612560
        ;   Label: LAB_0044d8dc
    PUSH EBX                            ; 0044d8e2 | g_CDemonRenderer_01bc120c
    CALL engine_drender.cpp_CDemonRenderer_popViewport_FUN_00483c40 ; 0044d8e3
        ;   XREF to: 00483c40 (UNCONDITIONAL_CALL)  ; void engine_drender.cpp_CDemonRenderer_popViewport_FUN_00483c40(CDemonRenderer * this_ptr)
    MOV EAX,[0x01c4eff8]                ; 0044d8e8 | g_INT_01c4eff8
    MOV dword ptr [EBP + 0x1c0],EAX     ; 0044d8ed
    MOV EAX,[0x01c4effc]                ; 0044d8f3 | g_INT_01c4effc
    MOV ESI,0x1482664                   ; 0044d8f8
    MOV dword ptr [EBP + 0x1c4],EAX     ; 0044d8fd
    MOV EAX,[0x01c4f000]                ; 0044d903 | g_INT_01c4f000
    MOV EDI,0x1c4354c                   ; 0044d908
    MOV dword ptr [EBP + 0x1c8],EAX     ; 0044d90d
    MOV EAX,[0x01c4f004]                ; 0044d913 | g_INT_01c4f004
    MOV ECX,dword ptr [0x0061b49c]      ; 0044d918 | g_INT_0061b49c
    MOV dword ptr [EBP + 0x1cc],EAX     ; 0044d91e
    MOV EAX,[0x0148265c]                ; 0044d924 | g_BackgroundSavedBitsPerPixel
    ADD ESP,0x4                         ; 0044d929
    MOV [0x0061b4a0],EAX                ; 0044d92c | g_INT_0061b4a0
    MOV EAX,[0x01482660]                ; 0044d931 | g_BackgroundSavedUseExternalRenderer
    SHL ECX,0x2                         ; 0044d936
    MOV [0x01c50948],EAX                ; 0044d939 | g_INT_01c50948
    PUSH EDI                            ; 0044d93e | g_ScreenBufferArray
    MOV EAX,ECX                         ; 0044d93f
    SHR ECX,0x2                         ; 0044d941
    MOVSD.REP ES:EDI,ESI                ; 0044d944 | g_BackgroundSavedScreenBufferArray | g_ScreenBufferArray | g_BackgroundSavedScreenBufferArray[1]
    MOV CL,AL                           ; 0044d946
    AND CL,0x3                          ; 0044d948
    MOVSB.REP ES:EDI,ESI                ; 0044d94b | g_BackgroundSavedScreenBufferArray[1] | g_ScreenBufferArray[1]
    POP EDI                             ; 0044d94d
    MOV EAX,[0x01483924]                ; 0044d94e | g_BackgroundSavedRedBitPosition
    MOV [0x01c4e9d4],EAX                ; 0044d953 | g_RedBitPosition
    MOV EAX,[0x01483928]                ; 0044d958 | g_BackgroundSavedGreenBitPosition
    MOV [0x01c4e9e0],EAX                ; 0044d95d | g_GreenBitPosition
    MOV EAX,[0x0148392c]                ; 0044d962 | g_BackgroundSavedBlueBitPosition
    MOV ESI,dword ptr [ESP + 0x18]      ; 0044d967
    MOV [0x01c4e9ec],EAX                ; 0044d96b | g_BlueBitPosition
    TEST ESI,ESI                        ; 0044d970
    JZ 0x0044d8d7                       ; 0044d972
        ;   XREF to: 0044d8d7 (CONDITIONAL_JUMP)  ; LAB_0044d8d7
    MOV EDI,dword ptr [EBP + 0x148]     ; 0044d978
    XOR ESI,ESI                         ; 0044d97e
    TEST EDI,EDI                        ; 0044d980
    JLE 0x0044d9d0                      ; 0044d982
        ;   XREF to: 0044d9d0 (CONDITIONAL_JUMP)  ; LAB_0044d9d0
    XOR EDI,EDI                         ; 0044d984
    MOV EDX,dword ptr [EBP + 0x144]     ; 0044d986
        ;   Label: LAB_0044d986
    IMUL EDX,ESI                        ; 0044d98c
    MOV EAX,dword ptr [EBP + 0x144]     ; 0044d98f
    MOV ECX,dword ptr [EDI + 0x1c4480c] ; 0044d995 | g_ZBufferScanlineArray
    SHL EAX,0x2                         ; 0044d99b
    MOV EBX,dword ptr [EBP + 0x15c]     ; 0044d99e
    PUSH EAX                            ; 0044d9a4
    ADD ECX,EAX                         ; 0044d9a5
    SHL EDX,0x2                         ; 0044d9a7
    PUSH ECX                            ; 0044d9aa
    ADD EDX,EBX                         ; 0044d9ab
    ADD EDI,0x4                         ; 0044d9ad
    PUSH EDX                            ; 0044d9b0
    INC ESI                             ; 0044d9b1
    CALL core_dstrendr.cpp_memcpyMMX_FUN_004886f1 ; 0044d9b2
        ;   XREF to: 004886f1 (UNCONDITIONAL_CALL)  ; void core_dstrendr.cpp_memcpyMMX_FUN_004886f1(void * dest, void * src, int byte_count)
    MOV EAX,dword ptr [EBP + 0x148]     ; 0044d9b7
    ADD ESP,0xc                         ; 0044d9bd
    CMP ESI,EAX                         ; 0044d9c0
    JL 0x0044d986                       ; 0044d9c2
        ;   XREF to: 0044d986 (CONDITIONAL_JUMP)  ; LAB_0044d986
    LEA EAX,[EAX]                       ; 0044d9c4
    LEA EDX,[EDX]                       ; 0044d9ca
    CMP dword ptr [0x01c50948],0x0      ; 0044d9d0 | g_INT_01c50948
        ;   Label: LAB_0044d9d0
    JZ 0x0044d8d7                       ; 0044d9d7
        ;   XREF to: 0044d8d7 (CONDITIONAL_JUMP)  ; LAB_0044d8d7
    PUSH 0x0                            ; 0044d9dd
    CALL engine_special.cpp_masterZBuffer_FUN_00582a80 ; 0044d9df
        ;   XREF to: 00582a80 (UNCONDITIONAL_CALL)  ; int engine_special.cpp_masterZBuffer_FUN_00582a80(int slot)
    ADD ESP,0x4                         ; 0044d9e4
    POP EBP                             ; 0044d9e7
    POP EDI                             ; 0044d9e8
    POP ESI                             ; 0044d9e9
    POP EBX                             ; 0044d9ea
    RET                                 ; 0044d9eb

