// Name: shape_edittool.cpp_CEditorTools_promptForValidDouble_FUN_0047d900
// Address: 0047d900
// Address Range: [[0047d900, 0047da03]]
// Convention: __cdecl
// Signature: int __cdecl shape_edittool_cpp_CEditorTools_promptForValidDouble_FUN_0047d900(CEditorTools *this_ptr,char *prompt_text,double *result_ptr,int enable_range_check,double min_value,double max_value,int show_current_value)

#include "nocturne.h"

int __cdecl shape_edittool_cpp_CEditorTools_promptForValidDouble_FUN_0047d900(CEditorTools *this_ptr,char *prompt_text,double *result_ptr,int enable_range_check,double min_value,double max_value,int show_current_value)

{
  int iVar1;
  uint uStack_48;
  uint uStack_44;
  ulonglong uStack_40;
  ulonglong uStack_38;
  char acStack_30 [32];
  
  if ((show_current_value & 1U) == 0) {
    acStack_30[0] = '\0';
  }
  else {
    uStack_40 = min_value;
    uStack_38 = max_value;
    _sprintf(acStack_30,"%.15g",*(uint *)result_ptr,
               *(uint *)((int)result_ptr + 4));
    min_value = uStack_40;
    max_value = uStack_38;
  }
  while( true ) {
    while( true ) {
      uStack_40 = min_value;
      uStack_38 = max_value;
      iVar1 = shape_edittool_cpp_CEditorTools_showTextInputDialog_FUN_0047dae0
                        (this_ptr,prompt_text,acStack_30,0x1e,1);
      if (iVar1 == 0) {
        return 0;
      }
      iVar1 = sscanf(acStack_30,"%lf",&uStack_48);
      if (iVar1 == 1) break;
      shape_edittool_cpp_CEditorTools_showError_FUN_0047be40
                (this_ptr,"Please enter a valid number.");
      min_value = uStack_40;
      max_value = uStack_38;
    }
    if ((enable_range_check == 0) ||
       ((uStack_40 <= __BITCAST_DOUBLE(CONCAT44(uStack_44,uStack_48)) &&
        (__BITCAST_DOUBLE(CONCAT44(uStack_44,uStack_48)) <= uStack_38)))) break;
    shape_edittool_cpp_CEditorTools_showError_FUN_0047be40
              (this_ptr,"Please enter a valid integer between %.15g and %.15g.",(uint)uStack_40,uStack_40._4_4_,
               (uint)uStack_38,uStack_38._4_4_);
    min_value = uStack_40;
    max_value = uStack_38;
  }
  *(uint *)result_ptr = uStack_48;
  *(uint *)((int)result_ptr + 4) = uStack_44;
  return 1;
}
