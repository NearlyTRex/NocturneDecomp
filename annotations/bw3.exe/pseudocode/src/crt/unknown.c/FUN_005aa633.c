// Name: crt_unknown.c_FUN_005aa633
// Address: 005aa633
// Address Range: [[005aa633, 005aa63d]]
// Convention: unknown
// Signature: void crt_unknown_c_FUN_005aa633(void)

#include "nocturne.h"

void FUN_005aa633(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(6);
  (*pcVar1)();
  return;
}
