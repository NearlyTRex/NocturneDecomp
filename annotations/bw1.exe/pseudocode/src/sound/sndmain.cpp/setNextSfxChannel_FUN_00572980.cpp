// Name: sound_sndmain.cpp_setNextSfxChannel_FUN_00572980
// Address: 00572980
// Address Range: [[00572980, 005729cd]]
// Convention: __cdecl
// Signature: void __cdecl sound_sndmain_cpp_setNextSfxChannel_FUN_00572980(int channel_index)

#include "nocturne.h"

void __cdecl sound_sndmain_cpp_setNextSfxChannel_FUN_00572980(int channel_index)

{
  if ((channel_index < 0) || (0x1f < channel_index)) {
    g_CurrentFilename = "..\\sound\\sndmain.cpp";
    g_CurrentLineNumber = 3696;
    core_main_c_displayErrorAndQuit_FUN_005030e0("setNextSfxChannel - invalid channel index: %d",channel_index);
  }
  g_CSfxOptions_ARRAY_02c78cf0[g_SfxLastSlot].channel_index = channel_index;
  return;
}
