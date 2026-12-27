; *****************************************************************************
;                               FUNCTION
; *****************************************************************************
; void __cdecl core_sound_cpp_CSound_setReverbPreset_FUN_0052ece0(CSound *this_ptr,int index)
;
; Parameters:
; CSound *         Stack[0x4]:4   this_ptr
; int              Stack[0x8]:4   index
;
; XREF[1]:
;   core_set.cpp_CDemonSet_setCameraView_FUN_005088f0 at 00508d2d
;
; Referenced Globals:
;   TerminatedCString s_core_sound_cpp_00594c03
;   TerminatedCString s_CSound_setReverbPreset_i_00594c15
;   undefined4 g_ReverbPresetTable[0].reverb.volume
;   undefined4 g_ReverbPresetTable[0].reverb.decay_time
;   undefined4 g_ReverbPresetTable[0].reverb.damping
;   char* g_CurrentFilename
;   int g_CurrentLineNumber
;
; Called Functions:
;   core_main.c_displayErrorAndQuit_FUN_004c8440
;   core_sound.cpp_CSound_setReverb_FUN_0052ecb0
;
; *****************************************************************************

section .text

    PUSH EBX                            ; 0052ece0
        ;   Label: core_sound.cpp_CSound_setReverbPreset_FUN_0052ece0
    MOV EBX,dword ptr [ESP + 0xc]       ; 0052ece1
    TEST EBX,EBX                        ; 0052ece5
    JL 0x0052ed14                       ; 0052ece7
        ;   XREF to: 0052ed14 (CONDITIONAL_JUMP)  ; LAB_0052ed14
    CMP EBX,0x1b                        ; 0052ece9
    JGE 0x0052ed14                      ; 0052ecec
        ;   XREF to: 0052ed14 (CONDITIONAL_JUMP)  ; LAB_0052ed14
    MOV EAX,EBX                         ; 0052ecee
        ;   Label: LAB_0052ecee
    SHL EAX,0x4                         ; 0052ecf0
    PUSH dword ptr [EAX + 0x5bed78]     ; 0052ecf3 | g_ReverbPresetTable[0].reverb.damping
    PUSH dword ptr [EAX + 0x5bed74]     ; 0052ecf9 | g_ReverbPresetTable[0].reverb.decay_time
    MOV EBX,dword ptr [ESP + 0x10]      ; 0052ecff
    PUSH dword ptr [EAX + 0x5bed70]     ; 0052ed03 | g_ReverbPresetTable[0].reverb.volume
    PUSH EBX                            ; 0052ed09
    CALL core_sound.cpp_CSound_setReverb_FUN_0052ecb0 ; 0052ed0a
        ;   XREF to: 0052ecb0 (UNCONDITIONAL_CALL)  ; void core_sound.cpp_CSound_setReverb_FUN_0052ecb0(CSound * this_ptr, float volume, float decay_time, float damping)
    ADD ESP,0x10                        ; 0052ed0f
    POP EBX                             ; 0052ed12
    RET                                 ; 0052ed13
    MOV EDX,0x594c03                    ; 0052ed14 | = "..\\core\\sound.cpp"
        ;   Label: LAB_0052ed14
    MOV ECX,0x402                       ; 0052ed19
    PUSH 0x594c15                       ; 0052ed1e | = "CSound::setReverbPreset - invalid index"
    MOV dword ptr [0x01cc4800],EDX      ; 0052ed23 | g_CurrentFilename
    MOV dword ptr [0x01cc4804],ECX      ; 0052ed29 | g_CurrentLineNumber
    CALL core_main.c_displayErrorAndQuit_FUN_004c8440 ; 0052ed2f
        ;   XREF to: 004c8440 (UNCONDITIONAL_CALL)  ; void core_main.c_displayErrorAndQuit_FUN_004c8440(char * format)
    ADD ESP,0x4                         ; 0052ed34
    JMP 0x0052ecee                      ; 0052ed37
        ;   XREF to: 0052ecee (UNCONDITIONAL_JUMP)  ; LAB_0052ecee

