// Name: core_gabriela.cpp_CGabriella_updateAimTracking_FUN_004b1530
// Address: 004b1530
// Address Range: [[004b1530, 004b1be2]]
// Convention: __cdecl
// Signature: void __cdecl core_gabriela_cpp_CGabriella_updateAimTracking_FUN_004b1530(CGabriella *this_ptr,float delta_time,int is_holstering)

#include "nocturne.h"

void __cdecl core_gabriela_cpp_CGabriella_updateAimTracking_FUN_004b1530(CGabriella *this_ptr,float delta_time,int is_holstering)

{
  CDemonActor *target_actor;
  SMotion *pSVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_10d4 [970];
  CVector3f *input_world_point;
  float fVar6;
  CVector3f aCStack_194 [10];
  float fStack_11c;
  float fStack_118;
  float fStack_114;
  float fStack_110;
  float fStack_10c;
  float fStack_108;
  CBoundingBox3D CStack_104;
  CVector3f CStack_ec;
  float fStack_e0;
  float afStack_dc [5];
  CVector3f CStack_c8;
  CVector3f CStack_bc;
  float fStack_b0;
  float afStack_ac [4];
  float fStack_9c;
  CVector3f CStack_98;
  CVector3f CStack_8c;
  CVector3f CStack_80;
  CVector3f CStack_74;
  CVector3f CStack_68;
  float fStack_5c;
  float afStack_58 [4];
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float local_2c;
  CDemonActor *local_28;
  float local_24;
  int local_20;
  uint local_18;
  float local_14;
  
  bVar5 = 0;
  if ((is_holstering == 0) &&
     (pSVar1 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0
                         (&(this_ptr->base).base.model.base), pSVar1->state_index == 2)) {
    is_holstering = 1;
  }
  if (((this_ptr->base).aim_mode == AIM_MODE_AUTO) ||
     ((this_ptr->base).control_type == HERO_CONTROL_AI)) {
    if ((this_ptr->weapon_state_flags == 0) || (is_holstering != 0)) {
      this_ptr->aim_target = (CDemonActor *)0x0;
    }
    else if (this_ptr->fire_state == 0) {
      local_24 = 1e+30;
      local_28 = (CDemonActor *)0x0;
      local_20 = 0;
      for (iVar2 = 0; iVar2 < g_CDemonSetPtr->actor_count; iVar2 = iVar2 + 1) {
        target_actor = *(CDemonActor **)((int)g_CDemonSetPtr->actors + local_20);
        local_14 = core_gabriela_cpp_CGabriella_scoreTargetVisibility_FUN_004b11a0
                             (this_ptr,target_actor,(uint)(target_actor == this_ptr->aim_target));
        if ((0.0 <= local_14) && (local_14 < local_24)) {
          local_28 = target_actor;
          local_24 = local_14;
        }
        local_20 = local_20 + 4;
      }
      this_ptr->aim_target = local_28;
    }
    if (this_ptr->fire_state == 2) {
      if (this_ptr->aim_target == (CDemonActor *)0x0) {
        this_ptr->aim_yaw = 0.0;
        this_ptr->aim_pitch = this_ptr->aim_yaw;
        this_ptr->target_aim_yaw = this_ptr->aim_pitch;
        this_ptr->target_aim_pitch = this_ptr->target_aim_yaw;
      }
      fVar6 = delta_time / (0.3f * (float)0.5) + this_ptr->aim_weight;
    }
    else if (this_ptr->aim_target == (CDemonActor *)0x0) {
      if (0.0 < this_ptr->fire_cooldown_timer) goto LAB_004b15cd;
      fVar6 = this_ptr->aim_weight - delta_time / 0.3f;
    }
    else {
      __arrinit(&stack0xfffffe64,10,&g_CVectorTypeInfo);
      iVar2 = (*((this_ptr->aim_target->vtable)._ub)->getTargetPoints)
                        (this_ptr->aim_target,(CVector3f *)&stack0xfffffe64);
      if (iVar2 < 1) {
        (*((this_ptr->aim_target->vtable)._ub)->getBoundingBox)(this_ptr->aim_target,&CStack_104);
        pCVar3 = &CStack_104;
        pfVar4 = &fStack_11c;
        for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
          *pfVar4 = (pCVar3->min).x;
          pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
          pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
        }
        afStack_58[2] = fStack_11c + fStack_110;
        afStack_58[3] = fStack_118 + fStack_10c;
        fStack_48 = fStack_114 + fStack_108;
        afStack_ac[2] = fStack_11c + fStack_110;
        afStack_ac[(uint)bVar5 * -2 + 3] = afStack_58[(uint)bVar5 * -2 + 3];
        afStack_ac[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
             afStack_58[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4];
        fStack_44 = afStack_ac[2] * 0.5f;
        fStack_40 = afStack_ac[3] * 0.5f;
        fStack_3c = fStack_9c * 0.5f;
        CStack_74.x = afStack_ac[2] * 0.5f;
        *(float *)((int)&CStack_74 + (uint)bVar5 * -8 + 4) = afStack_58[(uint)bVar5 * -2 + 6];
        *(float *)((int)&CStack_74 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
             afStack_58[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 7];
        if (&CStack_68 != &CStack_74) {
          CStack_68.x = CStack_74.x;
          CStack_68.y = CStack_74.y;
        }
      }
      else if (&CStack_68 != aCStack_194) {
        CStack_68.x = aCStack_194[0].x;
        CStack_68.y = aCStack_194[0].y;
      }
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                (this_ptr->aim_target,&CStack_68,&CStack_98);
      input_world_point = &CStack_c8;
      CStack_c8.x = CStack_98.x;
      *(uint *)((int)&CStack_c8 + (uint)bVar5 * -8 + 4) =
           *(uint *)((int)&CStack_98 + (uint)bVar5 * -8 + 4);
      *(uint *)((int)&CStack_c8 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
           *(uint *)((int)&CStack_98 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                ((CDemonActor *)this_ptr,input_world_point,&CStack_8c);
      fStack_5c = CStack_8c.x;
      afStack_58[(uint)bVar5 * -2] = *(float *)((int)&CStack_8c + (uint)bVar5 * -8 + 4);
      fVar6 = (float)g_GabriellaIndices[6];
      afStack_58[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           *(float *)((int)&CStack_8c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_005469a0
                (&(this_ptr->base).base.model,(int)fVar6,&CStack_bc);
      fVar6 = fStack_5c;
      fStack_e0 = CStack_bc.x;
      afStack_dc[(uint)bVar5 * -2] = *(float *)((int)&CStack_bc + (uint)bVar5 * -8 + 4);
      afStack_dc[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           *(float *)((int)&CStack_bc + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      fStack_b0 = fVar6 - fStack_e0;
      afStack_ac[0] = afStack_58[0] - afStack_dc[0];
      afStack_ac[1] = afStack_58[1] - afStack_dc[1];
      CStack_80.x = fVar6 - fStack_e0;
      *(float *)((int)&CStack_80 + (uint)bVar5 * -8 + 4) = afStack_ac[(uint)bVar5 * -2];
      *(float *)((int)&CStack_80 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
           afStack_ac[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
      core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0(&CStack_80,&CStack_ec);
      fVar6 = delta_time / 0.3f;
      afStack_dc[2] = CStack_ec.x;
      afStack_dc[(uint)bVar5 * -2 + 3] = *(float *)((int)&CStack_ec + (uint)bVar5 * -8 + 4);
      afStack_dc[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
           *(float *)((int)&CStack_ec + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      this_ptr->target_aim_pitch = afStack_dc[2];
      fVar6 = fVar6 + this_ptr->aim_weight;
      this_ptr->target_aim_yaw = afStack_dc[3];
    }
  }
  else {
    fVar6 = (this_ptr->base).player_input.look_up_down_speed * 3.141593f *
            (float)2 * delta_time + this_ptr->target_aim_pitch;
    local_18 = 0x3fc90fdb;
    this_ptr->target_aim_pitch = fVar6;
    if (fVar6 < -1.570796f) {
      this_ptr->target_aim_pitch = -1.5707964;
    }
    if (1.5707964 < this_ptr->target_aim_pitch) {
      this_ptr->target_aim_pitch = 1.5707964;
    }
    fVar6 = delta_time / 0.3f + this_ptr->aim_weight;
    this_ptr->target_aim_yaw = 0.0;
  }
  this_ptr->aim_weight = fVar6;
LAB_004b15cd:
  if (1.0 < this_ptr->aim_weight) {
    this_ptr->aim_weight = 1.0;
  }
  if (this_ptr->aim_weight < 0.0) {
    this_ptr->aim_pitch = 0.0;
    this_ptr->aim_yaw = 0.0;
    this_ptr->aim_weight = 0.0;
  }
  if (0.0 < this_ptr->aim_weight) {
    local_28 = (CDemonActor *)
               core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0
                         (this_ptr->target_aim_yaw - this_ptr->aim_yaw);
    local_2c = core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0
                         (this_ptr->target_aim_pitch - this_ptr->aim_pitch);
    fVar6 = delta_time * 3.141593f * (float)1.5;
    if ((float)local_28 < -fVar6) {
      local_28 = (CDemonActor *)-fVar6;
    }
    if (fVar6 < (float)local_28) {
      local_28 = (CDemonActor *)fVar6;
    }
    if (local_2c < -fVar6) {
      local_2c = -fVar6;
    }
    if (fVar6 < local_2c) {
      local_2c = fVar6;
    }
    this_ptr->aim_pitch = this_ptr->aim_pitch + local_2c;
    this_ptr->aim_yaw = this_ptr->aim_yaw + (float)local_28;
    return;
  }
  this_ptr->aim_pitch = this_ptr->target_aim_pitch;
  this_ptr->aim_yaw = this_ptr->target_aim_yaw;
  return;
}
