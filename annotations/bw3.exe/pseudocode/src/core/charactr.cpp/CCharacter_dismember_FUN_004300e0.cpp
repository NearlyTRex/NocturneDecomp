// Name: core_charactr.cpp_CCharacter_dismember_FUN_004300e0
// Address: 004300e0
// Address Range: [[004300e0, 00430428]]
// Convention: __cdecl
// Signature: void __cdecl core_charactr_cpp_CCharacter_dismember_FUN_004300e0(CCharacter *this_ptr,CVector3f *impact_point,float impact_force,int render_in_background)

#include "nocturne.h"

void __cdecl core_charactr_cpp_CCharacter_dismember_FUN_004300e0(CCharacter *this_ptr,CVector3f *impact_point,float impact_force,int render_in_background)

{
  CEnemy *this_ptr_00;
  CDeformableModel *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1094 [990];
  CVector3f *pCVar6;
  float min_value;
  float max_value;
  float local_108;
  CMatrix3x3f local_104;
  CBoundingBox3D local_dc;
  float local_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  CVector3f local_ac;
  CVector3f CStack_a0;
  CVector3f CStack_94;
  CVector3f local_88;
  float fStack_7c;
  float afStack_78 [2];
  CVector3f local_70;
  CVector3f local_64;
  CVector3f local_58;
  float fStack_4c;
  float afStack_48 [2];
  CVector3f CStack_40;
  float fStack_34;
  float afStack_30 [4];
  int local_20;
  int local_1c;
  float local_18;
  
  bVar5 = 0;
  local_108 = impact_force;
  sound_sndmain_cpp_killSfx_FUN_00556be0(this_ptr->sfx_handle);
  if ((this_ptr->model).model_name[0] != '\0') {
    pCVar1 = core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_0054ea40(&this_ptr->model);
    local_20 = pCVar1->num_parts;
    if (1 < local_20) {
      if (local_108 < 0.0) {
        local_108 = 20.0;
      }
      local_1c = 0;
      if (0 < local_20) {
        do {
          pCVar6 = impact_point;
          if ((impact_point != (CVector3f *)0x0) && (0.0 < local_108)) {
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250(impact_point,&local_70)
            ;
            min_value = -local_108;
            afStack_30[3] = min_value;
            local_ac.x = local_70.x;
            *(uint *)((int)&local_ac + (uint)bVar5 * -8 + 4) =
                 *(uint *)((int)&local_70 + (uint)bVar5 * -8 + 4);
            max_value = local_108;
            *(uint *)((int)&local_ac + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
                 *(uint *)((int)&local_70 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
            local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(min_value,max_value);
            local_ac.y = local_18 + local_ac.y;
            local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(afStack_30[3],local_108);
            local_ac.x = local_18 + local_ac.x;
            core_dirmat_cpp_CMatrix3x3f_buildRotationMatrix_FUN_0045b550(&local_104,&local_ac);
            local_88.z = SQRT(impact_point->z * impact_point->z +
                              impact_point->x * impact_point->x + impact_point->y * impact_point->y)
            ;
            local_88.x = 0.0;
            local_88.y = 0.0;
            afStack_30[2] = local_88.z;
            core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_0045b800(&local_104,&local_88,&local_64)
            ;
            local_58.x = local_64.x;
            *(uint *)((int)&local_58 + (uint)bVar5 * -8 + 4) =
                 *(uint *)((int)&local_64 + (uint)bVar5 * -8 + 4);
            *(uint *)((int)&local_58 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
                 *(uint *)((int)&local_64 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
            pCVar6 = &local_58;
          }
          core_charactr_cpp_CCharacter_detachBodyPart_FUN_00430520
                    (this_ptr,local_1c,pCVar6,render_in_background);
          local_1c = local_1c + 1;
        } while (local_1c < local_20);
      }
    }
  }
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_dc);
  pCVar3 = &local_dc;
  pfVar4 = &local_c4;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  fStack_4c = local_c4 + fStack_b8;
  afStack_48[0] = fStack_c0 + fStack_b4;
  afStack_48[1] = fStack_bc + fStack_b0;
  fStack_7c = local_c4 + fStack_b8;
  afStack_78[(uint)bVar5 * -2] = afStack_48[(uint)bVar5 * -2];
  afStack_78[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       afStack_48[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  pCVar6 = &CStack_40;
  fStack_34 = fStack_7c * 0.5f;
  afStack_30[0] = afStack_78[0] * 0.5f;
  afStack_30[1] = afStack_78[1] * 0.5f;
  CStack_40.x = fStack_7c * 0.5f;
  *(float *)((int)&CStack_40 + (uint)bVar5 * -8 + 4) = afStack_30[(uint)bVar5 * -2];
  *(float *)((int)&CStack_40 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       afStack_30[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(&this_ptr->base,pCVar6,&CStack_a0);
  CStack_94.x = CStack_a0.x;
  *(uint *)((int)&CStack_94 + (uint)bVar5 * -8 + 4) =
       *(uint *)((int)&CStack_a0 + (uint)bVar5 * -8 + 4);
  *(uint *)((int)&CStack_94 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       *(uint *)((int)&CStack_a0 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  if (this_ptr->is_fully_burned == 0) {
    core_gore_cpp_CGore_spawnBloodBurst_FUN_004ce9c0
              (g_CGorePtr,&CStack_94,impact_point,100,this_ptr->blood_type);
  }
  else {
    this_ptr->fire_count = 0;
  }
  this_ptr_00 = (CEnemy *)
                core_actor_cpp_castToClassHash_FUN_0040c840
                          (&this_ptr->base,g_CEnemyClassInfo.name_hash);
  if (this_ptr_00 != (CEnemy *)0x0) {
    core_enemy_cpp_CEnemy_spawnItems_FUN_00489c90(this_ptr_00);
    (this_ptr->base).lifecycle_state = ACTOR_DESTROYED;
    return;
  }
  (this_ptr->base).lifecycle_state = ACTOR_DESTROYED;
  return;
}
