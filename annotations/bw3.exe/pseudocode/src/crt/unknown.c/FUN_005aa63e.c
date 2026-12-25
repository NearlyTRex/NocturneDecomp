// Name: crt_unknown.c_FUN_005aa63e
// Address: 005aa63e
// Address Range: [[005aa63e, 005aa648]]
// Convention: unknown
// Signature: void crt_unknown_c_FUN_005aa63e(void)

#include "nocturne.h"

void FUN_005aa63e(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(6);
  (*pcVar1)();
  return;
}
