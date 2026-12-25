// Name: core_script.cpp_CScript_loadScript_FUN_00543e00
// Address: 00543e00
// Address Range: [[00543e00, 00543fcc]]
// Convention: __cdecl
// Signature: int __cdecl core_script_cpp_CScript_loadScript_FUN_00543e00(CScript *this_ptr,char *filename)

#include "nocturne.h"

int __cdecl core_script_cpp_CScript_loadScript_FUN_00543e00(CScript *this_ptr,char *filename)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  _FILE *file_handle;
  long lVar4;
  long lVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  char *pcVar9;
  byte bVar11;
  char local_318 [512];
  char local_118 [260];
  CStrList *local_14;
  char *pcVar10;
  
  bVar11 = 0;
  core_script_cpp_CScript_clear_FUN_00543740(this_ptr);
  iVar3 = engine_dosio_cpp_getFileSize_FUN_00478fb0("world",filename);
  if (0 < iVar3) {
    splitpath(filename,(char *)0x0,(char *)0x0,local_118,(char *)0x0);
    pcVar8 = ".txt";
    iVar7 = -1;
    pcVar10 = local_118;
    do {
      pcVar9 = pcVar10;
      if (iVar7 == 0) break;
      iVar7 = iVar7 + -1;
      pcVar9 = pcVar10 + (uint)bVar11 * -2 + 1;
      cVar1 = *pcVar10;
      pcVar10 = pcVar9;
    } while (cVar1 != '\0');
    pcVar9 = pcVar9 + -1;
    do {
      cVar1 = *pcVar8;
      *pcVar9 = cVar1;
      if (cVar1 == '\0') break;
      cVar1 = pcVar8[1];
      pcVar8 = pcVar8 + 2;
      pcVar9[1] = cVar1;
      pcVar9 = pcVar9 + 2;
    } while (cVar1 != '\0');
    core_script_cpp_CScript_dbLoad_FUN_0054af20(this_ptr,local_118);
    file_handle = engine_dosio_cpp_getFile_FUN_00479180("world",filename,"rt");
    if (file_handle != (_FILE *)0x0) {
      lVar4 = _ftell(file_handle);
      local_14 = &this_ptr->script_text;
      bVar2 = true;
      do {
        iVar7 = 0;
        while( true ) {
          lVar5 = _ftell(file_handle);
          if (iVar3 + lVar4 <= lVar5) break;
          iVar6 = _fgetc(file_handle);
          if (iVar6 == -1) goto LAB_00543f00;
          if (iVar6 != 0xd) {
            if (iVar6 == 10) goto LAB_00543f00;
            if (iVar6 == 0) {
              _fclose(file_handle);
              iVar3 = shape_edittool_cpp_CStrList_getItemCount_FUN_0049df50(&this_ptr->script_text);
              shape_edittool_cpp_CEditorTools_showError_FUN_004943a0
                        (g_CEditorToolsPtr,"Probable non-text file %s detected near line %d.  Cannot use script.",filename,iVar3 + 1);
              core_script_cpp_CScript_clear_FUN_00543740(this_ptr);
              return 0;
            }
            local_318[iVar7] = (char)iVar6;
            iVar7 = iVar7 + 1;
          }
        }
        bVar2 = false;
LAB_00543f00:
        local_318[iVar7] = '\0';
        shape_edittool_cpp_CStrList_add_FUN_004994d0(local_14,local_318);
        if (!bVar2) {
          _fclose(file_handle);
          core_script_cpp_CScript_buildParsedLines_FUN_00543fd0(this_ptr);
          core_script_cpp_CScript_initRuntime_FUN_00544190(this_ptr);
          return 1;
        }
      } while( true );
    }
  }
  return 1;
}
