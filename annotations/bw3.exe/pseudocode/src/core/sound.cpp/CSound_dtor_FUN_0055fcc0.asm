; *****************************************************************************
;                               FUNCTION
; *****************************************************************************
; void __cdecl core_sound_cpp_CSound_dtor_FUN_0055fcc0(CSound *this_ptr)
;
; Parameters:
; CSound *         Stack[0x4]:4   this_ptr
;
; XREF[2]:
;   core_main.c_displayErrorAndQuit_FUN_004e4330 at 004e43a1
;   core_main.c_finalizeGameSystems_FUN_004e4c70 at 004e4cac
;
; Called Functions:
;   sound_sndmain.cpp_shutdownSoundSystem_FUN_00558010
;
; *****************************************************************************

section .text

    CALL sound_sndmain.cpp_shutdownSoundSystem_FUN_00558010 ; 0055fcc0
        ;   XREF to: 00558010 (UNCONDITIONAL_CALL)  ; void sound_sndmain.cpp_shutdownSoundSystem_FUN_00558010()
        ;   Label: core_sound.cpp_CSound_dtor_FUN_0055fcc0
    RET                                 ; 0055fcc5

