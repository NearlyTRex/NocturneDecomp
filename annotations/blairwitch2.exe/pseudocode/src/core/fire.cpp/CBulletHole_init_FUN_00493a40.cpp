// Name: core_fire.cpp_CBulletHole_init_FUN_00493a40
// Address: 00493a40
// Address Range: [[00493a40, 00493ce3]]
// Convention: __cdecl
// Signature: void __cdecl core_fire_cpp_CBulletHole_init_FUN_00493a40(CBulletHole *this_ptr,CVector3f *hit_position,CVector3f *surface_normal,CDemonActor *hit_actor)

#include "nocturne.h"

void __cdecl core_fire_cpp_CBulletHole_init_FUN_00493a40(CBulletHole *this_ptr,CVector3f *hit_position,CVector3f *surface_normal,CDemonActor *hit_actor)

{
  int iVar1;
  CMatrix3x4f *pCVar2;
  CMatrix3x4f *pCVar3;
  byte bVar4;
  float10 fVar5;
  float afStackY_1078 [967];
  CMatrix3x4f CStack_150;
  CMatrix3x4f CStack_120;
  CMatrix3x4f CStack_f0;
  CMatrix3x4f CStack_c0;
  CVector3f CStack_90;
  float fStack_84;
  float afStack_80 [2];
  CVector3f local_78;
  byte local_64 [56];
  float local_2c [4];
  float local_1c;
  
  bVar4 = 0;
  if (this_ptr != (CBulletHole *)hit_position) {
    (this_ptr->position).x = hit_position->x;
    (this_ptr->position).y = hit_position->y;
    (this_ptr->position).z = hit_position->z;
  }
  local_64._36_4_ = surface_normal->x * 0.1f;
  local_64._40_4_ = surface_normal->y * 0.1f;
  local_64._44_4_ = surface_normal->z * 0.1f;
  local_64._0_4_ = (this_ptr->position).x + (float)local_64._36_4_;
  local_64._4_4_ = (this_ptr->position).y + (float)local_64._40_4_;
  local_64._8_4_ = (this_ptr->position).z + (float)local_64._44_4_;
  if (this_ptr != (CBulletHole *)local_64) {
    (this_ptr->position).x = (float)local_64._0_4_;
    (this_ptr->position).y = (float)local_64._4_4_;
    (this_ptr->position).z = (float)local_64._8_4_;
  }
  CStack_150.m[0].x = 6.725222e-39;
  local_64._24_4_ = local_64._0_4_;
  local_64._28_4_ = local_64._4_4_;
  local_64._32_4_ = local_64._8_4_;
  local_64._48_4_ = local_64._36_4_;
  local_64._52_4_ = local_64._40_4_;
  local_2c[0] = (float)local_64._44_4_;
  fVar5 = atan2
                    ((float10)surface_normal->y,
                     SQRT((float10)surface_normal->x * (float10)surface_normal->x +
                          (float10)surface_normal->z * (float10)surface_normal->z));
  (this_ptr->euler_angles).z = 0.0;
  (this_ptr->euler_angles).x = (float)-fVar5;
  CStack_150.m[0].w = 6.725255e-39;
  fVar5 = atan2((float10)surface_normal->x,(float10)surface_normal->z);
  (this_ptr->euler_angles).y = (float)fVar5;
  iVar1 = core_actor_cpp_getRandomInt_FUN_0040cfc0(0,3);
  this_ptr->active = 1;
  this_ptr->texture_index = iVar1;
  this_ptr->actor_ptr = (CDemonActor *)hit_position;
  if (hit_position != (CVector3f *)0x0) {
    core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00591c10
              (&CStack_120,&this_ptr->position,&this_ptr->euler_angles);
    core_xform_cpp_buildMatrixFromEulerAndPosition_FUN_00591ad0
              (&CStack_f0,&(this_ptr->actor_ptr->location).position,
               &(this_ptr->actor_ptr->orient).vec);
    core_xform_cpp_multiplyMatrix3x4_FUN_005916b0(&CStack_120,&CStack_f0,&CStack_150);
    pCVar2 = &CStack_150;
    pCVar3 = &CStack_c0;
    for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
      pCVar3->m[0].w = pCVar2->m[0].w;
      pCVar2 = (CMatrix3x4f *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CMatrix3x4f *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    core_xform_cpp_getTranslation_FUN_00592720(&CStack_c0,&local_78);
    local_64._4_4_ = local_78.x;
    *(uint *)(local_64 + (uint)bVar4 * -8 + 8) =
         *(uint *)((int)&local_78 + (uint)bVar4 * -8 + 4);
    *(uint *)(local_64 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 0xc) =
         *(uint *)((int)&local_78 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    if (&this_ptr->transformed_pos != (CVector3f *)(local_64 + 4)) {
      (this_ptr->transformed_pos).x = (float)local_64._4_4_;
      (this_ptr->transformed_pos).y = (float)local_64._8_4_;
      (this_ptr->transformed_pos).z = (float)local_64._12_4_;
    }
    core_xform_cpp_matrixToEulerAngles_FUN_00591de0(&CStack_c0,(CVector3f *)(local_64 + 0x34));
    fStack_84 = (float)local_64._52_4_;
    afStack_80[(uint)bVar4 * -2] = local_2c[(uint)bVar4 * -2];
    afStack_80[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         local_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    if (&this_ptr->euler_angles != (CVector3f *)&fStack_84) {
      (this_ptr->euler_angles).x = fStack_84;
      (this_ptr->euler_angles).y = afStack_80[0];
      (this_ptr->euler_angles).z = afStack_80[1];
    }
    core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408d30
              (this_ptr->actor_ptr,surface_normal,&CStack_90);
    local_2c[2] = CStack_90.x;
    local_2c[(uint)bVar4 * -2 + 3] = *(float *)((int)&CStack_90 + (uint)bVar4 * -8 + 4);
    local_2c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
         *(float *)((int)&CStack_90 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    if (&this_ptr->actor_local_space != (CVector3f *)(local_2c + 2)) {
      (this_ptr->actor_local_space).x = local_2c[2];
      (this_ptr->actor_local_space).y = local_2c[3];
      (this_ptr->actor_local_space).z = local_1c;
      return;
    }
  }
  return;
}
