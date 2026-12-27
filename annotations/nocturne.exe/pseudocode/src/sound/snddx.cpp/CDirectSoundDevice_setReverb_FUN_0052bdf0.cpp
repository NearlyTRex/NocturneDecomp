// Name: sound_snddx.cpp_CDirectSoundDevice_setReverb_FUN_0052bdf0
// Address: 0052bdf0
// Address Range: [[0052bdf0, 0052be3c]]
// Convention: __cdecl
// Signature: void __cdecl sound_snddx_cpp_CDirectSoundDevice_setReverb_FUN_0052bdf0(CDirectSoundDevice *this_ptr,float volume,float decay_time,float damping)

#include "nocturne.h"

void __cdecl sound_snddx_cpp_CDirectSoundDevice_setReverb_FUN_0052bdf0(CDirectSoundDevice *this_ptr,float volume,float decay_time,float damping)

{
  uint local_10;
  float local_c;
  float local_8;
  float local_4;
  
  if (g_DirectSoundPropertySet == (IKsPropertySet *)0x0) {
    return;
  }
  local_c = volume;
  local_8 = decay_time;
  local_10 = 0;
  local_4 = damping;
  (*g_DirectSoundPropertySet->vtable->Set)
            (g_DirectSoundPropertySet,&g_DSPROPSETID_EAX_ReverbProperties,0,(LPVOID)0x0,0,&local_10,
             0x10);
  return;
}
