// Name: core_stranger.cpp_CStranger_processFrame_FUN_00563060
// Address: 00563060
// Address Range: [[00563060, 005656e9]]
// Convention: __cdecl
// Signature: void __cdecl core_stranger_cpp_CStranger_processFrame_FUN_00563060(CStranger *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_stranger_cpp_CStranger_processFrame_FUN_00563060(CStranger *this_ptr,float delta_time)

{
  CLocation *pCVar1;
  CDeformableModelInstance *pCVar2;
  CVector3f *pCVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  CDemonActor *pCVar9;
  CLadder *pCVar10;
  CWeapon *pCVar11;
  CBoxActor *pCVar12;
  EWalkState EVar13;
  int iVar14;
  CCharacter_full_vtable *pCVar15;
  float fVar16;
  float fVar17;
  CGame *pCVar18;
  SMotion *pSVar19;
  CAmmoBox *this_ptr_00;
  float fVar20;
  float fVar21;
  uint uVar22;
  int iVar23;
  float *pfVar24;
  uint *puVar25;
  CBoundingBox3D *pCVar26;
  int desired_state_index;
  byte bVar27;
  float afStackY_138c [956];
  CCharacter *this_ptr_01;
  CStranger *pCVar28;
  CVector3f *pCVar29;
  double dVar30;
  float fStack_470;
  float fStack_46c;
  CMotionController *pCStack_468;
  float fStack_454;
  byte auStack_450 [52];
  CDemonActor *pCStack_41c;
  CStranger *pCStack_418;
  CCharacter *pCStack_40c;
  CCharacter *pCStack_408;
  CBoundingBox3D CStack_404;
  float fStack_3ec;
  float fStack_3e8;
  float fStack_3e4;
  float fStack_3e0;
  float fStack_3dc;
  float fStack_3d8;
  CBoundingBox3D local_3d4;
  float local_3bc;
  float fStack_3b8;
  float fStack_3b4;
  float fStack_3b0;
  float fStack_3ac;
  float fStack_3a8;
  float fStack_3a4;
  float fStack_3a0;
  float afStack_39c [4];
  CVector3f CStack_38c;
  float afStack_380 [5];
  byte auStack_36c [8];
  float afStack_364 [2];
  CVector3f CStack_35c;
  float fStack_350;
  float fStack_34c;
  float afStack_348 [5];
  CVector3f CStack_334;
  float afStack_328 [2];
  CVector3f aCStack_320 [2];
  float fStack_304;
  float afStack_300 [4];
  float fStack_2f0;
  float fStack_2ec;
  float fStack_2e8;
  byte auStack_2d4 [8];
  float afStack_2cc [7];
  CVector3f CStack_2b0;
  CVector3f CStack_2a0;
  float fStack_294;
  CVector3f aCStack_290 [2];
  CVector3f CStack_278;
  float fStack_26c;
  float afStack_268 [4];
  float fStack_258;
  float fStack_254;
  float fStack_250;
  float fStack_24c;
  float fStack_248;
  float fStack_244;
  float fStack_240;
  CVector3f CStack_23c;
  float fStack_230;
  float afStack_22c [2];
  CVector3f CStack_224;
  CVector3f CStack_218;
  float fStack_20c;
  float afStack_208 [3];
  byte auStack_1fc [12];
  float fStack_1f0;
  byte auStack_1ec [8];
  float afStack_1e4 [5];
  float fStack_1d0;
  float afStack_1cc [5];
  float fStack_1b8;
  uint uStack_1b4;
  float fStack_1b0;
  float fStack_1a0;
  byte auStack_19c [12];
  float afStack_190 [2];
  CVector3f CStack_188;
  CVector3f aCStack_17c [2];
  float fStack_15c;
  float fStack_158;
  CVector3f CStack_154;
  CVector3f CStack_148;
  CVector3f CStack_13c;
  float fStack_130;
  UOrientationVector UStack_12c;
  CVector3f CStack_11c;
  CVector3f CStack_110;
  CVector3f aCStack_104 [2];
  float fStack_e8;
  float afStack_e4 [4];
  float fStack_d4;
  byte auStack_d0 [12];
  float fStack_c4;
  float afStack_c0 [6];
  CVector3f CStack_a8;
  float fStack_9c;
  CVector3f CStack_98;
  float afStack_8c [5];
  CMotionController *pCStack_78;
  CMotionController *pCStack_74;
  uint uStack_70;
  CMotionController *pCStack_64;
  int iStack_60;
  CBoxActor *pCStack_5c;
  float fStack_58;
  CDeformableModelInstance *pCStack_54;
  CMotionController *pCStack_50;
  CMotionController *pCStack_48;
  CCharacter *pCStack_44;
  float fStack_40;
  uint uStack_3c;
  int iStack_34;
  CMotionController *pCStack_30;
  int local_2c;
  int iStack_28;
  int iStack_24;
  CLadder *pCStack_20;
  CCharacter_full_vtable *pCStack_1c;
  CMotionController *pCStack_18;
  float fStack_14;
  
  bVar27 = 0;
  local_2c = core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                       (g_CEventListPtr,"DebugActionPending");
  pCVar9 = (this_ptr->base).base.carry_hands[1].carry_actor;
  if ((pCVar9 != (CDemonActor *)0x0) && ((this_ptr->carry_object_bbox).max.x < -999999.0f)) {
    (*((pCVar9->vtable)._ub)->getBoundingBox)(pCVar9,&local_3d4);
    pCVar26 = &local_3d4;
    pfVar24 = &local_3bc;
    for (iVar23 = 6; iVar23 != 0; iVar23 = iVar23 + -1) {
      *pfVar24 = (pCVar26->min).x;
      pCVar26 = (CBoundingBox3D *)((int)pCVar26 + ((uint)bVar27 * -2 + 1) * 4);
      pfVar24 = pfVar24 + (uint)bVar27 * -2 + 1;
    }
    if (&this_ptr->carry_object_bbox != (CBoundingBox3D *)&local_3bc) {
      (this_ptr->carry_object_bbox).min.x = local_3bc;
      (this_ptr->carry_object_bbox).min.y = fStack_3b8;
      (this_ptr->carry_object_bbox).min.z = fStack_3b4;
    }
    pCVar29 = &(this_ptr->carry_object_bbox).max;
    if (pCVar29 != (CVector3f *)&fStack_3b0) {
      pCVar29->x = fStack_3b0;
      (this_ptr->carry_object_bbox).max.y = fStack_3ac;
      (this_ptr->carry_object_bbox).max.z = fStack_3a8;
    }
    CStack_2a0.y = (this_ptr->carry_object_bbox).min.x + (this_ptr->carry_object_bbox).max.x;
    CStack_2a0.z = (this_ptr->carry_object_bbox).min.y + (this_ptr->carry_object_bbox).max.y;
    fStack_294 = (this_ptr->carry_object_bbox).min.z + (this_ptr->carry_object_bbox).max.z;
    fStack_230 = CStack_2a0.y;
    afStack_22c[(uint)bVar27 * -2] = *(float *)((int)&CStack_2a0 + (uint)bVar27 * -8 + 8);
    afStack_22c[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1] =
         (&fStack_294)[(uint)bVar27 * -2 + (uint)bVar27 * -2];
    CStack_13c.z = fStack_230 * 0.5f;
    fStack_130 = afStack_22c[0] * 0.5f;
    UStack_12c.vec.x = afStack_22c[1] * 0.5f;
    auStack_19c._8_4_ = fStack_230 * 0.5f;
    afStack_190[(uint)bVar27 * -2] = (&fStack_130)[(uint)bVar27 * -2];
    afStack_190[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1] =
         *(float *)((int)&UStack_12c + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4);
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
              ((this_ptr->base).base.carry_hands[1].carry_actor,(CVector3f *)(auStack_19c + 8),
               &CStack_278);
    pCVar29 = &CStack_38c;
    CStack_38c.x = CStack_278.x;
    afStack_380[(uint)bVar27 * -2 + -2] = *(float *)((int)&CStack_278 + (uint)bVar27 * -8 + 4);
    afStack_380[(uint)bVar27 * -2 + (uint)bVar27 * -2 + -1] =
         *(float *)((int)&CStack_278 + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4 + 8);
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
              ((CDemonActor *)this_ptr,pCVar29,&CStack_23c);
    CStack_334.z = CStack_23c.x;
    afStack_328[(uint)bVar27 * -2] = *(float *)((int)&CStack_23c + (uint)bVar27 * -8 + 4);
    afStack_328[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1] =
         *(float *)((int)&CStack_23c + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8);
    if (&this_ptr->carry_object_world_center != (CVector3f *)&CStack_334.z) {
      (this_ptr->carry_object_world_center).x = CStack_334.z;
      (this_ptr->carry_object_world_center).y = afStack_328[0];
      (this_ptr->carry_object_world_center).z = afStack_328[1];
    }
  }
  core_charactr_cpp_CCharacter_processSmoking_FUN_0042a7a0((CCharacter *)this_ptr,delta_time);
  core_game_cpp_CGame_slamDT_FUN_004bd460(g_CGamePtr,delta_time);
  fVar20 = (this_ptr->base).invincibility_timer - delta_time;
  (this_ptr->base).invincibility_timer = fVar20;
  if (fVar20 < 0.0) {
    (this_ptr->base).invincibility_timer = 0.0;
  }
  fVar20 = this_ptr->action_timer - delta_time;
  this_ptr->action_timer = fVar20;
  if (fVar20 < 0.0) {
    this_ptr->action_timer = 0.0;
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
  core_stranger_cpp_CStranger_getHandsMidpoint_FUN_00565f30(this_ptr,aCStack_290);
  pCVar29 = (CVector3f *)(auStack_1ec + 4);
  auStack_1ec._4_4_ = aCStack_290[0].x;
  afStack_1e4[(uint)bVar27 * -2] = *(float *)((int)aCStack_290 + (uint)bVar27 * -8 + 4);
  afStack_1e4[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1] =
       *(float *)((int)aCStack_290 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8);
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            ((CDemonActor *)this_ptr,pCVar29,aCStack_320);
  fStack_20c = aCStack_320[0].x;
  afStack_208[(uint)bVar27 * -2] = *(float *)((int)aCStack_320 + (uint)bVar27 * -8 + 4);
  pCVar28 = this_ptr;
  fVar20 = delta_time;
  afStack_208[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1] =
       *(float *)((int)aCStack_320 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8);
  core_stranger_cpp_CStranger_processMotionEvents_FUN_005656f0(pCVar28,fVar20);
  iStack_34 = 1;
  fStack_40 = 1.4013e-45;
  uStack_3c = 1;
  iStack_28 = 1;
  iStack_24 = 1;
  pCVar9 = (this_ptr->base).base.grabbed_by;
  if (pCVar9 != (CDemonActor *)0x0) {
    iStack_34 = 0;
    uStack_3c = 0;
    iStack_28 = 0;
    iStack_24 = 0;
    fStack_40 = 0.0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"grabbedBy=%s\n",pCVar9);
    }
  }
  if ((this_ptr->base).pushed_object != (CBoxActor *)0x0) {
    iStack_28 = 0;
    iStack_24 = 0;
    iStack_34 = 0;
    uStack_3c = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710
                (g_CConsolePtr,"pushedObject=%s\n",(this_ptr->base).pushed_object);
    }
  }
  if (((this_ptr->base).ladder_to_climb != (CLadder *)0x0) ||
     (this_ptr->ladder_to_descend != (CLadder *)0x0)) {
    fStack_40 = 0.0;
    uStack_3c = 0;
    iStack_28 = 0;
    iStack_24 = 0;
    iStack_34 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"ladder\n");
    }
  }
  if (((this_ptr->base).object_to_pick_up != (CDemonActor *)0x0) || (this_ptr->action_pending == 4))
  {
    iStack_28 = 0;
    iStack_24 = 0;
    iStack_34 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"pickup\n");
    }
  }
  pCVar2 = &(this_ptr->base).base.model;
  pCStack_18 = (CMotionController *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                         (&pCVar2->base,0x24);
  if ((((0.0 < (float)pCStack_18) ||
       (pCStack_18 = (CMotionController *)
                     core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                               (&pCVar2->base,0x28), 0.0 < (float)pCStack_18)) ||
      (pCStack_18 = (CMotionController *)
                    core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                              (&pCVar2->base,0x29), 0.0 < (float)pCStack_18)) ||
     ((this_ptr->base).base.hit_points <= 0.0)) {
    uStack_3c = 0;
    iStack_28 = 0;
    iStack_24 = 0;
    iStack_34 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"hurt\n");
    }
  }
  pCVar2 = &(this_ptr->base).base.model;
  pCStack_18 = (CMotionController *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                         (&pCVar2->base,0x1c);
  if (((0.0 < (float)pCStack_18) ||
      (pCStack_18 = (CMotionController *)
                    core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                              (&pCVar2->base,0x1d), 0.0 < (float)pCStack_18)) ||
     ((pCStack_18 = (CMotionController *)
                    core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                              (&pCVar2->base,0x1e), 0.0 < (float)pCStack_18 ||
      ((this_ptr->action_pending == 5 || ((this_ptr->base).door_to_open != (CDoor *)0x0)))))) {
    iStack_24 = 0;
    iStack_34 = 0;
    iStack_28 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"door\n");
    }
  }
  pCStack_18 = (CMotionController *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                         (&(this_ptr->base).base.model.base,0x2e);
  if (0.0 < (float)pCStack_18) {
    uStack_3c = 0;
    iStack_28 = 0;
    fStack_40 = 0.0;
    iStack_24 = 0;
    iStack_34 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"sitting\n");
    }
  }
  if (this_ptr->action_pending == 1) {
    iStack_24 = 0;
    iStack_28 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"stashinventory\n");
    }
  }
  if (this_ptr->action_pending == 2) {
    iStack_24 = 0;
    iStack_28 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"placeobject\n");
    }
  }
  if (this_ptr->action_pending == 6) {
    iStack_24 = 0;
    iStack_28 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"putdownobject\n");
    }
  }
  if (this_ptr->action_pending == 3) {
    iStack_24 = 0;
    iStack_28 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"toss\n");
    }
  }
  if (this_ptr->action_pending == 7) {
    iStack_24 = 0;
    iStack_28 = 0;
    if (local_2c != 0) {
      engine_console_cpp_CConsole_printf_FUN_00436710(g_CConsolePtr,"attackmelee\n");
    }
  }
  if ((this_ptr->base).base.grabbed_by == (CDemonActor *)0x0) {
    if ((this_ptr->base).base.base.standing_platform != (CPlatform *)0x0) {
      fStack_40 = 1.4013e-45;
    }
    if ((this_ptr->base).base.base.location.position.y !=
        (this_ptr->base).base.closest_distance_threshold) {
      fStack_40 = 1.4013e-45;
    }
  }
  (this_ptr->base).base.walk_step_speed = (this_ptr->base).base.model.accumulated_root_motion.z;
  core_charactr_cpp_CCharacter_updateTurnSpeed_FUN_0042b2a0((CCharacter *)this_ptr,delta_time);
  pCVar2 = &(this_ptr->base).base.model;
  pSVar19 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0(&pCVar2->base);
  if ((pSVar19->state_index == 4) ||
     (pSVar19 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0(&pCVar2->base),
     pSVar19->state_index == 5)) {
    (this_ptr->base).base.model.accumulated_root_motion.x =
         (this_ptr->base).base.model.accumulated_root_motion.x * (float)2;
  }
  if ((this_ptr->base).nearby_interactive_actor == (CDemonActor *)0x0) {
    fVar20 = this_ptr->interact_blend - delta_time * (float)2;
    this_ptr->interact_blend = fVar20;
    if (fVar20 < 0.0) {
      this_ptr->interact_blend = 0.0;
    }
  }
  else {
    fVar20 = delta_time * (float)2 + this_ptr->interact_blend;
    this_ptr->interact_blend = fVar20;
    if (1.0 < fVar20) {
      this_ptr->interact_blend = 1.0;
    }
  }
  pCVar10 = (this_ptr->base).ladder_to_climb;
  uStack_70 = 1;
  if (pCVar10 == (CLadder *)0x0) {
    if (this_ptr->ladder_to_descend == (CLadder *)0x0) {
      pCVar9 = (this_ptr->base).nearby_interactive_actor;
      if (pCVar9 == (CDemonActor *)0x0) {
        pCVar9 = (this_ptr->base).base.grabbed_by;
        if (pCVar9 == (CDemonActor *)0x0) {
          pCVar12 = (this_ptr->base).pushed_object;
          if (pCVar12 == (CBoxActor *)0x0) {
            iVar23 = core_charactr_cpp_CCharacter_processWalking_FUN_004287f0
                               ((CCharacter *)this_ptr,delta_time);
            pCVar2 = &(this_ptr->base).base.model;
            if (iVar23 == 0) {
              if (iStack_34 != 0) {
                pSVar19 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0
                                    (&pCVar2->base);
                switch(pSVar19->state_index) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                  if ((this_ptr->base).base.is_on_ground != 0) {
                    desired_state_index = 0;
                    pSVar19 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0
                                        (&(this_ptr->base).base.model.base);
                    iVar23 = pSVar19->state_index;
                    if ((this_ptr->base).player_input.action_state.walk == 0) {
                      if ((this_ptr->base).player_input.action_state.backup == 0) {
                        fVar20 = (this_ptr->base).player_input.strafe_speed;
                        if ((float)-0.01 <= fVar20) {
                          if (0.01 < (double)fVar20) {
                            desired_state_index = 5;
                          }
                        }
                        else {
                          desired_state_index = 4;
                        }
                      }
                      else {
                        desired_state_index = 2;
                      }
                    }
                    else if ((this_ptr->base).player_input.action_state.run == 0) {
                      desired_state_index = 1;
                    }
                    else {
                      desired_state_index = 3;
                    }
                    pCStack_78 = &(this_ptr->base).base.model.base;
                    pCStack_18 = (CMotionController *)
                                 core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                                           (pCStack_78,1);
                    pCStack_1c = (CCharacter_full_vtable *)((float)pCStack_18 * 2.5f);
                    pCStack_18 = (CMotionController *)
                                 core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                                           (pCStack_78,3);
                    pCStack_1c = (CCharacter_full_vtable *)
                                 ((float)pCStack_18 * 3.5f + (float)pCStack_1c);
                    pCStack_18 = (CMotionController *)
                                 core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                                           (pCStack_78,2);
                    fVar17 = (float)pCStack_18 * 1.5f;
                    fVar20 = (this_ptr->base).player_input.strafe_speed;
                    fVar16 = (this_ptr->base).player_input.turn_speed *
                             (this_ptr->base).base.turn_speed;
                    iVar14 = (this_ptr->base).player_input.action_state.jump;
                    (this_ptr->base).base.turn_angle_accumulator = fVar16;
                    fVar21 = (this_ptr->base).base.turn_angle_accumulator;
                    fVar4 = (this_ptr->base).base.turn_angle_accumulator;
                    fVar5 = (this_ptr->right_arm_aim).aim_yaw;
                    fVar6 = (this_ptr->left_arm_aim).aim_yaw;
                    fVar7 = (this_ptr->right_arm_aim).target_yaw;
                    fVar8 = (this_ptr->left_arm_aim).target_yaw;
                    this_ptr->turn_angle = this_ptr->turn_angle - fVar16;
                    (this_ptr->right_arm_aim).aim_yaw = fVar5 - fVar16;
                    (this_ptr->left_arm_aim).aim_yaw = fVar6 - fVar21;
                    (this_ptr->right_arm_aim).target_yaw = fVar7 - fVar21;
                    fVar21 = (this_ptr->base).base.position_delta.x;
                    (this_ptr->left_arm_aim).target_yaw = fVar8 - fVar4;
                    (this_ptr->base).base.position_delta.x =
                         fVar20 * delta_time * (fVar17 + (float)pCStack_1c) + fVar21;
                    if ((iVar14 != 0) && ((this_ptr->base).base.layer_action_index != 0xe)) {
                      switch(iVar23) {
                      case 0:
                      case 1:
                      case 2:
                      case 4:
                      case 5:
                        desired_state_index = 0xb;
                        break;
                      case 3:
                        desired_state_index = 7;
                        break;
                      default:
                        goto switchD_00564db7_default;
                      }
                      (this_ptr->base).base.is_on_ground = 0;
                    }
switchD_00564db7_default:
                    if (desired_state_index != iVar23) {
                      core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                                (&(this_ptr->base).base.model.base,desired_state_index,1);
                    }
                    if ((this_ptr->base).player_input.action_state.use_item != 0) {
                      core_hero_cpp_CHero_tryUseSelectedItem_FUN_004cfc80(&this_ptr->base);
                      uStack_70 = 0;
                      break;
                    }
                  }
                  uStack_70 = 0;
                  break;
                case 7:
                case 8:
                case 9:
                case 10:
                case 0xb:
                case 0xc:
                case 0xd:
                case 0xe:
                  (this_ptr->base).base.is_on_ground = 0;
                }
              }
            }
            else {
              EVar13 = (this_ptr->base).base.walk_state;
              if (EVar13 < 2) {
                if (EVar13 == WALK_STATE_WALKING) {
                  iVar23 = 1;
                }
                else {
                  iVar23 = 0;
                }
LAB_00564b9f:
                core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                          (&(this_ptr->base).base.model.base,iVar23,1);
              }
              else {
                if (EVar13 < WALK_STATE_NO_PATH) {
                  iVar23 = 3;
                  goto LAB_00564b9f;
                }
                if (EVar13 != WALK_STATE_NO_PATH) {
                  iVar23 = 0;
                  goto LAB_00564b9f;
                }
                core_motion_cpp_CMotionController_setDesiredState_FUN_00503620(&pCVar2->base,0,1);
                engine_console_cpp_CConsole_printf_FUN_00436710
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
            pCStack_20 = pCVar10;
            if ((this_ptr->base).player_input.action_state.fire != 0) {
              (*((pCVar12->base).vtable._ub)->getBoundingBox)(&pCVar12->base,&CStack_404);
              pCVar26 = &CStack_404;
              pfVar24 = &fStack_3ec;
              for (iVar23 = 6; iVar23 != 0; iVar23 = iVar23 + -1) {
                *pfVar24 = (pCVar26->min).x;
                pCVar26 = (CBoundingBox3D *)((int)pCVar26 + ((uint)bVar27 * -2 + 1) * 4);
                pfVar24 = pfVar24 + (uint)bVar27 * -2 + 1;
              }
              fStack_350 = fStack_3ec + fStack_3e0;
              fStack_34c = fStack_3e8 + fStack_3dc;
              afStack_348[0] = fStack_3e4 + fStack_3d8;
              fStack_254 = fStack_3ec + fStack_3e0;
              afStack_268[(uint)bVar27 * -2 + 6] = afStack_348[(uint)bVar27 * -2 + -1];
              afStack_268[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 7] =
                   afStack_348[(uint)bVar27 * -2 + (uint)bVar27 * -2];
              afStack_8c[0] = fStack_254 * 0.5f;
              afStack_8c[1] = fStack_250 * 0.5f;
              afStack_8c[2] = fStack_24c * 0.5f;
              aCStack_17c[0].x = fStack_254 * 0.5f;
              *(float *)((int)aCStack_17c + (uint)bVar27 * -8 + 4) =
                   afStack_8c[(uint)bVar27 * -2 + 1];
              *(float *)((int)aCStack_17c + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8) =
                   afStack_8c[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 2];
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                        (&((this_ptr->base).pushed_object)->base,aCStack_17c,&CStack_11c);
              pCVar29 = &CStack_224;
              CStack_224.x = CStack_11c.x;
              *(uint *)((int)&CStack_224 + (uint)bVar27 * -8 + 4) =
                   *(uint *)((int)&CStack_11c + (uint)bVar27 * -8 + 4);
              *(uint *)((int)&CStack_224 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8) =
                   *(uint *)
                    ((int)&CStack_11c + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4 + 8);
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                        ((CDemonActor *)this_ptr,pCVar29,&CStack_110);
              auStack_d0._8_4_ = CStack_110.x;
              afStack_c0[(uint)bVar27 * -2 + -1] =
                   *(float *)((int)aCStack_104 + (uint)bVar27 * -8 + -8);
              afStack_c0[(uint)bVar27 * -2 + (uint)bVar27 * -2] =
                   *(float *)((int)aCStack_104 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + -4);
              core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0
                        ((CVector3f *)(auStack_d0 + 8),aCStack_104);
              fStack_1d0 = aCStack_104[0].x;
              afStack_1cc[(uint)bVar27 * -2] = *(float *)((int)aCStack_104 + (uint)bVar27 * -8 + 4);
              afStack_1cc[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1] =
                   *(float *)((int)aCStack_104 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8);
              pCStack_468 = (CMotionController *)
                            core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0(afStack_1cc[0]);
              pCStack_18 = pCStack_468;
              fStack_1a0 = fStack_3e0 - fStack_3ec;
              auStack_19c._0_4_ = fStack_3dc - fStack_3e8;
              auStack_19c._4_4_ = fStack_3d8 - fStack_3e4;
              afStack_268[2] = fStack_3e0 - fStack_3ec;
              afStack_268[(uint)bVar27 * -2 + 3] = *(float *)(auStack_19c + (uint)bVar27 * -8);
              afStack_268[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 4] =
                   afStack_190[(uint)bVar27 * -2 + (uint)bVar27 * -2 + -2];
              fStack_d4 = afStack_268[2] * 0.5f;
              auStack_d0._0_4_ = afStack_268[3] * 0.5f;
              auStack_d0._4_4_ = fStack_258 * 0.5f;
              fStack_1b8 = afStack_268[2] * 0.5f;
              afStack_1cc[(uint)bVar27 * -2 + 6] = *(float *)(auStack_d0 + (uint)bVar27 * -8);
              afStack_1cc[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 7] =
                   *(float *)(auStack_d0 + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4 + 4);
              uStack_1b4 = 0;
              if ((((afStack_c0[0] - SQRT(fStack_1b0 * fStack_1b0 + fStack_1b8 * fStack_1b8) <
                     (float)3) && (1.0 < fStack_c4)) &&
                  (fStack_c4 < (float)5)) &&
                 (ABS((float)pCStack_468) < (float)0.78539816337500001)) {
                pCStack_50 = (CMotionController *)(delta_time * 3.141593f);
                if ((float)pCStack_468 < -(float)pCStack_50) {
                  pCStack_468 = (CMotionController *)-(float)pCStack_50;
                }
                if ((float)pCStack_50 < (float)pCStack_468) {
                  pCStack_468 = pCStack_50;
                }
                (this_ptr->base).base.base.orient.vec.y =
                     (this_ptr->base).base.base.orient.vec.y + (float)pCStack_468;
                core_charactr_cpp_CCharacter_setOrientation_FUN_00429d60
                          ((CCharacter *)this_ptr,&(this_ptr->base).base.base.orient);
                goto switchD_00564c2e_caseD_6;
              }
            }
            if (pCStack_20 == (CLadder *)0x0) {
              core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                        (&(this_ptr->base).base.model.base,0,1);
              core_hero_cpp_CHero_stopPushingBox_FUN_004cf830(&this_ptr->base);
            }
          }
        }
        else {
          if ((this_ptr->base).base.grabbed_type == 0) {
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                      ((CDemonActor *)this_ptr,&(pCVar9->location).position,
                       (CVector3f *)(auStack_36c + 4));
            CStack_98.x = (float)auStack_36c._4_4_;
            afStack_8c[(uint)bVar27 * -2 + -2] = afStack_364[(uint)bVar27 * -2];
            afStack_8c[(uint)bVar27 * -2 + (uint)bVar27 * -2 + -1] =
                 afStack_364[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1];
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0(&CStack_98,&CStack_188)
            ;
            afStack_1cc[2] = CStack_188.x;
            afStack_1cc[(uint)bVar27 * -2 + 3] =
                 *(float *)((int)aCStack_17c + (uint)bVar27 * -8 + -8);
            afStack_1cc[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 4] =
                 *(float *)((int)aCStack_17c + (uint)bVar27 * -8 + (uint)bVar27 * -8 + -4);
            pCStack_18 = (CMotionController *)
                         core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0(afStack_1cc[3]);
            pCStack_30 = pCStack_18;
            if ((float)pCStack_18 < -1.570796f) {
              pCStack_30 = (CMotionController *)((float)pCStack_18 + 3.141593f);
            }
            if (1.570796f < (float)pCStack_30) {
              pCStack_30 = (CMotionController *)((float)pCStack_30 + -3.141593f);
            }
            pCStack_64 = (CMotionController *)(delta_time * 3.141593f);
            pCStack_74 = (CMotionController *)-(float)pCStack_64;
            if ((float)pCStack_30 < (float)pCStack_74) {
              pCStack_30 = pCStack_74;
            }
            if ((float)pCStack_64 < (float)pCStack_30) {
              pCStack_30 = pCStack_64;
            }
            (this_ptr->base).base.base.orient.vec.y =
                 (this_ptr->base).base.base.orient.vec.y + (float)pCStack_30;
            core_charactr_cpp_CCharacter_setOrientation_FUN_00429d60
                      ((CCharacter *)this_ptr,&(this_ptr->base).base.base.orient);
          }
          pCStack_44 = (CCharacter *)(this_ptr->base).base.grabbed_by;
          pCStack_1c = (pCStack_44->base).vtable._uc;
          pCStack_54 = &(this_ptr->base).base.model;
          core_skeleton_cpp_CDeformableModelInstance_getBoneCachedModelPosition_FUN_00546a90
                    (pCStack_54,0,&CStack_35c);
          pCVar15 = pCStack_1c;
          this_ptr_01 = pCStack_44;
          pCVar29 = &CStack_218;
          CStack_218.x = CStack_35c.x;
          *(uint *)((int)&CStack_218 + (uint)bVar27 * -8 + 4) =
               *(uint *)((int)&CStack_35c + (uint)bVar27 * -8 + 4);
          pCVar28 = this_ptr;
          *(uint *)((int)&CStack_218 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8) =
               *(uint *)((int)&CStack_35c + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8);
          iVar23 = (*(pCVar15->_uc).attractActorToward)(this_ptr_01,(CDemonActor *)pCVar28,pCVar29);
          if (iVar23 == 0) {
            (this_ptr->base).base.grabbed_by = (CDemonActor *)0x0;
          }
          else if ((this_ptr->base).base.grabbed_by != (CDemonActor *)0x0) {
            fVar20 = this_ptr->grab_timer + delta_time;
            this_ptr->grab_timer = fVar20;
            if ((1.5f <= fVar20) && ((this_ptr->base).base.grabbed_type != 1)) {
              fVar20 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                                 (pCStack_48,0x22);
              fVar21 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                                 (pCStack_48,0x23);
              if (fVar21 + fVar20 <= 0.0) {
                (*(((this_ptr->base).base.base.vtable._uc)->_uc).releaseFromGrab)
                          ((CCharacter *)this_ptr);
              }
              else if ((this_ptr->base).player_input.action_state.fire != 0) {
                core_motion_cpp_CMotionController_setDesiredState_FUN_00503620(pCStack_48,0x23,1);
                (this_ptr->base).player_input.action_state.fire = 0;
              }
            }
            goto switchD_00564c2e_caseD_6;
          }
          core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      else {
        (*((pCVar9->vtable)._ub)->getInteractionInfo)
                  (pCVar9,(SInteractionInfo *)(auStack_450 + 0x2c));
        if ((pCStack_41c == (CDemonActor *)0x0) || (this_ptr != pCStack_418)) {
          core_hero_cpp_CHero_stopNearbyInteraction_FUN_004cfad0(&this_ptr->base);
        }
        else {
          pCVar9 = (pCStack_418->base).nearby_interactive_actor;
          pfVar24 = (float *)((int)pCVar9 + (uint)bVar27 * -8 + 0x34);
          auStack_2d4._4_4_ = (pCVar9->orient).vec.x;
          afStack_2cc[(uint)bVar27 * -2] = *pfVar24;
          afStack_2cc[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1] = pfVar24[(uint)bVar27 * -2 + 1];
          pCStack_44 = (CCharacter *)
                       ((pCStack_418->base).player_input.turn_speed * 3.141593f *
                        (float)0.5 * delta_time);
          if ((float)pCStack_44 < (float)pCStack_408) {
            pCStack_44 = pCStack_408;
          }
          if ((float)pCStack_40c < (float)pCStack_44) {
            pCStack_44 = pCStack_40c;
          }
          afStack_2cc[0] =
               core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0(afStack_2cc[0] + (float)pCStack_44);
          fStack_40 = (this_ptr->base).player_input.look_up_down_speed * 3.141593f *
                      (float)0.5 * delta_time;
          if (fStack_40 < CStack_404.min.y) {
            fStack_40 = CStack_404.min.y;
          }
          if (CStack_404.min.x < fStack_40) {
            fStack_40 = CStack_404.min.x;
          }
          auStack_2d4._4_4_ =
               core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0((float)auStack_2d4._4_4_ + fStack_40);
          pCVar9 = (this_ptr->base).nearby_interactive_actor;
          pCVar2 = &(this_ptr->base).base.model;
          fStack_14 = (float)auStack_2d4._4_4_;
          iVar23 = (*((pCVar9->vtable)._ub)->updateInteraction)
                             (pCVar9,(UOrientationVector *)(auStack_2d4 + 4),
                              &(this_ptr->base).player_input);
          if (iVar23 == 0) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_00503620(&pCVar2->base,0,1);
            core_hero_cpp_CHero_stopNearbyInteraction_FUN_004cfad0(&this_ptr->base);
          }
          else {
            fVar20 = core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0
                               ((((this_ptr->base).nearby_interactive_actor)->orient).vec.y -
                                (this_ptr->base).base.base.orient.vec.y);
            if ((float)-0.01 <= fVar20) {
              if ((double)fVar20 <= 0.01) {
                iVar23 = 0;
              }
              else {
                iVar23 = 4;
              }
            }
            else {
              iVar23 = 5;
            }
            core_motion_cpp_CMotionController_setDesiredState_FUN_00503620(&pCVar2->base,iVar23,1);
            puVar25 = (uint *)((int)this_ptr + (uint)bVar27 * -8 + 0x34);
            UStack_12c.vec.x = (this_ptr->base).base.base.orient.vec.x;
            *(uint *)((int)&UStack_12c + (uint)bVar27 * -8 + 4) = *puVar25;
            *(uint *)((int)&UStack_12c + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8) =
                 puVar25[(uint)bVar27 * -2 + 1];
            UStack_12c.vec.y = fVar20 * this_ptr->interact_blend + UStack_12c.vec.y;
            core_charactr_cpp_CCharacter_setOrientation_FUN_00429d60
                      ((CCharacter *)this_ptr,&UStack_12c);
            CStack_a8.z = (float)pCStack_408 + (float)-1;
            CStack_a8.x = 0.0;
            CStack_a8.y = 0.0;
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                      ((this_ptr->base).nearby_interactive_actor,&CStack_a8,(CVector3f *)auStack_36c
                      );
            afStack_328[1] = (float)auStack_36c._0_4_;
            *(uint *)((int)aCStack_320 + (uint)bVar27 * -8) =
                 *(uint *)(auStack_36c + (uint)bVar27 * -8 + 4);
            *(float *)((int)aCStack_320 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 4) =
                 afStack_364[(uint)bVar27 * -2 + (uint)bVar27 * -2];
            pfVar24 = &this_ptr->interact_blend;
            fStack_9c = afStack_328[1] - (this_ptr->base).base.base.location.position.x;
            CStack_98.x = aCStack_320[0].x - (this_ptr->base).base.base.location.position.y;
            pCVar29 = &CStack_2a0;
            CStack_98.y = aCStack_320[0].y - (this_ptr->base).base.base.location.position.z;
            CStack_2a0.x = fStack_9c;
            *(uint *)((int)&CStack_2a0 + (uint)bVar27 * -8 + 4) =
                 *(uint *)((int)&CStack_98 + (uint)bVar27 * -8);
            *(float *)((int)&CStack_2a0 + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4 + 8) =
                 afStack_8c[(uint)bVar27 * -2 + (uint)bVar27 * -2 + -2];
            core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408d30
                      ((CDemonActor *)this_ptr,pCVar29,(CVector3f *)auStack_1ec);
            afStack_1cc[1] = (float)auStack_1ec._0_4_;
            afStack_1cc[(uint)bVar27 * -2 + 2] = afStack_1e4[(uint)bVar27 * -2 + -1];
            afStack_1cc[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 3] =
                 afStack_1e4[(uint)bVar27 * -2 + (uint)bVar27 * -2];
            pCVar29 = &(this_ptr->base).base.model.accumulated_root_motion;
            fStack_15c = afStack_1cc[1] * *pfVar24;
            fStack_158 = afStack_1cc[2] * *pfVar24;
            CStack_154.x = afStack_1cc[3] * *pfVar24;
            CStack_278.z = afStack_1cc[1] * *pfVar24;
            afStack_268[(uint)bVar27 * -2 + -1] = (&fStack_158)[(uint)bVar27 * -2];
            afStack_268[(uint)bVar27 * -2 + (uint)bVar27 * -2] =
                 *(float *)((int)&CStack_154 + (uint)bVar27 * -8 + (uint)bVar27 * -8);
            if (pCVar29 != (CVector3f *)&CStack_278.z) {
              pCVar29->x = CStack_278.z;
              (this_ptr->base).base.model.accumulated_root_motion.y = fStack_26c;
              (this_ptr->base).base.model.accumulated_root_motion.z = afStack_268[0];
            }
            (this_ptr->base).base.model.accumulated_root_motion.y = 0.0;
          }
        }
      }
    }
    else {
      pCStack_18 = (CMotionController *)
                   core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                             (&(this_ptr->base).base.model.base,0x2b);
      if (0.0 < (float)pCStack_18) {
        if ((this_ptr->base).base.base.location.position.y <
            (this_ptr->ladder_to_descend->base).location.position.y + 1.0) {
          core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      else {
        this_ptr->ladder_to_descend = (CLadder *)0x0;
      }
      if (0.0 < this_ptr->ladder_blend_time) {
        if (this_ptr->ladder_blend_time <= delta_time) {
          this_ptr->ladder_blend_time = 0.0;
          fStack_46c = 1.0;
        }
        else {
          fStack_46c = delta_time / this_ptr->ladder_blend_time;
          this_ptr->ladder_blend_time = this_ptr->ladder_blend_time - delta_time;
        }
        pCVar29 = &this_ptr->ladder_offset;
        fStack_248 = pCVar29->x * fStack_46c;
        pCVar1 = &(this_ptr->base).base.base.location;
        fVar4 = 1.0 - fStack_46c;
        fStack_244 = (this_ptr->ladder_offset).y * fStack_46c;
        fStack_240 = (this_ptr->ladder_offset).z * fStack_46c;
        afStack_2cc[0] = fStack_248;
        afStack_2cc[(uint)bVar27 * -2 + 1] = afStack_268[(uint)bVar27 * -2 + 9];
        afStack_2cc[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 2] =
             afStack_268[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 10];
        fVar20 = (this_ptr->base).base.base.location.position.y;
        fVar21 = (this_ptr->base).base.base.location.position.z;
        (pCVar1->position).x = (pCVar1->position).x + afStack_2cc[0];
        (this_ptr->base).base.base.location.position.y = fVar20 + afStack_2cc[1];
        (this_ptr->base).base.base.location.position.z = fVar21 + afStack_2cc[2];
        pCVar29->x = pCVar29->x * fVar4;
        (this_ptr->ladder_offset).y = (this_ptr->ladder_offset).y * fVar4;
        (this_ptr->ladder_offset).z = (this_ptr->ladder_offset).z * fVar4;
        fStack_58 = fVar4;
        pCStack_18 = (CMotionController *)
                     core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0
                               (this_ptr->ladder_facing_angle -
                                (this_ptr->base).base.base.orient.vec.y);
        (this_ptr->base).base.turn_angle_accumulator = (float)pCStack_18 * fStack_46c;
      }
      fVar20 = (*((this_ptr->base).base.base.vtable._ub)->cylinderGroundCheck)
                         ((CDemonActor *)this_ptr,(this_ptr->base).base.collision_cylinder_height,
                          (CVector3f *)0x0);
      (this_ptr->base).base.closest_distance_threshold = fVar20;
    }
  }
  else {
    pCStack_18 = (CMotionController *)
                 core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0
                           (&(this_ptr->base).base.model.base,0x2a);
    if (0.0 < (float)pCStack_18) {
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                (&((this_ptr->base).ladder_to_climb)->base,
                 &((this_ptr->base).ladder_to_climb)->ladder_size,(CVector3f *)(auStack_1fc + 8));
      afStack_300[1] = (float)auStack_1fc._8_4_;
      afStack_300[(uint)bVar27 * -2 + 2] = (&fStack_1f0)[(uint)bVar27 * -2];
      afStack_300[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 3] =
           *(float *)(auStack_1ec + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4);
      if (afStack_300[2] + (float)-4 < (this_ptr->base).base.base.location.position.y
         ) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                  (&(this_ptr->base).base.model.base,0,1);
      }
    }
    else {
      (this_ptr->base).ladder_to_climb = (CLadder *)0x0;
    }
    if (0.0 < this_ptr->ladder_blend_time) {
      if (this_ptr->ladder_blend_time <= delta_time) {
        this_ptr->ladder_blend_time = 0.0;
        fStack_470 = 1.0;
      }
      else {
        fStack_470 = delta_time / this_ptr->ladder_blend_time;
        this_ptr->ladder_blend_time = this_ptr->ladder_blend_time - delta_time;
      }
      pCVar29 = &this_ptr->ladder_offset;
      fStack_3a4 = pCVar29->x * fStack_470;
      pCVar1 = &(this_ptr->base).base.base.location;
      pCVar12 = (CBoxActor *)(1.0 - fStack_470);
      fStack_3a0 = (this_ptr->ladder_offset).y * fStack_470;
      afStack_39c[0] = (this_ptr->ladder_offset).z * fStack_470;
      fStack_2f0 = fStack_3a4;
      afStack_300[(uint)bVar27 * -2 + 5] = afStack_39c[(uint)bVar27 * -2 + -1];
      afStack_300[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 6] =
           afStack_39c[(uint)bVar27 * -2 + (uint)bVar27 * -2];
      fVar20 = (this_ptr->base).base.base.location.position.y;
      fVar21 = (this_ptr->base).base.base.location.position.z;
      (pCVar1->position).x = (pCVar1->position).x + fStack_2f0;
      (this_ptr->base).base.base.location.position.y = fVar20 + fStack_2ec;
      (this_ptr->base).base.base.location.position.z = fVar21 + fStack_2e8;
      pCVar29->x = pCVar29->x * (float)pCVar12;
      (this_ptr->ladder_offset).y = (this_ptr->ladder_offset).y * (float)pCVar12;
      (this_ptr->ladder_offset).z = (this_ptr->ladder_offset).z * (float)pCVar12;
      pCStack_5c = pCVar12;
      pCStack_18 = (CMotionController *)
                   core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0
                             (this_ptr->ladder_facing_angle -
                              (this_ptr->base).base.base.orient.vec.y);
      (this_ptr->base).base.turn_angle_accumulator = (float)pCStack_18 * fStack_470;
    }
  }
switchD_00564c2e_caseD_6:
  pCVar2 = &(this_ptr->base).base.model;
  pSVar19 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0(&pCVar2->base);
  if ((pSVar19->state_index == 0x1b) &&
     (this_ptr_00 = (CAmmoBox *)
                    core_actor_cpp_castToClassHash_FUN_0040c8f0
                              ((this_ptr->base).object_to_pick_up,g_CAmmoBoxClassInfo.name_hash),
     this_ptr_00 != (CAmmoBox *)0x0)) {
    fVar20 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00503e60(&pCVar2->base);
    core_ammobox_cpp_CAmmoBox_openBox_FUN_0040e600(this_ptr_00,fVar20);
  }
  core_charactr_cpp_CCharacter_preProcess_FUN_00424470((CCharacter *)this_ptr);
  core_stranger_cpp_CStranger_updateTurnBlending_FUN_00567530(this_ptr,delta_time);
  if (iStack_60 != 0) {
    (this_ptr->pending_velocity).z = 0.0;
    (this_ptr->pending_velocity).y = (this_ptr->pending_velocity).z;
    (this_ptr->pending_velocity).x = (this_ptr->pending_velocity).y;
  }
  if (((this_ptr->base).ladder_to_climb == (CLadder *)0x0) &&
     (this_ptr->ladder_to_descend == (CLadder *)0x0)) {
    if (pCStack_30 == (CMotionController *)0x0) goto LAB_005639ef;
    pCStack_50 = &(this_ptr->base).base.model.base;
    pSVar19 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_005035c0(pCStack_50);
    fVar20 = 18.0f * delta_time;
    pCVar29 = &(this_ptr->base).base.model.accumulated_root_motion;
    iVar23 = pSVar19->state_index;
    pCVar3 = &(this_ptr->base).base.position_delta;
    CStack_38c.y = pCVar29->x + pCVar3->x;
    CStack_38c.z = (this_ptr->base).base.model.accumulated_root_motion.y +
                   (this_ptr->base).base.position_delta.y;
    afStack_380[0] =
         (this_ptr->base).base.model.accumulated_root_motion.z +
         (this_ptr->base).base.position_delta.z;
    CStack_2b0.x = CStack_38c.y;
    *(float *)((int)&CStack_2b0 + ((uint)bVar27 * -2 + -1) * 4 + 8) =
         afStack_380[(uint)bVar27 * -2 + -1];
    *(float *)((int)&CStack_2b0 + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4 + 8) =
         afStack_380[(uint)bVar27 * -2 + (uint)bVar27 * -2];
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    pCVar29->x = (this_ptr->base).base.model.accumulated_root_motion.y;
    (this_ptr->base).base.position_delta.z = 0.0;
    (this_ptr->base).base.position_delta.y = (this_ptr->base).base.position_delta.z;
    pCVar3->x = (this_ptr->base).base.position_delta.y;
    fStack_58 = fVar20;
    iStack_28 = iVar23;
    if (iVar23 == 7) {
      CStack_2b0.x = 0.0;
      CStack_2b0.y = 0.0;
      this_ptr->jump_speed = 18.0f;
      this_ptr->airborne_timer = 0.0;
      CStack_2b0.z = fVar20;
    }
    else {
      if (iVar23 == 8) {
        fVar4 = (float)32;
        fVar21 = (this_ptr->base).base.velocity.y;
        this_ptr->jump_speed = 18.0f;
        fVar21 = fVar21 - delta_time * fVar4;
        this_ptr->airborne_timer = 0.0;
        CStack_2b0.z = fVar20;
        goto LAB_00564f88;
      }
      if (iVar23 == 9) {
        fVar4 = (float)32;
        CStack_2b0.x = 0.0;
        CStack_2b0.y = 0.0;
        fVar21 = 0.5f * 18.0f;
        CStack_2b0.z = this_ptr->jump_speed * delta_time;
        this_ptr->airborne_timer = 0.0;
        fVar20 = (this_ptr->base).base.velocity.y;
        this_ptr->jump_speed = this_ptr->jump_speed - fVar21 * delta_time;
        fVar21 = this_ptr->jump_speed;
        (this_ptr->base).base.velocity.y = fVar20 - delta_time * fVar4;
        if (fVar21 < 0.0) {
          this_ptr->jump_speed = 0.0;
          core_motion_cpp_CMotionController_setDesiredState_FUN_00503620(pCStack_50,0xf,1);
        }
      }
      else if (iVar23 == 10) {
        CStack_2b0.y = 0.0;
        CStack_2b0.x = 0.0;
        CStack_2b0.z = fVar20;
      }
      else if (iVar23 == 0xb) {
        this_ptr->airborne_timer = 0.0;
        this_ptr->jump_speed = 10.0f;
      }
      else if (iVar23 == 0xc) {
        CStack_2b0.z = 10.0f * delta_time;
        fVar20 = (float)32;
        fVar21 = (this_ptr->base).base.velocity.y;
        this_ptr->jump_speed = 10.0f;
        fVar21 = fVar21 - delta_time * fVar20;
        this_ptr->airborne_timer = 0.0;
LAB_00564f88:
        CStack_2b0.y = 0.0;
        CStack_2b0.x = 0.0;
LAB_00564f8a:
        (this_ptr->base).base.velocity.y = fVar21;
      }
      else if (iVar23 == 0xd) {
        fVar4 = (float)32;
        CStack_2b0.x = 0.0;
        CStack_2b0.y = 0.0;
        fVar21 = 0.5f * 10.0f;
        CStack_2b0.z = this_ptr->jump_speed * delta_time;
        this_ptr->airborne_timer = 0.0;
        fVar20 = (this_ptr->base).base.velocity.y;
        this_ptr->jump_speed = this_ptr->jump_speed - fVar21 * delta_time;
        fVar21 = this_ptr->jump_speed;
        (this_ptr->base).base.velocity.y = fVar20 - delta_time * fVar4;
        if (fVar21 < 0.0) {
          this_ptr->jump_speed = 0.0;
          core_motion_cpp_CMotionController_setDesiredState_FUN_00503620(pCStack_50,0xf,1);
        }
      }
      else {
        if (iVar23 != 0xe) {
          if (iVar23 == 0xf) {
            CStack_2b0.z = 0.0;
            fVar21 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
            this_ptr->airborne_timer = 9999.9;
            goto LAB_00564f88;
          }
          if (iVar23 == 0x10) {
            CStack_2b0.z = 0.0;
            CStack_2b0.y = 0.0;
            CStack_2b0.x = 0.0;
            fVar21 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
          }
          else {
            fVar21 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
          }
          goto LAB_00564f8a;
        }
        CStack_2b0.y = 0.0;
      }
    }
    core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408d30
              ((CDemonActor *)this_ptr,&this_ptr->pending_velocity,&CStack_13c);
    CStack_2a0.z = CStack_13c.x;
    (&fStack_294)[(uint)bVar27 * -2] = *(float *)((int)&CStack_13c + (uint)bVar27 * -8 + 4);
    *(uint *)((int)aCStack_290 + (uint)bVar27 * -8 + (uint)bVar27 * -8) =
         *(uint *)((int)&CStack_13c + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4 + 8);
    fStack_304 = (this_ptr->base).base.velocity.x * delta_time;
    pCVar29 = &CStack_2b0;
    afStack_300[0] = (this_ptr->base).base.velocity.y * delta_time;
    afStack_300[1] = (this_ptr->base).base.velocity.z * delta_time;
    afStack_364[0] = fStack_304;
    afStack_364[(uint)bVar27 * -2 + 1] = afStack_300[(uint)bVar27 * -2];
    *(float *)((int)&CStack_35c + (uint)bVar27 * -8 + (uint)bVar27 * -8) =
         afStack_300[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1];
    CStack_11c.y = afStack_364[0] + CStack_2a0.z;
    CStack_11c.z = afStack_364[1] + fStack_294;
    CStack_110.x = CStack_35c.x + aCStack_290[0].x;
    afStack_e4[2] = afStack_364[0] + CStack_2a0.z;
    afStack_e4[(uint)bVar27 * -2 + 3] = *(float *)((int)&CStack_11c + (uint)bVar27 * -8 + 8);
    afStack_e4[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 4] =
         *(float *)((int)aCStack_104 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + -0xc);
    CStack_2b0.x = CStack_2b0.x + afStack_e4[2];
    CStack_2b0.y = CStack_2b0.y + afStack_e4[3];
    CStack_2b0.z = CStack_2b0.z + fStack_d4;
    this_ptr->fall_velocity_snapshot = (this_ptr->base).base.velocity.y;
    core_charactr_cpp_CCharacter_moveAndCollide_FUN_00423a60((CCharacter *)this_ptr,pCVar29);
    if ((this_ptr->base).base.base.location.position.y <
        (this_ptr->base).base.closest_distance_threshold + (float)0.10000000000000001) {
      (this_ptr->base).base.is_on_ground = 1;
    }
    if (((iStack_28 == 0xf) || (iStack_28 == 9)) || (iStack_28 == 0xd)) {
      if ((this_ptr->base).base.is_on_ground != 0) {
        engine_console_cpp_CConsole_printf_FUN_00436710
                  (g_CConsolePtr,"Splat at %3.2f fps\n",
                   (double)(this_ptr->base).base.velocity.y);
        fVar20 = -this_ptr->fall_velocity_snapshot;
        dVar30 = (double)fVar20;
        if (fVar20 < (float)20) {
          if (((iStack_28 == 0xd) || (iStack_28 == 9)) || (iStack_28 == 0xf)) goto LAB_0056514e;
        }
        else {
          core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)auStack_450);
          fVar21 = (float)(((float10)dVar30 + (float10)-20) *
                           (float10)0.050000000000000003 * (float10)100);
          auStack_450._4_4_ = fVar21;
          if (0x42c80000 < (int)fVar21) {
            auStack_450._4_4_ = 9999.0;
          }
          pCVar15 = (this_ptr->base).base.base.vtable._uc;
          (this_ptr->base).invincibility_timer = 0.0;
          (*(pCVar15->_uc).processDamage)((CCharacter *)this_ptr,(SDamageInfo *)auStack_450);
          if (((this_ptr->base).base.hit_points <= 0.0) || (0x42c80000 < (int)fVar21)) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                      (&(this_ptr->base).base.model.base,0x12,1);
            (*((this_ptr->base).base.base.vtable._ub)->playSound)
                      ((CDemonActor *)this_ptr,"fall-?.wav");
            iVar23 = (this_ptr->base).base.is_on_ground;
            fStack_454 = 0.5f;
            goto joined_r0x00565514;
          }
          dVar30 = 2.12199579936439e-314;
LAB_0056514e:
          core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                    (&(this_ptr->base).base.model.base,SUB84(__BITCAST_UINT64(dVar30),0),
                     (int)((ulonglong)dVar30 >> 0x20));
        }
        (*((this_ptr->base).base.base.vtable._ub)->processFootstepAtOffset)
                  ((CDemonActor *)this_ptr,&g_ZeroVector,fVar20 * 0.025f + 1.0);
      }
      iVar23 = (this_ptr->base).base.is_on_ground;
      fStack_454 = 0.5f;
    }
    else {
      iVar23 = (this_ptr->base).base.is_on_ground;
      fStack_454 = 0.5f;
    }
joined_r0x00565514:
    0.5f = fStack_454;
    if (iVar23 == 0) {
      this_ptr->airborne_timer = this_ptr->airborne_timer + delta_time;
      if (iStack_28 == 3) {
        fStack_454 = fStack_454 * (float)2;
      }
      if ((fStack_454 < this_ptr->airborne_timer) ||
         (this_ptr->fall_velocity_snapshot < (float)-20)) {
        if (iStack_28 != 0xf) {
          core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                    (&(this_ptr->base).base.model.base,0xf,1);
        }
        (this_ptr->base).base.is_on_ground = 0;
      }
      goto LAB_005639ef;
    }
  }
  else {
    pCVar29 = &(this_ptr->base).base.model.accumulated_root_motion;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408cf0
              ((CDemonActor *)this_ptr,pCVar29,(CVector3f *)auStack_2d4);
    pCVar1 = &(this_ptr->base).base.base.location;
    afStack_268[3] = (float)auStack_2d4._0_4_;
    afStack_268[(uint)bVar27 * -2 + 4] = *(float *)(auStack_2d4 + (uint)bVar27 * -8 + 4);
    afStack_268[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 5] =
         afStack_2cc[(uint)bVar27 * -2 + (uint)bVar27 * -2];
    fVar20 = (this_ptr->base).base.base.location.position.y;
    fVar21 = (this_ptr->base).base.base.location.position.z;
    (pCVar1->position).x = (pCVar1->position).x + afStack_268[3];
    (this_ptr->base).base.base.location.position.y = fVar20 + fStack_258;
    (this_ptr->base).base.base.location.position.z = fVar21 + fStack_254;
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    pCVar29->x = (this_ptr->base).base.model.accumulated_root_motion.y;
  }
  this_ptr->airborne_timer = 0.0;
LAB_005639ef:
  (this_ptr->pending_velocity).z = 0.0;
  (this_ptr->pending_velocity).y = (this_ptr->pending_velocity).z;
  (this_ptr->pending_velocity).x = (this_ptr->pending_velocity).y;
  pCVar18 = g_CGamePtr;
  if (iStack_24 != 0) {
    if ((this_ptr->base).player_input.action_state.draw != 0) {
      if (this_ptr->guns_drawn == 0) {
        this_ptr->guns_drawn = 1;
      }
      else {
        this_ptr->guns_drawn = 0;
        if (pCVar18->flashlight_active != 0) {
          pCVar18->flashlight_active = 0;
          (*((this_ptr->base).base.base.vtable._ub)->playSound)
                    ((CDemonActor *)this_ptr,"flashlit.wav");
        }
      }
    }
    if ((((this_ptr->base).player_input.action_state.light != 0) &&
        (pCVar11 = (this_ptr->base).inventories[0].selected_weapons
                   [(this_ptr->base).inventories[0].current_group], pCVar11 != (CWeapon *)0x0)) &&
       (pCVar11->can_attach_light != 0)) {
      uVar22 = (uint)(g_CGamePtr->flashlight_active == 0);
      g_CGamePtr->flashlight_active = uVar22;
      if (uVar22 != 0) {
        this_ptr->guns_drawn = 1;
      }
      (*((this_ptr->base).base.base.vtable._ub)->playSound)
                ((CDemonActor *)this_ptr,"flashlit.wav");
    }
  }
  pCVar11 = (this_ptr->base).inventories[0].selected_weapons
            [(this_ptr->base).inventories[0].current_group];
  if (pCVar11 == (CWeapon *)0x0) {
    g_CGamePtr->flashlight_active = 0;
  }
  else if (pCVar11->can_attach_light == 0) {
    g_CGamePtr->flashlight_active = 0;
  }
  if (local_2c != 0) {
    core_stranger_cpp_CStranger_updateWeaponLayerActions_FUN_0056db50(this_ptr,delta_time);
  }
  if (this_ptr->guns_drawn == 0) {
    fVar20 = this_ptr->guns_drawn_blend - delta_time / 1.2f;
    this_ptr->guns_drawn_blend = fVar20;
    if (fVar20 < 0.0) {
      this_ptr->guns_drawn_blend = 0.0;
    }
  }
  else {
    fVar20 = delta_time / 1.1f + this_ptr->guns_drawn_blend;
    this_ptr->guns_drawn_blend = fVar20;
    if (1.0 < fVar20) {
      this_ptr->guns_drawn_blend = 1.0;
    }
  }
  fVar20 = (this_ptr->right_arm_aim).recoil_timer - delta_time / 0.2f;
  this_ptr->frame_cleared = 0.0;
  (this_ptr->right_arm_aim).recoil_timer = fVar20;
  if (fVar20 <= 0.0) {
    (this_ptr->right_arm_aim).recoil_timer = 0.0;
  }
  fVar20 = (this_ptr->left_arm_aim).recoil_timer - delta_time / 0.2f;
  (this_ptr->left_arm_aim).recoil_timer = fVar20;
  if (fVar20 <= 0.0) {
    (this_ptr->left_arm_aim).recoil_timer = 0.0;
  }
  if (pCStack_18 != (CMotionController *)0x0) {
    core_stranger_cpp_CStranger_handleActionButton_FUN_0056e4d0(this_ptr);
  }
  core_stranger_cpp_CStranger_updateProceduralAnimation_FUN_00565ff0(this_ptr);
  if ((((this_ptr->base).aim_mode == AIM_MODE_MANUAL) && (this_ptr->weapon != (CWeapon *)0x0)) &&
     (this_ptr->weapon->weapon_type == WEAPON_TYPE_GUN)) {
    core_skeleton_cpp_CDeformableModelInstance_computeBoneTransforms_FUN_00546ae0
              (&(this_ptr->base).base.model);
    core_stranger_cpp_CStranger_updateWeaponPosition_FUN_005683d0(this_ptr,0);
    core_stranger_cpp_CStranger_aimLeftPistol_FUN_0056ca10(this_ptr);
    core_stranger_cpp_CStranger_updateProceduralAnimation_FUN_00565ff0(this_ptr);
  }
  core_stranger_cpp_CStranger_updateArmRecoilBlend_FUN_0056d3d0(this_ptr,delta_time,(int)fStack_14);
  core_stranger_cpp_CStranger_updateClothSimulation_FUN_0056eb60(this_ptr);
  core_charactr_cpp_CCharacter_applyGestureLookAt_FUN_00429e90((CCharacter *)this_ptr,delta_time);
  pCVar2 = &(this_ptr->base).base.model;
  fVar20 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_005038a0(&pCVar2->base,6);
  if (fVar20 <= 0.0) {
    core_hero_cpp_CHero_stopPushingBox_FUN_004cf830(&this_ptr->base);
  }
  else {
    fVar20 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00503e60(&pCVar2->base);
    if ((1.0 < fVar20) &&
       (pCStack_5c = (CBoxActor *)
                     core_actor_cpp_castToClassHash_FUN_0040c8f0
                               (&((this_ptr->base).pushed_object)->base,
                                g_CBoxActorClassInfo.name_hash), pCStack_5c != (CBoxActor *)0x0)) {
      core_stranger_cpp_CStranger_getHandsMidpoint_FUN_00565f30(this_ptr,&CStack_154);
      pCVar29 = (CVector3f *)auStack_19c;
      auStack_19c._0_4_ = CStack_154.x;
      *(uint *)(auStack_19c + (uint)bVar27 * -8 + 4) =
           *(uint *)((int)&CStack_154 + (uint)bVar27 * -8 + 4);
      afStack_190[(uint)bVar27 * -2 + (uint)bVar27 * -2 + -1] =
           *(float *)((int)&CStack_154 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                ((CDemonActor *)this_ptr,pCVar29,(CVector3f *)auStack_d0);
      pCVar29 = &CStack_334;
      CStack_98.y = (float)auStack_d0._0_4_;
      afStack_8c[(uint)bVar27 * -2 + -1] = *(float *)(auStack_d0 + (uint)bVar27 * -8 + 4);
      afStack_8c[(uint)bVar27 * -2 + (uint)bVar27 * -2] =
           *(float *)(auStack_d0 + ((uint)bVar27 * -2 + (uint)bVar27 * -2) * 4 + 8);
      afStack_300[2] = CStack_98.y - (float)auStack_1fc._0_4_;
      afStack_300[3] = CStack_98.z - (float)auStack_1fc._4_4_;
      fStack_2f0 = afStack_8c[0] - (float)auStack_1fc._8_4_;
      CStack_334.x = CStack_98.y - (float)auStack_1fc._0_4_;
      afStack_328[(uint)bVar27 * -2 + -2] = afStack_300[(uint)bVar27 * -2 + 3];
      afStack_328[(uint)bVar27 * -2 + (uint)bVar27 * -2 + -1] =
           afStack_300[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 4];
      CStack_334.y = 0.0;
      core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408d30
                ((CDemonActor *)this_ptr,pCVar29,&CStack_148);
      fStack_e8 = CStack_148.x;
      afStack_e4[(uint)bVar27 * -2] = *(float *)((int)&CStack_148 + (uint)bVar27 * -8 + 4);
      afStack_e4[(uint)bVar27 * -2 + (uint)bVar27 * -2 + 1] =
           *(float *)((int)&CStack_148 + (uint)bVar27 * -8 + (uint)bVar27 * -8 + 8);
      if (0.0 < afStack_e4[1]) {
        core_boxactor_cpp_CBoxActor_resolveRayPush_FUN_0041cb40
                  (pCStack_5c,(CVector3f *)auStack_1fc,&CStack_334);
      }
    }
  }
  core_stranger_cpp_CStranger_updateWeaponPosition_FUN_005683d0(this_ptr,0);
  core_stranger_cpp_CStranger_autoAimAtThreat_FUN_0056bf00(this_ptr,0,delta_time);
  core_stranger_cpp_CStranger_autoAimAtThreat_FUN_0056bf00(this_ptr,1,delta_time);
  core_stranger_cpp_CStranger_handleFireButton_FUN_0056e850(this_ptr,delta_time);
  core_inv_cpp_CInventory_updateInventory_FUN_004dccd0((this_ptr->base).inventories);
  core_stranger_cpp_CStranger_processWeaponTick_FUN_0056eed0(this_ptr,delta_time);
  if ((this_ptr->weapon != (CWeapon *)0x0) && ((this_ptr->weapon->base).is_transparent != 0)) {
    (this_ptr->base).base.base.is_transparent = 1;
  }
  iVar23 = sound_sndmain_cpp_isSfxPlaying_FUN_00550b70(this_ptr->goggle_sfx_handles[0]);
  if (iVar23 == 0) {
    if (g_CGamePtr->goggles_active != 0) {
      sound_sndmain_cpp_killSfx_FUN_00551050(this_ptr->goggle_sfx_handles[1]);
      sound_sndmain_cpp_pushSfxOptions_FUN_00550450();
      sound_sndmain_cpp_setNextSfxFlagBits_FUN_005503a0(1);
      uVar22 = sound_sndmain_cpp_startSfx_FUN_005506b0("goggle-on.wav");
      this_ptr->goggle_sfx_handles[1] = uVar22;
      sound_sndmain_cpp_setNextSfxVolume_FUN_00550270(0.0);
      uVar22 = sound_sndmain_cpp_startSfx_FUN_005506b0("goggle-loop.wav");
      this_ptr->goggle_sfx_handles[0] = uVar22;
      sound_sndmain_cpp_popSfxOptions_FUN_005504d0();
      sound_sndmain_cpp_setSfxFade_FUN_00551080(this_ptr->goggle_sfx_handles[0],1.0,1.0,0);
      return;
    }
  }
  else if (g_CGamePtr->goggles_active == 0) {
    sound_sndmain_cpp_killSfx_FUN_00551050(this_ptr->goggle_sfx_handles[1]);
    sound_sndmain_cpp_killSfx_FUN_00551050(this_ptr->goggle_sfx_handles[0]);
    sound_sndmain_cpp_pushSfxOptions_FUN_00550450();
    sound_sndmain_cpp_setNextSfxFlagBits_FUN_005503a0(1);
    sound_sndmain_cpp_startSfx_FUN_005506b0("goggle-off.wav");
    sound_sndmain_cpp_popSfxOptions_FUN_005504d0();
    return;
  }
  return;
}
