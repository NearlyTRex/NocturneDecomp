// Name: core_trigger.cpp_CTrigger_calculateTestRadius_FUN_0056eed0
// Address: 0056eed0
// Address Range: [[0056eed0, 0056ef90]]
// Convention: __cdecl
// Signature: void __cdecl core_trigger_cpp_CTrigger_calculateTestRadius_FUN_0056eed0(CTrigger *this_ptr)

#include "nocturne.h"

void __cdecl core_trigger_cpp_CTrigger_calculateTestRadius_FUN_0056eed0(CTrigger *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  double dVar5;
  float afStackY_1018 [1004];
  float local_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  CBoundingBox3D local_48;
  float fStack_30;
  float afStack_2c [4];
  float fStack_1c;
  
  bVar4 = 0;
  switch(this_ptr->trigger_cause) {
  case TRIGGER_CAUSE_HERO:
  case TRIGGER_CAUSE_ACTOR:
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_48);
    pCVar2 = &local_48;
    pfVar3 = &stack0xffffffa0;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *pfVar3 = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
    }
    afStack_2c[2] = fStack_54 - local_60;
    afStack_2c[3] = fStack_50 - fStack_5c;
    fStack_1c = fStack_4c - fStack_58;
    fStack_30 = fStack_54 - local_60;
    afStack_2c[(uint)bVar4 * -2] = afStack_2c[(uint)bVar4 * -2 + 3];
    afStack_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         afStack_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4];
    dVar5 = ceil
                      ((double)(SQRT(afStack_2c[1] * afStack_2c[1] +
                                     fStack_30 * fStack_30 + afStack_2c[0] * afStack_2c[0]) +
                               (float)10));
    this_ptr->test_radius = (float)dVar5;
  }
  return;
}
