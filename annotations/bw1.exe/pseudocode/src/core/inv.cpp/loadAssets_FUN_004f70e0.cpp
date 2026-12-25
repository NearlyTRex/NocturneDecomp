// Name: core_inv.cpp_loadAssets_FUN_004f70e0
// Address: 004f70e0
// Address Range: [[004f70e0, 004f759a]]
// Convention: __cdecl
// Signature: void __cdecl core_inv_cpp_loadAssets_FUN_004f70e0(void)

#include "nocturne.h"

void __cdecl core_inv_cpp_loadAssets_FUN_004f70e0(void)

{
  char cVar1;
  _FILE *p_Var2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  
  g_InventoryScreenHeight = g_INT_0061b49c;
  p_Var2 = engine_dosio_cpp_getFile_FUN_00479180
                     ("data","invsize.txt","rt");
  if (p_Var2 != (_FILE *)0x0) {
    _fscanf(p_Var2,"%d,%d\n",&g_InventoryWidth,&g_InventoryHeight);
    _fclose(p_Var2);
  }
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&g_InvBackgroundBitmap,"invback",g_InventoryWidth,g_InventoryHeight);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d08d8c,"invback2",g_InventoryHeight,g_InventoryHeight);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&g_WeapBackgroundBitmap,"weapback",g_InventoryWidth,g_InventoryHeight);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d08db4,"weapback2",g_InventoryHeight,g_InventoryHeight);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&g_BatteryIconBitmap,"battery",0x10,0x20);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1b9e4,"hbar1",0x1b,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1b9f8,"hbar2",0x1b,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1ba0c,"tommyclip24x24",0x18,0x18);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1ba20,"bullet24x24",0x18,0x18);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1ba34,"lithium24x24",0x18,0x18);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1ba48,"mercurybullet24x24",0x18,0x18);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1ba5c,"shotshell24x24",0x18,0x18);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1ba70,"silverbullet24x24",0x18,0x18);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1ba84,"holybullet24x24",0x18,0x18);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1baf4,"sps100x82",100,0x52);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08,"spsf1",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 1,"spsf2",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 2,"spsf3",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 3,"spsf4",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 4,"spsl1",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 5,"spsl2",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 6,"spsl3",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 7,"spsl4",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 8,"spsm1",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 9,"spsm2",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 10,"spsm3",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 0xb,"spsm4",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 0xc,"spss1",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 0xd,"spss2",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 0xe,"spss3",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (CAlphaBitmap_ARRAY_01d1bb08 + 0xf,"spss4",0x40,0x40);
  engine_alphabit_cpp_CAlphaBitmap_load_FUN_0040d220
            (&CAlphaBitmap_01d1ba98,"compass_background",0x40,0x40);
  pcVar4 = "compass_arrow.raw";
  pcVar5 = g_SMRGLTextureBasic_01d1baac.texture_name;
  do {
    cVar1 = *pcVar4;
    *pcVar5 = cVar1;
    if (cVar1 == '\0') break;
    cVar1 = pcVar4[1];
    pcVar4 = pcVar4 + 2;
    pcVar5[1] = cVar1;
    pcVar5 = pcVar5 + 2;
  } while (cVar1 != '\0');
  engine_texture_cpp_ensureTextureLoaded_FUN_00597a20(&g_SMRGLTextureBasic_01d1baac);
  g_INT_01d1bc48 = -1;
  if (g_CGamePtr->game_pixy < 0x180) {
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d08d8c,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d08db4,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1b9e4,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1b9f8,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1ba0c,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1ba20,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1ba34,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1ba48,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1ba5c,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1ba70,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1ba84,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1ba98,2,2);
    engine_alphabit_cpp_CAlphaBitmap_scale_FUN_0040d840(&CAlphaBitmap_01d1baf4,2,2);
  }
  g_ItemDefinitionCount = 0;
  p_Var2 = engine_dosio_cpp_getFile_FUN_00479180
                     (&g_CHAR_005e61d6,"itemlist.txt","rt");
  if (p_Var2 != (_FILE *)0x0) {
    while ((p_Var2->_flag & 0x10) == 0) {
      iVar3 = core_inv_cpp_loadItem_FUN_004f6e90
                        (g_ItemDefinitionArray + g_ItemDefinitionCount,p_Var2);
      if (iVar3 == 0) break;
      g_ItemDefinitionCount = g_ItemDefinitionCount + 1;
    }
    _fclose(p_Var2);
  }
  return;
}
