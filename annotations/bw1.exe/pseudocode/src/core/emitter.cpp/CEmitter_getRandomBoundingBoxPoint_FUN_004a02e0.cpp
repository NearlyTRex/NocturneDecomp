// Name: core_emitter.cpp_CEmitter_getRandomBoundingBoxPoint_FUN_004a02e0
// Address: 004a02e0
// Address Range: [[004a02e0, 004a0383]]
// Convention: __stack_esi
// Signature: CVector3f * __stack_esi core_emitter_cpp_CEmitter_getRandomBoundingBoxPoint_FUN_004a02e0(CEmitter *this_ptr,CVector3f *out_point)

#include "nocturne.h"

CVector3f * __stack_esi core_emitter_cpp_CEmitter_getRandomBoundingBoxPoint_FUN_004a02e0(CEmitter *this_ptr,CVector3f *out_point)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  uint *puVar4;
  byte bVar5;
  float afStackY_1004 [1001];
  float local_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  CBoundingBox3D local_40;
  CVector3f CStack_28;
  CVector3f CStack_1c;
  float fStack_10;
  
  bVar5 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_40);
  pCVar2 = &local_40;
  pfVar3 = &stack0xffffffa8;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar5 * -2 + 1;
  }
  CStack_28.x = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(local_58,fStack_4c);
  fStack_10 = CStack_28.x;
  CStack_28.y = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fStack_54,fStack_48);
  fStack_10 = CStack_28.y;
  CStack_28.z = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fStack_50,fStack_44);
  fStack_10 = CStack_28.z;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(&this_ptr->base,&CStack_28,&CStack_1c);
  puVar4 = (uint *)((int)out_point + (uint)bVar5 * -8 + 4);
  out_point->x = CStack_1c.x;
  *puVar4 = *(uint *)((int)&CStack_1c + (uint)bVar5 * -8 + 4);
  puVar4[(uint)bVar5 * -2 + 1] =
       *(uint *)((int)&CStack_1c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  return out_point;
}
