// Name: core_demnfolk.cpp_getObjectHeightScale_FUN_00458630
// Address: 00458630
// Address Range: [[00458630, 004586c3]]
// Convention: __cdecl
// Signature: float __cdecl core_demnfolk_cpp_getObjectHeightScale_FUN_00458630(CDemonActor *actor)

#include "nocturne.h"

float __cdecl core_demnfolk_cpp_getObjectHeightScale_FUN_00458630(CDemonActor *actor)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_1008 [1004];
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  CBoundingBox3D CStack_38;
  float fStack_20;
  float afStack_1c [4];
  float fStack_c;
  uint uStack_8;
  
  bVar4 = 0;
  uStack_8 = 0x3f800000;
  if (actor == (CDemonActor *)0x0) {
    return 1.0;
  }
  (*((actor->vtable)._ub)->getBoundingBox)(actor,&CStack_38);
  pCVar2 = &CStack_38;
  pfVar3 = &stack0xffffffb0;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  fStack_20 = fStack_44 - fStack_50;
  afStack_1c[0] = fStack_40 - fStack_4c;
  afStack_1c[1] = fStack_3c - fStack_48;
  afStack_1c[2] = fStack_44 - fStack_50;
  afStack_1c[(uint)bVar4 * -2 + 3] = afStack_1c[(uint)bVar4 * -2];
  afStack_1c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
       afStack_1c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
  return fStack_c * (float)0.5 + 1.0;
}
