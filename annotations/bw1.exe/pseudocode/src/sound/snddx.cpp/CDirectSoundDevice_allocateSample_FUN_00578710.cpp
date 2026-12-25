// Name: sound_snddx.cpp_CDirectSoundDevice_allocateSample_FUN_00578710
// Address: 00578710
// Address Range: [[00578710, 005789dc]]
// Convention: __cdecl
// Signature: int __cdecl sound_snddx_cpp_CDirectSoundDevice_allocateSample_FUN_00578710(CDirectSoundDevice *this_ptr,CSampleInfo *sample_info)

#include "nocturne.h"

int __cdecl sound_snddx_cpp_CDirectSoundDevice_allocateSample_FUN_00578710(CDirectSoundDevice *this_ptr,CSampleInfo *sample_info)

{
  IDirectSoundBuffer *pIVar1;
  uint uVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char acStack_1d8 [400];
  DSBUFFERDESC DStack_48;
  tWAVEFORMATEX tStack_24;
  
  if (g_DirectSound != (IDirectSound *)0x0) {
    iVar6 = 1;
    iVar4 = 0x18;
    pIVar1 = g_IDirectSoundBuffer_PTR_ARRAY_02c81dc4[6];
    while (pIVar1 != (IDirectSoundBuffer *)0x0) {
      iVar6 = iVar6 + 1;
      if (0x617 < iVar4 + 0x18) break;
      pIVar1 = *(IDirectSoundBuffer **)((int)g_IDirectSoundBuffer_PTR_ARRAY_02c81dc4 + iVar4 + 0x18)
      ;
      iVar4 = iVar4 + 0x18;
    }
    if (iVar6 < 0x41) {
      memset(&tStack_24,0,0x12);
      memset(&DStack_48,0,0x24);
      DStack_48.dwSize = 0x24;
      DStack_48.dwFlags = 0xa0;
      if (g_INT_02c823dc != 0) {
        DStack_48.dwFlags = 0xa8;
      }
      if (g_DirectSound3DListener == (IDirectSound3DListener *)0x0) {
        DStack_48.dwFlags = DStack_48.dwFlags | 0x40;
      }
      else {
        DStack_48.dwFlags = DStack_48.dwFlags | 0x10;
      }
      if (sample_info->streaming_flag == 2) {
        tStack_24.wFormatTag = 0x20;
        tStack_24.nChannels = (WORD)sample_info->num_channels;
        tStack_24.nSamplesPerSec = sample_info->sample_rate;
        iVar4 = (uint)tStack_24.nChannels * sample_info->bit_depth;
        iVar5 = iVar4 >> 0x1f;
        uVar2 = (int)((iVar4 + iVar5 * -0x10) - (uint)(iVar5 << 3 < 0)) >> 4;
        tStack_24.nBlockAlign = (WORD)uVar2;
        tStack_24.nAvgBytesPerSec = sample_info->sample_rate * (uVar2 & 0xffff);
        tStack_24.wBitsPerSample = 4;
        DStack_48.dwBufferBytes = (sample_info->sample_count * sample_info->num_channels) / 2;
      }
      else {
        tStack_24.wFormatTag = 1;
        tStack_24.nChannels = (WORD)sample_info->num_channels;
        tStack_24.nSamplesPerSec = sample_info->sample_rate;
        iVar4 = (uint)tStack_24.nChannels * sample_info->bit_depth;
        iVar5 = iVar4 >> 0x1f;
        uVar2 = (int)((iVar4 + iVar5 * -8) - (uint)(iVar5 << 2 < 0)) >> 3;
        tStack_24.nBlockAlign = (WORD)uVar2;
        uVar2 = uVar2 & 0xffff;
        tStack_24.nAvgBytesPerSec = sample_info->sample_rate * uVar2;
        tStack_24.wBitsPerSample = (WORD)sample_info->bit_depth;
        DStack_48.dwBufferBytes = sample_info->sample_count * uVar2;
      }
      DStack_48.lpwfxFormat = &tStack_24;
      uVar2 = (*g_DirectSound->vtable->CreateSoundBuffer)
                        (g_DirectSound,&DStack_48,
                         g_IDirectSoundBuffer_PTR_ARRAY_02c81dc4 + iVar6 * 6,(LPUNKNOWN)0x0);
      if (uVar2 == 0) {
        if (g_IDirectSoundBuffer_PTR_ARRAY_02c81dc4[iVar6 * 6] != (IDirectSoundBuffer *)0x0) {
          iVar4 = sample_info->bit_depth * 0x100 * sample_info->num_channels;
          iVar5 = iVar4 >> 0x1f;
          g_IDirectSoundBuffer_PTR_ARRAY_02c81dc4[iVar6 * 6 + 2] =
               (IDirectSoundBuffer *)((int)((iVar4 + iVar5 * -8) - (uint)(iVar5 << 2 < 0)) >> 3);
          g_IDirectSoundBuffer_PTR_ARRAY_02c81dc4[iVar6 * 6 + 4] = (IDirectSoundBuffer *)0x0;
          g_IDirectSoundBuffer_PTR_ARRAY_02c81dc4[iVar6 * 6 + 3] =
               (IDirectSoundBuffer *)DStack_48.dwBufferBytes;
          return iVar6;
        }
      }
      else {
        pcVar3 = sound_snddx_cpp_getDirectSoundErrorString_FUN_00577500(uVar2);
        _sprintf(acStack_1d8,"DirectSux: Unable to %s.  (%s)","Create secondary buffer"
                   ,pcVar3);
        sound_sndmain_cpp_logSoundError_FUN_005773f0(acStack_1d8);
      }
      sound_sndmain_cpp_logSoundError_FUN_005773f0("DirectSoundDevice::allocateSample - access failed\n");
      return 0;
    }
  }
  return 0;
}
