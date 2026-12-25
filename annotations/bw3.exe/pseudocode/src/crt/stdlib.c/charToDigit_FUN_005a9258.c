// Name: crt_stdlib.c_charToDigit_FUN_005a9258
// Address: 005a9258
// Address Range: [[005a9258, 005a9286]]
// Convention: __cdecl
// Signature: int __cdecl crt_stdlib_c_charToDigit_FUN_005a9258(char ch)

#include "nocturne.h"

int __cdecl charToDigit(char ch)

{
  int iVar1;
  undefined3 in_stack_00000005;
  
  if ((0x2f < _ch) && (_ch < 0x3a)) {
    return _ch + -0x30;
  }
  iVar1 = tolower(_ch);
  if ((0x60 < iVar1) && (iVar1 < 0x67)) {
    return iVar1 + -0x57;
  }
  return 0x10;
}
