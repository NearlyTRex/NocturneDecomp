; *****************************************************************************
;                               FUNCTION
; *****************************************************************************
; void __cdecl core_sound_cpp_CSound_dtor_FUN_0057cb90(CSound *this_ptr)
;
; Parameters:
; CSound *         Stack[0x4]:4   this_ptr
;
; XREF[2]:
;   core_main.c_displayErrorAndQuit_FUN_005030e0 at 00503151
;   core_main.c_finalizeGameSystems_FUN_00503a30 at 00503a6c
;
; Called Functions:
;   sound_sndmain.cpp_shutdownSoundSystem_FUN_00574ea0
;
; *****************************************************************************

section .text

    CALL sound_sndmain.cpp_shutdownSoundSystem_FUN_00574ea0 ; 0057cb90
        ;   XREF to: 00574ea0 (UNCONDITIONAL_CALL)  ; void sound_sndmain.cpp_shutdownSoundSystem_FUN_00574ea0()
        ;   Label: core_sound.cpp_CSound_dtor_FUN_0057cb90
    RET                                 ; 0057cb95

