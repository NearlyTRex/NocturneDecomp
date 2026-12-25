// Name: shape_edittool.cpp_CEditorTools_showYesAllNoCancelDialog_FUN_0047c880
// Address: 0047c880
// Address Range: [[0047c880, 0047c96a]]
// Convention: __cdecl
// Signature: int __cdecl shape_edittool_cpp_CEditorTools_showYesAllNoCancelDialog_FUN_0047c880(CEditorTools *this_ptr,char *format,...)

#include "nocturne.h"

int __cdecl shape_edittool_cpp_CEditorTools_showYesAllNoCancelDialog_FUN_0047c880(CEditorTools *this_ptr,char *format,...)

{
  int iVar1;
  CStrList CStack_18;
  byte *puStack_8;
  
  puStack_8 = &stack0x0000000c;
  _vsprintf(g_CHAR_ARRAY_01c241f0,format,(va_list_t)&puStack_8);
  puStack_8 = (byte *)0x0;
  shape_edittool_cpp_CStrList_ctor_FUN_00480d20(&CStack_18);
  shape_edittool_cpp_CStrList_add_FUN_00480e70(&CStack_18,"^Yes");
  shape_edittool_cpp_CStrList_add_FUN_00480e70(&CStack_18,"Yes to ^All");
  shape_edittool_cpp_CStrList_add_FUN_00480e70(&CStack_18,"^No");
  shape_edittool_cpp_CStrList_add_FUN_00480e70(&CStack_18,"^Cancel");
  iVar1 = shape_edittool_cpp_showMultiChoiceDialog_FUN_0047c0f0
                    ((CStrList *)g_CHAR_ARRAY_01c241f0,(char *)&CStack_18,0);
  if (iVar1 == 0) {
    iVar1 = 1;
  }
  else if (iVar1 == 1) {
    iVar1 = 2;
  }
  else {
    if (iVar1 != 2) {
      shape_edittool_cpp_CStrList_dtor_FUN_00480d40(&CStack_18,0);
      return -1;
    }
    iVar1 = 0;
  }
  shape_edittool_cpp_CStrList_dtor_FUN_00480d40(&CStack_18,0);
  return iVar1;
}
