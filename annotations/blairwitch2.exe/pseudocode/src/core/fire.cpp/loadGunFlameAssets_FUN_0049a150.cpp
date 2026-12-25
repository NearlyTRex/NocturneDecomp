// Name: core_fire.cpp_loadGunFlameAssets_FUN_0049a150
// Address: 0049a150
// Address Range: [[0049a150, 0049a19a]]
// Convention: __cdecl
// Signature: void __cdecl core_fire_cpp_loadGunFlameAssets_FUN_0049a150(void)

#include "nocturne.h"

void __cdecl core_fire_cpp_loadGunFlameAssets_FUN_0049a150(void)

{
  int iVar1;
  SMRGLTextureBasic *texture;
  int iVar2;
  char *buffer;
  
  iVar2 = 0xbe;
  iVar1 = 0;
  buffer = g_GunFlameTextures[0].texture_name;
  do {
    texture = g_GunFlameTextures + iVar1;
    _sprintf(buffer,"fr46%03d.raw",iVar2);
    iVar2 = iVar2 + 1;
    buffer = buffer + 0x18;
    iVar1 = iVar1 + 1;
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046ca00
              (g_CDemonRenderer_PTR_0060b280,texture);
  } while (iVar1 < 0x14);
  return;
}
