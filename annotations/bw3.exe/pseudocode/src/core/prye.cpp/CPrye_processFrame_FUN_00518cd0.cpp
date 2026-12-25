// Name: core_prye.cpp_CPrye_processFrame_FUN_00518cd0
// Address: 00518cd0
// Address Range: [[00518cd0, 0051b54d]]
// Convention: __cdecl
// Signature: void __cdecl core_prye_cpp_CPrye_processFrame_FUN_00518cd0(CPrye *this_ptr,float delta_time)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

void __cdecl core_prye_cpp_CPrye_processFrame_FUN_00518cd0(CPrye *this_ptr,float delta_time)

{
  CLocation *pCVar1;
  CDeformableModelInstance *pCVar2;
  float fVar3;
  CLadder *pCVar4;
  CWeapon *pCVar5;
  EWalkState EVar6;
  uint uVar7;
  CCharacter_full_vtable *pCVar8;
  float fVar9;
  CGame *pCVar10;
  SMotion *pSVar11;
  float fVar12;
  CAmmoBox *this_ptr_00;
  CDemonActor *pCVar13;
  CBoxActor *pCVar14;
  int iVar15;
  int desired_state_index;
  CMotionController *unaff_EBP;
  uint *puVar16;
  float *pfVar17;
  CBoundingBox3D *pCVar18;
  byte bVar19;
  float afStackY_13c0 [945];
  CPrye *this_ptr_01;
  CVector3f *pCVar20;
  CVector3f *pCVar21;
  double in_stack_fffffb20;
  uint uVar22;
  CVector3f *pCStack_4b0;
  float fStack_4a4;
  float fStack_49c;
  float fStack_498;
  byte auStack_484 [52];
  CDemonActor *pCStack_450;
  CPrye *pCStack_44c;
  float fStack_440;
  float fStack_43c;
  CBoundingBox3D CStack_438;
  float fStack_420;
  float fStack_41c;
  float fStack_418;
  float fStack_414;
  float fStack_410;
  float fStack_40c;
  CBoundingBox3D local_408;
  float local_3f0;
  float fStack_3ec;
  float fStack_3e8;
  float fStack_3e4;
  float fStack_3e0;
  float fStack_3dc;
  float fStack_3d8;
  float afStack_3d4 [3];
  byte auStack_3c8 [12];
  float fStack_3bc;
  byte auStack_3b8 [8];
  float afStack_3b0 [5];
  float fStack_39c;
  float afStack_398 [4];
  float fStack_388;
  CVector3f aCStack_384 [2];
  float fStack_36c;
  float afStack_368 [2];
  CVector3f CStack_360;
  float fStack_354;
  float afStack_350 [6];
  CVector3f CStack_338;
  CVector3f CStack_32c;
  float afStack_320 [4];
  float fStack_310;
  byte auStack_2fc [12];
  float afStack_2f0 [4];
  float fStack_2e0;
  CVector3f CStack_2cc;
  float fStack_2c0;
  UOrientationVector aUStack_2bc [2];
  float fStack_2a4;
  float afStack_2a0 [5];
  byte auStack_28c [12];
  float afStack_280 [4];
  CVector3f CStack_270;
  float afStack_264 [5];
  float fStack_250;
  byte auStack_24c [12];
  float afStack_240 [3];
  byte auStack_234 [8];
  float afStack_22c [4];
  CVector3f CStack_21c;
  float afStack_210 [4];
  float afStack_200 [7];
  float fStack_1e4;
  CVector3f CStack_1e0;
  float afStack_1d4 [4];
  CVector3f CStack_1c4;
  CVector3f CStack_1b0;
  float afStack_1a4 [3];
  CVector3f aCStack_198 [2];
  float fStack_180;
  float afStack_17c [4];
  float fStack_16c;
  float fStack_168;
  float fStack_164;
  float fStack_160;
  byte auStack_150 [12];
  CVector3f aCStack_144 [2];
  CVector3f CStack_12c;
  float afStack_120 [4];
  float fStack_110;
  float fStack_10c;
  float fStack_108;
  float fStack_104;
  float fStack_100;
  CVector3f aCStack_fc [2];
  CVector3f CStack_e0;
  float fStack_d0;
  float fStack_cc;
  byte auStack_c8 [12];
  float afStack_bc [4];
  float fStack_ac;
  byte auStack_9c [8];
  float fStack_94;
  CVector3f CStack_90;
  CCharacter *pCStack_7c;
  CLadder *pCStack_78;
  CVector3f *pCStack_74;
  uint uStack_70;
  CVector3f *pCStack_68;
  float fStack_64;
  CVector3f *pCStack_60;
  CVector3f *pCStack_5c;
  float fStack_54;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  int iStack_3c;
  CVector3f *pCStack_38;
  int local_34;
  int iStack_30;
  int iStack_2c;
  CCharacter_full_vtable *pCStack_28;
  int iStack_20;
  CDeformableModelInstance *pCStack_1c;
  CVector3f *pCStack_18;
  float *pfStack_14;
  
  bVar19 = 0;
  local_34 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                       (g_CEventListPtr,"DebugActionPending");
  pCVar13 = (this_ptr->base).base.carry_hands[1].carry_actor;
  if ((pCVar13 != (CDemonActor *)0x0) && ((this_ptr->carry_object_bbox).max.x < -999999.0f)) {
    (*((pCVar13->vtable)._ub)->getBoundingBox)(pCVar13,&local_408);
    pCVar18 = &local_408;
    pfVar17 = &local_3f0;
    for (iVar15 = 6; iVar15 != 0; iVar15 = iVar15 + -1) {
      *pfVar17 = (pCVar18->min).x;
      pCVar18 = (CBoundingBox3D *)((int)pCVar18 + ((uint)bVar19 * -2 + 1) * 4);
      pfVar17 = pfVar17 + (uint)bVar19 * -2 + 1;
    }
    if (&this_ptr->carry_object_bbox != (CBoundingBox3D *)&local_3f0) {
      (this_ptr->carry_object_bbox).min.x = local_3f0;
      (this_ptr->carry_object_bbox).min.y = fStack_3ec;
      (this_ptr->carry_object_bbox).min.z = fStack_3e8;
    }
    pCVar20 = &(this_ptr->carry_object_bbox).max;
    if (pCVar20 != (CVector3f *)&fStack_3e4) {
      pCVar20->x = fStack_3e4;
      (this_ptr->carry_object_bbox).max.y = fStack_3e0;
      (this_ptr->carry_object_bbox).max.z = fStack_3dc;
    }
    afStack_17c[2] = (this_ptr->carry_object_bbox).min.x + (this_ptr->carry_object_bbox).max.x;
    afStack_17c[3] = (this_ptr->carry_object_bbox).min.y + (this_ptr->carry_object_bbox).max.y;
    fStack_16c = (this_ptr->carry_object_bbox).min.z + (this_ptr->carry_object_bbox).max.z;
    afStack_120[3] = afStack_17c[2];
    afStack_120[(uint)bVar19 * -2 + 4] = afStack_17c[(uint)bVar19 * -2 + 3];
    afStack_120[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 5] =
         afStack_17c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4];
    afStack_1a4[0] = afStack_120[3] * 0.5f;
    afStack_1a4[1] = fStack_110 * 0.5f;
    afStack_1a4[2] = fStack_10c * 0.5f;
    auStack_234._0_4_ = afStack_120[3] * 0.5f;
    afStack_22c[(uint)bVar19 * -2 + -1] = afStack_1a4[(uint)bVar19 * -2 + 1];
    afStack_22c[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
         afStack_1a4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
              ((this_ptr->base).base.carry_hands[1].carry_actor,(CVector3f *)auStack_234,aCStack_198
              );
    pCVar20 = aCStack_fc;
    aCStack_fc[0].x = aCStack_198[0].x;
    *(uint *)((int)aCStack_fc + (uint)bVar19 * -8 + 4) =
         *(uint *)((int)aCStack_198 + (uint)bVar19 * -8 + 4);
    *(uint *)((int)aCStack_fc + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
         *(uint *)((int)aCStack_198 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
              ((CDemonActor *)this_ptr,pCVar20,&CStack_1b0);
    afStack_398[2] = CStack_1b0.x;
    afStack_398[(uint)bVar19 * -2 + 3] = afStack_1a4[(uint)bVar19 * -2 + -2];
    afStack_398[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4] =
         afStack_1a4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1];
    if (&this_ptr->carry_object_world_center != (CVector3f *)(afStack_398 + 2)) {
      (this_ptr->carry_object_world_center).x = afStack_398[2];
      (this_ptr->carry_object_world_center).y = afStack_398[3];
      (this_ptr->carry_object_world_center).z = fStack_388;
    }
  }
  core_game_cpp_CGame_slamDT_FUN_004bf3a0(g_CGamePtr,delta_time);
  core_charactr_cpp_CCharacter_processSmoking_FUN_00433c60((CCharacter *)this_ptr,delta_time);
  fVar12 = (this_ptr->base).invincibility_timer - delta_time;
  (this_ptr->base).invincibility_timer = fVar12;
  if (fVar12 < 0.0) {
    (this_ptr->base).invincibility_timer = 0.0;
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
  core_prye_cpp_CPrye_getHandsMidpoint_FUN_0051c100(this_ptr,(CVector3f *)(auStack_3b8 + 4));
  pCVar20 = &CStack_270;
  CStack_270.x = (float)auStack_3b8._4_4_;
  afStack_264[(uint)bVar19 * -2 + -2] = afStack_3b0[(uint)bVar19 * -2];
  afStack_264[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1] =
       afStack_3b0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
            ((CDemonActor *)this_ptr,pCVar20,(CVector3f *)auStack_9c);
  fStack_3d8 = (float)auStack_9c._0_4_;
  afStack_3d4[(uint)bVar19 * -2] = *(float *)(auStack_9c + (uint)bVar19 * -8 + 4);
  this_ptr_01 = this_ptr;
  fVar12 = delta_time;
  afStack_3d4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
       (&fStack_94)[(uint)bVar19 * -2 + (uint)bVar19 * -2];
  core_prye_cpp_CPrye_processMotionEvents_FUN_0051b550(this_ptr_01,fVar12);
  iStack_3c = 1;
  fStack_44 = 1.4013e-45;
  fStack_40 = 1.4013e-45;
  iStack_2c = 1;
  iStack_30 = 1;
  pCVar13 = (this_ptr->base).base.grabbed_by;
  if (pCVar13 != (CDemonActor *)0x0) {
    iStack_3c = 0;
    fStack_40 = 0.0;
    iStack_2c = 0;
    iStack_30 = 0;
    fStack_44 = 0.0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"grabbedBy=%s\n",pCVar13);
    }
  }
  if ((this_ptr->base).pushed_object != (CBoxActor *)0x0) {
    iStack_2c = 0;
    iStack_30 = 0;
    iStack_3c = 0;
    fStack_40 = 0.0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"pushedObject=%s\n",(this_ptr->base).pushed_object);
    }
  }
  if (((this_ptr->base).ladder_to_climb != (CLadder *)0x0) ||
     (this_ptr->ladder_to_descend != (CLadder *)0x0)) {
    fStack_44 = 0.0;
    fStack_40 = 0.0;
    iStack_2c = 0;
    iStack_30 = 0;
    iStack_3c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"ladder\n");
    }
  }
  if (((this_ptr->base).object_to_pick_up != (CDemonActor *)0x0) ||
     ((this_ptr->base).action_pending == 4)) {
    iStack_2c = 0;
    iStack_30 = 0;
    iStack_3c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"pickup\n");
    }
  }
  pCVar2 = &(this_ptr->base).base.model;
  pCStack_18 = (CVector3f *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                         (&pCVar2->base,0x31);
  if ((((0.0 < (float)pCStack_18) ||
       (pCStack_18 = (CVector3f *)
                     core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                               (&pCVar2->base,0x35), 0.0 < (float)pCStack_18)) ||
      (pCStack_18 = (CVector3f *)
                    core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                              (&pCVar2->base,0x36), 0.0 < (float)pCStack_18)) ||
     ((this_ptr->base).base.hit_points <= 0.0)) {
    fStack_40 = 0.0;
    iStack_2c = 0;
    iStack_30 = 0;
    iStack_3c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"hurt\n");
    }
  }
  pCStack_18 = (CVector3f *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                         (&(this_ptr->base).base.model.base,0x2a);
  if (((0.0 < (float)pCStack_18) || ((this_ptr->base).action_pending == 5)) ||
     ((this_ptr->base).door_to_open != (CDoor *)0x0)) {
    iStack_30 = 0;
    iStack_3c = 0;
    iStack_2c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"door\n");
    }
  }
  pCStack_18 = (CVector3f *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                         (&(this_ptr->base).base.model.base,0x2b);
  if (((0.0 < (float)pCStack_18) || ((this_ptr->base).action_pending == 5)) ||
     ((this_ptr->base).door_to_open != (CDoor *)0x0)) {
    iStack_30 = 0;
    iStack_3c = 0;
    iStack_2c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"door\n");
    }
  }
  pCVar2 = &(this_ptr->base).base.model;
  pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base);
  if ((((((pSVar11->state_index != 0x2a) &&
         (pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base),
         pSVar11->state_index != 0x2b)) &&
        (pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base),
        pSVar11->state_index != 0x28)) &&
       ((pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base),
        pSVar11->state_index != 0x29 &&
        (pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base),
        pSVar11->state_index != 0x27)))) &&
      ((iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
       iVar15 != 0x2a &&
       ((iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
        iVar15 != 0x2b &&
        (iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
        iVar15 != 0x28)))))) &&
     ((iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
      iVar15 != 0x29 &&
      (iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
      iVar15 != 0x27)))) {
    if ((this_ptr->base).action_pending == 5) {
      (this_ptr->base).action_pending = 0;
    }
    if ((this_ptr->base).door_to_open != (CDoor *)0x0) {
      (this_ptr->base).door_to_open = (CDoor *)0x0;
    }
  }
  pCVar2 = &(this_ptr->base).base.model;
  pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base);
  if ((((pSVar11->state_index != 0x20) &&
       (pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base),
       pSVar11->state_index != 0x1e)) &&
      (pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base),
      pSVar11->state_index != 0x22)) &&
     (((pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base),
       pSVar11->state_index != 0x23 &&
       (iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
       iVar15 != 0x20)) &&
      ((iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
       iVar15 != 0x1e &&
       ((iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
        iVar15 != 0x22 &&
        (iVar15 = core_motion_cpp_CMotionController_getStateIndex_FUN_004fc0c0(&pCVar2->base),
        iVar15 != 0x23)))))))) {
    if ((this_ptr->base).action_pending == 4) {
      (this_ptr->base).action_pending = 0;
    }
    if ((this_ptr->base).object_to_pick_up != (CDemonActor *)0x0) {
      (this_ptr->base).object_to_pick_up = (CDemonActor *)0x0;
    }
  }
  pCStack_18 = (CVector3f *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                         (&(this_ptr->base).base.model.base,0x3b);
  if (0.0 < (float)pCStack_18) {
    fStack_40 = 0.0;
    iStack_2c = 0;
    fStack_44 = 0.0;
    iStack_30 = 0;
    iStack_3c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"sitting\n");
    }
  }
  if ((this_ptr->base).action_pending == 1) {
    iStack_30 = 0;
    iStack_2c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"stashinventory\n");
    }
  }
  iVar15 = (this_ptr->base).action_pending;
  if ((iVar15 == 8) || (iVar15 == 9)) {
    iStack_30 = 0;
    iStack_2c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"stashinventory\n");
    }
  }
  if ((this_ptr->base).action_pending == 2) {
    iStack_30 = 0;
    iStack_2c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"placeobject\n");
    }
  }
  if ((this_ptr->base).action_pending == 6) {
    iStack_30 = 0;
    iStack_2c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"putdownobject\n");
    }
  }
  if ((this_ptr->base).action_pending == 3) {
    iStack_30 = 0;
    iStack_2c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"toss\n");
    }
  }
  if ((this_ptr->base).action_pending == 7) {
    iStack_30 = 0;
    iStack_2c = 0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"attackmelee\n");
    }
  }
  if (((this_ptr->base).lever_to_pull != (CLever *)0x0) ||
     (pCStack_18 = (CVector3f *)
                   core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                             (&(this_ptr->base).base.model.base,0x2c), 0.0 < (float)pCStack_18)) {
    iStack_2c = 0;
    iStack_30 = 0;
    iStack_3c = 0;
    fStack_40 = 0.0;
    if (local_34 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"leverToPull=%s\n",(this_ptr->base).lever_to_pull);
    }
  }
  if ((this_ptr->base).base.grabbed_by == (CDemonActor *)0x0) {
    if ((this_ptr->base).base.base.standing_platform != (CPlatform *)0x0) {
      fStack_44 = 1.4013e-45;
    }
    if ((this_ptr->base).base.base.location.position.y !=
        (this_ptr->base).base.closest_distance_threshold) {
      fStack_44 = 1.4013e-45;
    }
  }
  (this_ptr->base).base.walk_step_speed = (this_ptr->base).base.model.accumulated_root_motion.z;
  core_charactr_cpp_CCharacter_updateTurnSpeed_FUN_00434850((CCharacter *)this_ptr,delta_time);
  if ((this_ptr->base).nearby_interactive_actor == (CDemonActor *)0x0) {
    fVar12 = this_ptr->interact_blend -
             delta_time * (float)2 * (float)2;
    this_ptr->interact_blend = fVar12;
    if (fVar12 < 0.0) {
      this_ptr->interact_blend = 0.0;
    }
  }
  else {
    fVar12 = delta_time * (float)2 + this_ptr->interact_blend;
    this_ptr->interact_blend = fVar12;
    if (1.0 < fVar12) {
      this_ptr->interact_blend = 1.0;
    }
  }
  pCVar4 = (this_ptr->base).ladder_to_climb;
  uStack_70 = 1;
  if (pCVar4 == (CLadder *)0x0) {
    if (this_ptr->ladder_to_descend == (CLadder *)0x0) {
      pCVar13 = (this_ptr->base).nearby_interactive_actor;
      if (pCVar13 == (CDemonActor *)0x0) {
        if ((this_ptr->base).base.grabbed_by == (CDemonActor *)0x0) {
          if ((this_ptr->base).pushed_object == (CBoxActor *)0x0) {
            iVar15 = core_charactr_cpp_CCharacter_processWalking_FUN_00431660
                               ((CCharacter *)this_ptr,delta_time);
            pCVar2 = &(this_ptr->base).base.model;
            if (iVar15 == 0) {
              if (iStack_3c != 0) {
                pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070
                                    (&pCVar2->base);
                uVar7 = pSVar11->state_index;
                if ((((((uVar7 < 8) || (uVar7 < 9)) || (uVar7 < 0xd)) ||
                     ((uVar7 < 0xe || (uVar7 < 0xf)))) || (uVar7 < 0x10)) ||
                   ((uVar7 < 0x11 || (uVar7 == 0x7a)))) {
                  if ((this_ptr->base).base.is_on_ground != 0) {
                    pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070
                                        (&(this_ptr->base).base.model.base);
                    iVar15 = pSVar11->state_index;
                    desired_state_index = 0;
                    if ((this_ptr->base).player_input.action_state.walk == 0) {
                      if ((this_ptr->base).player_input.action_state.backup == 0) {
                        fVar12 = (this_ptr->base).player_input.strafe_speed;
                        in_stack_fffffb20 = (double)fVar12;
                        if ((float)-0.01 <= fVar12) {
                          if (0.01 < in_stack_fffffb20) {
                            if ((this_ptr->base).player_input.action_state.run == 0) {
                              desired_state_index = 6;
                            }
                            else {
                              desired_state_index = 8;
                            }
                          }
                        }
                        else if ((this_ptr->base).player_input.action_state.run == 0) {
                          desired_state_index = 5;
                        }
                        else {
                          desired_state_index = 7;
                        }
                      }
                      else if ((this_ptr->base).player_input.action_state.run == 0) {
                        fVar12 = (this_ptr->base).player_input.strafe_speed;
                        if ((float)-0.01 <= fVar12) {
                          if ((double)fVar12 <= 0.01) {
                            desired_state_index = 2;
                          }
                          else {
                            desired_state_index = 0x10;
                          }
                        }
                        else {
                          desired_state_index = 0xf;
                        }
                      }
                      else {
                        fVar12 = (this_ptr->base).player_input.strafe_speed;
                        if ((float)-0.01 <= fVar12) {
                          if ((double)fVar12 <= 0.01) {
                            desired_state_index = 3;
                          }
                          else {
                            desired_state_index = 0xe;
                          }
                        }
                        else {
                          desired_state_index = 0xd;
                        }
                      }
                    }
                    else if ((this_ptr->base).player_input.action_state.run == 0) {
                      fVar12 = (this_ptr->base).player_input.strafe_speed;
                      if ((float)-0.01 <= fVar12) {
                        if ((double)fVar12 <= 0.01) {
                          desired_state_index = 1;
                        }
                        else {
                          desired_state_index = 0xc;
                        }
                      }
                      else {
                        desired_state_index = 0xb;
                      }
                    }
                    else {
                      fVar12 = (this_ptr->base).player_input.strafe_speed;
                      if ((float)-0.01 <= fVar12) {
                        if ((double)fVar12 <= 0.01) {
                          desired_state_index = 4;
                        }
                        else {
                          desired_state_index = 10;
                        }
                      }
                      else {
                        desired_state_index = 9;
                      }
                    }
                    if (((this_ptr->base).player_input.action_state.quick_turn != 0) &&
                       ((this_ptr->base).base.layer_action_index != 0x11)) {
                      this_ptr->quick_turn_angle = 0.0;
                      this_ptr->quick_turn_active = 1;
                    }
                    if (this_ptr->quick_turn_active == 0) {
                      fVar12 = (this_ptr->base).player_input.turn_speed *
                               (this_ptr->base).base.turn_speed;
                      (this_ptr->base).base.turn_angle_accumulator = fVar12;
                      this_ptr->turn_angle = this_ptr->turn_angle - fVar12;
                    }
                    if ((this_ptr->base).action_pending == 5) {
                      (this_ptr->base).action_pending = 0;
                    }
                    if ((this_ptr->base).door_to_open != (CDoor *)0x0) {
                      (this_ptr->base).door_to_open = (CDoor *)0x0;
                    }
                    if (desired_state_index != iVar15) {
                      core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                                (&(this_ptr->base).base.model.base,desired_state_index,1);
                    }
                    if ((this_ptr->base).player_input.action_state.use_item != 0) {
                      core_hero_cpp_CHero_tryUseSelectedItem_FUN_004d3c90(&this_ptr->base);
                    }
                  }
                  uStack_70 = 0;
                }
              }
            }
            else {
              EVar6 = (this_ptr->base).base.walk_state;
              if (EVar6 < 2) {
                if (EVar6 == WALK_STATE_WALKING) {
                  iVar15 = 1;
                }
                else {
                  iVar15 = 0;
                }
LAB_0051ac8d:
                core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                          (&(this_ptr->base).base.model.base,iVar15,1);
              }
              else {
                if (EVar6 < WALK_STATE_NO_PATH) {
                  iVar15 = 4;
                  goto LAB_0051ac8d;
                }
                if (EVar6 != WALK_STATE_NO_PATH) {
                  iVar15 = 0;
                  goto LAB_0051ac8d;
                }
                core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar2->base,0,1);
                engine_console_cpp_CConsole_printf_FUN_00441ff0
                          (g_CConsolePtr,"%s confused while walking to scriptDest!\n",this_ptr);
              }
              (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
              (this_ptr->base).base.model.accumulated_root_motion.y =
                   (this_ptr->base).base.model.accumulated_root_motion.z;
              (this_ptr->base).base.model.accumulated_root_motion.x =
                   (this_ptr->base).base.model.accumulated_root_motion.y;
            }
          }
          else {
            pCStack_78 = pCVar4;
            if ((this_ptr->base).player_input.action_state.fire != 0) {
              pCVar14 = (this_ptr->base).pushed_object;
              (*((pCVar14->base).vtable._ub)->getBoundingBox)(&pCVar14->base,&CStack_438);
              pCVar18 = &CStack_438;
              pfVar17 = &fStack_420;
              for (iVar15 = 6; iVar15 != 0; iVar15 = iVar15 + -1) {
                *pfVar17 = (pCVar18->min).x;
                pCVar18 = (CBoundingBox3D *)((int)pCVar18 + ((uint)bVar19 * -2 + 1) * 4);
                pfVar17 = pfVar17 + (uint)bVar19 * -2 + 1;
              }
              fStack_39c = fStack_420 + fStack_414;
              afStack_398[0] = fStack_41c + fStack_410;
              afStack_398[1] = fStack_418 + fStack_40c;
              fStack_168 = fStack_420 + fStack_414;
              afStack_17c[(uint)bVar19 * -2 + 6] = afStack_398[(uint)bVar19 * -2];
              afStack_17c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 7] =
                   afStack_398[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
              afStack_bc[2] = fStack_168 * 0.5f;
              afStack_bc[3] = fStack_164 * 0.5f;
              fStack_ac = fStack_160 * 0.5f;
              CStack_90.x = fStack_168 * 0.5f;
              *(float *)((int)&CStack_90 + (uint)bVar19 * -8 + 4) =
                   afStack_bc[(uint)bVar19 * -2 + 3];
              *(float *)((int)&CStack_90 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
                   afStack_bc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4];
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                        (&((this_ptr->base).pushed_object)->base,&CStack_90,&CStack_21c);
              pCVar20 = &CStack_360;
              CStack_360.x = CStack_21c.x;
              *(float *)((int)&CStack_360 + (uint)bVar19 * -8 + 4) =
                   afStack_210[(uint)bVar19 * -2 + -2];
              *(float *)((int)&CStack_360 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
                   afStack_210[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1];
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                        ((CDemonActor *)this_ptr,pCVar20,(CVector3f *)(auStack_c8 + 8));
              auStack_24c._0_4_ = auStack_c8._8_4_;
              *(float *)(auStack_24c + (uint)bVar19 * -8 + 4) = afStack_bc[(uint)bVar19 * -2];
              afStack_240[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1] =
                   afStack_bc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
              core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250
                        ((CVector3f *)auStack_24c,(CVector3f *)(auStack_3c8 + 8));
              fStack_354 = (float)auStack_3c8._8_4_;
              afStack_350[(uint)bVar19 * -2] = (&fStack_3bc)[(uint)bVar19 * -2];
              afStack_350[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
                   *(float *)(auStack_3b8 + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4);
              pCStack_4b0 = (CVector3f *)
                            core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0(afStack_350[0]);
              pCStack_18 = pCStack_4b0;
              CStack_338.z = fStack_414 - fStack_420;
              CStack_32c.x = fStack_410 - fStack_41c;
              CStack_32c.y = fStack_40c - fStack_418;
              fStack_180 = fStack_414 - fStack_420;
              afStack_17c[(uint)bVar19 * -2] = *(float *)((int)&CStack_32c + (uint)bVar19 * -8);
              afStack_17c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
                   afStack_320[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -2];
              fStack_108 = fStack_180 * 0.5f;
              fStack_104 = afStack_17c[0] * 0.5f;
              fStack_100 = afStack_17c[1] * 0.5f;
              afStack_210[3] = fStack_180 * 0.5f;
              afStack_200[(uint)bVar19 * -2] = afStack_120[(uint)bVar19 * -2 + 7];
              afStack_200[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
                   afStack_120[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 8];
              afStack_200[0] = 0.0;
              if (((((float)auStack_24c._8_4_ -
                     SQRT(afStack_200[1] * afStack_200[1] + afStack_210[3] * afStack_210[3]) <
                     (float)3) && (1.0 < (double)(float)auStack_24c._4_4_)) &&
                  ((double)(float)auStack_24c._4_4_ < 5)) &&
                 (ABS((float)pCStack_4b0) < (float)0.78539816337500001)) {
                pCStack_60 = (CVector3f *)(delta_time * 3.141593f);
                pCStack_74 = (CVector3f *)-(float)pCStack_60;
                if ((float)pCStack_4b0 < (float)pCStack_74) {
                  pCStack_4b0 = pCStack_74;
                }
                if ((float)pCStack_60 < (float)pCStack_4b0) {
                  pCStack_4b0 = pCStack_60;
                }
                (this_ptr->base).base.base.orient.vec.y =
                     (this_ptr->base).base.base.orient.vec.y + (float)pCStack_4b0;
                core_charactr_cpp_CCharacter_setOrientation_FUN_00433220
                          ((CCharacter *)this_ptr,&(this_ptr->base).base.base.orient);
                goto LAB_0051976f;
              }
            }
            if (pCStack_78 == (CLadder *)0x0) {
              core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                        (&(this_ptr->base).base.model.base,0,1);
              core_hero_cpp_CHero_stopPushingBox_FUN_004d3850(&this_ptr->base);
            }
          }
        }
        else {
          if ((this_ptr->base).base.grabbed_type == 0) {
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                      ((CDemonActor *)this_ptr,
                       &(((this_ptr->base).base.grabbed_by)->location).position,aCStack_144);
            aCStack_384[0].x = aCStack_144[0].x;
            *(uint *)((int)aCStack_384 + (uint)bVar19 * -8 + 4) =
                 *(uint *)((int)aCStack_144 + (uint)bVar19 * -8 + 4);
            *(uint *)((int)aCStack_384 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
                 *(uint *)((int)aCStack_144 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250
                      (aCStack_384,&CStack_12c);
            fStack_36c = CStack_12c.x;
            afStack_368[(uint)bVar19 * -2] = afStack_120[(uint)bVar19 * -2 + -2];
            afStack_368[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
                 afStack_120[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1];
            pCStack_18 = (CVector3f *)core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0(afStack_368[0])
            ;
            pCStack_38 = pCStack_18;
            if ((float)pCStack_18 < -1.570796f) {
              pCStack_38 = (CVector3f *)((float)pCStack_18 + 3.141593f);
            }
            if (1.570796f < (float)pCStack_38) {
              pCStack_38 = (CVector3f *)((float)pCStack_38 + -3.141593f);
            }
            pCStack_5c = (CVector3f *)(delta_time * 3.141593f);
            pCStack_68 = (CVector3f *)-(float)pCStack_5c;
            if ((float)pCStack_38 < (float)pCStack_68) {
              pCStack_38 = pCStack_68;
            }
            if ((float)pCStack_5c < (float)pCStack_38) {
              pCStack_38 = pCStack_5c;
            }
            (this_ptr->base).base.base.orient.vec.y =
                 (this_ptr->base).base.base.orient.vec.y + (float)pCStack_38;
            core_charactr_cpp_CCharacter_setOrientation_FUN_00433220
                      ((CCharacter *)this_ptr,&(this_ptr->base).base.base.orient);
          }
          pCStack_7c = (CCharacter *)(this_ptr->base).base.grabbed_by;
          pCStack_28 = (pCStack_7c->base).vtable._uc;
          pCStack_1c = &(this_ptr->base).base.model;
          core_skeleton_cpp_CDeformableModelInstance_getBoneCachedModelPosition_FUN_0054dcc0
                    (pCStack_1c,0,&CStack_1e0);
          pCVar20 = (CVector3f *)auStack_150;
          auStack_150._0_4_ = CStack_1e0.x;
          *(float *)(auStack_150 + (uint)bVar19 * -8 + 4) = afStack_1d4[(uint)bVar19 * -2 + -2];
          *(float *)(auStack_150 + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4 + 8) =
               afStack_1d4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1];
          iVar15 = (*(pCStack_28->_uc).attractActorToward)
                             (pCStack_7c,(CDemonActor *)this_ptr,pCVar20);
          if (iVar15 == 0) {
            (this_ptr->base).base.grabbed_by = (CDemonActor *)0x0;
          }
          else if ((this_ptr->base).base.grabbed_by != (CDemonActor *)0x0) {
            fVar12 = this_ptr->grab_timer + delta_time;
            this_ptr->grab_timer = fVar12;
            if ((1.5f <= fVar12) && ((this_ptr->base).base.grabbed_type != 1)) {
              pCStack_1c = (CDeformableModelInstance *)
                           core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                                     (unaff_EBP,0x2f);
              fVar12 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                                 (unaff_EBP,0x30);
              if (fVar12 + (float)pCStack_1c <= 0.0) {
                (*(((this_ptr->base).base.base.vtable._uc)->_uc).releaseFromGrab)
                          ((CCharacter *)this_ptr);
              }
              else if (((this_ptr->base).player_input.action_state.fire != 0) ||
                      (g_MouseButtonFlags.dword != 0)) {
                core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                          (&(this_ptr->base).base.model.base,0x30,1);
                (this_ptr->base).player_input.action_state.fire = 0;
              }
            }
            goto LAB_0051976f;
          }
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      else {
        (*((pCVar13->vtable)._ub)->getInteractionInfo)
                  (pCVar13,(SInteractionInfo *)(auStack_484 + 0x2c));
        if ((pCStack_450 == (CDemonActor *)0x0) || (this_ptr != pCStack_44c)) {
          core_hero_cpp_CHero_stopNearbyInteraction_FUN_004d3af0(&this_ptr->base);
        }
        else {
          pCVar13 = (pCStack_44c->base).nearby_interactive_actor;
          puVar16 = (uint *)((int)pCVar13 + (uint)bVar19 * -8 + 0x34);
          aUStack_2bc[0]._0_4_ = (pCVar13->orient).vec.x;
          *(uint *)((int)aUStack_2bc + (uint)bVar19 * -8 + 4) = *puVar16;
          *(uint *)((int)aUStack_2bc + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
               puVar16[(uint)bVar19 * -2 + 1];
          uVar22 = (uint)((ulonglong)in_stack_fffffb20 >> 0x20);
          fStack_44 = (pCStack_44c->base).player_input.turn_speed * 3.141593f *
                      (float)0.5 * delta_time;
          if (fStack_44 < fStack_43c) {
            fStack_44 = fStack_43c;
          }
          if (fStack_440 < fStack_44) {
            fStack_44 = fStack_440;
          }
          aUStack_2bc[0]._4_4_ =
               core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                         ((float)aUStack_2bc[0]._4_4_ + fStack_44);
          fStack_40 = (this_ptr->base).player_input.look_up_down_speed * 3.141593f *
                      (float)0.5 * delta_time;
          if (fStack_40 < CStack_438.min.y) {
            fStack_40 = CStack_438.min.y;
          }
          if (CStack_438.min.x < fStack_40) {
            fStack_40 = CStack_438.min.x;
          }
          aUStack_2bc[0]._0_4_ =
               core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                         ((float)aUStack_2bc[0]._0_4_ + fStack_40);
          pCVar13 = (this_ptr->base).nearby_interactive_actor;
          pCVar2 = &(this_ptr->base).base.model;
          iVar15 = (*((pCVar13->vtable)._ub)->updateInteraction)
                             (pCVar13,aUStack_2bc,&(this_ptr->base).player_input);
          if (iVar15 == 0) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar2->base,0,1);
            in_stack_fffffb20 = __BITCAST_DOUBLE(CONCAT44(uVar22,this_ptr));
            core_hero_cpp_CHero_stopNearbyInteraction_FUN_004d3af0(&this_ptr->base);
          }
          else {
            fVar12 = core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                               ((((this_ptr->base).nearby_interactive_actor)->orient).vec.y -
                                (this_ptr->base).base.base.orient.vec.y);
            if ((float)-0.01 <= fVar12) {
              if ((double)fVar12 <= 0.01) {
                iVar15 = 0;
              }
              else {
                iVar15 = 5;
              }
            }
            else {
              iVar15 = 6;
            }
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar2->base,iVar15,1);
            pfVar17 = (float *)((int)this_ptr + (uint)bVar19 * -8 + 0x34);
            auStack_24c._8_4_ = (this_ptr->base).base.base.orient.vec.x;
            afStack_240[(uint)bVar19 * -2] = *pfVar17;
            afStack_240[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] = pfVar17[(uint)bVar19 * -2 + 1];
            afStack_240[0] = fVar12 * this_ptr->interact_blend + afStack_240[0];
            core_charactr_cpp_CCharacter_setOrientation_FUN_00433220
                      ((CCharacter *)this_ptr,(UOrientationVector *)(auStack_24c + 8));
            afStack_3b0[0] = fStack_43c + (float)-1;
            auStack_3b8._0_4_ = 0.0;
            auStack_3b8._4_4_ = 0.0;
            pfStack_14 = (float *)afStack_3b0[0];
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                      ((this_ptr->base).nearby_interactive_actor,(CVector3f *)auStack_3b8,
                       (CVector3f *)auStack_28c);
            afStack_2f0[1] = (float)auStack_28c._0_4_;
            afStack_2f0[(uint)bVar19 * -2 + 2] = *(float *)(auStack_28c + (uint)bVar19 * -8 + 4);
            afStack_2f0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 3] =
                 afStack_280[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1];
            pfStack_14 = &this_ptr->interact_blend;
            fStack_250 = afStack_2f0[1] - (this_ptr->base).base.base.location.position.x;
            auStack_24c._0_4_ = afStack_2f0[2] - (this_ptr->base).base.base.location.position.y;
            auStack_24c._4_4_ = afStack_2f0[3] - (this_ptr->base).base.base.location.position.z;
            in_stack_fffffb20 = __BITCAST_DOUBLE(CONCAT44(uVar22,afStack_200 + 1));
            afStack_200[1] = fStack_250;
            afStack_200[(uint)bVar19 * -2 + 2] = *(float *)(auStack_24c + (uint)bVar19 * -8);
            afStack_200[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 3] =
                 afStack_240[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -2];
            core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b40
                      ((CDemonActor *)this_ptr,SUB84(__BITCAST_UINT64(in_stack_fffffb20),0),
                       (CVector3f *)(auStack_150 + 8));
            fStack_d0 = (float)auStack_150._8_4_;
            (&fStack_cc)[(uint)bVar19 * -2] = *(float *)((int)aCStack_144 + (uint)bVar19 * -8);
            *(uint *)(auStack_c8 + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4) =
                 *(uint *)((int)aCStack_144 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 4);
            pCVar20 = &(this_ptr->base).base.model.accumulated_root_motion;
            fStack_2a4 = fStack_d0 * *pfStack_14;
            afStack_2a0[0] = fStack_cc * *pfStack_14;
            afStack_2a0[1] = (float)auStack_c8._0_4_ * *pfStack_14;
            fStack_1e4 = fStack_d0 * *pfStack_14;
            *(float *)((int)&CStack_1e0 + (uint)bVar19 * -8) = afStack_2a0[(uint)bVar19 * -2];
            afStack_1d4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -2] =
                 afStack_2a0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
            if (pCVar20 != (CVector3f *)&fStack_1e4) {
              pCVar20->x = fStack_1e4;
              (this_ptr->base).base.model.accumulated_root_motion.y = CStack_1e0.x;
              (this_ptr->base).base.model.accumulated_root_motion.z = CStack_1e0.y;
            }
            (this_ptr->base).base.model.accumulated_root_motion.y = 0.0;
          }
        }
      }
    }
    else {
      pCStack_18 = (CVector3f *)
                   core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                             (&(this_ptr->base).base.model.base,0x38);
      if (0.0 < (float)pCStack_18) {
        if ((this_ptr->base).base.base.location.position.y <
            (this_ptr->ladder_to_descend->base).location.position.y + 1.0) {
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      else {
        this_ptr->ladder_to_descend = (CLadder *)0x0;
      }
      if (0.0 < this_ptr->ladder_blend_time) {
        if (this_ptr->ladder_blend_time <= delta_time) {
          this_ptr->ladder_blend_time = 0.0;
          fStack_49c = 1.0;
        }
        else {
          fStack_49c = delta_time / this_ptr->ladder_blend_time;
          this_ptr->ladder_blend_time = this_ptr->ladder_blend_time - delta_time;
        }
        pCVar20 = &this_ptr->ladder_offset;
        afStack_2f0[2] = pCVar20->x * fStack_49c;
        pCVar1 = &(this_ptr->base).base.base.location;
        fVar9 = 1.0 - fStack_49c;
        afStack_2f0[3] = (this_ptr->ladder_offset).y * fStack_49c;
        fStack_2e0 = (this_ptr->ladder_offset).z * fStack_49c;
        afStack_320[2] = afStack_2f0[2];
        afStack_320[(uint)bVar19 * -2 + 3] = afStack_2f0[(uint)bVar19 * -2 + 3];
        afStack_320[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4] =
             afStack_2f0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4];
        fVar12 = (this_ptr->base).base.base.location.position.y;
        fVar3 = (this_ptr->base).base.base.location.position.z;
        (pCVar1->position).x = (pCVar1->position).x + afStack_320[2];
        (this_ptr->base).base.base.location.position.y = fVar12 + afStack_320[3];
        (this_ptr->base).base.base.location.position.z = fVar3 + fStack_310;
        pCVar20->x = pCVar20->x * fVar9;
        (this_ptr->ladder_offset).y = (this_ptr->ladder_offset).y * fVar9;
        (this_ptr->ladder_offset).z = (this_ptr->ladder_offset).z * fVar9;
        fStack_54 = fVar9;
        pCStack_18 = (CVector3f *)
                     core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                               (this_ptr->ladder_facing_angle -
                                (this_ptr->base).base.base.orient.vec.y);
        (this_ptr->base).base.turn_angle_accumulator = (float)pCStack_18 * fStack_49c;
      }
      fVar12 = (*((this_ptr->base).base.base.vtable._ub)->cylinderGroundCheck)
                         ((CDemonActor *)this_ptr,(this_ptr->base).base.collision_cylinder_height,
                          (CVector3f *)0x0);
      (this_ptr->base).base.closest_distance_threshold = fVar12;
    }
  }
  else {
    pCStack_18 = (CVector3f *)
                 core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                           (&(this_ptr->base).base.model.base,0x37);
    if (0.0 < (float)pCStack_18) {
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                (&((this_ptr->base).ladder_to_climb)->base,
                 &((this_ptr->base).ladder_to_climb)->ladder_size,(CVector3f *)(auStack_2fc + 8));
      afStack_120[0] = (float)auStack_2fc._8_4_;
      afStack_120[(uint)bVar19 * -2 + 1] = afStack_2f0[(uint)bVar19 * -2];
      afStack_120[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2] =
           afStack_2f0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
      if (afStack_120[1] + (float)-4 < (this_ptr->base).base.base.location.position.y
         ) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,0,1);
      }
    }
    else {
      (this_ptr->base).ladder_to_climb = (CLadder *)0x0;
    }
    if (0.0 < this_ptr->ladder_blend_time) {
      if (this_ptr->ladder_blend_time <= delta_time) {
        this_ptr->ladder_blend_time = 0.0;
        fStack_4a4 = 1.0;
      }
      else {
        fStack_4a4 = delta_time / this_ptr->ladder_blend_time;
        this_ptr->ladder_blend_time = this_ptr->ladder_blend_time - delta_time;
      }
      pCVar20 = &this_ptr->ladder_offset;
      CStack_32c.z = pCVar20->x * fStack_4a4;
      pCVar1 = &(this_ptr->base).base.base.location;
      fVar9 = 1.0 - fStack_4a4;
      afStack_320[0] = (this_ptr->ladder_offset).y * fStack_4a4;
      afStack_320[1] = (this_ptr->ladder_offset).z * fStack_4a4;
      afStack_1d4[3] = CStack_32c.z;
      *(float *)((int)&CStack_1c4 + (uint)bVar19 * -8) = afStack_320[(uint)bVar19 * -2];
      *(float *)((int)&CStack_1c4 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 4) =
           afStack_320[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
      fVar12 = (this_ptr->base).base.base.location.position.y;
      fVar3 = (this_ptr->base).base.base.location.position.z;
      (pCVar1->position).x = (pCVar1->position).x + afStack_1d4[3];
      (this_ptr->base).base.base.location.position.y = fVar12 + CStack_1c4.x;
      (this_ptr->base).base.base.location.position.z = fVar3 + CStack_1c4.y;
      pCVar20->x = pCVar20->x * fVar9;
      (this_ptr->ladder_offset).y = (this_ptr->ladder_offset).y * fVar9;
      (this_ptr->ladder_offset).z = (this_ptr->ladder_offset).z * fVar9;
      fStack_64 = fVar9;
      pCStack_18 = (CVector3f *)
                   core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                             (this_ptr->ladder_facing_angle -
                              (this_ptr->base).base.base.orient.vec.y);
      (this_ptr->base).base.turn_angle_accumulator = (float)pCStack_18 * fStack_4a4;
    }
  }
LAB_0051976f:
  if (0.0 < this_ptr->door_align_timer) {
    if (this_ptr->door_align_timer <= delta_time) {
      this_ptr->door_align_timer = 0.0;
      fStack_498 = 1.0;
    }
    else {
      fStack_498 = delta_time / this_ptr->door_align_timer;
      this_ptr->door_align_timer = this_ptr->door_align_timer - delta_time;
    }
    pCVar20 = &this_ptr->door_align_offset;
    afStack_398[0] = pCVar20->x * fStack_498;
    pCVar21 = &CStack_e0;
    afStack_398[1] = (this_ptr->door_align_offset).y * fStack_498;
    afStack_398[2] = (this_ptr->door_align_offset).z * fStack_498;
    CStack_e0.x = afStack_398[0];
    *(float *)((int)&CStack_e0 + (uint)bVar19 * -8 + 4) = afStack_398[(uint)bVar19 * -2 + 1];
    *(float *)((int)&CStack_e0 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
         afStack_398[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2];
    core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b40
              ((CDemonActor *)this_ptr,pCVar21,(CVector3f *)(auStack_9c + 4));
    pCVar21 = &(this_ptr->base).base.model.accumulated_root_motion;
    CStack_12c.y = (float)auStack_9c._4_4_;
    afStack_120[(uint)bVar19 * -2 + -1] = (&fStack_94)[(uint)bVar19 * -2];
    afStack_120[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
         *(float *)((int)&CStack_90 + (uint)bVar19 * -8 + (uint)bVar19 * -8);
    fVar12 = (this_ptr->base).base.model.accumulated_root_motion.y;
    fVar3 = (this_ptr->base).base.model.accumulated_root_motion.z;
    fStack_48 = 1.0 - fStack_498;
    pCVar21->x = pCVar21->x + CStack_12c.y;
    (this_ptr->base).base.model.accumulated_root_motion.y = fVar12 + CStack_12c.z;
    (this_ptr->base).base.model.accumulated_root_motion.z = fVar3 + afStack_120[0];
    pCVar20->x = pCVar20->x * fStack_48;
    (this_ptr->door_align_offset).y = (this_ptr->door_align_offset).y * fStack_48;
    (this_ptr->door_align_offset).z = (this_ptr->door_align_offset).z * fStack_48;
    fVar12 = core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                       (this_ptr->door_align_yaw - (this_ptr->base).base.base.orient.vec.y);
    (this_ptr->base).base.turn_angle_accumulator = fVar12 * fStack_498;
  }
  pCVar2 = &(this_ptr->base).base.model;
  pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar2->base);
  if ((pSVar11->state_index == 0x26) &&
     (this_ptr_00 = (CAmmoBox *)
                    core_actor_cpp_castToClassHash_FUN_0040c840
                              ((this_ptr->base).object_to_pick_up,g_CAmmoBoxClassInfo.name_hash),
     this_ptr_00 != (CAmmoBox *)0x0)) {
    fVar12 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930(&pCVar2->base);
    core_ammobox_cpp_CAmmoBox_openBox_FUN_0040e6b0(this_ptr_00,fVar12);
  }
  core_charactr_cpp_CCharacter_preProcess_FUN_0042cd30((CCharacter *)this_ptr);
  core_prye_cpp_CPrye_updateTurnBlending_FUN_0051e380(this_ptr,delta_time);
  if (pCStack_60 != (CVector3f *)0x0) {
    (this_ptr->pending_velocity).z = 0.0;
    (this_ptr->pending_velocity).y = (this_ptr->pending_velocity).z;
    (this_ptr->pending_velocity).x = (this_ptr->pending_velocity).y;
  }
  if (((this_ptr->base).ladder_to_climb == (CLadder *)0x0) &&
     (this_ptr->ladder_to_descend == (CLadder *)0x0)) {
    if (local_34 == 0) goto LAB_005199e6;
    pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070
                        (&(this_ptr->base).base.model.base);
    fVar12 = (float)pSVar11->state_index;
    pCVar20 = &(this_ptr->base).base.model.accumulated_root_motion;
    pCVar21 = &(this_ptr->base).base.position_delta;
    CStack_21c.y = pCVar20->x + pCVar21->x;
    CStack_21c.z = (this_ptr->base).base.model.accumulated_root_motion.y +
                   (this_ptr->base).base.position_delta.y;
    afStack_210[0] =
         (this_ptr->base).base.model.accumulated_root_motion.z +
         (this_ptr->base).base.position_delta.z;
    auStack_c8._0_4_ = CStack_21c.y;
    *(float *)(auStack_c8 + (uint)bVar19 * -8 + 4) = afStack_210[(uint)bVar19 * -2 + -1];
    afStack_bc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1] =
         afStack_210[(uint)bVar19 * -2 + (uint)bVar19 * -2];
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    pCVar20->x = (this_ptr->base).base.model.accumulated_root_motion.y;
    (this_ptr->base).base.position_delta.z = 0.0;
    (this_ptr->base).base.position_delta.y = (this_ptr->base).base.position_delta.z;
    pCVar21->x = (this_ptr->base).base.position_delta.y;
    if (fVar12 == 3.64338e-44) {
      auStack_c8._8_4_ = 0.0;
      auStack_c8._4_4_ = 0.0;
      auStack_c8._0_4_ = 0.0;
      fVar3 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
      this_ptr->airborne_timer = 9999.9;
    }
    else {
      if (fVar12 == 3.78351e-44) {
        auStack_c8._8_4_ = 0.0;
        auStack_c8._4_4_ = 0.0;
        auStack_c8._0_4_ = 0.0;
      }
      fVar3 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
    }
    (this_ptr->base).base.velocity.y = fVar3;
    fStack_40 = fVar12;
    core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b40
              ((CDemonActor *)this_ptr,&this_ptr->pending_velocity,(CVector3f *)(auStack_234 + 4));
    CStack_270.y = (float)auStack_234._4_4_;
    afStack_264[(uint)bVar19 * -2 + -1] = afStack_22c[(uint)bVar19 * -2];
    afStack_264[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
         afStack_22c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
    afStack_368[0] = (this_ptr->base).base.velocity.x * delta_time;
    pCVar20 = (CVector3f *)auStack_c8;
    afStack_368[1] = (this_ptr->base).base.velocity.y * delta_time;
    CStack_360.x = (this_ptr->base).base.velocity.z * delta_time;
    afStack_280[2] = afStack_368[0];
    afStack_280[(uint)bVar19 * -2 + 3] = afStack_368[(uint)bVar19 * -2 + 1];
    *(uint *)((int)&CStack_270 + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4) =
         *(uint *)((int)&CStack_360 + (uint)bVar19 * -8 + (uint)bVar19 * -8);
    afStack_bc[0] = afStack_280[2] + CStack_270.y;
    afStack_bc[1] = afStack_280[3] + CStack_270.z;
    afStack_bc[2] = CStack_270.x + afStack_264[0];
    afStack_17c[0] = afStack_280[2] + CStack_270.y;
    afStack_17c[(uint)bVar19 * -2 + 1] = afStack_bc[(uint)bVar19 * -2 + 1];
    afStack_17c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2] =
         afStack_bc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2];
    auStack_c8._0_4_ = (float)auStack_c8._0_4_ + afStack_17c[0];
    auStack_c8._4_4_ = (float)auStack_c8._4_4_ + afStack_17c[1];
    auStack_c8._8_4_ = (float)auStack_c8._8_4_ + afStack_17c[2];
    this_ptr->fall_velocity_snapshot = (this_ptr->base).base.velocity.y;
    core_charactr_cpp_CCharacter_moveAndCollide_FUN_0042c230((CCharacter *)this_ptr,pCVar20);
    if ((this_ptr->base).base.base.location.position.y <
        (this_ptr->base).base.closest_distance_threshold + (float)0.10000000000000001) {
      (this_ptr->base).base.is_on_ground = 1;
    }
    if ((fStack_40 == 3.64338e-44) && ((this_ptr->base).base.is_on_ground != 0)) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"Splat at %3.2f fps\n",(double)(this_ptr->base).base.velocity.y
                );
      fVar12 = -this_ptr->fall_velocity_snapshot;
      if (fVar12 < (float)20) {
        if (fStack_40 == 3.64338e-44) goto LAB_0051b278;
LAB_0051b287:
        (*((this_ptr->base).base.base.vtable._ub)->processFootstepAtOffset)
                  ((CDemonActor *)this_ptr,&g_ZeroVector,fVar12 * 0.025f + 1.0);
        goto LAB_0051b2ad;
      }
      core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)auStack_484);
      fVar3 = (fVar12 + (float)-20) * (float)0.050000000000000003 *
              (float)100;
      auStack_484._4_4_ = fVar3;
      if (0x42c80000 < (int)fVar3) {
        auStack_484._4_4_ = 9999.0;
      }
      pCVar8 = (this_ptr->base).base.base.vtable._uc;
      (this_ptr->base).invincibility_timer = 0.0;
      (*(pCVar8->_uc).processDamage)((CCharacter *)this_ptr,(SDamageInfo *)auStack_484);
      if ((0.0 < (this_ptr->base).base.hit_points) && ((int)fVar3 < 0x42c80001)) {
        in_stack_fffffb20 = 2.12199580479911e-314;
LAB_0051b278:
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,SUB84(__BITCAST_UINT64(in_stack_fffffb20),0),
                   (int)((ulonglong)in_stack_fffffb20 >> 0x20));
        goto LAB_0051b287;
      }
      core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                (&(this_ptr->base).base.model.base,0x1d,1);
      (*((this_ptr->base).base.base.vtable._ub)->playSound)
                ((CDemonActor *)this_ptr,"fall-?.wav");
      iVar15 = (this_ptr->base).base.is_on_ground;
      fVar12 = 0x3F000000;
    }
    else {
LAB_0051b2ad:
      iVar15 = (this_ptr->base).base.is_on_ground;
      fVar12 = 0x3F000000;
    }
    0x3F000000 = fVar12;
    if (iVar15 == 0) {
      this_ptr->airborne_timer = this_ptr->airborne_timer + delta_time;
      auStack_484._12_4_ = fVar12;
      if (iStack_30 == 4) {
        auStack_484._12_4_ = fVar12 * (float)2;
      }
      if (((float)auStack_484._12_4_ < this_ptr->airborne_timer) ||
         (this_ptr->fall_velocity_snapshot < (float)-20)) {
        if (iStack_30 != 0x1a) {
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                    (&(this_ptr->base).base.model.base,0x1a,1);
        }
        (this_ptr->base).base.is_on_ground = 0;
      }
      goto LAB_005199e6;
    }
  }
  else {
    pCStack_18 = &(this_ptr->base).base.model.accumulated_root_motion;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
              ((CDemonActor *)this_ptr,pCStack_18,(CVector3f *)(auStack_28c + 8));
    pCVar1 = &(this_ptr->base).base.base.location;
    afStack_2a0[1] = (float)auStack_28c._8_4_;
    afStack_2a0[(uint)bVar19 * -2 + 2] = afStack_280[(uint)bVar19 * -2];
    afStack_2a0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 3] =
         afStack_280[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
    fVar12 = (this_ptr->base).base.base.location.position.y;
    fVar3 = (this_ptr->base).base.base.location.position.z;
    (pCVar1->position).x = (pCVar1->position).x + afStack_2a0[1];
    (this_ptr->base).base.base.location.position.y = fVar12 + afStack_2a0[2];
    (this_ptr->base).base.base.location.position.z = fVar3 + afStack_2a0[3];
    pCStack_18->z = 0.0;
    pCStack_18->y = pCStack_18->z;
    pCStack_18->x = pCStack_18->y;
  }
  this_ptr->airborne_timer = 0.0;
LAB_005199e6:
  (this_ptr->pending_velocity).z = 0.0;
  (this_ptr->pending_velocity).y = (this_ptr->pending_velocity).z;
  (this_ptr->pending_velocity).x = (this_ptr->pending_velocity).y;
  pCVar10 = g_CGamePtr;
  if (iStack_2c != 0) {
    if (((this_ptr->base).player_input.action_state.draw != 0) ||
       (((this_ptr->base).player_input.action_state.fire != 0 && (this_ptr->guns_drawn == 0)))) {
      if (this_ptr->guns_drawn == 0) {
        if (((this_ptr->base).base.carry_hands[0].carry_actor == (CDemonActor *)0x0) ||
           (((this_ptr->base).inventory.selected_weapon)->number_of_hands_needed == 1)) {
          this_ptr->guns_drawn = 1;
        }
      }
      else {
        this_ptr->guns_drawn = 0;
        if (pCVar10->flashlight_active != 0) {
          pCVar10->flashlight_active = 0;
          (*((this_ptr->base).base.base.vtable._ub)->playSound)
                    ((CDemonActor *)this_ptr,"flashlit.wav");
        }
      }
    }
    if ((this_ptr->base).player_input.action_state.light != 0) {
      pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c840
                          ((this_ptr->base).base.carry_hands[0].carry_actor,
                           g_CDemonActorType_007e1a18.name_hash);
      if (pCVar13 == (CDemonActor *)0x0) {
        if (((this_ptr->weapon == (CWeapon *)0x0) || (this_ptr->weapon->number_of_hands_needed == 1)
            ) && (iVar15 = core_inv_cpp_CInventory_hasItemOfClass_FUN_004dba80
                                     (&(this_ptr->base).inventory,"CLightActor"),
                 iVar15 != 0)) {
          (this_ptr->base).action_pending = 8;
        }
      }
      else {
        (this_ptr->base).action_pending = 9;
      }
    }
    pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c840
                        ((this_ptr->base).base.carry_hands[0].carry_actor,
                         g_CDemonActorType_007e1a18.name_hash);
    if ((pCVar13 != (CDemonActor *)0x0) && (*(int *)(pCVar13[0x1a].create_event + 0x38) != 0)) {
      this_ptr->aim_pitch =
           (this_ptr->base).player_input.look_up_down_speed * 3.141593f *
           (float)2 * delta_time + this_ptr->aim_pitch;
      pCStack_5c = (CVector3f *)core_prye_cpp_CPrye_getFlashlightMinAngle_FUN_0051c0a0(this_ptr);
      pfStack_14 = (float *)core_prye_cpp_CPrye_getFlashlightMaxAngle_FUN_0051c0f0(this_ptr);
      if (this_ptr->aim_pitch < (float)pCStack_5c) {
        this_ptr->aim_pitch = (float)pCStack_5c;
      }
      if ((float)pfStack_14 < this_ptr->aim_pitch) {
        this_ptr->aim_pitch = (float)pfStack_14;
      }
    }
  }
  pCVar5 = (this_ptr->base).inventory.selected_weapon;
  if (pCVar5 == (CWeapon *)0x0) {
    g_CGamePtr->flashlight_active = 0;
  }
  else if (pCVar5->can_attach_light == 0) {
    g_CGamePtr->flashlight_active = 0;
  }
  if (iStack_30 != 0) {
    core_prye_cpp_CPrye_updateWeaponLayerActions_FUN_00524940(this_ptr,delta_time);
  }
  if (this_ptr->guns_drawn == 0) {
    fVar12 = this_ptr->guns_drawn_blend - delta_time / 1.2f;
    this_ptr->guns_drawn_blend = fVar12;
    if (fVar12 < 0.0) {
      this_ptr->guns_drawn_blend = 0.0;
    }
  }
  else {
    fVar12 = delta_time / 1.1f + this_ptr->guns_drawn_blend;
    this_ptr->guns_drawn_blend = fVar12;
    if (1.0 < fVar12) {
      this_ptr->guns_drawn_blend = 1.0;
    }
  }
  fVar12 = (this_ptr->right_arm_aim).recoil_timer - delta_time / 0.2f;
  (this_ptr->right_arm_aim).recoil_timer = fVar12;
  if (fVar12 <= 0.0) {
    (this_ptr->right_arm_aim).recoil_timer = 0.0;
  }
  fVar12 = (this_ptr->left_arm_aim).recoil_timer - delta_time / 0.2f;
  (this_ptr->left_arm_aim).recoil_timer = fVar12;
  if (fVar12 <= 0.0) {
    (this_ptr->left_arm_aim).recoil_timer = 0.0;
  }
  if (pCStack_1c != (CDeformableModelInstance *)0x0) {
    core_prye_cpp_CPrye_handleActionButton_FUN_00525930(this_ptr);
  }
  core_prye_cpp_CPrye_updateProceduralAnimation_FUN_0051c1c0(this_ptr);
  pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c840
                      ((this_ptr->base).base.carry_hands[0].carry_actor,
                       g_CDemonActorType_007e1a18.name_hash);
  if ((pCVar13 != (CDemonActor *)0x0) && (this_ptr->weapon != (CWeapon *)0x0)) {
    core_skeleton_cpp_CDeformableModelInstance_computeBoneTransforms_FUN_0054dd10
              (&(this_ptr->base).base.model);
    core_prye_cpp_CPrye_updateWeaponPosition_FUN_0051f360(this_ptr,0);
    core_prye_cpp_CPrye_aimLeftPistol_FUN_00523800(this_ptr);
    core_prye_cpp_CPrye_updateProceduralAnimation_FUN_0051c1c0(this_ptr);
  }
  core_prye_cpp_CPrye_updateArmRecoilBlend_FUN_00524170(this_ptr,delta_time,iStack_20);
  core_prye_cpp_CPrye_updateClothSimulation_FUN_00526cf0(this_ptr);
  core_charactr_cpp_CCharacter_applyGestureLookAt_FUN_00433350((CCharacter *)this_ptr,delta_time);
  pCVar2 = &(this_ptr->base).base.model;
  fVar12 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350(&pCVar2->base,0x11);
  if (fVar12 <= 0.0) {
    core_hero_cpp_CHero_stopPushingBox_FUN_004d3850(&this_ptr->base);
  }
  else {
    fVar12 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930(&pCVar2->base);
    if ((1.0 < fVar12) &&
       (pCVar14 = (CBoxActor *)
                  core_actor_cpp_castToClassHash_FUN_0040c840
                            (&((this_ptr->base).pushed_object)->base,g_CBoxActorClassInfo.name_hash)
       , pCVar14 != (CBoxActor *)0x0)) {
      core_prye_cpp_CPrye_getHandsMidpoint_FUN_0051c100(this_ptr,(CVector3f *)auStack_2fc);
      pCVar20 = &CStack_338;
      CStack_338.x = (float)auStack_2fc._0_4_;
      *(uint *)((int)&CStack_338 + (uint)bVar19 * -8 + 4) =
           *(uint *)(auStack_2fc + (uint)bVar19 * -8 + 4);
      *(float *)((int)&CStack_338 + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4 + 8) =
           afStack_2f0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,pCVar20,&CStack_1c4);
      pCVar20 = &CStack_32c;
      fStack_2c0 = CStack_1c4.x;
      *(uint *)((int)aUStack_2bc + (uint)bVar19 * -8) =
           *(uint *)((int)&CStack_1c4 + (uint)bVar19 * -8 + 4);
      *(uint *)((int)aUStack_2bc + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 4) =
           *(uint *)((int)&CStack_1c4 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
      CStack_1b0.y = fStack_2c0 - (float)auStack_3c8._0_4_;
      CStack_1b0.z = (float)aUStack_2bc[0]._0_4_ - (float)auStack_3c8._4_4_;
      afStack_1a4[0] = (float)aUStack_2bc[0]._4_4_ - (float)auStack_3c8._8_4_;
      CStack_32c.x = fStack_2c0 - (float)auStack_3c8._0_4_;
      afStack_320[(uint)bVar19 * -2 + -2] = afStack_1a4[(uint)bVar19 * -2 + -1];
      afStack_320[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1] =
           afStack_1a4[(uint)bVar19 * -2 + (uint)bVar19 * -2];
      CStack_32c.y = 0.0;
      core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b40
                ((CDemonActor *)this_ptr,pCVar20,&CStack_2cc);
      CStack_1e0.y = CStack_2cc.x;
      afStack_1d4[(uint)bVar19 * -2 + -1] = *(float *)((int)&CStack_2cc + (uint)bVar19 * -8 + 4);
      afStack_1d4[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
           *(float *)((int)&CStack_2cc + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
      if (0.0 < afStack_1d4[0]) {
        core_boxactor_cpp_CBoxActor_resolveRayPush_FUN_0041ff20
                  (pCVar14,(CVector3f *)auStack_3c8,&CStack_32c);
      }
    }
  }
  core_prye_cpp_CPrye_updateWeaponPosition_FUN_0051f360(this_ptr,0);
  core_prye_cpp_CPrye_autoAimAtThreat_FUN_00522b00(this_ptr,0,delta_time);
  core_prye_cpp_CPrye_autoAimAtThreat_FUN_00522b00(this_ptr,1,delta_time);
  core_prye_cpp_CPrye_handleFireButton_FUN_005263c0(this_ptr,delta_time);
  core_inv_cpp_CInventory_updateInventory_FUN_004dcdb0(&(this_ptr->base).inventory);
  core_prye_cpp_CPrye_processWeaponTick_FUN_00526dc0(this_ptr,delta_time);
  pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c840
                      ((this_ptr->base).base.carry_hands[0].carry_actor,
                       g_CDemonActorType_007e1a18.name_hash);
  if (pCVar13 != (CDemonActor *)0x0) {
    pCVar13[0x1a].create_event[0x38] = '\x01';
    pCVar13[0x1a].create_event[0x39] = '\0';
    pCVar13[0x1a].create_event[0x3a] = '\0';
    pCVar13[0x1a].create_event[0x3b] = '\0';
    pCVar13 = (this_ptr->base).base.carry_hands[0].carry_actor;
    (*((pCVar13->vtable)._ub)->process)(pCVar13,delta_time);
  }
  if (pCStack_1c == (CDeformableModelInstance *)0x0) {
    core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
  }
  else {
    fVar12 = (this_ptr->base).hero_action_range + delta_time;
    (this_ptr->base).hero_action_range = fVar12;
    if ((float)0.25 < fVar12) {
      core_hero_cpp_CHero_findHeroAction_FUN_004d4900(&this_ptr->base,1);
    }
  }
  if ((this_ptr->weapon != (CWeapon *)0x0) && ((this_ptr->weapon->base).is_transparent != 0)) {
    (this_ptr->base).base.base.is_transparent = 1;
    return;
  }
  return;
}
