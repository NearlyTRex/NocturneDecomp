// Name: core_health.cpp_CHealthItem_process_FUN_004cdb60
// Address: 004cdb60
// Address Range: [[004cdb60, 004cdd9c]]
// Convention: __cdecl
// Signature: void __cdecl core_health_cpp_CHealthItem_process_FUN_004cdb60(CHealthItem *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_health_cpp_CHealthItem_process_FUN_004cdb60(CHealthItem *this_ptr,float delta_time)

{
  CDemonActor_vtable *pCVar1;
  float fVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  uint *puVar5;
  CMatrix3x4f *pCVar6;
  float *pfVar7;
  uint *puVar8;
  CMatrix3x4f *pCVar9;
  byte bVar10;
  float afStackY_18ac [1478];
  CMatrix3x4f CStack_160;
  CMatrix3x4f CStack_130;
  CBoundingBox3D CStack_100;
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  float fStack_dc;
  float fStack_d8;
  float fStack_d4;
  CQuaternion4f CStack_d0;
  CQuaternion4f CStack_c0;
  CVector3f CStack_b0;
  float fStack_a4;
  float afStack_a0 [2];
  CVector3f CStack_98;
  float fStack_8c;
  float afStack_88 [4];
  float fStack_78;
  CVector3f CStack_74;
  CVector3f CStack_68;
  CVector3f CStack_5c;
  CVector3f CStack_50;
  float fStack_44;
  float afStack_40 [4];
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar10 = 0;
  core_bwspart_cpp_CSimpleParticleSystem_process_FUN_005a8180
            ((this_ptr->base).particle_systems,delta_time);
  fVar2 = this_ptr->check_timer - delta_time;
  this_ptr->check_timer = fVar2;
  if (0.0 < fVar2) {
    return;
  }
  pCVar1 = (this_ptr->base).vtable._ub;
  this_ptr->check_timer = 0.2;
  (*pCVar1->getBoundingBox)(&this_ptr->base,&CStack_100);
  pCVar4 = &CStack_100;
  pfVar7 = &fStack_e8;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *pfVar7 = (pCVar4->min).x;
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar10 * -2 + 1) * 4);
    pfVar7 = pfVar7 + (uint)bVar10 * -2 + 1;
  }
  fStack_44 = fStack_e8 + fStack_dc;
  afStack_40[0] = fStack_e4 + fStack_d8;
  afStack_40[1] = fStack_e0 + fStack_d4;
  fStack_a4 = fStack_e8 + fStack_dc;
  afStack_a0[(uint)bVar10 * -2] = afStack_40[(uint)bVar10 * -2];
  afStack_a0[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1] =
       afStack_40[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1];
  fStack_2c = fStack_a4 * 0.5f;
  fStack_28 = afStack_a0[0] * 0.5f;
  fStack_24 = afStack_a0[1] * 0.5f;
  fStack_1c = core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60(0.0,6.2831855);
  fStack_14 = fStack_1c;
  fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60(0.0,6.2831855);
  fStack_14 = fStack_18;
  fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60(0.0,6.2831855);
  CStack_50.x = fStack_1c;
  fStack_20 = fStack_14;
  CStack_50.y = fStack_18;
  CStack_50.z = fStack_14;
  afStack_88[2] = fStack_2c;
  afStack_88[(uint)bVar10 * -2 + 3] = afStack_40[(uint)bVar10 * -2 + 6];
  afStack_88[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 4] =
       afStack_40[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 7];
  core_xform_cpp_eulerToQuaternion_FUN_00594380(&CStack_50,&CStack_c0);
  CStack_d0.w = CStack_c0.w;
  puVar8 = (uint *)((int)&CStack_d0 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
  puVar5 = (uint *)((int)&CStack_c0 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
  *(uint *)((int)&CStack_d0 + (uint)bVar10 * -8 + 4) =
       *(uint *)((int)&CStack_c0 + (uint)bVar10 * -8 + 4);
  *puVar8 = *puVar5;
  puVar8[(uint)bVar10 * -2 + 1] = puVar5[(uint)bVar10 * -2 + 1];
  core_xform_cpp_quaternionToMatrix3x4_FUN_00593a10(&CStack_d0,&CStack_160);
  CStack_68.x = 0.0;
  pCVar6 = &CStack_160;
  pCVar9 = &CStack_130;
  for (iVar3 = 0xc; iVar3 != 0; iVar3 = iVar3 + -1) {
    pCVar9->m[0].w = pCVar6->m[0].w;
    pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar10 * -2 + 1) * 4);
    pCVar9 = (CMatrix3x4f *)((int)pCVar9 + ((uint)bVar10 * -2 + 1) * 4);
  }
  CStack_68.y = 0.0;
  CStack_68.z = 0.5;
  core_xform_cpp_transformVector3x4_FUN_00591530(&CStack_68,&CStack_130,&CStack_98);
  fStack_8c = CStack_98.x;
  afStack_88[(uint)bVar10 * -2] = *(float *)((int)&CStack_98 + (uint)bVar10 * -8 + 4);
  afStack_88[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1] =
       *(float *)((int)&CStack_98 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
  afStack_40[2] = fStack_8c + afStack_88[2];
  afStack_40[3] = afStack_88[0] + afStack_88[3];
  fStack_30 = afStack_88[1] + fStack_78;
  CStack_74.x = fStack_8c + afStack_88[2];
  *(float *)((int)&CStack_74 + (uint)bVar10 * -8 + 4) = afStack_40[(uint)bVar10 * -2 + 3];
  *(float *)((int)&CStack_74 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
       afStack_40[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 4];
  CStack_5c.x = g_ZeroVector.x;
  *(uint *)((int)&CStack_5c + (uint)bVar10 * -8 + 4) =
       *(uint *)((int)&g_ZeroVector + (uint)bVar10 * -8 + 4);
  *(uint *)((int)&CStack_5c + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
       *(uint *)((uint)bVar10 * -8 + 0x2653714 + (uint)bVar10 * -8);
  CStack_b0.y = 1.0;
  CStack_b0.x = 0.0;
  CStack_b0.z = 0.0;
  CStack_74.x = CStack_74.x + (this_ptr->base).location.position.x;
  CStack_74.y = CStack_74.y + (this_ptr->base).location.position.y;
  CStack_74.z = CStack_74.z + (this_ptr->base).location.position.z;
  core_bwspart_cpp_CSimpleParticleSystem_emit_FUN_005a8300
            (g_CSimpleParticleSystemPtr,1.0,1.0,0.0,0.4,0.0,1.0,0.0,0.0,&CStack_74,&CStack_5c,
             &CStack_b0,0);
  return;
}
