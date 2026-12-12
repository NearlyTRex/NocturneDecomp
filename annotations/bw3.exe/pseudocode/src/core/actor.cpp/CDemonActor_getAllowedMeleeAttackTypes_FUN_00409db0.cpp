// Name: core_actor.cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409db0
// Address: 00409db0
// Address Range: [[00409db0, 00409f5d]]
// Convention: __cdecl
// Signature: int __cdecl core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409db0(CDemonActor *this_ptr)

#include "nocturne.h"

int __cdecl core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409db0(CDemonActor *this_ptr)

{
  int iVar1;
  uint uVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1010 [995];
  CBoundingBox3D CStack_58;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float afStack_24 [4];
  float fStack_14;
  
  bVar5 = 0;
  (*((this_ptr->vtable)._ub)->getBoundingBox)(this_ptr,&CStack_58);
  pCVar3 = &CStack_58;
  pfVar4 = &fStack_40;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  fStack_28 = fStack_34 - fStack_40;
  afStack_24[0] = fStack_30 - fStack_3c;
  afStack_24[1] = fStack_2c - fStack_38;
  afStack_24[2] = fStack_34 - fStack_40;
  afStack_24[(uint)bVar5 * -2 + 3] = afStack_24[(uint)bVar5 * -2];
  afStack_24[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
       afStack_24[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  uVar2 = 0;
  if (((((afStack_24[2] < (float)2) && (afStack_24[3] < (float)2))
       && (fStack_14 < (float)2)) &&
      (((float)0.69999999999999996 < afStack_24[2] && ((float)0.69999999999999996 < afStack_24[3])))) &&
     ((float)0.69999999999999996 < fStack_14)) {
    uVar2 = 4;
  }
  if (((afStack_24[2] < 1.0) && (afStack_24[3] < 1.0)) &&
     (((float)2 < fStack_14 &&
      (((fStack_14 < (float)6 && (afStack_24[2] < fStack_14)) &&
       (afStack_24[3] < fStack_14)))))) {
    uVar2 = uVar2 | 2;
  }
  if ((((afStack_24[2] < 1.0) && (afStack_24[3] < 1.0)) &&
      ((1.0 < fStack_14 && ((fStack_14 < (float)2 && (afStack_24[2] < fStack_14)))))
      ) && (afStack_24[3] < fStack_14)) {
    uVar2 = uVar2 | 4;
  }
  return uVar2;
}
