// Name: core_scat.cpp_CScat_updateAiming_FUN_005424f0
// Address: 005424f0
// Address Range: [[005424f0, 00542b89]]
// Convention: __cdecl
// Signature: void __cdecl core_scat_cpp_CScat_updateAiming_FUN_005424f0(CScat *this_ptr,float delta_time,int is_holstered)

#include "nocturne.h"

void __cdecl core_scat_cpp_CScat_updateAiming_FUN_005424f0(CScat *this_ptr,float delta_time,int is_holstered)

{
  CDemonActor *target;
  SMotion *pSVar1;
  int iVar2;
  float fVar3;
  CBoundingBox3D *pCVar4;
  int iVar5;
  float *pfVar6;
  byte bVar7;
  float afStackY_10d8 [969];
  byte local_1a0 [12];
  float fStack_194;
  CBoundingBox3D CStack_120;
  float fStack_108;
  float fStack_104;
  float fStack_100;
  float fStack_fc;
  float fStack_f8;
  float fStack_f4;
  CVector3f CStack_f0;
  CVector3f CStack_e4;
  float fStack_d8;
  float afStack_d4 [2];
  CVector3f CStack_cc;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  CVector3f CStack_a8;
  CVector3f CStack_9c;
  float fStack_90;
  float afStack_8c [4];
  float fStack_7c;
  CVector3f CStack_78;
  CVector3f CStack_6c;
  CVector3f CStack_60;
  float fStack_54;
  float afStack_50 [4];
  float fStack_40;
  float local_34;
  float local_30;
  float local_28;
  float local_24;
  CDemonActor *local_20;
  float local_1c;
  float local_18;
  
  bVar7 = 0;
  this_ptr->aim_converged = 0;
  if ((is_holstered == 0) &&
     (pSVar1 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                         (&(this_ptr->base).base.model.base), pSVar1->state_index == 2)) {
    is_holstered = 1;
  }
  local_24 = this_ptr->aim_yaw;
  if (((this_ptr->base).aim_mode == AIM_MODE_AUTO) ||
     ((this_ptr->base).control_type == HERO_CONTROL_AI)) {
    if ((this_ptr->guns_drawn == 0) || (is_holstered != 0)) {
      this_ptr->aim_target = (CDemonActor *)0x0;
    }
    else if ((this_ptr->base).player_input.action_state.fire == 0) {
      local_20 = (CDemonActor *)is_holstered;
      local_1c = 1e+30;
      iVar5 = 0;
      for (iVar2 = 0; iVar2 < g_CDemonSetPtr->actor_count; iVar2 = iVar2 + 1) {
        target = *(CDemonActor **)((int)g_CDemonSetPtr->actors + iVar5);
        local_18 = core_scat_cpp_CScat_scoreAimTarget_FUN_00542b90
                             (this_ptr,target,(uint)(target == this_ptr->aim_target));
        if ((0.0 <= local_18) && (local_18 < local_1c)) {
          local_20 = target;
          local_1c = local_18;
        }
        iVar5 = iVar5 + 4;
      }
      this_ptr->aim_target = local_20;
    }
    if ((this_ptr->base).player_input.action_state.fire == 0) {
      if (this_ptr->aim_target != (CDemonActor *)0x0) {
        __arrinit(local_1a0,10,&g_CVectorTypeInfo);
        iVar2 = (*((this_ptr->aim_target->vtable)._ub)->getTargetPoints)
                          (this_ptr->aim_target,(CVector3f *)local_1a0);
        if (iVar2 < 1) {
          (*((this_ptr->aim_target->vtable)._ub)->getBoundingBox)(this_ptr->aim_target,&CStack_120);
          pCVar4 = &CStack_120;
          pfVar6 = &fStack_108;
          for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
            *pfVar6 = (pCVar4->min).x;
            pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar7 * -2 + 1) * 4);
            pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
          }
          afStack_50[2] = fStack_108 + fStack_fc;
          afStack_50[3] = fStack_104 + fStack_f8;
          fStack_40 = fStack_100 + fStack_f4;
          fStack_90 = fStack_108 + fStack_fc;
          afStack_8c[(uint)bVar7 * -2] = afStack_50[(uint)bVar7 * -2 + 3];
          afStack_8c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
               afStack_50[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4];
          fStack_d8 = fStack_90 * 0.5f;
          afStack_d4[0] = afStack_8c[0] * 0.5f;
          afStack_d4[1] = afStack_8c[1] * 0.5f;
          CStack_cc.x = fStack_90 * 0.5f;
          afStack_d4[(uint)bVar7 * -2 + 3] = afStack_d4[(uint)bVar7 * -2];
          afStack_d4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
               afStack_d4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
          if (&CStack_a8 != (CVector3f *)(afStack_d4 + 2)) {
            CStack_a8.x = CStack_cc.x;
            CStack_a8.y = CStack_cc.y;
          }
        }
        else if (&CStack_a8 != (CVector3f *)(local_1a0 + 8)) {
          CStack_a8.x = (float)local_1a0._8_4_;
          CStack_a8.y = fStack_194;
        }
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                  (this_ptr->aim_target,&CStack_a8,&CStack_78);
        CStack_e4.x = CStack_78.x;
        *(uint *)((int)&CStack_e4 + (uint)bVar7 * -8 + 4) =
             *(uint *)((int)&CStack_78 + (uint)bVar7 * -8 + 4);
        *(uint *)((int)&CStack_e4 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             *(uint *)((int)&CStack_78 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                  ((CDemonActor *)this_ptr,&CStack_e4,&CStack_f0);
        afStack_8c[2] = CStack_f0.x;
        afStack_8c[(uint)bVar7 * -2 + 3] = *(float *)((int)&CStack_f0 + (uint)bVar7 * -8 + 4);
        afStack_8c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
             *(float *)((int)&CStack_f0 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                  (&(this_ptr->base).base.model,g_ScatIndices[6],&CStack_60);
        fVar3 = afStack_8c[2];
        fStack_b4 = CStack_60.x;
        afStack_d4[(uint)bVar7 * -2 + 9] = *(float *)((int)&CStack_60 + (uint)bVar7 * -8 + 4);
        afStack_d4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 10] =
             *(float *)((int)&CStack_60 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        fStack_c0 = fVar3 - fStack_b4;
        fStack_bc = afStack_8c[3] - fStack_b0;
        fStack_b8 = fStack_7c - fStack_ac;
        CStack_9c.x = fVar3 - fStack_b4;
        *(float *)((int)&CStack_9c + (uint)bVar7 * -8 + 4) = afStack_d4[(uint)bVar7 * -2 + 6];
        *(float *)((int)&CStack_9c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             afStack_d4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 7];
        core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520(&CStack_9c,&CStack_6c);
        fStack_54 = CStack_6c.x;
        afStack_50[(uint)bVar7 * -2] = *(float *)((int)&CStack_6c + (uint)bVar7 * -8 + 4);
        afStack_50[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
             *(float *)((int)&CStack_6c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        local_1a0._0_4_ = fStack_54;
        local_1c = afStack_50[0];
      }
    }
    else if (this_ptr->aim_target == (CDemonActor *)0x0) {
      this_ptr->aim_yaw = 0.0;
      this_ptr->aim_pitch = this_ptr->aim_yaw;
      local_24 = this_ptr->aim_pitch;
    }
  }
  else {
    local_34 = 1.5707964;
    local_24 = 0.0;
  }
  local_24 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(local_1c - this_ptr->aim_yaw);
  local_28 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                       ((float)local_1a0._0_4_ - this_ptr->aim_pitch);
  local_20 = (CDemonActor *)(delta_time * 3.141593f * (float)1.5);
  local_30 = -(float)local_20;
  if (local_24 < local_30) {
    local_24 = local_30;
  }
  if ((float)local_20 < local_24) {
    local_24 = (float)local_20;
  }
  local_34 = -(float)local_20;
  if (local_28 < local_34) {
    local_28 = local_34;
  }
  if ((float)local_20 < local_28) {
    local_28 = (float)local_20;
  }
  this_ptr->aim_pitch = this_ptr->aim_pitch + local_28;
  this_ptr->aim_yaw = this_ptr->aim_yaw + local_24;
  if ((this_ptr->aim_target != (CDemonActor *)0x0) && (is_holstered == 0)) {
    fVar3 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(this_ptr->aim_yaw - local_1c);
    if (((float)0.02 <= ABS(fVar3)) &&
       (fVar3 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(this_ptr->aim_yaw - local_1c),
       (float)0.02 <= ABS(fVar3))) {
      return;
    }
    this_ptr->aim_converged = 1;
    return;
  }
  return;
}
