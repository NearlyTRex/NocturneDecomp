// Name: core_charactr.cpp_CCharacter_dismember_FUN_00430d90
// Address: 00430d90
// Address Range: [[00430d90, 004310a3]]
// Convention: __cdecl
// Signature: void __cdecl core_charactr_cpp_CCharacter_dismember_FUN_00430d90(CCharacter *this_ptr,CVector3f *impact_point,float impact_force,int render_in_background)

#include "nocturne.h"

void __cdecl core_charactr_cpp_CCharacter_dismember_FUN_00430d90(CCharacter *this_ptr,CVector3f *impact_point,float impact_force,int render_in_background)

{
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
  float local_dc;
  float fStack_d8;
  float fStack_d4;
  float fStack_d0;
  float fStack_cc;
  float fStack_c8;
  CBoundingBox3D local_c4;
  float fStack_ac;
  float afStack_a8 [2];
  CVector3f local_a0;
  float fStack_94;
  float afStack_90 [2];
  CVector3f local_88;
  CVector3f CStack_7c;
  CVector3f CStack_70;
  CVector3f CStack_64;
  CVector3f local_58;
  float fStack_4c;
  float afStack_48 [2];
  CVector3f local_40;
  CVector3f local_34;
  float local_28;
  float local_24;
  int local_20;
  int local_1c;
  float local_18;
  
  bVar5 = 0;
  local_108 = impact_force;
  sound_sndmain_cpp_killSfx_FUN_00573a80(this_ptr->sfx_handle);
  if ((this_ptr->model).model_name[0] != '\0') {
    pCVar1 = core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_00569eb0(&this_ptr->model);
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
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520(impact_point,&local_a0)
            ;
            min_value = -local_108;
            local_24 = min_value;
            local_58.x = local_a0.x;
            *(uint *)((int)&local_58 + (uint)bVar5 * -8 + 4) =
                 *(uint *)((int)&local_a0 + (uint)bVar5 * -8 + 4);
            max_value = local_108;
            *(uint *)((int)&local_58 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
                 *(uint *)((int)&local_a0 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
            local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(min_value,max_value);
            local_58.y = local_18 + local_58.y;
            local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(local_24,local_108);
            local_58.x = local_18 + local_58.x;
            core_dirmat_cpp_CMatrix3x3f_buildRotationMatrix_FUN_0045f3e0(&local_104,&local_58);
            local_40.z = SQRT(impact_point->z * impact_point->z +
                              impact_point->x * impact_point->x + impact_point->y * impact_point->y)
            ;
            local_40.x = 0.0;
            local_40.y = 0.0;
            local_28 = local_40.z;
            core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_0045f690(&local_104,&local_40,&local_34)
            ;
            local_88.x = local_34.x;
            *(uint *)((int)&local_88 + (uint)bVar5 * -8 + 4) =
                 *(uint *)((int)&local_34 + (uint)bVar5 * -8 + 4);
            *(uint *)((int)&local_88 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
                 *(uint *)((int)&local_34 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
            pCVar6 = &local_88;
          }
          core_charactr_cpp_CCharacter_detachBodyPart_FUN_004311a0
                    (this_ptr,local_1c,pCVar6,render_in_background);
          local_1c = local_1c + 1;
        } while (local_1c < local_20);
      }
    }
  }
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_c4);
  pCVar3 = &local_c4;
  pfVar4 = &local_dc;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  fStack_ac = local_dc + fStack_d0;
  afStack_a8[0] = fStack_d8 + fStack_cc;
  afStack_a8[1] = fStack_d4 + fStack_c8;
  fStack_94 = local_dc + fStack_d0;
  afStack_90[(uint)bVar5 * -2] = afStack_a8[(uint)bVar5 * -2];
  afStack_90[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       afStack_a8[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  pCVar6 = &CStack_7c;
  fStack_4c = fStack_94 * 0.5f;
  afStack_48[0] = afStack_90[0] * 0.5f;
  afStack_48[1] = afStack_90[1] * 0.5f;
  CStack_7c.x = fStack_94 * 0.5f;
  *(float *)((int)&CStack_7c + (uint)bVar5 * -8 + 4) = afStack_48[(uint)bVar5 * -2];
  *(float *)((int)&CStack_7c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       afStack_48[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(&this_ptr->base,pCVar6,&CStack_64);
  CStack_70.x = CStack_64.x;
  *(uint *)((int)&CStack_70 + (uint)bVar5 * -8 + 4) =
       *(uint *)((int)&CStack_64 + (uint)bVar5 * -8 + 4);
  *(uint *)((int)&CStack_70 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       *(uint *)((int)&CStack_64 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  if (this_ptr->is_fully_burned == 0) {
    core_gore_cpp_CGore_spawnBloodBurst_FUN_004e6060
              (g_CGorePtr,&CStack_70,impact_point,100,this_ptr->blood_type);
    (this_ptr->base).lifecycle_state = ACTOR_DESTROYED;
    return;
  }
  this_ptr->fire_count = 0;
  (this_ptr->base).lifecycle_state = ACTOR_DESTROYED;
  return;
}
