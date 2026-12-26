// Name: core_sound.cpp_CSound_getReverbPresetName_FUN_0057dab0
// Address: 0057dab0
// Address Range: [[0057dab0, 0057dacc]]
// Convention: __cdecl
// Signature: char * __cdecl core_sound_cpp_CSound_getReverbPresetName_FUN_0057dab0(CSound *this_ptr,int index)

#include "nocturne.h"

char * __cdecl core_sound_cpp_CSound_getReverbPresetName_FUN_0057dab0(CSound *this_ptr,int index)

{
  if ((-1 < index) && (index < 0x1b)) {
    return g_ReverbPresetTable[index].name;
  }
  return "????";
}
