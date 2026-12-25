// Name: crt_unknown.c_FUN_005c1594
// Address: 005c1594
// Address Range: [[005c1594, 005c1612]]
// Convention: unknown
// Signature: _FILE * crt_unknown_c_FUN_005c1594(_FILE *param_1)

#include "nocturne.h"

_FILE * FUN_005c1594(_FILE *param_1)

{
  _FILE *file_handle;
  FileListNode *pFVar1;
  FileListNode *pFVar2;
  
  (*(code *)PTR_crt_unknown_c_FUN_005c50d4_00626610)();
  for (pFVar1 = g_AllocatedListHead; pFVar1 != (FileListNode *)0x0; pFVar1 = pFVar1->next) {
    file_handle = pFVar1->file_struct;
    if (param_1 == file_handle) {
      if ((file_handle->_flag & 3) != 0) {
        _fclose(file_handle,1);
      }
      (*(code *)PTR_crt_unknown_c_FUN_005c50d4_00626614)();
      return param_1;
    }
  }
  pFVar1 = (FileListNode *)&g_FreeListHeadPointer;
  do {
    pFVar2 = pFVar1;
    pFVar1 = pFVar2->next;
    if (pFVar1 == (FileListNode *)0x0) {
      setErrno(4);
      (*(code *)PTR_crt_unknown_c_FUN_005c50d4_00626614)();
      return (_FILE *)0x0;
    }
  } while (param_1 != pFVar1->file_struct);
  pFVar2->next = pFVar1->next;
  pFVar1->next = g_AllocatedListHead;
  g_AllocatedListHead = pFVar1;
  (*(code *)PTR_crt_unknown_c_FUN_005c50d4_00626614)();
  return param_1;
}
