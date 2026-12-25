// Name: sound_snddx.cpp_enumerateDirectSoundDevice_FUN_0057a290
// Address: 0057a290
// Address Range: [[0057a290, 0057a336]]
// Convention: __cdecl
// Signature: int __cdecl sound_snddx_cpp_enumerateDirectSoundDevice_FUN_0057a290(UINT device_id,SSoundDeviceInfo *device_info)

#include "nocturne.h"

int __cdecl sound_snddx_cpp_enumerateDirectSoundDevice_FUN_0057a290(UINT device_id,SSoundDeviceInfo *device_info)

{
  DWORD DVar1;
  
  if (g_DirectSoundDeviceCount < 0) {
    g_DirectSoundDeviceCount = 0;
    DirectSoundEnumerateA
              (sound_snddx_cpp_directSoundEnumerationCallback_FUN_00579f70,(LPVOID)0x0);
  }
  if ((-1 < (int)device_id) && ((int)device_id < g_DirectSoundDeviceCount)) {
    device_info->device_id = device_id;
    device_info->api_type = 1;
    DVar1 = g_DirectSoundDevices[device_id].has_hardware_mixing;
    device_info->flags = 0;
    device_info->has_hardware_mixing = DVar1;
    device_info->is_emulated = g_DirectSoundDevices[device_id].is_emulated;
    device_info->is_primary_device = g_DirectSoundDevices[device_id].is_primary_device;
    _sprintf(device_info->device_name,"DirectSound: %s",device_id * 0x11c + 0x2c81058);
    return 1;
  }
  return 0;
}
