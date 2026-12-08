// Name: core_zombiepriest.cpp_getObjectGrabPointLocal_FUN_0058d2f0
// Address: 0058d2f0
// Address Range: [[0058d2f0, 0058d3a9]]
// Convention: __stack_esi
// Signature: CVector3f * __stack_esi core_zombiepriest_cpp_getObjectGrabPointLocal_FUN_0058d2f0(CDemonActor *actor,CVector3f *out_point)

#include "nocturne.h"

CVector3f * __stack_esi core_zombiepriest_cpp_getObjectGrabPointLocal_FUN_0058d2f0(CDemonActor *actor,CVector3f *out_point)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_1028 [1005];
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  CBoundingBox3D CStack_58;
  float fStack_40;
  float afStack_3c [4];
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar4 = 0;
  (*((actor->vtable)._ub)->getBoundingBox)(actor,&CStack_58);
  pCVar2 = &CStack_58;
  pfVar3 = &stack0xffffff90;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  fStack_40 = fStack_70 + fStack_64;
  afStack_3c[0] = fStack_6c + fStack_60;
  afStack_3c[1] = fStack_68 + fStack_5c;
  fStack_1c = fStack_70 + fStack_64;
  afStack_3c[(uint)bVar4 * -2 + 9] = afStack_3c[(uint)bVar4 * -2];
  afStack_3c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 10] =
       afStack_3c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
  fStack_28 = fStack_1c * 0.5f;
  fStack_24 = fStack_18 * 0.5f;
  fStack_20 = fStack_14 * 0.5f;
  afStack_3c[2] = fStack_1c * 0.5f;
  afStack_3c[(uint)bVar4 * -2 + 3] = afStack_3c[(uint)bVar4 * -2 + 6];
  afStack_3c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
       afStack_3c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7];
  fStack_2c = fStack_68 + (float)0.40000000000000002;
  pfVar3 = (float *)((int)out_point + (uint)bVar4 * -8 + 4);
  out_point->x = afStack_3c[2];
  *pfVar3 = afStack_3c[(uint)bVar4 * -2 + 3];
  pfVar3[(uint)bVar4 * -2 + 1] = afStack_3c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4];
  return out_point;
}
