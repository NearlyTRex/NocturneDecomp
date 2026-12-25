// Name: sound_sndmain.cpp_enableSfxChannel_FUN_00573c50
// Address: 00573c50
// Address Range: [[00573c50, 00573cc4]]
// Convention: __cdecl
// Signature: void __cdecl sound_sndmain_cpp_enableSfxChannel_FUN_00573c50(int channel_index,int enable_state)

#include "nocturne.h"

void __cdecl sound_sndmain_cpp_enableSfxChannel_FUN_00573c50(int channel_index,int enable_state)

{
  int iVar1;
  
  if ((channel_index < 0) || (0x1f < channel_index)) {
    g_CurrentFilename = "..\\sound\\sndmain.cpp";
    g_CurrentLineNumber = 4389;
    core_main_c_displayErrorAndQuit_FUN_005030e0("enableSfxChannel - invalid channel index: %d",channel_index);
  }
  g_SfxChannelEnabled[channel_index] = enable_state;
  if (enable_state == 0) {
    sound_sndmain_cpp_lockSound_FUN_00575d20();
    iVar1 = 0;
    do {
      if (channel_index ==
          *(int *)((int)g_CSfxSlot_ARRAY_02c745ec[0].options.userdata + iVar1 + -0x44)) {
        sound_sndmain_cpp_CSfxSlot_kill_FUN_00571d70
                  ((CSfxSlot *)((int)g_CSfxSlot_ARRAY_02c745ec[0].options.userdata + iVar1 + -0x44))
        ;
      }
      iVar1 = iVar1 + 0x11c;
    } while (iVar1 != 0x4700);
    sound_sndmain_cpp_unlockSound_FUN_00573e70();
  }
  return;
}
