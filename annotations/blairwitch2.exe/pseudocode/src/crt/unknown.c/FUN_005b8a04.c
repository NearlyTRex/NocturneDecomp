// Name: crt_unknown.c_FUN_005b8a04
// Address: 005b8a04
// Address Range: [[005b8a04, 005b8a29]]
// Convention: unknown
// Signature: int crt_unknown_c_FUN_005b8a04(_FILE *param_1,int param_2)

#include "nocturne.h"

int FUN_005b8a04(_FILE *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = _fclose(param_1,param_2);
  FUN_005be810(param_1);
  return iVar1;
}
