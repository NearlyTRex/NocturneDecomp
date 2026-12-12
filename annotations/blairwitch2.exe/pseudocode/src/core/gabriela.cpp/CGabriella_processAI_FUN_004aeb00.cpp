// Name: core_gabriela.cpp_CGabriella_processAI_FUN_004aeb00
// Address: 004aeb00
// Address Range: [[004aeb00, 004af3ae]]
// Convention: __cdecl
// Signature: void __cdecl core_gabriela_cpp_CGabriella_processAI_FUN_004aeb00(CGabriella *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_gabriela_cpp_CGabriella_processAI_FUN_004aeb00(CGabriella *this_ptr,float delta_time)

{
  float fVar1;
  CHero *pCVar2;
  EHeroTask EVar3;
  float fVar4;
  CDemonSet *this_ptr_00;
  float fVar5;
  float fVar6;
  CEnemy *pCVar7;
  SMotion *pSVar8;
  int iVar9;
  CBoundingBox3D *pCVar10;
  float *pfVar11;
  byte bVar12;
  float afStackY_1168 [986];
  float local_1e8;
  float local_1e4;
  CBoundingBox3D CStack_1e0;
  float fStack_1c8;
  float fStack_1c4;
  float fStack_1c0;
  float fStack_1bc;
  float fStack_1b8;
  float fStack_1b4;
  float local_1b0;
  float fStack_1ac;
  float fStack_1a8;
  float fStack_1a4;
  float fStack_1a0;
  float fStack_19c;
  CBoundingBox3D local_198;
  float fStack_180;
  float afStack_17c [5];
  float local_168;
  float local_164;
  float local_160;
  float fStack_15c;
  float fStack_158;
  float fStack_154;
  CVector3f CStack_150;
  float fStack_144;
  float afStack_140 [4];
  float local_130;
  CVector3f local_12c;
  float fStack_120;
  float afStack_11c [2];
  CVector3f local_114;
  float fStack_108;
  float afStack_104 [4];
  float fStack_f4;
  float fStack_f0;
  float fStack_ec;
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  float fStack_dc;
  float fStack_d8;
  float fStack_d4;
  float fStack_d0;
  float local_cc;
  float local_c8;
  float local_c4;
  float local_c0;
  float local_bc;
  float local_b8;
  CVector3f CStack_b4;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  float local_90;
  float local_8c;
  float local_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float local_78;
  float local_74;
  float local_70;
  CVector3f local_6c;
  float fStack_60;
  float afStack_5c [2];
  CVector3f CStack_54;
  float fStack_48;
  float afStack_44 [4];
  float fStack_34;
  float local_2c;
  float local_28;
  float fStack_24;
  float local_20;
  CEnemy *local_1c;
  float local_18;
  
  bVar12 = 0;
  local_20 = 0.25;
  memset(&(this_ptr->base).player_input,0,0x34);
  if ((this_ptr->base).ai_task != HERO_TASK_STAND) {
    pCVar2 = g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4];
    local_168 = (this_ptr->base).base.base.location.position.x -
                (pCVar2->base).base.location.position.x;
    local_164 = (this_ptr->base).base.base.location.position.y -
                (pCVar2->base).base.location.position.y;
    local_160 = (this_ptr->base).base.base.location.position.z -
                (pCVar2->base).base.location.position.z;
    local_cc = local_168;
    afStack_104[(uint)bVar12 * -2 + 0xf] = afStack_17c[(uint)bVar12 * -2 + 6];
    afStack_104[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x10] =
         afStack_17c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 7];
    local_1e8 = SQRT(local_c4 * local_c4 + local_cc * local_cc + local_c8 * local_c8);
    if ((this_ptr->base).ai_task == HERO_TASK_GUARD) {
      local_1e8 = 0.0;
    }
    if ((float)4 <= local_1e8) {
      iVar9 = core_path_cpp_CPathMap_findPathWithRetry_FUN_00513650
                        (&g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->path_map,
                         &(this_ptr->base).base.base.location.position,&local_114,
                         (this_ptr->base).base.base.set_list_index);
      if (iVar9 != 0) {
        local_18 = core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0
                             (local_114.y - (this_ptr->base).base.base.orient.vec.y);
        fVar1 = local_18 * 0.3183099f * (float)4;
        local_2c = -local_20;
        (this_ptr->base).player_input.turn_speed = fVar1;
        if (fVar1 < local_2c) {
          (this_ptr->base).player_input.turn_speed = local_2c;
        }
        if (local_20 < (this_ptr->base).player_input.turn_speed) {
          (this_ptr->base).player_input.turn_speed = local_20;
        }
        (this_ptr->base).player_input.action_state.walk = 1;
        pCVar2 = g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4];
        local_90 = (this_ptr->base).base.base.location.position.x -
                   (pCVar2->base).base.location.position.x;
        local_8c = (this_ptr->base).base.base.location.position.y -
                   (pCVar2->base).base.location.position.y;
        local_88 = (this_ptr->base).base.base.location.position.z -
                   (pCVar2->base).base.location.position.z;
        local_78 = local_90;
        *(uint *)((int)&CStack_b4 + ((uint)bVar12 * -2 + 0xf) * 4 + 4) =
             *(uint *)((int)&CStack_b4 + ((uint)bVar12 * -2 + 9) * 4 + 4);
        *(uint *)((int)&CStack_b4 + ((uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x10) * 4 + 4) =
             *(uint *)((int)&CStack_b4 + ((uint)bVar12 * -2 + (uint)bVar12 * -2 + 10) * 4 + 4)
        ;
        if (afStack_104 + 0x11 != &local_78) {
          local_c0 = local_78;
          local_bc = local_74;
          local_b8 = local_70;
        }
        if ((float)10 <
            SQRT(local_b8 * local_b8 + local_c0 * local_c0 + local_bc * local_bc)) {
          (this_ptr->base).player_input.action_state.run = 1;
          return;
        }
      }
    }
    else {
      local_1e4 = 9999.9;
      EVar3 = (this_ptr->base).ai_task;
      local_1c = (CEnemy *)0x0;
      if ((EVar3 == HERO_TASK_KILL) || (EVar3 == HERO_TASK_GUARD)) {
        local_1c = core_hero_cpp_CHero_closestEnemy_FUN_004d00c0(&this_ptr->base,&stack0xfffffe1c);
      }
      if ((local_1c == (CEnemy *)0x0) || ((float)30 <= local_1e4)) {
        if (this_ptr->weapon_state_flags != 0) {
          pSVar8 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0
                             (&(this_ptr->base).base.model.base);
          if (pSVar8->state_index == 0) {
            (this_ptr->base).player_input.action_state.draw = 1;
            return;
          }
        }
      }
      else {
        if (this_ptr->weapon_state_flags == 0) {
          pSVar8 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0
                             (&(this_ptr->base).base.model.base);
          if (pSVar8->state_index == 0) {
            (this_ptr->base).player_input.action_state.draw = 1;
          }
        }
        afStack_140[2] =
             (local_1c->base).base.location.position.x -
             (this_ptr->base).base.base.location.position.x;
        afStack_140[3] =
             (local_1c->base).base.location.position.y -
             (this_ptr->base).base.base.location.position.y;
        local_130 = (local_1c->base).base.location.position.z -
                    (this_ptr->base).base.base.location.position.z;
        local_12c.x = afStack_140[2];
        *(float *)((int)&local_12c + (uint)bVar12 * -8 + 4) = afStack_140[(uint)bVar12 * -2 + 3];
        *(float *)((int)&local_12c + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8) =
             afStack_140[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4];
        core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0(&local_12c,&local_6c);
        afStack_17c[2] = local_6c.x;
        afStack_17c[(uint)bVar12 * -2 + 3] = *(float *)((int)&local_6c + (uint)bVar12 * -8 + 4);
        afStack_17c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4] =
             *(float *)((int)&local_6c + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
        local_18 = core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0
                             (afStack_17c[3] - (this_ptr->base).base.base.orient.vec.y);
        fVar1 = local_18 * 0.3183099f * (float)4;
        local_28 = -local_20;
        (this_ptr->base).player_input.turn_speed = fVar1;
        if (fVar1 < local_28) {
          (this_ptr->base).player_input.turn_speed = local_28;
        }
        if (local_20 < (this_ptr->base).player_input.turn_speed) {
          (this_ptr->base).player_input.turn_speed = local_20;
        }
        fVar1 = (this_ptr->base).player_input.turn_speed;
        if (((float)-0.050000000000000003 < fVar1) && ((double)fVar1 < 0.050000000000000003)) {
          (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)
                    ((CDemonActor *)this_ptr,&local_198);
          pCVar10 = &local_198;
          pfVar11 = &local_1b0;
          for (iVar9 = 6; iVar9 != 0; iVar9 = iVar9 + -1) {
            *pfVar11 = (pCVar10->min).x;
            pCVar10 = (CBoundingBox3D *)((int)pCVar10 + ((uint)bVar12 * -2 + 1) * 4);
            pfVar11 = pfVar11 + (uint)bVar12 * -2 + 1;
          }
          afStack_44[2] = local_1b0 + fStack_1a4;
          afStack_44[3] = fStack_1ac + fStack_1a0;
          fStack_34 = fStack_1a8 + fStack_19c;
          fStack_15c = local_1b0 + fStack_1a4;
          afStack_17c[(uint)bVar12 * -2 + 9] = afStack_44[(uint)bVar12 * -2 + 3];
          afStack_17c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 10] =
               afStack_44[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4];
          afStack_104[2] = fStack_15c * 0.5f;
          afStack_104[3] = fStack_158 * 0.5f;
          fStack_f4 = fStack_154 * 0.5f;
          fStack_e4 = fStack_15c * 0.5f;
          afStack_104[(uint)bVar12 * -2 + 9] = afStack_104[(uint)bVar12 * -2 + 3];
          afStack_104[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 10] =
               afStack_104[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4];
          fStack_a8 = (this_ptr->base).base.base.location.position.x + fStack_e4;
          fStack_a4 = (this_ptr->base).base.base.location.position.y + fStack_e0;
          fStack_a0 = (this_ptr->base).base.base.location.position.z + fStack_dc;
          CStack_150.x = fStack_a8;
          *(uint *)((int)&CStack_150 + (uint)bVar12 * -8 + 4) =
               *(uint *)((int)&CStack_b4 + ((uint)bVar12 * -2 + 3) * 4 + 4);
          *(uint *)((int)&CStack_150 + ((uint)bVar12 * -2 + (uint)bVar12 * -2) * 4 + 8) =
               *(uint *)
                ((int)&CStack_b4 + ((uint)bVar12 * -2 + (uint)bVar12 * -2 + 4) * 4 + 4);
          (*((local_1c->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)local_1c,&CStack_1e0)
          ;
          pCVar10 = &CStack_1e0;
          pfVar11 = &fStack_1c8;
          for (iVar9 = 6; iVar9 != 0; iVar9 = iVar9 + -1) {
            *pfVar11 = (pCVar10->min).x;
            pCVar10 = (CBoundingBox3D *)((int)pCVar10 + ((uint)bVar12 * -2 + 1) * 4);
            pfVar11 = pfVar11 + (uint)bVar12 * -2 + 1;
          }
          fStack_f0 = fStack_1c8 + fStack_1bc;
          fStack_ec = fStack_1c4 + fStack_1b8;
          fStack_e8 = fStack_1c0 + fStack_1b4;
          fStack_108 = fStack_1c8 + fStack_1bc;
          afStack_104[(uint)bVar12 * -2] = afStack_104[(uint)bVar12 * -2 + 6];
          pCVar7 = local_1c;
          afStack_104[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
               afStack_104[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 7];
          fStack_180 = fStack_108 * 0.5f;
          afStack_17c[0] = afStack_104[0] * 0.5f;
          afStack_17c[1] = afStack_104[1] * 0.5f;
          fStack_60 = fStack_108 * 0.5f;
          afStack_5c[(uint)bVar12 * -2] = afStack_17c[(uint)bVar12 * -2];
          afStack_5c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
               afStack_17c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
          fStack_144 = (pCVar7->base).base.location.position.x + fStack_60;
          afStack_140[0] = (pCVar7->base).base.location.position.y + afStack_5c[0];
          afStack_140[1] = (pCVar7->base).base.location.position.z + afStack_5c[1];
          CStack_54.x = fStack_144;
          *(float *)((int)&CStack_54 + (uint)bVar12 * -8 + 4) = afStack_140[(uint)bVar12 * -2];
          *(float *)((int)&CStack_54 + ((uint)bVar12 * -2 + (uint)bVar12 * -2) * 4 + 8) =
               afStack_140[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
          fStack_48 = CStack_54.x - CStack_150.x;
          afStack_44[0] = CStack_54.y - CStack_150.y;
          afStack_44[1] = CStack_54.z - CStack_150.z;
          fStack_9c = CStack_54.x - CStack_150.x;
          *(float *)((int)&CStack_b4 + ((uint)bVar12 * -2 + 6) * 4 + 4) =
               afStack_44[(uint)bVar12 * -2];
          fVar6 = CStack_54.z;
          fVar5 = CStack_54.y;
          fVar1 = CStack_54.x;
          *(float *)((int)&CStack_b4 + ((uint)bVar12 * -2 + (uint)bVar12 * -2 + 7) * 4 + 4) =
               afStack_44[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
          fStack_24 = SQRT(fStack_94 * fStack_94 + fStack_9c * fStack_9c + fStack_98 * fStack_98);
          if (fStack_24 <= 0.0) {
            fStack_98 = 0.0;
            fStack_9c = 0.0;
            fStack_94 = 0.0;
          }
          else {
            fVar4 = 1.0 / fStack_24;
            fStack_9c = fStack_9c * fVar4;
            fStack_98 = fStack_98 * fVar4;
            fStack_94 = fStack_94 * fVar4;
          }
          fStack_84 = fStack_9c * 3.0f;
          fStack_80 = fStack_98 * 3.0f;
          fStack_7c = fStack_94 * 3.0f;
          fStack_d8 = fStack_9c * 3.0f;
          afStack_104[(uint)bVar12 * -2 + 0xc] =
               *(float *)((int)&CStack_b4 + ((uint)bVar12 * -2 + 0xc) * 4 + 4);
          afStack_104[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 0xd] =
               *(float *)((int)&CStack_b4 + ((uint)bVar12 * -2 + (uint)bVar12 * -2 + 0xd) * 4 + 4);
          fStack_120 = fVar1 + fStack_d8;
          afStack_11c[0] = fVar5 + fStack_d4;
          afStack_11c[1] = fVar6 + fStack_d0;
          CStack_b4.x = fVar1 + fStack_d8;
          *(float *)((int)&CStack_b4 + (uint)bVar12 * -8 + 4) = afStack_11c[(uint)bVar12 * -2];
          *(float *)((int)&CStack_b4 + ((uint)bVar12 * -2 + (uint)bVar12 * -2 + 1) * 4 + 4) =
               afStack_11c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
          if (&CStack_54 != &CStack_b4) {
            CStack_54.x = CStack_b4.x;
            CStack_54.y = CStack_b4.y;
            CStack_54.z = CStack_b4.z;
          }
          core_setcolid_cpp_CDemonSet_setRayType_FUN_00537eb0(g_CDemonSetPtr,1);
          core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,(CDemonActor *)this_ptr);
          this_ptr_00 = g_CDemonSetPtr;
          g_CDemonSetPtr->collision_actor = (CDemonActor *)0x0;
          core_setcolid_cpp_CDemonSet_raycast_FUN_00535ee0(this_ptr_00,&CStack_150,&CStack_54);
          core_setcolid_cpp_CDemonSet_init_FUN_00537e00(g_CDemonSetPtr);
          if (local_1c == (CEnemy *)g_CDemonSetPtr->collision_actor) {
            (this_ptr->base).player_input.action_state.fire = 1;
            return;
          }
        }
      }
    }
  }
  return;
}
