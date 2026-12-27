// Name: core_sound.cpp_CSound_getReverbPresetName_FUN_005b3c70
// Address: 005b3c70
// Address Range: [[005b3c70, 005b3c8c]]
// Convention: __cdecl
// Signature: char * __cdecl core_sound_cpp_CSound_getReverbPresetName_FUN_005b3c70(CSound *this_ptr,int index)

#include "nocturne.h"

char * __cdecl core_sound_cpp_CSound_getReverbPresetName_FUN_005b3c70(CSound *this_ptr,int index)

{
  if ((-1 < index) && (index < 0x1b)) {
    return g_ReverbPresetTable[index].name;
  }
  return "????";
}
