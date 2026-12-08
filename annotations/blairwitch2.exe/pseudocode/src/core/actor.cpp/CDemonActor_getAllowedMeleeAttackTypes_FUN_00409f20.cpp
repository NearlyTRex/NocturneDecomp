// Name: core_actor.cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409f20
// Address: 00409f20
// Address Range: [[00409f20, 0040a046]]
// Convention: __cdecl
// Signature: int __cdecl core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409f20(CDemonActor *this_ptr)

#include "nocturne.h"

int __cdecl core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409f20(CDemonActor *this_ptr)

{
  int iVar1;
  uint uVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1010 [1001];
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  CBoundingBox3D CStack_40;
  float fStack_28;
  float afStack_24 [4];
  float fStack_14;
  
  bVar5 = 0;
  (*((this_ptr->vtable)._ub)->getBoundingBox)(this_ptr,&CStack_40);
  pCVar3 = &CStack_40;
  pfVar4 = &stack0xffffffa8;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  fStack_28 = fStack_4c - fStack_58;
  afStack_24[0] = fStack_48 - fStack_54;
  afStack_24[1] = fStack_44 - fStack_50;
  afStack_24[2] = fStack_4c - fStack_58;
  afStack_24[(uint)bVar5 * -2 + 3] = afStack_24[(uint)bVar5 * -2];
  afStack_24[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
       afStack_24[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  uVar2 = 0;
  if ((((afStack_24[2] < 1.0) && (afStack_24[3] < 1.0)) && ((float)2 < fStack_14))
     && (((fStack_14 < (float)6 && (afStack_24[2] < fStack_14)) &&
         (afStack_24[3] < fStack_14)))) {
    uVar2 = 2;
  }
  if (((afStack_24[2] < 1.0) && (afStack_24[3] < 1.0)) &&
     ((1.0 < fStack_14 &&
      (((fStack_14 < (float)2 && (afStack_24[2] < fStack_14)) &&
       (afStack_24[3] < fStack_14)))))) {
    uVar2 = uVar2 | 4;
  }
  return uVar2;
}
