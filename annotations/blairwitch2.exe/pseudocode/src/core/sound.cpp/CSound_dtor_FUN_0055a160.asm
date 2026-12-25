; *****************************************************************************
;                               FUNCTION
; *****************************************************************************
; void __cdecl core_sound_cpp_CSound_dtor_FUN_0055a160(CSound *this_ptr)
;
; Parameters:
; CSound *         Stack[0x4]:4   this_ptr
;
; XREF[2]:
;   core_main.c_displayErrorAndQuit_FUN_004e4500 at 004e4571
;   core_main.c_finalizeGameSystems_FUN_004e4e20 at 004e4e5c
;
; Called Functions:
;   sound_sndmain.cpp_shutdownSoundSystem_FUN_00552470
;
; *****************************************************************************

section .text

    CALL sound_sndmain.cpp_shutdownSoundSystem_FUN_00552470 ; 0055a160
        ;   XREF to: 00552470 (UNCONDITIONAL_CALL)  ; void sound_sndmain.cpp_shutdownSoundSystem_FUN_00552470()
        ;   Label: core_sound.cpp_CSound_dtor_FUN_0055a160
    RET                                 ; 0055a165

