// Name: shape_edittool.cpp_CStrList_populateFromFilesNoDuplicates_FUN_0049a0d0
// Address: 0049a0d0
// Address Range: [[0049a0d0, 0049a2fe]]
// Convention: __cdecl
// Signature: void __cdecl shape_edittool_cpp_CStrList_populateFromFilesNoDuplicates_FUN_0049a0d0(CStrList *this_ptr,char *directory_path,char *file_pattern)

#include "nocturne.h"

void __cdecl shape_edittool_cpp_CStrList_populateFromFilesNoDuplicates_FUN_0049a0d0(CStrList *this_ptr,char *directory_path,char *file_pattern)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  int index;
  byte bVar6;
  CFileFinder *str2;
  CPodSearchContext local_844;
  CFileFinder local_528;
  char local_414 [260];
  char local_310;
  byte local_30f [255];
  char local_210 [256];
  char local_110 [256];
  
  bVar6 = 0;
  if ((directory_path == (char *)0x0) || (*directory_path == '\0')) {
    pcVar3 = local_110;
    do {
      cVar1 = *file_pattern;
      *pcVar3 = cVar1;
      if (cVar1 == '\0') break;
      cVar1 = file_pattern[1];
      file_pattern = file_pattern + 2;
      pcVar3[1] = cVar1;
      pcVar3 = pcVar3 + 2;
    } while (cVar1 != '\0');
  }
  else {
    _sprintf(local_110,"%s\\%s",directory_path,file_pattern);
  }
  if (g_CDemonPodPtr != (CDemonPod *)0x0) {
    engine_pod_cpp_CPod_initSearch_FUN_0053cb00(&g_CDemonPodPtr->base,local_110,&local_844);
    while (local_844.current_file_info.found_path[0] != '\0') {
      engine_dosio_cpp_splitPath_FUN_00479580
                ((char *)&local_844,(char *)0x0,(char *)0x0,local_210,&local_310);
      if (local_310 == '.') {
        uVar5 = 0xffffffff;
        pcVar3 = &local_310;
        do {
          if (uVar5 == 0) break;
          uVar5 = uVar5 - 1;
          cVar1 = *pcVar3;
          pcVar3 = pcVar3 + (uint)bVar6 * -2 + 1;
        } while (cVar1 != '\0');
        memmove(&local_310,local_30f,~uVar5 - 1);
      }
      engine_dosio_cpp_makePath_FUN_004795b0(local_414,(char *)0x0,(char *)0x0,local_210,&local_310)
      ;
      iVar2 = shape_edittool_cpp_CStrList_findString_FUN_00499960(this_ptr,local_414);
      if (iVar2 < 0) {
        shape_edittool_cpp_CStrList_add_FUN_004994d0(this_ptr,local_414);
      }
      engine_pod_cpp_CPod_getNextSearchResult_FUN_0053cb50(&g_CDemonPodPtr->base,&local_844);
    }
  }
  iVar2 = this_ptr->item_count;
  engine_dosio_cpp_CFileFinder_ctor_FUN_00479320(&local_528);
  engine_dosio_cpp_CFileFinder_openSearch_FUN_00479360(&local_528,local_110);
  do {
    if (local_528.filename[0] == '\0') {
      engine_dosio_cpp_CFileFinder_closeSearch_FUN_00479460(&local_528);
      engine_dosio_cpp_CFileFinder_dtor_FUN_00479340(&local_528,0);
      return;
    }
    index = 0;
    if (0 < iVar2) {
      do {
        str2 = &local_528;
        pcVar3 = shape_edittool_cpp_CStrList_getStringAt_FUN_004998a0(this_ptr,index);
        iVar4 = _stricmp(pcVar3,str2->filename);
        if (iVar4 == 0) goto LAB_0049a255;
        index = index + 1;
      } while (index < iVar2);
    }
    shape_edittool_cpp_CStrList_add_FUN_004994d0(this_ptr,local_528.filename);
LAB_0049a255:
    engine_dosio_cpp_CFileFinder_findNext_FUN_004793e0(&local_528);
  } while( true );
}
