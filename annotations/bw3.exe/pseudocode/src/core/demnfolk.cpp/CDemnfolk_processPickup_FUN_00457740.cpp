// Name: core_demnfolk.cpp_CDemnfolk_processPickup_FUN_00457740
// Address: 00457740
// Address Range: [[00457740, 0045809f]]
// Convention: __cdecl
// Signature: int __cdecl core_demnfolk_cpp_CDemnfolk_processPickup_FUN_00457740(CDemnfolk *this_ptr,float delta_time)

#include "nocturne.h"

int __cdecl core_demnfolk_cpp_CDemnfolk_processPickup_FUN_00457740(CDemnfolk *this_ptr,float delta_time)

{
  uint uVar1;
  float fVar2;
  CDemonActor *pCVar3;
  CDemonActor *pCVar4;
  int iVar5;
  int iVar6;
  CLocation *pCVar7;
  int unaff_EBP;
  CBoundingBox3D *pCVar8;
  CVector3f *pCVar9;
  float *pfVar10;
  byte bVar11;
  float afStackY_112c [953];
  float fVar12;
  float *pfVar13;
  float fStack_22c;
  int aiStack_208 [13];
  CVector3f CStack_1d4;
  CVector3f CStack_1c8;
  CBoundingBox3D CStack_1bc;
  CVector3f CStack_1a4;
  CVector3f CStack_198;
  CBoundingBox3D CStack_18c;
  CBoundingBox3D CStack_174;
  float fStack_15c;
  float fStack_158;
  float fStack_154;
  CVector3f CStack_144;
  CVector3f CStack_138;
  CVector3f CStack_12c;
  CVector3f CStack_120;
  CVector3f CStack_114;
  CVector3f CStack_108;
  float fStack_fc;
  float afStack_f8 [2];
  CVector3f CStack_f0;
  float fStack_e4;
  float afStack_e0 [2];
  CVector3f CStack_d8;
  CVector3f CStack_cc;
  CVector3f CStack_c0;
  CVector3f CStack_b4;
  CVector3f CStack_a8;
  float fStack_9c;
  float afStack_98 [2];
  CVector3f CStack_90;
  CVector3f CStack_84;
  CVector3f CStack_78;
  CVector3f CStack_6c;
  float fStack_60;
  float afStack_5c [4];
  float fStack_4c;
  CVector3f CStack_48;
  float afStack_3c [2];
  int iStack_34;
  float local_30;
  CLocation *local_2c;
  int local_28;
  float *local_24;
  float *local_20;
  uint local_1c;
  float *local_18;
  
  bVar11 = 0;
  if (this_ptr->part_indices[4] < 0) {
    return 0;
  }
  fVar12 = this_ptr->pickup_scan_timer - delta_time;
  this_ptr->pickup_scan_timer = fVar12;
  if (0.0 < fVar12) {
    this_ptr->pickup_seed = this_ptr->pickup_seed + 1;
    local_18 = (float *)core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(5.0,10.0);
    this_ptr->pickup_scan_timer = (float)local_18;
  }
  if ((this_ptr->base).base.carry_hands[0].carry_actor != (CDemonActor *)0x0) {
    return 0;
  }
  if ((this_ptr->base).base.carry_hands[1].carry_actor != (CDemonActor *)0x0) {
    return 0;
  }
  if (0.0 < this_ptr->pickup_approach_progress) {
    fVar12 = this_ptr->pickup_approach_progress - delta_time;
    this_ptr->pickup_approach_progress = fVar12;
    if (0.0 <= fVar12) {
      return 0;
    }
    this_ptr->pickup_approach_progress = 0.0;
    return 0;
  }
  pCVar4 = this_ptr->pickup_target;
  pCVar7 = &(this_ptr->base).base.base.location;
  if (pCVar4 == (CDemonActor *)0x0) {
    local_24 = &fStack_15c;
    local_30 = 0.0;
    local_28 = 0;
    local_1c = 0;
    local_2c = pCVar7;
    for (local_20 = (float *)0x0; (int)local_20 < g_CDemonSetPtr->actor_count;
        local_20 = (float *)((int)local_20 + 1)) {
      pCVar4 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + local_28);
      pCVar3 = (*((pCVar4->vtable)._ub)->getCarrier)(pCVar4);
      if ((pCVar3 == (CDemonActor *)0x0) &&
         (iVar6 = (*((pCVar4->vtable)._ub)->canPickup)(pCVar4,(CDemonActor *)this_ptr), iVar6 == 3))
      {
        (*((pCVar4->vtable)._ub)->getBoundingBox)(pCVar4,&CStack_1bc);
        pfVar13 = local_18;
        pCVar8 = &CStack_1bc;
        pfVar10 = &fStack_15c;
        for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
          *pfVar10 = (pCVar8->min).x;
          pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar11 * -2 + 1) * 4);
          pfVar10 = pfVar10 + (uint)bVar11 * -2 + 1;
        }
        pCVar9 = &CStack_6c;
        fStack_e4 = *pfVar13 - fStack_15c;
        afStack_e0[0] = pfVar13[1] - fStack_158;
        afStack_e0[1] = pfVar13[2] - fStack_154;
        CStack_6c.x = *pfVar13 - fStack_15c;
        *(float *)((int)&CStack_6c + (uint)bVar11 * -8 + 4) = afStack_e0[(uint)bVar11 * -2];
        *(float *)((int)&CStack_6c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        local_28 = core_demnfolk_cpp_classifyObjectShape_FUN_004549e0(pCVar9);
        if (((local_28 != 0) &&
            (iVar6 = core_demnfolk_cpp_CDemnfolk_canPickupWithHand_FUN_00458140(this_ptr,local_28),
            iVar6 != 0)) &&
           ((iVar6 = core_actor_cpp_isOfClass_FUN_0040c790(pCVar4,"CBodyPart"), iVar6 == 0
            || ((pCVar4->set_list_index & 3U) == (this_ptr->pickup_seed & 3U))))) {
          fStack_fc = (pCVar4->location).position.x - *local_20;
          afStack_f8[0] = (pCVar4->location).position.y - local_20[1];
          afStack_f8[1] = (pCVar4->location).position.z - local_20[2];
          fStack_60 = fStack_fc;
          afStack_5c[(uint)bVar11 * -2] = afStack_f8[(uint)bVar11 * -2];
          afStack_5c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               afStack_f8[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
          afStack_5c[0] = afStack_5c[0] * afStack_5c[0] * afStack_5c[0] * afStack_5c[0];
          fStack_22c = SQRT(afStack_5c[1] * afStack_5c[1] +
                            fStack_60 * fStack_60 + afStack_5c[0] * afStack_5c[0]);
          if (((float)5 <= fStack_22c) &&
             (fStack_22c <= this_ptr->pickup_range_factor * 15.0f)) {
            *(CDemonActor **)(&stack0xfffffddc + unaff_EBP) = pCVar4;
            *(int *)((int)aiStack_208 + unaff_EBP + 0xc) = local_28;
            unaff_EBP = unaff_EBP + 4;
            local_24 = (float *)((int)local_24 + 1);
            if (0x27 < unaff_EBP) break;
          }
        }
      }
      local_28 = local_28 + 4;
    }
    if ((int)local_30 < 1) {
      return 0;
    }
    iVar6 = core_actor_cpp_getRandomInt_FUN_0040cea0(0,(int)local_30 + -1);
    this_ptr->pickup_target = *(CDemonActor **)(&stack0xfffffddc + iVar6 * 4 + -0xc);
    iVar6 = aiStack_208[iVar6];
    this_ptr->pickup_approach_progress = -40.0;
    this_ptr->object_shape_class = iVar6;
    this_ptr->pickup_seed = this_ptr->pickup_seed + 1;
    engine_console_cpp_CConsole_printf_FUN_00441ff0
              (g_CConsolePtr,"%s is going to try to pick up %s\n",this_ptr,this_ptr->pickup_target);
    return 1;
  }
  pCVar4 = (*((pCVar4->vtable)._ub)->getCarrier)(pCVar4);
  if (pCVar4 != (CDemonActor *)0x0) {
    engine_console_cpp_CConsole_printf_FUN_00441ff0
              (g_CConsolePtr,"%s can't pick up %s, sombody else beat me to it!\n",this_ptr,this_ptr->pickup_target);
    this_ptr->pickup_target = (CDemonActor *)0x0;
    this_ptr->pickup_approach_progress = 0.0;
    core_demnfolk_cpp_CDemnfolk_resetChaseState_FUN_00458fb0(this_ptr);
    return 0;
  }
  fVar12 = (pCVar7->position).x - (this_ptr->pickup_target->location).position.x;
  fVar2 = (this_ptr->base).base.base.location.position.z -
          (this_ptr->pickup_target->location).position.z;
  fVar12 = (float)5 -
           SQRT(fVar2 * fVar2 + fVar12 * fVar12) * (float)0.33333333333333298;
  if (fVar12 < 1.0) {
    fVar12 = 1.0;
  }
  this_ptr->pickup_approach_progress = delta_time * fVar12 + this_ptr->pickup_approach_progress;
  iStack_34 = core_demnfolk_cpp_CDemnfolk_getPickupHandIndex_FUN_004580a0
                        (this_ptr,this_ptr->object_shape_class);
  iVar6 = -1;
  if ((((-1 < iStack_34) && (this_ptr->pickup_approach_progress < 0.0)) &&
      (iVar5 = (*((this_ptr->pickup_target->vtable)._ub)->canPickup)
                         (this_ptr->pickup_target,(CDemonActor *)this_ptr), iVar5 == 3)) &&
     (iVar5 = core_demnfolk_cpp_CDemnfolk_canPickupWithHand_FUN_00458140
                        (this_ptr,this_ptr->object_shape_class), iVar5 != 0)) {
    uVar1 = this_ptr->object_shape_class;
    if (uVar1 < 2) {
      if (uVar1 == 1) {
LAB_004579af:
        pCVar4 = this_ptr->pickup_target;
        (*((pCVar4->vtable)._ub)->getBoundingBox)(pCVar4,&CStack_18c);
        pfVar13 = afStack_3c;
        pCVar8 = &CStack_18c;
        pCVar9 = &CStack_1d4;
        for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
          pCVar9->x = (pCVar8->min).x;
          pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar11 * -2 + 1) * 4);
          pCVar9 = (CVector3f *)((int)pCVar9 + ((uint)bVar11 * -2 + 1) * 4);
        }
        afStack_3c[0] = 0.5;
        core_bodypart_cpp_addVector_FUN_00416c50(&CStack_1d4,&CStack_1c8,&CStack_78);
        CStack_144.x = CStack_78.x;
        *(uint *)((int)&CStack_144 + (uint)bVar11 * -8 + 4) =
             *(uint *)((int)&CStack_78 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_144 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             *(uint *)((int)&CStack_78 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        core_bodypart_cpp_scaleVector_FUN_00416bd0(&CStack_144,pfVar13,&CStack_48);
        pCVar9 = &CStack_f0;
        afStack_5c[2] = CStack_48.x;
        afStack_5c[(uint)bVar11 * -2 + 3] = afStack_3c[(uint)bVar11 * -2 + -2];
        afStack_5c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4] =
             afStack_3c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1];
        fStack_4c = CStack_1d4.z + (float)0.40000000000000002;
        CStack_f0.x = afStack_5c[2];
        *(float *)((int)&CStack_f0 + (uint)bVar11 * -8 + 4) = afStack_5c[(uint)bVar11 * -2 + 3];
        *(float *)((int)&CStack_f0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_5c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(pCVar4,pCVar9,&CStack_108);
        CStack_90.x = CStack_108.x;
        afStack_98[(uint)bVar11 * -2 + 3] = *(float *)((int)&CStack_108 + (uint)bVar11 * -8 + 4);
        afStack_98[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4] =
             *(float *)((int)&CStack_108 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        if (&CStack_d8 != (CVector3f *)(afStack_98 + 2)) {
          CStack_d8.x = CStack_90.x;
          CStack_d8.y = CStack_90.y;
          CStack_d8.z = CStack_90.z;
        }
      }
      else {
LAB_00457d36:
        pCVar4 = this_ptr->pickup_target;
        if ((CLocation *)&CStack_d8 != &pCVar4->location) {
          CStack_d8.x = (pCVar4->location).position.x;
          CStack_d8.y = (pCVar4->location).position.y;
          CStack_d8.z = (pCVar4->location).position.z;
        }
      }
    }
    else {
      if (2 < uVar1) {
        if (uVar1 != 3) goto LAB_00457d36;
        goto LAB_004579af;
      }
      pCVar4 = this_ptr->pickup_target;
      (*((pCVar4->vtable)._ub)->getBoundingBox)(pCVar4,&CStack_174);
      pfVar13 = &local_30;
      pCVar8 = &CStack_174;
      pCVar9 = &CStack_1a4;
      for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
        pCVar9->x = (pCVar8->min).x;
        pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar11 * -2 + 1) * 4);
        pCVar9 = (CVector3f *)((int)pCVar9 + ((uint)bVar11 * -2 + 1) * 4);
      }
      local_30 = 0.5;
      core_bodypart_cpp_addVector_FUN_00416c50(&CStack_1a4,&CStack_198,&CStack_c0);
      CStack_a8.x = CStack_c0.x;
      *(uint *)((int)&CStack_a8 + (uint)bVar11 * -8 + 4) =
           *(uint *)((int)&CStack_c0 + (uint)bVar11 * -8 + 4);
      *(uint *)((int)&CStack_a8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           *(uint *)((int)&CStack_c0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      core_bodypart_cpp_scaleVector_FUN_00416bd0(&CStack_a8,pfVar13,&CStack_138);
      pCVar9 = &CStack_120;
      fStack_9c = CStack_138.x;
      afStack_98[(uint)bVar11 * -2] = *(float *)((int)&CStack_138 + (uint)bVar11 * -8 + 4);
      afStack_98[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
           *(float *)((int)&CStack_138 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      afStack_98[1] = CStack_1a4.z + (float)0.40000000000000002;
      CStack_120.x = fStack_9c;
      *(float *)((int)&CStack_120 + (uint)bVar11 * -8 + 4) = afStack_98[(uint)bVar11 * -2];
      *(float *)((int)&CStack_120 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           afStack_98[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(pCVar4,pCVar9,&CStack_12c);
      CStack_cc.x = CStack_12c.x;
      *(uint *)((int)&CStack_cc + (uint)bVar11 * -8 + 4) =
           *(uint *)((int)&CStack_12c + (uint)bVar11 * -8 + 4);
      *(uint *)((int)&CStack_cc + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4 + 4) =
           *(uint *)((int)&CStack_12c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      if (&CStack_d8 != &CStack_cc) {
        CStack_d8.x = CStack_cc.x;
        CStack_d8.y = CStack_cc.y;
        CStack_d8.z = CStack_cc.z;
      }
    }
    pCVar7 = local_2c;
    CStack_b4.x = g_ZeroVector.x;
    *(uint *)((int)&CStack_b4 + (uint)bVar11 * -8 + 4) =
         *(uint *)((int)&g_ZeroVector + (uint)bVar11 * -8 + 4);
    *(uint *)((int)&CStack_b4 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8) =
         *(uint *)((uint)bVar11 * -8 + 0x2cfd908 + (uint)bVar11 * -8);
    if (pCVar7 == (CLocation *)0x0) {
      CStack_114.y = (float)pCVar7;
      CStack_114.z = (float)pCVar7;
      CStack_114.x = -1.5;
      if (&CStack_b4 != &CStack_114) {
        CStack_b4.x = -1.5;
        CStack_b4.y = 0.0;
        CStack_b4.z = 0.0;
      }
    }
    if (local_2c == (CLocation *)0x1) {
      CStack_84.y = 0.0;
      CStack_84.z = 0.0;
      CStack_84.x = 1.5;
      if (&CStack_b4 != (CVector3f *)(afStack_98 + 5)) {
        CStack_b4.x = 1.5;
        CStack_b4.y = 0.0;
        CStack_b4.z = 0.0;
      }
    }
    iVar6 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042b9e0
                      ((CCharacter *)this_ptr,&CStack_d8,(CPathMap *)0x0,&CStack_b4,0.0,0.0);
  }
  if (iVar6 < 0) {
    engine_console_cpp_CConsole_printf_FUN_00441ff0
              (g_CConsolePtr,"%s can't pick up %s, giving up\n",this_ptr);
    this_ptr->pickup_target = (CDemonActor *)0x0;
    this_ptr->pickup_approach_progress = 20.0;
    core_demnfolk_cpp_CDemnfolk_resetChaseState_FUN_00458fb0(this_ptr);
    return 0;
  }
  if (iVar6 < 1) {
    return 1;
  }
  engine_console_cpp_CConsole_printf_FUN_00441ff0
            (g_CConsolePtr,"%s beginning to pickup %s\n",this_ptr);
  uVar1 = this_ptr->object_shape_class;
  if (uVar1 < 2) {
    if (uVar1 != 1) {
LAB_00457e1a:
      g_CurrentFilename = "..\\core\\demnfolk.cpp";
      g_CurrentLineNumber = 1557;
      core_main_c_displayErrorAndQuit_FUN_004e4330("Invalid demon townsfolk object shape!");
      return 1;
    }
  }
  else {
    if (uVar1 < 3) {
      iVar6 = 0x21;
      goto LAB_00457dbc;
    }
    if (uVar1 != 3) goto LAB_00457e1a;
  }
  iVar6 = 0x1f;
LAB_00457dbc:
  core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
            (&(this_ptr->base).base.model.base,iVar6,1);
  return 1;
}
