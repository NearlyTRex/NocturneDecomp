// Name: crt_stdlib.c_charToDigit_FUN_005c63e8
// Address: 005c63e8
// Address Range: [[005c63e8, 005c6416]]
// Convention: __cdecl
// Signature: int __cdecl crt_stdlib_c_charToDigit_FUN_005c63e8(char ch)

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
