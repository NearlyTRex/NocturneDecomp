// Name: sound_snddx.cpp_CDirectSoundDevice_setReverb_FUN_005b0340
// Address: 005b0340
// MANUAL RECONSTRUCTION
// Address Range: [[005b0340, 005b038c]]
// Convention: __cdecl
// Signature: void __cdecl sound_snddx_cpp_CDirectSoundDevice_setReverb_FUN_005b0340(CDirectSoundDevice *this_ptr,float volume,float decay_time,float damping)

#include "nocturne.h"

void __cdecl sound_snddx_cpp_CDirectSoundDevice_setReverb_FUN_005b0340(CDirectSoundDevice *this_ptr,float volume,float decay_time,float damping)

{
  struct {
    uint environment;
    float volume;
    float decay_time;
    float damping;
  } local_10;

  if (g_DirectSoundPropertySet == (IKsPropertySet *)0x0) {
    return;
  }
  local_10.volume = volume;
  local_10.decay_time = decay_time;
  local_10.environment = 0;
  local_10.damping = damping;
  (*g_DirectSoundPropertySet->vtable->Set)
            (g_DirectSoundPropertySet,&g_DSPROPSETID_EAX_ReverbProperties,0,(LPVOID)0x0,0,&local_10,
             sizeof(local_10));
  return;
}
