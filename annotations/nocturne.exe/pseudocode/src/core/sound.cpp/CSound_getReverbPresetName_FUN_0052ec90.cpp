// Name: core_sound.cpp_CSound_getReverbPresetName_FUN_0052ec90
// Address: 0052ec90
// Address Range: [[0052ec90, 0052ecac]]
// Convention: __cdecl
// Signature: char * __cdecl core_sound_cpp_CSound_getReverbPresetName_FUN_0052ec90(CSound *this_ptr,int index)

#include "nocturne.h"

char * __cdecl core_sound_cpp_CSound_getReverbPresetName_FUN_0052ec90(CSound *this_ptr,int index)

{
  if ((-1 < index) && (index < 0x1b)) {
    return g_ReverbPresetTable[index].name;
  }
  return "????";
}
