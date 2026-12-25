// Name: crt_stdio.c_fclose_FUN_005b8af0
// Address: 005b8af0
// Address Range: [[005b8af0, 005b8be1]]
// Convention: __cdecl
// Signature: int __cdecl crt_stdio_c_fclose_FUN_005b8af0(_FILE *file_handle,int force_close_flag)

#include "nocturne.h"

int __cdecl _fclose(_FILE *file_handle,int force_close_flag)

{
  uint uVar1;
  long lVar2;
  uint uVar3;
  char acStack_124 [276];
  
  if (file_handle->_flag == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0;
    if ((file_handle->_flag & 0x1000) != 0) {
      uVar1 = FUN_005bea80(file_handle);
    }
    (*(code *)PTR_crt_unknown_c_FUN_005bce04_0061f2a8)(file_handle->_handle);
    lVar2 = _ftell(file_handle);
    if (lVar2 != -1) {
      FUN_005bebb0(file_handle->_handle,lVar2,0);
    }
    if (force_close_flag != 0) {
      uVar3 = FUN_005bec40(file_handle->_handle);
      uVar1 = uVar1 | uVar3;
    }
    if ((file_handle->_flag & 8) != 0) {
      debugFree(file_handle->_link->__reserve_end);
      file_handle->_link->__reserve_end = (char *)0x0;
    }
    if ((file_handle->_flag & 0x800) != 0) {
      FUN_005b8a3c(acStack_124,*(byte *)&file_handle->_link->__get_ptr);
      _remove(acStack_124);
    }
    (*(code *)PTR_crt_unknown_c_FUN_005bce04_0061f2ac)(file_handle->_handle);
    if (force_close_flag != 0) {
      (*(code *)PTR_crt_unknown_c_FUN_005bce18_0061f2b4)(file_handle->_handle);
    }
  }
  return uVar1;
}
