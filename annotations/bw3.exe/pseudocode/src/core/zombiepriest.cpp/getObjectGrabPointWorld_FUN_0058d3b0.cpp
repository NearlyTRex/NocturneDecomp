// Name: core_zombiepriest.cpp_getObjectGrabPointWorld_FUN_0058d3b0
// Address: 0058d3b0
// Address Range: [[0058d3b0, 0058d4a5]]
// Convention: __stack_esi
// Signature: CVector3f * __stack_esi core_zombiepriest_cpp_getObjectGrabPointWorld_FUN_0058d3b0(CDemonActor *actor,CVector3f *out_point)

#include "nocturne.h"

CVector3f * __stack_esi core_zombiepriest_cpp_getObjectGrabPointWorld_FUN_0058d3b0(CDemonActor *actor,CVector3f *out_point)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  uint *puVar4;
  byte bVar5;
  float afStackY_1040 [1004];
  CBoundingBox3D CStack_88;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  CVector3f CStack_58;
  float fStack_4c;
  float afStack_48 [2];
  CVector3f CStack_40;
  CVector3f CStack_34;
  CVector3f CStack_28;
  float fStack_1c;
  float afStack_18 [3];
  
  bVar5 = 0;
  (*((actor->vtable)._ub)->getBoundingBox)(actor,&CStack_88);
  pCVar2 = &CStack_88;
  pfVar3 = &fStack_70;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = *(float *)pCVar2;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar5 * -2 + 1;
  }
  core_actor_cpp_CVector3f_ctor_FUN_0040d220(&CStack_28);
  CStack_28.x = fStack_70 + fStack_64;
  CStack_28.y = fStack_6c + fStack_60;
  CStack_28.z = fStack_68 + fStack_5c;
  fStack_1c = fStack_70 + fStack_64;
  afStack_18[(uint)bVar5 * -2] = *(float *)((int)&CStack_28 + (uint)bVar5 * -8 + 4);
  afStack_18[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       *(float *)((int)&CStack_28 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  core_actor_cpp_CVector3f_ctor_FUN_0040d220(&CStack_58);
  CStack_58.x = fStack_1c * 0.5f;
  CStack_58.y = afStack_18[0] * 0.5f;
  CStack_58.z = afStack_18[1] * 0.5f;
  fStack_4c = fStack_1c * 0.5f;
  afStack_48[(uint)bVar5 * -2] = *(float *)((int)&CStack_58 + (uint)bVar5 * -8 + 4);
  afStack_48[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       *(float *)((int)&CStack_58 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  afStack_48[1] = fStack_68 + (float)0.40000000000000002;
  CStack_40.x = fStack_4c;
  *(float *)((int)&CStack_40 + (uint)bVar5 * -8 + 4) = afStack_48[(uint)bVar5 * -2];
  *(float *)((int)&CStack_40 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       afStack_48[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(actor,&CStack_40,&CStack_34);
  puVar4 = (uint *)((int)out_point + (uint)bVar5 * -8 + 4);
  out_point->x = CStack_34.x;
  *puVar4 = *(uint *)((int)&CStack_34 + (uint)bVar5 * -8 + 4);
  puVar4[(uint)bVar5 * -2 + 1] =
       *(uint *)((int)&CStack_34 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  return out_point;
}
