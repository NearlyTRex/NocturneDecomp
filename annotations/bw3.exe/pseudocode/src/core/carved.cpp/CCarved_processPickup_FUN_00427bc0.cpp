// Name: core_carved.cpp_CCarved_processPickup_FUN_00427bc0
// Address: 00427bc0
// Address Range: [[00427bc0, 00428514]]
// Convention: __cdecl
// Signature: int __cdecl core_carved_cpp_CCarved_processPickup_FUN_00427bc0(CCarved *this_ptr,float delta_time)

#include "nocturne.h"

int __cdecl core_carved_cpp_CCarved_processPickup_FUN_00427bc0(CCarved *this_ptr,float delta_time)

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
  int aiStack_224 [7];
  uint auStack_208 [13];
  CBoundingBox3D CStack_1d4;
  float fStack_1bc;
  float fStack_1b8;
  float fStack_1b4;
  CVector3f CStack_1a4;
  CVector3f CStack_198;
  CVector3f CStack_18c;
  CVector3f CStack_180;
  CBoundingBox3D CStack_174;
  CBoundingBox3D CStack_15c;
  float fStack_144;
  float afStack_140 [2];
  CVector3f CStack_138;
  CVector3f CStack_12c;
  CVector3f CStack_120;
  CVector3f CStack_114;
  float fStack_108;
  float afStack_104 [2];
  CVector3f CStack_fc;
  CVector3f CStack_f0;
  float fStack_e4;
  float afStack_e0 [2];
  CVector3f CStack_d8;
  CVector3f CStack_cc;
  CVector3f CStack_c0;
  float fStack_b4;
  float afStack_b0 [2];
  CVector3f CStack_a8;
  CVector3f CStack_9c;
  float fStack_90;
  float afStack_8c [2];
  CVector3f CStack_84;
  CVector3f CStack_78;
  CVector3f CStack_6c;
  CVector3f CStack_60;
  CVector3f CStack_54;
  CVector3f CStack_48;
  float fStack_38;
  float fStack_34;
  int local_30;
  CLocation *local_2c;
  float *local_28;
  int local_24;
  float *local_20;
  float *local_1c;
  float local_18;
  
  bVar11 = 0;
  if (this_ptr->part_indices[4] < 0) {
    return 0;
  }
  fVar12 = this_ptr->pickup_scan_timer - delta_time;
  this_ptr->pickup_scan_timer = fVar12;
  if (0.0 < fVar12) {
    this_ptr->pickup_seed = this_ptr->pickup_seed + 1;
    local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(5.0,10.0);
    this_ptr->pickup_scan_timer = local_18;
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
    local_28 = &fStack_1bc;
    local_30 = 0;
    local_24 = 0;
    local_1c = (float *)0x0;
    local_2c = pCVar7;
    for (local_20 = (float *)0x0; (int)local_20 < g_CDemonSetPtr->actor_count;
        local_20 = (float *)((int)local_20 + 1)) {
      pCVar4 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + local_24);
      pCVar3 = (*((pCVar4->vtable)._ub)->getCarrier)(pCVar4);
      if ((pCVar3 == (CDemonActor *)0x0) &&
         (iVar6 = (*((pCVar4->vtable)._ub)->canPickup)(pCVar4,(CDemonActor *)this_ptr), iVar6 == 3))
      {
        (*((pCVar4->vtable)._ub)->getBoundingBox)(pCVar4,&CStack_1d4);
        pfVar13 = local_1c;
        pCVar8 = &CStack_1d4;
        pfVar10 = &fStack_1bc;
        for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
          *pfVar10 = (pCVar8->min).x;
          pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar11 * -2 + 1) * 4);
          pfVar10 = pfVar10 + (uint)bVar11 * -2 + 1;
        }
        pCVar9 = &CStack_a8;
        fStack_b4 = *pfVar13 - fStack_1bc;
        afStack_b0[0] = pfVar13[1] - fStack_1b8;
        afStack_b0[1] = pfVar13[2] - fStack_1b4;
        CStack_a8.x = *pfVar13 - fStack_1bc;
        *(float *)((int)&CStack_a8 + (uint)bVar11 * -8 + 4) = afStack_b0[(uint)bVar11 * -2];
        *(float *)((int)&CStack_a8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_b0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        local_28 = (float *)core_carved_cpp_classifyObjectShape_FUN_004257e0(pCVar9);
        if (((local_28 != (float *)0x0) &&
            (iVar6 = core_carved_cpp_CCarved_canPickupWithHand_FUN_004285c0(this_ptr,(int)local_28),
            iVar6 != 0)) &&
           ((iVar6 = core_actor_cpp_isOfClass_FUN_0040c790(pCVar4,"CBodyPart"), iVar6 == 0
            || ((pCVar4->set_list_index & 3U) == (this_ptr->pickup_seed & 3U))))) {
          fStack_90 = (pCVar4->location).position.x - *local_20;
          afStack_8c[0] = (pCVar4->location).position.y - local_20[1];
          afStack_8c[1] = (pCVar4->location).position.z - local_20[2];
          fStack_144 = fStack_90;
          afStack_140[(uint)bVar11 * -2] = afStack_8c[(uint)bVar11 * -2];
          afStack_140[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               afStack_8c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
          afStack_140[0] = afStack_140[0] * afStack_140[0] * afStack_140[0] * afStack_140[0];
          fStack_22c = SQRT(afStack_140[1] * afStack_140[1] +
                            fStack_144 * fStack_144 + afStack_140[0] * afStack_140[0]);
          if (((float)5 <= fStack_22c) &&
             (fStack_22c <= this_ptr->pickup_range_factor * 15.0f)) {
            *(CDemonActor **)((int)auStack_208 + unaff_EBP + 0xc) = pCVar4;
            *(float **)((int)aiStack_224 + unaff_EBP) = local_28;
            unaff_EBP = unaff_EBP + 4;
            local_24 = local_24 + 1;
            if (0x27 < unaff_EBP) break;
          }
        }
      }
      local_24 = local_24 + 4;
    }
    if (local_30 < 1) {
      return 0;
    }
    iVar6 = core_actor_cpp_getRandomInt_FUN_0040cea0(0,local_30 + -1);
    this_ptr->pickup_target = (CDemonActor *)auStack_208[iVar6];
    iVar6 = aiStack_224[iVar6 + -3];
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
    core_carved_cpp_CCarved_resetChaseState_FUN_00429090(this_ptr);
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
  fStack_34 = (float)core_carved_cpp_CCarved_getPickupHandIndex_FUN_00428520
                               (this_ptr,this_ptr->object_shape_class);
  iVar6 = -1;
  if ((((-1 < (int)fStack_34) && (this_ptr->pickup_approach_progress < 0.0)) &&
      (iVar5 = (*((this_ptr->pickup_target->vtable)._ub)->canPickup)
                         (this_ptr->pickup_target,(CDemonActor *)this_ptr), iVar5 == 3)) &&
     (iVar5 = core_carved_cpp_CCarved_canPickupWithHand_FUN_004285c0
                        (this_ptr,this_ptr->object_shape_class), iVar5 != 0)) {
    uVar1 = this_ptr->object_shape_class;
    if (uVar1 < 2) {
      if (uVar1 == 1) {
LAB_00427e2c:
        pCVar4 = this_ptr->pickup_target;
        (*((pCVar4->vtable)._ub)->getBoundingBox)(pCVar4,&CStack_174);
        pfVar13 = &fStack_34;
        pCVar8 = &CStack_174;
        pCVar9 = &CStack_1a4;
        for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
          pCVar9->x = (pCVar8->min).x;
          pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar11 * -2 + 1) * 4);
          pCVar9 = (CVector3f *)((int)pCVar9 + ((uint)bVar11 * -2 + 1) * 4);
        }
        fStack_34 = 0.5;
        core_bodypart_cpp_addVector_FUN_00416c50(&CStack_1a4,&CStack_198,&CStack_78);
        CStack_9c.x = CStack_78.x;
        *(uint *)((int)&CStack_9c + (uint)bVar11 * -8 + 4) =
             *(uint *)((int)&CStack_78 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_9c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             *(uint *)((int)&CStack_78 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        core_bodypart_cpp_scaleVector_FUN_00416bd0(&CStack_9c,pfVar13,&CStack_48);
        pCVar9 = &CStack_60;
        fStack_e4 = CStack_48.x;
        afStack_e0[(uint)bVar11 * -2] = *(float *)((int)&CStack_48 + (uint)bVar11 * -8 + 4);
        afStack_e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
             *(float *)((int)&CStack_48 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        afStack_e0[1] = CStack_1a4.z + (float)0.40000000000000002;
        CStack_60.x = fStack_e4;
        *(float *)((int)&CStack_60 + (uint)bVar11 * -8 + 4) = afStack_e0[(uint)bVar11 * -2];
        *(float *)((int)&CStack_60 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(pCVar4,pCVar9,&CStack_138);
        CStack_6c.x = CStack_138.x;
        *(uint *)((int)&CStack_6c + (uint)bVar11 * -8 + 4) =
             *(uint *)((int)&CStack_138 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_6c + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4 + 4) =
             *(uint *)((int)&CStack_138 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        if (&CStack_54 != &CStack_6c) {
          CStack_54.x = CStack_6c.x;
          CStack_54.y = CStack_6c.y;
          CStack_54.z = CStack_6c.z;
        }
      }
      else {
LAB_004281bf:
        pCVar4 = this_ptr->pickup_target;
        if ((CLocation *)&CStack_54 != &pCVar4->location) {
          CStack_54.x = (pCVar4->location).position.x;
          CStack_54.y = (pCVar4->location).position.y;
          CStack_54.z = (pCVar4->location).position.z;
        }
      }
    }
    else {
      if (2 < uVar1) {
        if (uVar1 != 3) goto LAB_004281bf;
        goto LAB_00427e2c;
      }
      pCVar4 = this_ptr->pickup_target;
      (*((pCVar4->vtable)._ub)->getBoundingBox)(pCVar4,&CStack_15c);
      pfVar13 = &fStack_38;
      pCVar8 = &CStack_15c;
      pCVar9 = &CStack_18c;
      for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
        pCVar9->x = (pCVar8->min).x;
        pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar11 * -2 + 1) * 4);
        pCVar9 = (CVector3f *)((int)pCVar9 + ((uint)bVar11 * -2 + 1) * 4);
      }
      fStack_38 = 0.5;
      core_bodypart_cpp_addVector_FUN_00416c50(&CStack_18c,&CStack_180,&CStack_c0);
      CStack_84.x = CStack_c0.x;
      *(uint *)((int)&CStack_84 + (uint)bVar11 * -8 + 4) =
           *(uint *)((int)&CStack_c0 + (uint)bVar11 * -8 + 4);
      *(uint *)((int)&CStack_84 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           *(uint *)((int)&CStack_c0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      core_bodypart_cpp_scaleVector_FUN_00416bd0(&CStack_84,pfVar13,&CStack_120);
      pCVar9 = &CStack_12c;
      fStack_108 = CStack_120.x;
      afStack_104[(uint)bVar11 * -2] = *(float *)((int)&CStack_120 + (uint)bVar11 * -8 + 4);
      afStack_104[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
           *(float *)((int)&CStack_120 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      afStack_104[1] = CStack_18c.z + (float)0.40000000000000002;
      CStack_12c.x = fStack_108;
      *(float *)((int)&CStack_12c + (uint)bVar11 * -8 + 4) = afStack_104[(uint)bVar11 * -2];
      *(float *)((int)&CStack_12c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           afStack_104[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(pCVar4,pCVar9,&CStack_f0);
      CStack_cc.x = CStack_f0.x;
      *(uint *)((int)&CStack_cc + (uint)bVar11 * -8 + 4) =
           *(uint *)((int)&CStack_f0 + (uint)bVar11 * -8 + 4);
      *(uint *)((int)&CStack_cc + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4 + 4) =
           *(uint *)((int)&CStack_f0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      if (&CStack_54 != (CVector3f *)(afStack_e0 + 5)) {
        CStack_54.x = CStack_cc.x;
        CStack_54.y = CStack_cc.y;
        CStack_54.z = CStack_cc.z;
      }
    }
    pCVar7 = local_2c;
    CStack_114.x = g_ZeroVector.x;
    *(uint *)((int)&CStack_114 + (uint)bVar11 * -8 + 4) =
         *(uint *)((int)&g_ZeroVector + (uint)bVar11 * -8 + 4);
    *(uint *)((int)&CStack_114 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8) =
         *(uint *)((uint)bVar11 * -8 + 0x2cfd908 + (uint)bVar11 * -8);
    if (pCVar7 == (CLocation *)0x0) {
      CStack_fc.y = (float)pCVar7;
      CStack_fc.z = (float)pCVar7;
      CStack_fc.x = -1.5;
      if (&CStack_114 != (CVector3f *)(afStack_104 + 2)) {
        CStack_114.x = -1.5;
        CStack_114.y = 0.0;
        CStack_114.z = 0.0;
      }
    }
    if (local_2c == (CLocation *)0x1) {
      CStack_d8.y = 0.0;
      CStack_d8.z = 0.0;
      CStack_d8.x = 1.5;
      if (&CStack_114 != (CVector3f *)(afStack_e0 + 2)) {
        CStack_114.x = 1.5;
        CStack_114.y = 0.0;
        CStack_114.z = 0.0;
      }
    }
    iVar6 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042b9e0
                      ((CCharacter *)this_ptr,&CStack_54,(CPathMap *)0x0,&CStack_114,0.0,0.0);
  }
  if (iVar6 < 0) {
    engine_console_cpp_CConsole_printf_FUN_00441ff0
              (g_CConsolePtr,"%s can't pick up %s, giving up\n",this_ptr);
    this_ptr->pickup_target = (CDemonActor *)0x0;
    this_ptr->pickup_approach_progress = 20.0;
    core_carved_cpp_CCarved_resetChaseState_FUN_00429090(this_ptr);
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
LAB_0042829b:
      g_CurrentFilename = "..\\core\\carved.cpp";
      g_CurrentLineNumber = 1247;
      core_main_c_displayErrorAndQuit_FUN_004e4330("Invalid demon townsfolk object shape!");
      return 1;
    }
  }
  else {
    if (uVar1 < 3) {
      return 1;
    }
    if (uVar1 != 3) goto LAB_0042829b;
  }
  core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
            (&(this_ptr->base).base.model.base,0x19,1);
  return 1;
}
