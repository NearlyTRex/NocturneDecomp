// Name: core_stranger.cpp_CStranger_tryPickupObject_FUN_0058c260
// Address: 0058c260
// Address Range: [[0058c260, 0058cd9a]]
// Convention: __cdecl
// Signature: int __cdecl core_stranger_cpp_CStranger_tryPickupObject_FUN_0058c260(CStranger *this_ptr,char *class_name)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

int __cdecl core_stranger_cpp_CStranger_tryPickupObject_FUN_0058c260(CStranger *this_ptr,char *class_name)

{
  CDeformableModelInstance *pCVar1;
  float fVar2;
  CDemonActor *pCVar3;
  CDemonActor *pCVar4;
  int iVar5;
  float *pfVar6;
  CBoundingBox3D *pCVar7;
  float *pfVar8;
  byte bVar9;
  float afStackY_1210 [991];
  CVector3f *pCVar10;
  CConsole *this_ptr_00;
  char *in_stack_fffffd78;
  float fStack_270;
  float fStack_26c;
  float fStack_268;
  float fStack_264;
  float fStack_260;
  float fStack_25c;
  CBoundingBox3D CStack_258;
  float fStack_234;
  float fStack_230;
  float fStack_22c;
  float fStack_228;
  float fStack_224;
  float afStack_220 [4];
  byte auStack_210 [12];
  float afStack_204 [4];
  float fStack_1f4;
  float fStack_1f0;
  float fStack_1ec;
  float fStack_1e8;
  float fStack_1e4;
  CVector3f CStack_1d4;
  CVector3f aCStack_1c8 [2];
  float fStack_1b0;
  float afStack_1ac [2];
  CVector3f CStack_1a4;
  float fStack_198;
  float fStack_194;
  float afStack_190 [4];
  CVector3f CStack_180;
  float fStack_174;
  float fStack_170;
  float afStack_16c [4];
  float afStack_15c [2];
  CVector3f CStack_154;
  float fStack_144;
  float afStack_140 [2];
  byte auStack_138 [12];
  float afStack_12c [4];
  float fStack_11c;
  float fStack_118;
  CVector3f CStack_114;
  float fStack_108;
  float afStack_104 [4];
  float fStack_f4;
  float fStack_e4;
  float fStack_e0;
  float afStack_dc [3];
  CVector3f CStack_d0;
  uint uStack_c4;
  CVector3f CStack_b8;
  float fStack_ac;
  CVector3f CStack_a8;
  float fStack_9c;
  float afStack_98 [4];
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_70;
  float fStack_6c;
  float afStack_68 [2];
  CVector3f aCStack_60 [2];
  CVector3f CStack_48;
  uint uStack_3c;
  uint local_34;
  CLocation *local_30;
  CLocation *pCStack_2c;
  CVector3f *pCStack_28;
  CVector3f *local_24;
  float *local_20;
  CVector3f *local_1c;
  float local_18;
  float *pfStack_14;
  
  bVar9 = 0;
  if (((((0.0 < this_ptr->action_timer) ||
        ((this_ptr->base).object_to_pick_up != (CDemonActor *)0x0)) ||
       (local_18 = core_charactr_cpp_CCharacter_getLayerActionBlendWeight_FUN_00434590
                             ((CCharacter *)this_ptr,0), local_18 < (float)0.98999999999999999)) ||
      ((local_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                             (&(this_ptr->base).base.model.base,0), local_18 < 1.0 ||
       ((this_ptr->base).base.carry_hands[0].carry_actor != (CDemonActor *)0x0)))) ||
     ((this_ptr->base).base.carry_hands[1].carry_actor != (CDemonActor *)0x0)) {
    return 0;
  }
  local_20 = &fStack_234;
  local_30 = &(this_ptr->base).base.base.location;
  local_34 = 0x40800000;
  local_24 = (CVector3f *)0x0;
  for (local_1c = (CVector3f *)0x0; (int)local_1c < g_CDemonSetPtr->actor_count;
      local_1c = (CVector3f *)((int)&local_1c->x + 1)) {
    pCVar3 = *(CDemonActor **)((int)&local_24[-1].x + (int)(g_CDemonSetPtr->cameras + 0xcb0) + 0xb0)
    ;
    pCVar4 = (*((pCVar3->vtable)._ub)->getCarrier)(pCVar3);
    if (pCVar4 == (CDemonActor *)0x0) {
      in_stack_fffffd78 = (char *)this_ptr;
      pCStack_2c = (CLocation *)(*((pCVar3->vtable)._ub)->canPickup)(pCVar3,(CDemonActor *)this_ptr)
      ;
      switch(pCStack_2c) {
      case (CLocation *)0x1:
        if ((this_ptr->base).base.carry_hands[0].carry_actor == (CDemonActor *)0x0) {
          in_stack_fffffd78 = (char *)0x58c6eb;
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0(pCVar3,local_24,&CStack_1d4);
          CStack_b8.y = CStack_1d4.x;
          *(uint *)((int)&CStack_b8 + (uint)bVar9 * -8 + 8) =
               *(uint *)((int)aCStack_1c8 + (uint)bVar9 * -8 + -8);
          (&fStack_ac)[(uint)bVar9 * -2 + (uint)bVar9 * -2] =
               *(float *)((int)aCStack_1c8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + -4);
          local_20 = (float *)SQRT(fStack_ac * fStack_ac +
                                   CStack_b8.y * CStack_b8.y + CStack_b8.z * CStack_b8.z);
          if ((float)local_20 <= 0.0) {
            CStack_b8.z = 0.0;
            CStack_b8.y = 0.0;
            fStack_ac = 0.0;
          }
          else {
            fVar2 = 1.0 / (float)local_20;
            CStack_b8.y = CStack_b8.y * fVar2;
            CStack_b8.z = CStack_b8.z * fVar2;
            fStack_ac = fStack_ac * fVar2;
          }
          if (fStack_ac <= 0.0) {
            aCStack_60[0].y = 3.0;
            aCStack_60[0].z = 2.0;
            aCStack_60[0].x = 0.0;
            if (&CStack_180 != aCStack_60) {
              CStack_180.x = 0.0;
              CStack_180.y = 3.0;
              CStack_180.z = 2.0;
            }
            goto LAB_0058c3de;
          }
        }
        break;
      case (CLocation *)0x2:
        if ((this_ptr->base).base.carry_hands[1].carry_actor == (CDemonActor *)0x0) {
          CStack_d0.z = 3.0;
          uStack_c4 = 0x40000000;
          CStack_d0.y = 0.0;
          if (&CStack_180 != (CVector3f *)&CStack_d0.y) {
            CStack_180.y = 3.0;
            CStack_180.z = 2.0;
            CStack_180.x = 0.0;
          }
LAB_0058c3de:
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                    ((CDemonActor *)this_ptr,&CStack_180,(CVector3f *)auStack_138);
          fStack_1b0 = (float)auStack_138._0_4_;
          afStack_1ac[(uint)bVar9 * -2] = *(float *)(auStack_138 + (uint)bVar9 * -8 + 4);
          afStack_1ac[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
               afStack_12c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + -1];
          (*((pCVar3->vtable)._ub)->getBoundingBox)(pCVar3,(CBoundingBox3D *)&stack0xfffffd84);
          pfVar6 = (float *)&stack0xfffffd84;
          pfVar8 = &fStack_234;
          for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
            *pfVar8 = *pfVar6;
            pfVar6 = pfVar6 + (uint)bVar9 * -2 + 1;
            pfVar8 = pfVar8 + (uint)bVar9 * -2 + 1;
          }
          fStack_e4 = fStack_234 + *pfStack_14;
          fStack_e0 = fStack_230 + pfStack_14[1];
          afStack_dc[0] = fStack_22c + pfStack_14[2];
          afStack_98[2] = fStack_234 + *pfStack_14;
          afStack_98[(uint)bVar9 * -2 + 3] = afStack_dc[(uint)bVar9 * -2 + -1];
          afStack_98[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
               afStack_dc[(uint)bVar9 * -2 + (uint)bVar9 * -2];
          pCVar10 = &CStack_48;
          fStack_9c = afStack_98[2] * 0.5f;
          afStack_98[0] = afStack_98[3] * 0.5f;
          afStack_98[1] = fStack_88 * 0.5f;
          CStack_48.x = afStack_98[2] * 0.5f;
          *(float *)((int)&CStack_48 + (uint)bVar9 * -8 + 4) = afStack_98[(uint)bVar9 * -2];
          *(float *)((int)&CStack_48 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
               afStack_98[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
          in_stack_fffffd78 = (char *)0x58c4da;
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(pCVar3,pCVar10,&CStack_a8);
          fStack_174 = CStack_a8.x;
          afStack_16c[(uint)bVar9 * -2 + -1] = *(float *)((int)&CStack_a8 + (uint)bVar9 * -8 + 4);
          afStack_16c[(uint)bVar9 * -2 + (uint)bVar9 * -2] =
               *(float *)((int)&CStack_a8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
          fStack_144 = fStack_174 - fStack_1b0;
          afStack_140[0] = fStack_170 - afStack_1ac[0];
          afStack_140[1] = afStack_16c[0] - afStack_1ac[1];
          afStack_12c[3] = fStack_174 - fStack_1b0;
          afStack_12c[(uint)bVar9 * -2 + 4] = afStack_140[(uint)bVar9 * -2];
          afStack_12c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 5] =
               afStack_140[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
          if ((ABS(fStack_11c) <= (float)5) &&
             (local_1c = (CVector3f *)(afStack_12c[3] * afStack_12c[3] + fStack_118 * fStack_118),
             (float)local_1c <= (float)pCStack_28)) {
            in_stack_fffffd78 = (char *)0x58c58e;
            iVar5 = core_actor_cpp_isOfClass_FUN_0040c550(pCVar3,class_name);
            if (iVar5 != 0) {
              (this_ptr->base).object_to_pick_up = pCVar3;
              pCStack_28 = local_1c;
              local_30 = pCStack_2c;
            }
          }
        }
        break;
      case (CLocation *)0x3:
      case (CLocation *)0x4:
        if ((this_ptr->base).base.carry_hands[1].carry_actor == (CDemonActor *)0x0) {
          in_stack_fffffd78 = (char *)0x58c5e4;
          iVar5 = (*((pCVar3->vtable)._ub)->canPickup)(pCVar3,(CDemonActor *)this_ptr);
          if (iVar5 != 4) {
LAB_0058c66a:
            fStack_194 = 2.0;
            CStack_1a4.z = 0.0;
            fStack_198 = 3.0;
            if (&CStack_180.z != &CStack_1a4.z) {
              fStack_174 = 3.0;
              fStack_170 = 2.0;
              CStack_180.z = 0.0;
            }
            goto LAB_0058c3de;
          }
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0(pCVar3,local_1c,&CStack_b8);
          auStack_210._8_4_ = CStack_b8.x;
          afStack_204[(uint)bVar9 * -2] = *(float *)((int)&CStack_b8 + (uint)bVar9 * -8 + 4);
          afStack_204[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
               *(float *)((int)&CStack_b8 + ((uint)bVar9 * -2 + (uint)bVar9 * -2) * 4 + 8);
          if (ABS((float)auStack_210._8_4_) <= 1.0) {
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
                      ((CVector3f *)(auStack_210 + 8),&CStack_d0);
            fStack_1f0 = CStack_d0.x;
            afStack_204[(uint)bVar9 * -2 + 6] = *(float *)((int)&CStack_d0 + (uint)bVar9 * -8 + 4);
            afStack_204[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 7] =
                 *(float *)((int)&CStack_d0 + ((uint)bVar9 * -2 + (uint)bVar9 * -2) * 4 + 8);
            if (ABS(fStack_1ec) <= (float)20) goto LAB_0058c66a;
          }
        }
      }
    }
    local_24 = (CVector3f *)&local_24->y;
  }
  pCVar3 = (this_ptr->base).object_to_pick_up;
  if (pCVar3 == (CDemonActor *)0x0) {
    return 0;
  }
  (*((pCVar3->vtable)._ub)->getBoundingBox)(pCVar3,&CStack_258);
  pCVar7 = &CStack_258;
  pfVar6 = &stack0xfffffd90;
  for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
    *pfVar6 = (pCVar7->min).x;
    pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar9 * -2 + 1) * 4);
    pfVar6 = pfVar6 + (uint)bVar9 * -2 + 1;
  }
  if (&this_ptr->carry_object_bbox != (CBoundingBox3D *)&stack0xfffffd90) {
    (this_ptr->carry_object_bbox).min.x = fStack_270;
    (this_ptr->carry_object_bbox).min.y = fStack_26c;
    (this_ptr->carry_object_bbox).min.z = fStack_268;
  }
  pCVar10 = &(this_ptr->carry_object_bbox).max;
  if (pCVar10 != (CVector3f *)&stack0xfffffd9c) {
    pCVar10->x = fStack_264;
    (this_ptr->carry_object_bbox).max.y = fStack_260;
    (this_ptr->carry_object_bbox).max.z = fStack_25c;
  }
  afStack_12c[3] = (this_ptr->carry_object_bbox).min.x + (this_ptr->carry_object_bbox).max.x;
  fStack_11c = (this_ptr->carry_object_bbox).min.y + (this_ptr->carry_object_bbox).max.y;
  fStack_118 = (this_ptr->carry_object_bbox).min.z + (this_ptr->carry_object_bbox).max.z;
  fStack_174 = afStack_12c[3];
  afStack_16c[(uint)bVar9 * -2 + -1] = afStack_12c[(uint)bVar9 * -2 + 4];
  afStack_16c[(uint)bVar9 * -2 + (uint)bVar9 * -2] =
       afStack_12c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 5];
  afStack_104[2] = fStack_174 * 0.5f;
  afStack_104[3] = fStack_170 * 0.5f;
  fStack_f4 = afStack_16c[0] * 0.5f;
  CStack_1d4.x = fStack_174 * 0.5f;
  *(float *)((int)aCStack_1c8 + (uint)bVar9 * -8 + -8) = afStack_104[(uint)bVar9 * -2 + 3];
  *(float *)((int)aCStack_1c8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + -4) =
       afStack_104[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
            ((this_ptr->base).object_to_pick_up,&CStack_1d4,aCStack_60);
  pCVar10 = (CVector3f *)auStack_210;
  auStack_210._0_4_ = aCStack_60[0].x;
  *(uint *)(auStack_210 + (uint)bVar9 * -8 + 4) =
       *(uint *)((int)aCStack_60 + ((uint)bVar9 * -2 + -1) * 4 + 8);
  afStack_204[(uint)bVar9 * -2 + (uint)bVar9 * -2 + -1] =
       *(float *)((int)aCStack_60 + ((uint)bVar9 * -2 + (uint)bVar9 * -2) * 4 + 8);
  core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
            ((CDemonActor *)this_ptr,pCVar10,&CStack_1a4);
  fStack_198 = CStack_1a4.x;
  afStack_190[(uint)bVar9 * -2 + -1] = *(float *)((int)&CStack_1a4 + (uint)bVar9 * -8 + 4);
  afStack_190[(uint)bVar9 * -2 + (uint)bVar9 * -2] =
       *(float *)((int)&CStack_1a4 + ((uint)bVar9 * -2 + (uint)bVar9 * -2) * 4 + 8);
  if (&this_ptr->carry_object_world_center != (CVector3f *)&fStack_198) {
    (this_ptr->carry_object_world_center).x = fStack_198;
    (this_ptr->carry_object_world_center).y = fStack_194;
    (this_ptr->carry_object_world_center).z = afStack_190[0];
  }
  switch(uStack_3c) {
  case 1:
    core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
              (&(this_ptr->base).base.model.base,0x26,1);
    this_ptr_00 = (CConsole *)(this_ptr->base).object_to_pick_up;
    break;
  case 2:
  case 3:
  case 4:
    pCVar3 = (this_ptr->base).object_to_pick_up;
    if ((pCVar3 == (CDemonActor *)0x0) ||
       (iVar5 = (*((pCVar3->vtable)._ub)->canPickup)(pCVar3,(CDemonActor *)this_ptr), iVar5 != 4)) {
      pCVar1 = &(this_ptr->base).base.model;
      if ((this_ptr->carry_object_world_center).y <= (float)2) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,0x1e,1);
        this_ptr_00 = g_CConsolePtr;
      }
      else {
        core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                  (pCVar1,g_INT_ARRAY_02c83600[0xe],&CStack_114);
        fStack_84 = CStack_114.x;
        afStack_98[(uint)bVar9 * -2 + 6] = *(float *)((int)&CStack_114 + (uint)bVar9 * -8 + 4);
        iVar5 = g_INT_ARRAY_02c83600[4];
        afStack_98[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 7] =
             *(float *)((int)&CStack_114 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
        core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                  (pCVar1,iVar5,aCStack_1c8);
        fVar2 = fStack_84;
        afStack_204[3] = aCStack_1c8[0].x;
        afStack_204[(uint)bVar9 * -2 + 4] = *(float *)((int)aCStack_1c8 + (uint)bVar9 * -8 + 4);
        afStack_204[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 5] =
             *(float *)((int)aCStack_1c8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
        fStack_228 = fVar2 - afStack_204[3];
        fStack_224 = fStack_80 - fStack_1f4;
        afStack_220[0] = fStack_7c - fStack_1f0;
        afStack_98[2] = fVar2 - afStack_204[3];
        afStack_98[(uint)bVar9 * -2 + 3] = afStack_220[(uint)bVar9 * -2 + -1];
        afStack_98[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
             afStack_220[(uint)bVar9 * -2 + (uint)bVar9 * -2];
        fVar2 = afStack_98[2] * afStack_98[2];
        fStack_1ec = afStack_204[3] - (this_ptr->carry_object_world_center).x;
        fStack_1e8 = fStack_1f4 - (this_ptr->carry_object_world_center).y;
        fStack_1e4 = fStack_1f0 - (this_ptr->carry_object_world_center).z;
        fStack_108 = fStack_1ec;
        afStack_104[(uint)bVar9 * -2] = afStack_204[(uint)bVar9 * -2 + 7];
        afStack_104[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
             afStack_204[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 8];
        if ((float)2 <
            ABS(SQRT(fStack_88 * fStack_88 + fVar2 + afStack_98[3] * afStack_98[3]) -
                SQRT(afStack_104[1] * afStack_104[1] +
                     fStack_108 * fStack_108 + afStack_104[0] * afStack_104[0]))) {
          engine_console_cpp_CConsole_printf_FUN_00445430
                    (g_CConsolePtr,"%s out of reach - canceling pickup\n",
                     (this_ptr->base).object_to_pick_up);
          (this_ptr->base).object_to_pick_up = (CDemonActor *)0x0;
          return 0;
        }
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,0x20,1);
        this_ptr_00 = g_CConsolePtr;
      }
    }
    else {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                ((this_ptr->base).object_to_pick_up,&(this_ptr->base).base.base.location.position,
                 &CStack_154);
      afStack_16c[3] = CStack_154.x;
      afStack_15c[(uint)bVar9 * -2] = *(float *)((int)&CStack_154 + (uint)bVar9 * -8 + 4);
      afStack_15c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
           *(float *)((int)&CStack_154 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
      fVar2 = (this_ptr->carry_object_world_center).y;
      pCVar1 = &(this_ptr->base).base.model;
      this_ptr->pickup_facing_reversed = (uint)(0.0 < afStack_15c[1]);
      if (fVar2 <= (float)2.5) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,0x22,1);
        in_stack_fffffd78 = "Picking up heavy %s crate\n";
        this_ptr_00 = g_CConsolePtr;
      }
      else {
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,0x23,1);
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                  ((CDemonActor *)this_ptr,
                   &(((this_ptr->base).object_to_pick_up)->location).position,
                   (CVector3f *)(auStack_138 + 8));
        fStack_70 = (float)auStack_138._8_4_;
        afStack_68[(uint)bVar9 * -2 + -1] = afStack_12c[(uint)bVar9 * -2];
        afStack_68[(uint)bVar9 * -2 + (uint)bVar9 * -2] =
             afStack_12c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
        if (&this_ptr->carry_object_world_center != (CVector3f *)(afStack_98 + 10)) {
          (this_ptr->carry_object_world_center).x = fStack_70;
          (this_ptr->carry_object_world_center).y = fStack_6c;
          (this_ptr->carry_object_world_center).z = afStack_68[0];
        }
        in_stack_fffffd78 = "Picking up heavy %s shelf\n";
        this_ptr_00 = g_CConsolePtr;
      }
    }
    break;
  default:
    g_CurrentFilename = "..\\core\\stranger.cpp";
    g_CurrentLineNumber = 3490;
    core_main_c_displayErrorAndQuit_FUN_005030e0("Hell froze - invalid pickUpType: %d",uStack_3c);
    goto LAB_0058ca05;
  }
  engine_console_cpp_CConsole_printf_FUN_00445430(this_ptr_00,in_stack_fffffd78);
LAB_0058ca05:
  this_ptr->action_timer = 4.0;
  (this_ptr->base).action_pending = 4;
  return 1;
}
