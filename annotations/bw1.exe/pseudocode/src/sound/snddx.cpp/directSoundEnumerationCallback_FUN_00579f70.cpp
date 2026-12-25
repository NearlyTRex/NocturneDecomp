// Name: sound_snddx.cpp_directSoundEnumerationCallback_FUN_00579f70
// Address: 00579f70
// Address Range: [[00579f70, 0057a1d6]]
// Convention: __cdecl
// Signature: int __cdecl sound_snddx_cpp_directSoundEnumerationCallback_FUN_00579f70(LPGUID device_guid,LPCSTR description,LPCSTR module,LPVOID context)

#include "nocturne.h"

int __cdecl sound_snddx_cpp_directSoundEnumerationCallback_FUN_00579f70(LPGUID device_guid,LPCSTR description,LPCSTR module,LPVOID context)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  int iVar4;
  SDirectSoundDeviceInfo *dest;
  uint *puVar5;
  uint *puVar6;
  uint *puVar7;
  uint *puVar8;
  byte bVar9;
  char *unaff_retaddr;
  char acStack_394 [392];
  char acStack_20c [404];
  byte bStack_78;
  DSCAPS DStack_74;
  LPDIRECTSOUND pIStack_14;
  
  bVar9 = 0;
  if (0xb < g_DirectSoundDeviceCount) {
    return 0;
  }
  pIStack_14 = (LPDIRECTSOUND)0x0;
  uVar2 = DirectSoundCreate(device_guid,&pIStack_14,(LPUNKNOWN)0x0);
  if (uVar2 != 0) {
    pcVar3 = sound_snddx_cpp_getDirectSoundErrorString_FUN_00577500(uVar2);
    _sprintf(acStack_394,"DirectSux: Unable to %s.  (%s)","create DirectSound object",
               pcVar3);
    sound_sndmain_cpp_logSoundError_FUN_005773f0(acStack_394);
    return 1;
  }
  if (pIStack_14 == (LPDIRECTSOUND)0x0) {
    return 1;
  }
  memset(&DStack_74,0,0x60);
  DStack_74.dwSize = 0x60;
  uVar2 = (*pIStack_14->vtable->GetCaps)(pIStack_14,&DStack_74);
  if (uVar2 != 0) {
    pcVar3 = sound_snddx_cpp_getDirectSoundErrorString_FUN_00577500(uVar2);
    _sprintf(acStack_20c,"DirectSux: Unable to %s.  (%s)","Querry DirectSound capabilities",
               pcVar3);
    sound_sndmain_cpp_logSoundError_FUN_005773f0(acStack_20c);
  }
  if ((int *)DStack_74.dwReserved1 != (int *)0x0) {
    (**(code **)(*(int *)DStack_74.dwReserved1 + 8))(DStack_74.dwReserved1);
    DStack_74.dwReserved1 = 0;
  }
  iVar1 = g_DirectSoundDeviceCount;
  if (uVar2 == 0) {
    iVar4 = g_DirectSoundDeviceCount * 0x11c;
    dest = g_DirectSoundDevices + g_DirectSoundDeviceCount;
    memset(dest,0,0x11c);
    if (device_guid == (LPGUID)0x0) {
      dest->is_primary_device = 1;
    }
    else {
      dest->is_primary_device = 0;
      puVar7 = (uint *)(iVar4 + 0x2c8104c + (uint)bVar9 * -8);
      puVar5 = (uint *)((int)device_guid + (uint)bVar9 * -8 + 4);
      g_DirectSoundDevices[iVar1].device_guid.Data1 = device_guid->Data1;
      puVar8 = puVar7 + (uint)bVar9 * -2 + 1;
      puVar6 = puVar5 + (uint)bVar9 * -2 + 1;
      *puVar7 = *puVar5;
      *puVar8 = *puVar6;
      puVar8[(uint)bVar9 * -2 + 1] = puVar6[(uint)bVar9 * -2 + 1];
    }
    g_DirectSoundDevices[iVar1].has_hardware_mixing = 0;
    if ((bStack_78 & 0x20) == 0) {
      g_DirectSoundDevices[iVar1].is_emulated = 0;
      if (DStack_74.dwPrimaryBuffers != 0) {
        g_DirectSoundDevices[iVar1].has_hardware_mixing = 1;
      }
      if (DStack_74.dwFreeHwMixingStaticBuffers != 0) {
        g_DirectSoundDevices[iVar1].has_hardware_mixing = 2;
      }
      if (DStack_74.dwFreeHw3DStaticBuffers == 0) {
        g_INT_02c823dc = 1;
        wincore_winrun_cpp_outputDebugString_FUN_005b3a90("SOUND: No onboard RAM detected.  Forcing samples to load in system memory.\n");
      }
      else {
        g_INT_02c823dc = 1;
        wincore_winrun_cpp_outputDebugString_FUN_005b3a90("SOUND: Onboard RAM detected.  Samples will be loaded into available onboard memory.\n");
      }
    }
    else {
      g_DirectSoundDevices[iVar1].is_emulated = 1;
    }
    _strncpy
              (g_DirectSoundDevices[iVar1].device_description,unaff_retaddr,0xff);
    g_DirectSoundDeviceCount = g_DirectSoundDeviceCount + 1;
    return 1;
  }
  return 1;
}
