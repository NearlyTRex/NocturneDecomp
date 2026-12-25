// Name: crt_unknown.c_FUN_005c0d54
// Address: 005c0d54
// Address Range: [[005c0d54, 005c0d79]]
// Convention: unknown
// Signature: int crt_unknown_c_FUN_005c0d54(_FILE *param_1,int param_2)

#include "nocturne.h"

int FUN_005c0d54(_FILE *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = _fclose(param_1,param_2);
  FUN_005c6ae0(param_1);
  return iVar1;
}
