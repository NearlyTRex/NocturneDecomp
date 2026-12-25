// Name: crt_unknown.c_FUN_005bf50e
// Address: 005bf50e
// Address Range: [[005bf50e, 005bf518]]
// Convention: unknown
// Signature: void crt_unknown_c_FUN_005bf50e(void)

#include "nocturne.h"

void FUN_005bf50e(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(6);
  (*pcVar1)();
  return;
}
